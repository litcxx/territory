#include "server.hpp"

#include <atomic>
#include <cassert>
#include <print>

#include <steam/steamnetworkingsockets.h>

#include "signal/handler.hpp"

namespace lit::net {
server::server(common::client_queue& incomming_queue, common::server_queue& outgoing_queue,
               common::net_config config)
    : incomming_queue_{incomming_queue}, outgoing_queue_{outgoing_queue}, config_{config} {
    assert(ptr_ == nullptr);
    ptr_ = this;
}

server::~server() { shutdown(); }

void server::shutdown() noexcept {
    common::quit.test_and_set(std::memory_order_relaxed);

    if (net_) {
        // close each client
        for (auto client : clients_) {
            net_->CloseConnection(client, 0, "Server is shutting down", true);
        }
        clients_.clear();

        // close listen socket
        net_->CloseListenSocket(listen_);
        listen_ = k_HSteamListenSocket_Invalid;

        // close pool group
        net_->DestroyPollGroup(poll_);
        poll_ = k_HSteamNetPollGroup_Invalid;
    }

    ptr_ = nullptr;
}

void server::start_listening() {
    net_ = SteamNetworkingSockets();

    SteamNetworkingIPAddr addr;
    addr.Clear();
    addr.m_port = config_.port;

    SteamNetworkingConfigValue_t opt[2];
    opt[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
                  reinterpret_cast<void*>(on_steam_net_connection_status_changed));
    opt[1].SetInt32(k_ESteamNetworkingConfig_IP_AllowWithoutAuth, 1);

    listen_ = net_->CreateListenSocketIP(addr, 2, opt);
    if (listen_ == k_HSteamListenSocket_Invalid) {
        throw std::runtime_error("CreateListenSocketIP()");
    }

    poll_ = net_->CreatePollGroup();
    if (poll_ == k_HSteamNetPollGroup_Invalid) {
        throw std::runtime_error("CreatePollGroup()");
    }
}

void server::run() {
    while (!common::quit.test(std::memory_order_relaxed)) {
        // receive all incoming messages from clients
        while (!common::quit.test(std::memory_order_relaxed)) {
            ISteamNetworkingMessage* gns_msg{};
            const int n = net_->ReceiveMessagesOnPollGroup(poll_, &gns_msg, 1);
            if (n == 0) {
                break;
            }
            if (n < 0) {
                throw std::runtime_error("error: ReceiveMessagesOnConnection()");
            }
            assert(clients_.contains(gns_msg->m_conn));

            common::client_msg client_msg;
            client_msg.conn = gns_msg->m_conn;
            if (!client_msg.payload.ParseFromArray(gns_msg->m_pData, gns_msg->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                incomming_queue_.enqueue(std::move(client_msg));
            }

            gns_msg->Release();
        }

        // send to clients
        common::server_queue outgoing_queue;
        swap(outgoing_queue, outgoing_queue_);
        common::server_msg server_msg;
        while (!common::quit.test(std::memory_order_relaxed) &&
               outgoing_queue.try_dequeue(server_msg)) {
            std::string data;
            if (!server_msg.payload.SerializeToString(&data)) {
                std::println(stderr, "Failed SerializeToString");
            } else {
                // TODO check return value
                net_->SendMessageToConnection(server_msg.conn, data.data(),
                                              static_cast<std::uint32_t>(data.size()),
                                              static_cast<int>(server_msg.flag), nullptr);
            }
        }

        net_->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void server::on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
    switch (info->m_info.m_eState) {
        case k_ESteamNetworkingConnectionState_None: {
            break;
        }
        case k_ESteamNetworkingConnectionState_Connecting: {
            assert(!clients_.contains(info->m_hConn));
            std::println("Connect request from: {}", info->m_info.m_szConnectionDescription);

            if (net_->AcceptConnection(info->m_hConn) != k_EResultOK) {
                net_->CloseConnection(info->m_hConn, 0, nullptr, false);
                std::println("Can't accept connection");
                break;
            }

            if (!net_->SetConnectionPollGroup(info->m_hConn, poll_)) {
                net_->CloseConnection(info->m_hConn, 0, nullptr, false);
                std::println("Failed to set poll group");
                break;
            }

            clients_.insert(info->m_hConn);
            break;
        }
        case k_ESteamNetworkingConnectionState_Connected: {
            std::println("k_ESteamNetworkingConnectionState_Connected");
            break;
        }
        case k_ESteamNetworkingConnectionState_ClosedByPeer:
        case k_ESteamNetworkingConnectionState_ProblemDetectedLocally: {
            std::println("Close client: {}", info->m_hConn);
            auto client = clients_.find(info->m_hConn);
            if (client != clients_.end()) {
                clients_.erase(info->m_hConn);
                // TODO notify game loop
            }
            net_->CloseConnection(info->m_hConn, 0, nullptr, false);
            break;
        }
        default: {
            ;
        }
    }
}
}  // namespace lit::net
