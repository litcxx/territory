#pragma once

#include <steam/steamnetworkingtypes.h>

#include "concurrentqueue/concurrentqueue.h"
#include "game.pb.h"

namespace lit::common {
template <typename T>
struct Message {
    T payload;
    int send_flags{k_nSteamNetworkingSend_Unreliable};
    HSteamNetConnection conn{k_HSteamNetConnection_Invalid};
};

using ClientMessage = Message<::game::ClientMessage>;
using ServerMessage = Message<::game::ServerMessage>;
using ClientInputMessage = Message<::game::Input>;

using ClientQueue = moodycamel::ConcurrentQueue<ClientMessage>;
using ServerQueue = moodycamel::ConcurrentQueue<ServerMessage>;
}  // namespace lit::common
