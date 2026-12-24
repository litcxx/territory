#include "server.hpp"

#include <steam/steamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include <array>
#include <atomic>
#include <cassert>
#include <print>
#include <string>

#include "common/config/net_config.hpp"
#include "common/utils/handler.hpp"

namespace lit::snet {
Server::Server(common::ClientQueue& incomming_queue, common::ServerQueue& outgoing_queue,
               common::NetworkConfig config)
    : incomming_queue_{incomming_queue}, outgoing_queue_{outgoing_queue}, config_{config} {
    assert(ptr == nullptr);
    ptr = this;
}

Server::~Server() { shutdown(); }

void Server::shutdown() noexcept {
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

    ptr = nullptr;
}

void Server::start_listening() {
    net_ = SteamNetworkingSockets();

    SteamNetworkingIPAddr addr{};
    addr.Clear();
    addr.m_port = config_.port;

    std::array<SteamNetworkingConfigValue_t, 2> opt{};
    opt[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
                  reinterpret_cast<void*>(on_steam_net_connection_status_changed));
    opt[1].SetInt32(k_ESteamNetworkingConfig_IP_AllowWithoutAuth, 1);

    listen_ = net_->CreateListenSocketIP(addr, 2, opt.data());
    if (listen_ == k_HSteamListenSocket_Invalid) {
        throw std::runtime_error("CreateListenSocketIP()");
    }

    poll_ = net_->CreatePollGroup();
    if (poll_ == k_HSteamNetPollGroup_Invalid) {
        throw std::runtime_error("CreatePollGroup()");
    }
}

void Server::run() {
    while (!common::quit.test(std::memory_order_relaxed)) {
        // receive all incoming messages from clients
        while (!common::quit.test(std::memory_order_relaxed)) {
            ISteamNetworkingMessage* gns_message{};
            const int n = net_->ReceiveMessagesOnPollGroup(poll_, &gns_message, 1);
            if (n == 0) {
                break;
            }
            if (n < 0) {
                throw std::runtime_error("error: ReceiveMessagesOnConnection()");
            }
            assert(clients_.contains(gns_message->m_conn));

            common::ClientMessage client_message;
            client_message.conn = gns_message->m_conn;
            if (!client_message.payload.ParseFromArray(gns_message->m_pData,
                                                       gns_message->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                incomming_queue_.enqueue(std::move(client_message));
            }

            gns_message->Release();
        }

        // send to clients
        common::ServerQueue outgoing_queue;
        swap(outgoing_queue, outgoing_queue_);
        common::ServerMessage server_message;
        while (!common::quit.test(std::memory_order_relaxed) &&
               outgoing_queue.try_dequeue(server_message)) {
            std::string data;
            if (!server_message.payload.SerializeToString(&data)) {
                std::println(stderr, "Failed SerializeToString");
            } else {
                // TODO check return value
                net_->SendMessageToConnection(server_message.conn, data.data(),
                                              static_cast<std::uint32_t>(data.size()),
                                              server_message.send_flags, nullptr);
            }
        }

        net_->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void Server::on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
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
            const auto client = clients_.find(info->m_hConn);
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
}  // namespace lit::snet
