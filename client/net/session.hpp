#pragma once

#include <mutex>
#include <queue>
#include <thread>

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

namespace lit::net {
class client {
  public:
    client();
    client(const client&) = delete;
    client& operator=(const client&) = delete;
    ~client();

    void run();

  private:
    void start_processing_input();
    void connect_to_server();
    void main_loop();

    static inline client* ptr_{nullptr};
    static void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info) {
        ptr_->on_steam_net_connection_status_changed(info);
    }
    void on_steam_net_connection_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    ISteamNetworkingSockets* net_{nullptr};
    HSteamNetConnection conn_{k_HSteamNetConnection_Invalid};

    std::thread input_thread_;
    std::queue<std::string> msgs_;
    std::mutex msgs_mutex_;
};
}  // namespace lit::net
