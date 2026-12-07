#pragma once

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include "utils/types.hpp"

namespace lit::net {
class client {
  public:
    client(SteamNetworkingIPAddr server_addr, common::server_queue& incoming_queue,
           common::client_queue& outgoing_queue);
    client(const client&) = delete;
    client& operator=(const client&) = delete;
    ~client();

    void connect();
    void run();
    HSteamNetConnection get_conn() const noexcept { return conn_; }
    void shutdown() noexcept;

  private:
    // GNS status change callback
    static inline client* ptr_{nullptr};
    static void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
        ptr_->on_steam_net_connection_status_changed(info);
    }
    void on_steam_net_connection_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    // GNS
    ISteamNetworkingSockets* net_{nullptr};
    HSteamNetConnection conn_{k_HSteamNetConnection_Invalid};
    SteamNetworkingIPAddr server_addr_;

    // I/O
    common::server_queue& incoming_queue_;
    common::client_queue& outgoing_queue_;
};
}  // namespace lit::net
