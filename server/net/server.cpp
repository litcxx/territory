#include "server.hpp"

#include <atomic>
#include <cassert>
#include <chrono>
#include <print>
#include <thread>

#include <steam/steamnetworkingsockets.h>

#include "signal/handler.hpp"

namespace lit::net {
server::server() {
    assert(ptr_ == nullptr);
    ptr_ = this;

    // initialize GNS
    SteamDatagramErrMsg errMsg;
    if (!GameNetworkingSockets_Init(nullptr, errMsg)) {
        throw std::runtime_error(std::format("GameNetworkingSockets_Init failed.  %s", errMsg));
    }
}

server::~server() {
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

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    GameNetworkingSockets_Kill();
}

void server::run() {
    start_listening();
    main_loop();
}

void server::start_listening() {
    net_ = SteamNetworkingSockets();

    SteamNetworkingIPAddr addr;
    addr.Clear();
    addr.m_port = 12345;

    SteamNetworkingConfigValue_t opt;
    opt.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
               reinterpret_cast<void*>(on_status_changed));

    listen_ = net_->CreateListenSocketIP(addr, 1, &opt);
    if (listen_ == k_HSteamListenSocket_Invalid) {
        throw std::runtime_error("CreateListenSocketIP()");
    }

    poll_ = net_->CreatePollGroup();
    if (poll_ == k_HSteamNetPollGroup_Invalid) {
        throw std::runtime_error("CreatePollGroup()");
    }
}

void server::main_loop() {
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

            std::println("received");

            ::game::ClientMessage protobuf_msg;
            if (!protobuf_msg.ParseFromArray(gns_msg->m_pData, gns_msg->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                std::lock_guard lock(msgs_mutex_);
                msgs_.push(std::move(protobuf_msg));
            }

            gns_msg->Release();
        }

        net_->RunCallbacks();
    }
}

void server::on_steam_net_connection_status_changed(
    SteamNetConnectionStatusChangedCallback_t* info) {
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
        case k_ESteamNetworkingConnectionState_ClosedByPeer: {
            std::println("k_ESteamNetworkingConnectionState_ClosedByPeer");
            break;
        }
        case k_ESteamNetworkingConnectionState_ProblemDetectedLocally: {
            net_->CloseConnection(info->m_hConn, 0, nullptr, false);
            break;
        }
        default: {
            ;
        }
    }
}
}  // namespace lit::net
