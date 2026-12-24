#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingtypes.h>

#include <cstdlib>
#include <format>
#include <print>
#include <thread>

// #include "config/game_config.hpp"
#include "client/graphics/app.hpp"
#include "client/net/client.hpp"
#include "common/config/net_config.hpp"
#include "common/net/gns.hpp"
#include "common/protocol/types.hpp"
#include "common/utils/handler.hpp"

int main(int argc, char** argv) {
    // COMMAND LINE ARGUMENTS
    bool standalone{};
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--standalone") {
            standalone = true;
        }
    }

    // CONFIG
    // lit::common::game_config game_config{.tick_rate = 60, .snapshot_rate = 30};
    const lit::common::NetworkConfig network_config{.port = 12345};

    // SHARED DATA
    lit::common::ServerQueue incoming_queue;
    lit::common::ClientQueue outgoing_queue;

    // SIGNALS
    lit::common::set_sigaction();

    if (!standalone) {
        // INIT GNS
        const lit::common::GNS gns;

        // NETWORK
        SteamNetworkingIPAddr server_address{};
        if (!SteamNetworkingUtils()->SteamNetworkingIPAddr_ParseString(
                &server_address, std::format("[::1]:{}", network_config.port).c_str())) {
            std::println(stderr, "Invalid server address");
            return EXIT_FAILURE;
        }
        lit::cnet::Client client(server_address, incoming_queue, outgoing_queue);
        const std::jthread net_thread([&] {
            client.connect();
            client.run();
        });
    }

    // GRAPHICS
    lit::cgraphics::App app(outgoing_queue);
    app.run();
}
