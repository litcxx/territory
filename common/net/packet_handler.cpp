#include "packet_handler.hpp"

#include <concurrentqueue/concurrentqueue.h>
#include <steam/steamnetworkingtypes.h>

#include <utility>

namespace lit::common {
PacketHandler::PacketHandler(HSteamNetConnection connection) : connection_{connection} {}

bool PacketHandler::enqueue(ClientMessage&& message) {
    return incoming_queue_.enqueue(std::move(message));
}
}  // namespace lit::common
