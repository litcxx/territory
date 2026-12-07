#include <format>
#include <print>

#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingsockets.h>

// #include "config/game_config.hpp"
#include "app.hpp"
#include "config/net_config.hpp"
#include "net/client.hpp"
#include "net/gns.hpp"
#include "signal/handler.hpp"

int main() {
    std::println("client");

    // CONFIG
    // lit::common::game_config game_config{.tick_rate = 60, .snapshot_rate = 30};
    lit::common::net_config net_config{.port = 12345};

    // INIT GNS
    lit::common::gns gns;

    // SHARED DATA
    lit::common::server_queue incoming_queue;
    lit::common::client_queue outgoing_queue;

    // SIGNALS
    lit::common::set_sigaction();

    // NETWORK
    SteamNetworkingIPAddr server_addr;
    if (!SteamNetworkingUtils()->SteamNetworkingIPAddr_ParseString(
            &server_addr, std::format("[::1]:{}", net_config.port).c_str())) {
        throw std::runtime_error("Invalid server address");
    }
    lit::net::client client(server_addr, incoming_queue, outgoing_queue);
    client.connect();
    std::jthread net_thread([&] { client.run(); });

    // GRAPHICS
    lit::graphics::app app;
    app.run();
}
