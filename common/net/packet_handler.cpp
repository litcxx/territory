#include "common/net/packet_handler.hpp"

#include <GameNetworkingSockets/steam/steamtypes.h>
#include <concurrentqueue/concurrentqueue.h>

namespace lit::common {
bool PacketHandler::enqueue(ClientMessage&& message) {
    if (message.send_flags & k_nSteamNetworkingSend_Reliable) {
        return incoming_queue_.enqueue(std::move(message));
    } else {
    }
    return incoming_queue_.enqueue(std::move(message));
}
}  // namespace lit::common
