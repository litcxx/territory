#include "common/net/packet_handler.hpp"

#include <gtest/gtest.h>

#include "common/protocol/types.hpp"
#include "game.pb.h"

// namespace {
// lit::common::ClientMessage make_test_message(std::uint32_t tick) {
//     ::game::ClientMessage message;
//     message.set_client_tick(tick);
//     return lit::common::ClientMessage{};
// }
// }  // namespace

// TEST(PacketHandlerTest, EmptyTest) {
//     // Arrange
//     lit::common::PacketHandler sut(0);
//
//     // Act
//
//     // Assert
//     EXPECT_EQ(sut.last_sequence_id(), 0);
// }
//
// TEST(PacketHandlerTest, EnqueueSequence) {
//     // Arrange
//     constexpr std::size_t count = 10;
//     lit::common::PacketHandler sut(0);
//
//     // Act
//     for (std::size_t i = 0; i < count; ++i) {
//         sut.enqueue();
//     }
//
//     // Assert
//     EXPECT_EQ(sut.last_sequence_id(), 0);
// }
