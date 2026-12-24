#include "server/net/session.hpp"

#include <utility>

#include "common/protocol/types.hpp"

namespace lit::snet {
Session::Session(HSteamNetConnection conn) : conn_{conn} {}

bool Session::enqueue(common::ClientMessage&& message) {
    switch (message.payload.payload_case()) {
        case ::game::ClientMessage::kPing:
            return packet_handler_.enqueue(std::move(message));
        case ::game::ClientMessage::kInput:
            return on_input(std::move(message));
        default:;
    }
    return false;
}

bool Session::on_input(common::ClientMessage&& message) {
    const std::uint32_t tick = message.payload.client_tick();
    if (message.send_flags & k_nSteamNetworkingSend_Reliable || tick > packet_handler_.tick()) {
        return packet_handler_.enqueue(std::move(message));
    }

    return false;
}
}  // namespace lit::snet
