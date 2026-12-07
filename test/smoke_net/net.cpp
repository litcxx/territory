#include <gtest/gtest.h>

#include <chrono>
#include <thread>

#include <steam/isteamnetworkingutils.h>
#include <steam/steamnetworkingsockets.h>

#include "client.hpp"
#include "config/game_config.hpp"
#include "config/net_config.hpp"
#include "net/gns.hpp"
#include "proto/messages.hpp"
#include "server.hpp"
#include "utils/types.hpp"
#include "world/world.hpp"

namespace {
constexpr std::chrono::milliseconds kTimeOut(50);
constexpr lit::common::game_config game_config{.tick_rate = 60, .snapshot_rate = 30};
constexpr lit::common::net_config net_config{.port = 28998};
}  // namespace

TEST(Net, ReliablePingPong) {
    // ARRANGE
    SteamNetworkingIPAddr server_addr;
    if (!SteamNetworkingUtils()->SteamNetworkingIPAddr_ParseString(&server_addr, "[::1]:28998")) {
        throw std::runtime_error("Invalid server address");
    }

    // server
    lit::common::client_queue server_incoming_queue;
    lit::common::server_queue server_outgoing_queue;

    lit::game::world world(server_incoming_queue, server_outgoing_queue, game_config);
    std::jthread game_therad([&] { world.run(); });

    lit::net::server server(server_incoming_queue, server_outgoing_queue, net_config);
    server.start_listening();

    // client
    lit::common::server_queue client_incoming_queue;
    lit::common::client_queue client_outgoing_queue;
    lit::net::client client(server_addr, client_incoming_queue, client_outgoing_queue);
    client.connect();

    // ACT
    std::jthread server_thread([&] { server.run(); });
    std::jthread client_thread([&] { client.run(); });

    constexpr std::size_t kMsgNum = 10;
    std::vector<lit::common::client_msg> msgs(
        kMsgNum, lit::common::make_ping(client.get_conn(), lit::common::net_flag::kReliable));
    client_outgoing_queue.enqueue_bulk(msgs.begin(), kMsgNum);
    std::this_thread::sleep_for(kTimeOut);

    server.shutdown();
    client.shutdown();
    std::this_thread::sleep_for(kTimeOut);

    // ASSERT
    EXPECT_EQ(server_incoming_queue.size_approx(), 0);
    EXPECT_EQ(server_outgoing_queue.size_approx(), 0);
    EXPECT_EQ(client_incoming_queue.size_approx(), 10);
    EXPECT_EQ(client_outgoing_queue.size_approx(), 0);
}

int main() {
    lit::common::gns gns;

    testing::InitGoogleTest();
    return RUN_ALL_TESTS();
}
