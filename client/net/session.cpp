#include "session.hpp"

#include <cassert>
#include <iostream>
#include <print>
#include <string>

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

    if (input_thread_.joinable()) {
        input_thread_.join();
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    GameNetworkingSockets_Kill();
}

void client::run() {
    start_processing_input();
    connect_to_server();
    main_loop();
}

void client::start_processing_input() {
    input_thread_ = std::thread([this]() {
        std::string msg;
        while (!common::quit.test(std::memory_order_relaxed) && std::getline(std::cin, msg)) {
            std::lock_guard lock(msgs_mutex_);
            msgs_.push(std::move(msg));
        }
    });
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
        // receive all incomming messages
        while (!common::quit.test(std::memory_order_relaxed)) {
            ISteamNetworkingMessage* msg{};
            int n = net_->ReceiveMessagesOnConnection(conn_, &msg, 1);
            if (n == 0) {
                break;
            }
            if (n < 0) {
                throw std::runtime_error("error: ReceiveMessagesOnConnection()");
            }
            std::string str(static_cast<char*>(msg->m_pData),
                            static_cast<std::size_t>(msg->m_cbSize));
            std::println("{}", str);
            msg->Release();
        }

        net_->RunCallbacks();

        // send all user inputs untill now
        std::queue<std::string> tmp_msgs;
        {
            std::lock_guard lock(msgs_mutex_);
            tmp_msgs = std::move(msgs_);
        }
        while (!common::quit.test(std::memory_order_relaxed) && !tmp_msgs.empty()) {
            std::string msg = std::move(tmp_msgs.front());
            tmp_msgs.pop();
            net_->SendMessageToConnection(conn_, msg.c_str(),
                                          static_cast<std::uint32_t>(msg.size()),
                                          k_nSteamNetworkingSend_Reliable, nullptr);
        }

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
