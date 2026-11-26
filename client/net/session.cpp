#include "session.hpp"

#include <cassert>
#include <print>
#include <thread>

#include <SDL3/SDL.h>
#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingsockets.h>

#include "signal/handler.hpp"

namespace lit::net {
client::client() {
    assert(ptr_ == nullptr);
    ptr_ = this;

    // initialize GNS
    SteamDatagramErrMsg errMsg;
    if (!GameNetworkingSockets_Init(nullptr, errMsg)) {
        throw std::runtime_error(std::format("GameNetworkingSockets_Init failed.  %s", errMsg));
    }
}

client::~client() {
    if (net_) {
        net_->CloseConnection(conn_, 0, nullptr, false);
        conn_ = k_HSteamNetConnection_Invalid;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    GameNetworkingSockets_Kill();
}

void client::run() {
    connect_to_server();
    main_loop();
}

void client::connect_to_server() {
    net_ = SteamNetworkingSockets();

    SteamNetworkingIPAddr addr;
    addr.ParseString("127.0.0.1:12345");

    SteamNetworkingConfigValue_t opt;
    opt.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
               reinterpret_cast<void*>(on_status_changed));

    conn_ = net_->ConnectByIPAddress(addr, 1, &opt);
    if (conn_ == k_HSteamNetConnection_Invalid) {
        throw std::runtime_error("error: ConnectByIPAddress()");
    }
}

void client::main_loop() {
    while (!common::quit.test(std::memory_order_relaxed)) {
        // receive all incoming messages from server
        while (!common::quit.test(std::memory_order_relaxed)) {
            ISteamNetworkingMessage* gns_msg{};
            int n = net_->ReceiveMessagesOnConnection(conn_, &gns_msg, 1);
            if (n == 0) {
                break;
            }
            if (n < 0) {
                throw std::runtime_error("error: ReceiveMessagesOnConnection()");
            }

            ::game::ServerMessage protobuf_msg;
            if (!protobuf_msg.ParseFromArray(gns_msg->m_pData, gns_msg->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                std::lock_guard lock(msgs_mutex_);
                msgs_.push(std::move(protobuf_msg));
            }

            gns_msg->Release();
        }

        net_->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void client::on_steam_net_connection_status_changed(
    SteamNetConnectionStatusChangedCallback_t* info) {
    switch (info->m_info.m_eState) {
        case k_ESteamNetworkingConnectionState_None: {
            std::println("k_ESteamNetworkingConnectionState_None");
            break;
        }
        case k_ESteamNetworkingConnectionState_Connecting: {
            std::println("k_ESteamNetworkingConnectionState_Connecting");
            break;
        };
        case k_ESteamNetworkingConnectionState_ProblemDetectedLocally: {
            net_->CloseConnection(conn_, 0, nullptr, false);
            conn_ = k_HSteamNetConnection_Invalid;
            throw std::runtime_error("k_ESteamNetworkingConnectionState_ProblemDetectedLocally");
        }
        case k_ESteamNetworkingConnectionState_ClosedByPeer: {
            std::println("k_ESteamNetworkingConnectionState_ClosedByPeer");
            common::quit.test_and_set(std::memory_order_relaxed);
            break;
        }
        default: {
            ;
        }
    }
}
}  // namespace lit::net
