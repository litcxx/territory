#pragma once

#include <steam/isteamnetworkingsockets.h>
#include <steam/steamnetworkingtypes.h>

#include <set>

#include "config/net_config.hpp"
#include "utils/types.hpp"

namespace lit::snet {
class Server {
  public:
    explicit Server(common::ClientQueue& incomming_queue, common::ServerQueue& outgoing_queue,
                    common::NetworkConfig config);
    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;
    ~Server();

    void start_listening();
    void run();
    void shutdown() noexcept;

  private:
    // GNS status change callback
    inline static Server* ptr{nullptr};
    static void on_steam_net_connection_status_changed(
        SteamNetConnectionStatusChangedCallback_t* info) {
        ptr->on_status_changed(info);
    }
    void on_status_changed(SteamNetConnectionStatusChangedCallback_t* info);

    // GNS
    ISteamNetworkingSockets* net_{nullptr};
    HSteamListenSocket listen_{k_HSteamNetConnection_Invalid};
    HSteamNetPollGroup poll_{k_HSteamNetPollGroup_Invalid};
    std::set<HSteamNetConnection> clients_;

    // SHARED DATA
    common::ClientQueue& incomming_queue_;
    common::ServerQueue& outgoing_queue_;

    common::NetworkConfig config_;
};
}  // namespace lit::snet
