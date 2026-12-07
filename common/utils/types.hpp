#pragma once

#include <cstdint>

#include <steam/steamnetworkingtypes.h>

#include "concurrentqueue/concurrentqueue.h"
#include "game.pb.h"

namespace lit::common {
enum class net_flag : std::uint8_t {
    kUnreliable = k_nSteamNetworkingSend_Unreliable,
    kReliable = k_nSteamNetworkingSend_Reliable,
};

template <typename MessageType>
struct net_msg {
    MessageType payload;
    HSteamNetConnection conn;
    net_flag flag;
};

using client_msg = net_msg<::game::ClientMessage>;
using server_msg = net_msg<::game::ServerMessage>;

using client_queue = moodycamel::ConcurrentQueue<client_msg>;
using server_queue = moodycamel::ConcurrentQueue<server_msg>;
}  // namespace lit::common
