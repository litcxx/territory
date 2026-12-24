#pragma once

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include "common/protocol/types.hpp"

namespace lit::cnet {
class Client {
  public:
    Client(SteamNetworkingIPAddr server_addr, common::ServerQueue& incoming_queue,
           common::ClientQueue& outgoing_queue);
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;
    ~Client();

    void connect();
    void run();
    HSteamNetConnection get_conn() const noexcept { return conn_; }
    void shutdown() noexcept;

  private:
    // GNS status change callback
    static inline Client* ptr{nullptr};
    static void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
        ptr->on_steam_net_connection_status_changed(info);
    }
    void on_steam_net_connection_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    // GNS
    ISteamNetworkingSockets* net_{nullptr};
    HSteamNetConnection conn_{k_HSteamNetConnection_Invalid};
    SteamNetworkingIPAddr server_addr_;

    // I/O
    common::ServerQueue& incoming_queue_;
    common::ClientQueue& outgoing_queue_;
};
}  // namespace lit::cnet
