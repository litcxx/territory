#pragma once

#include <steam/steamnetworkingtypes.h>

#include <cstdint>

#include "concurrentqueue/concurrentqueue.h"
#include "game.pb.h"

namespace lit::common {
enum class MessageFlag : std::uint8_t {
    Unreliable = k_nSteamNetworkingSend_Unreliable,
    Reliable = k_nSteamNetworkingSend_Reliable,
};

template <typename MessageType>
struct Message {
    MessageType payload;
    HSteamNetConnection conn;
    MessageFlag flag;
};

using ClientMessage = Message<::game::ClientMessage>;
using ServerMessage = Message<::game::ServerMessage>;

using ClientQueue = moodycamel::ConcurrentQueue<ClientMessage>;
using ServerQueue = moodycamel::ConcurrentQueue<ServerMessage>;

using ClientInputMessage = ::game::Input;
}  // namespace lit::common
