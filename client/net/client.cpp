#include "client.hpp"

#include <atomic>
#include <cassert>
#include <print>
#include <thread>

#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingsockets.h>

#include "signal/handler.hpp"

namespace lit::net {
client::client(SteamNetworkingIPAddr server_addr, common::server_queue& incoming_queue,
               common::client_queue& outgoing_queue)
    : server_addr_{server_addr}, incoming_queue_{incoming_queue}, outgoing_queue_{outgoing_queue} {
    assert(ptr_ == nullptr);
    ptr_ = this;
}

client::~client() { shutdown(); }

void client::shutdown() noexcept {
    common::quit.test_and_set(std::memory_order_relaxed);

    if (net_) {
        net_->CloseConnection(conn_, 0, nullptr, false);
        conn_ = k_HSteamNetConnection_Invalid;
    }

    ptr_ = nullptr;
}

void client::connect() {
    net_ = SteamNetworkingSockets();

    SteamNetworkingConfigValue_t opt[2];
    opt[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
                  reinterpret_cast<void*>(on_status_changed));
    opt[1].SetInt32(k_ESteamNetworkingConfig_IP_AllowWithoutAuth, 1);

    conn_ = net_->ConnectByIPAddress(server_addr_, 2, opt);
    if (conn_ == k_HSteamNetConnection_Invalid) {
        throw std::runtime_error("error: ConnectByIPAddress()");
    }
}

void client::run() {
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

            common::server_msg server_msg;
            server_msg.conn = gns_msg->m_conn;
            if (!server_msg.payload.ParseFromArray(gns_msg->m_pData, gns_msg->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                incoming_queue_.enqueue(std::move(server_msg));
            }

            gns_msg->Release();
        }

        // send to server
        common::client_queue outgoing_queue;
        swap(outgoing_queue, outgoing_queue_);
        common::client_msg client_msg;
        while (!common::quit.test(std::memory_order_relaxed) &&
               outgoing_queue.try_dequeue(client_msg)) {
            std::string data;
            if (!client_msg.payload.SerializeToString(&data)) {
                std::println(stderr, "Failed SerializeToString");
            } else {
                // TODO check return value
                net_->SendMessageToConnection(client_msg.conn, data.data(),
                                              static_cast<std::uint32_t>(data.size()),
                                              static_cast<int>(client_msg.flag), nullptr);
            }
        }

        net_->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void client::on_steam_net_connection_status_changed(
    SteamNetConnectionStatusChangedCallback_t* info) {
    switch (info->m_info.m_eState) {
        case k_ESteamNetworkingConnectionState_None: {
            std::println("client k_ESteamNetworkingConnectionState_None");
            break;
        }
        case k_ESteamNetworkingConnectionState_Connecting: {
            std::println("client k_ESteamNetworkingConnectionState_Connecting");
            break;
        };
        case k_ESteamNetworkingConnectionState_ProblemDetectedLocally: {
            net_->CloseConnection(conn_, 0, nullptr, false);
            conn_ = k_HSteamNetConnection_Invalid;
            throw std::runtime_error(
                "client k_ESteamNetworkingConnectionState_ProblemDetectedLocally");
        }
        case k_ESteamNetworkingConnectionState_ClosedByPeer: {
            std::println("client k_ESteamNetworkingConnectionState_ClosedByPeer");
            common::quit.test_and_set(std::memory_order_relaxed);
            break;
        }
        default: {
            ;
        }
    }
}
}  // namespace lit::net
