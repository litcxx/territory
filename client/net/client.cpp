#include "client.hpp"

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include <array>
#include <atomic>
#include <cassert>
#include <print>
#include <thread>

#include "signal/handler.hpp"
#include "utils/types.hpp"

namespace lit::cnet {
Client::Client(SteamNetworkingIPAddr server_addr, common::ServerQueue& incoming_queue,
               common::ClientQueue& outgoing_queue)
    : server_addr_{server_addr}, incoming_queue_{incoming_queue}, outgoing_queue_{outgoing_queue} {
    assert(ptr == nullptr);
    ptr = this;
}

Client::~Client() { shutdown(); }

void Client::shutdown() noexcept {
    common::quit.test_and_set(std::memory_order_relaxed);

    if (net_) {
        net_->CloseConnection(conn_, 0, nullptr, false);
        conn_ = k_HSteamNetConnection_Invalid;
    }

    ptr = nullptr;
}

void Client::connect() {
    net_ = SteamNetworkingSockets();

    std::array<SteamNetworkingConfigValue_t, 2> opt{};
    opt[0].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged,
                  reinterpret_cast<void*>(on_status_changed));
    opt[1].SetInt32(k_ESteamNetworkingConfig_IP_AllowWithoutAuth, 1);

    conn_ = net_->ConnectByIPAddress(server_addr_, 2, opt.data());
    if (conn_ == k_HSteamNetConnection_Invalid) {
        throw std::runtime_error("error: ConnectByIPAddress()");
    }
}

void Client::run() {
    while (!common::quit.test(std::memory_order_relaxed)) {
        // receive all incoming messages from server
        while (!common::quit.test(std::memory_order_relaxed)) {
            ISteamNetworkingMessage* gns_message{};
            int n = net_->ReceiveMessagesOnConnection(conn_, &gns_message, 1);
            if (n == 0) {
                break;
            }
            if (n < 0) {
                throw std::runtime_error("error: ReceiveMessagesOnConnection()");
            }

            common::ServerMessage server_message;
            server_message.conn = gns_message->m_conn;
            if (!server_message.payload.ParseFromArray(gns_message->m_pData,
                                                       gns_message->m_cbSize)) {
                std::println(stderr, "Failed parsed message");
            } else {
                incoming_queue_.enqueue(std::move(server_message));
            }

            gns_message->Release();
        }

        // send to server
        common::ClientQueue outgoing_queue;
        swap(outgoing_queue, outgoing_queue_);
        common::ClientMessage client_message;
        while (!common::quit.test(std::memory_order_relaxed) &&
               outgoing_queue.try_dequeue(client_message)) {
            std::string data;
            if (!client_message.payload.SerializeToString(&data)) {
                std::println(stderr, "Failed SerializeToString");
            } else {
                // TODO check return value
                net_->SendMessageToConnection(client_message.conn, data.data(),
                                              static_cast<std::uint32_t>(data.size()),
                                              static_cast<int>(client_message.flag), nullptr);
            }
        }

        net_->RunCallbacks();

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void Client::on_steam_net_connection_status_changed(
    SteamNetConnectionStatusChangedCallback_t* info) {
    switch (info->m_info.m_eState) {
        case k_ESteamNetworkingConnectionState_None: {
            std::println("Client k_ESteamNetworkingConnectionState_None");
            break;
        }
        case k_ESteamNetworkingConnectionState_Connecting: {
            std::println("Client k_ESteamNetworkingConnectionState_Connecting");
            break;
        };
        case k_ESteamNetworkingConnectionState_ProblemDetectedLocally: {
            net_->CloseConnection(conn_, 0, nullptr, false);
            conn_ = k_HSteamNetConnection_Invalid;
            throw std::runtime_error(
                "Client k_ESteamNetworkingConnectionState_ProblemDetectedLocally");
        }
        case k_ESteamNetworkingConnectionState_ClosedByPeer: {
            std::println("Client k_ESteamNetworkingConnectionState_ClosedByPeer");
            common::quit.test_and_set(std::memory_order_relaxed);
            break;
        }
        default: {
            ;
        }
    }
}
}  // namespace lit::cnet
