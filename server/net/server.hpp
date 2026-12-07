#pragma once

#include <set>

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include "config/net_config.hpp"
#include "utils/types.hpp"

namespace lit::net {
class server {
  public:
    explicit server(common::client_queue& incomming_queue, common::server_queue& outgoing_queue,
                    common::net_config config);
    server(const server&) = delete;
    server& operator=(const server&) = delete;
    ~server();

    void start_listening();
    void run();
    void shutdown() noexcept;

  private:
    // GNS status change callback
    inline static server* ptr_{nullptr};
    static void on_steam_net_connection_status_changed(
        SteamNetConnectionStatusChangedCallback_t* info) {
        ptr_->on_status_changed(info);
    }
    void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    // GNS
    ISteamNetworkingSockets* net_{nullptr};
    HSteamListenSocket listen_{k_HSteamNetConnection_Invalid};
    HSteamNetPollGroup poll_{k_HSteamNetPollGroup_Invalid};
    std::set<HSteamNetConnection> clients_;

    // SHARED DATA
    common::client_queue& incomming_queue_;
    common::server_queue& outgoing_queue_;

    common::net_config config_;
};
}  // namespace lit::net
