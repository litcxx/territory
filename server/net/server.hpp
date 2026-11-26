#pragma once

#include <mutex>
#include <queue>
#include <set>

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include "game.pb.h"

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

    // GNS
    ISteamNetworkingSockets* net_{nullptr};
    HSteamListenSocket listen_{k_HSteamNetConnection_Invalid};
    HSteamNetPollGroup poll_{k_HSteamNetPollGroup_Invalid};
    std::set<HSteamNetConnection> clients_;

    // Protobuf
    std::mutex msgs_mutex_;
    std::queue<::game::ClientMessage> msgs_;
};
}  // namespace lit::net
