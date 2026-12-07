#include <print>

#include "config/game_config.hpp"
#include "config/net_config.hpp"
#include "net/gns.hpp"
#include "net/server.hpp"
#include "signal/handler.hpp"
#include "world/world.hpp"

int main() {
    std::println("server");

    // CONFIG
    lit::common::game_config game_config{.tick_rate = 60, .snapshot_rate = 30};
    lit::common::net_config net_config{.port = 12345};

    // INIT GNS
    lit::common::gns gns;

    // SHARED DATA
    lit::common::client_queue incomming_queue;
    lit::common::server_queue outgoing_queue;

    // SIGNALS
    lit::common::set_sigaction();

    // GAME
    lit::game::world world(incomming_queue, outgoing_queue, game_config);
    std::jthread game_thread([&] { world.run(); });

    // NETWORK
    lit::net::server server(incomming_queue, outgoing_queue, net_config);
    server.start_listening();
    server.run();
}
