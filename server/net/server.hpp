#pragma once

#include <set>

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

namespace lit::net {
class server {
  public:
    server();
    server(const server&) = delete;
    server& operator=(const server&) = delete;
    ~server();

    void run();

  private:
    void start_listening();
    void main_loop();

    inline static server* ptr_{nullptr};
    static void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
        ptr_->on_steam_net_connection_status_changed(info);
    }
    void on_steam_net_connection_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    ISteamNetworkingSockets* net_{nullptr};
    HSteamListenSocket listen_{k_HSteamNetConnection_Invalid};
    HSteamNetPollGroup poll_{k_HSteamNetPollGroup_Invalid};
    std::set<HSteamNetConnection> clients_;
};
}  // namespace lit::net
