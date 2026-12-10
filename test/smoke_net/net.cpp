#include <gtest/gtest.h>
#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingsockets.h>

#include <chrono>
#include <cstddef>
#include <stdexcept>
#include <thread>
#include <vector>

#include "client.hpp"
#include "config/game_config.hpp"
#include "config/net_config.hpp"
#include "net/gns.hpp"
#include "protocol/messages.hpp"
#include "server.hpp"
#include "utils/types.hpp"
#include "world/world.hpp"

namespace {
constexpr std::chrono::milliseconds time_out(50);
constexpr std::size_t msg_num = 10;
constexpr lit::common::GameConfig game_config{.tick_rate = 60, .snapshot_rate = 30};
constexpr lit::common::NetworkConfig net_config{.port = 28998};
}  // namespace

TEST(Net, ReliablePingPong) {
    const lit::common::GNS gns;

    // ARRANGE
    SteamNetworkingIPAddr server_addr{};
    if (!SteamNetworkingUtils()->SteamNetworkingIPAddr_ParseString(&server_addr, "[::1]:28998")) {
        throw std::runtime_error("Invalid server address");
    }

    // server
    lit::common::ClientQueue server_incoming_queue;
    lit::common::ServerQueue server_outgoing_queue;

    lit::sgame::World world(server_incoming_queue, server_outgoing_queue, game_config);
    const std::jthread game_thread([&] { world.run(); });

    lit::snet::Server server(server_incoming_queue, server_outgoing_queue, net_config);
    server.start_listening();

    // client
    lit::common::ServerQueue client_incoming_queue;
    lit::common::ClientQueue client_outgoing_queue;
    lit::cnet::Client client(server_addr, client_incoming_queue, client_outgoing_queue);
    client.connect();

    // ACT
    const std::jthread server_thread([&] { server.run(); });
    const std::jthread client_thread([&] { client.run(); });

    std::vector<lit::common::ClientMessage> messages(
        msg_num, lit::common::make_ping(client.get_conn(), lit::common::MessageFlag::Reliable));
    client_outgoing_queue.enqueue_bulk(messages.begin(), msg_num);
    std::this_thread::sleep_for(time_out);

    server.shutdown();
    client.shutdown();
    std::this_thread::sleep_for(time_out);

    // ASSERT
    EXPECT_EQ(server_incoming_queue.size_approx(), 0);
    EXPECT_EQ(server_outgoing_queue.size_approx(), 0);
    EXPECT_EQ(client_incoming_queue.size_approx(), 10);
    EXPECT_EQ(client_outgoing_queue.size_approx(), 0);
}

int main() {
    testing::InitGoogleTest();
    return RUN_ALL_TESTS();
}
