#include <print>

#include "config/game_config.hpp"
#include "config/net_config.hpp"
#include "net/gns.hpp"
#include "net/server.hpp"
#include "proto/types.hpp"
#include "signal/handler.hpp"
#include "world/world.hpp"

int main() {
    std::println("server");

    // CONFIG
    const lit::common::GameConfig game_config{.tick_rate = 60, .snapshot_rate = 30};
    const lit::common::NetworkConfig net_config{.port = 12345};

    // INIT GNS
    const lit::common::GNS gns;

    // SHARED DATA
    lit::common::ClientQueue incomming_queue;
    lit::common::ServerQueue outgoing_queue;

    // SIGNALS
    lit::common::set_sigaction();

    // GAME
    lit::sgame::World world(incomming_queue, outgoing_queue, game_config);
    const std::jthread game_thread([&] { world.run(); });

    // NETWORK
    lit::snet::Server server(incomming_queue, outgoing_queue, net_config);
    server.start_listening();
    server.run();
}
