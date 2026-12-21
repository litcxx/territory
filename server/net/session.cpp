#include "session.hpp"

#include <utility>

#include "utils/types.hpp"

namespace lit::net {

bool Session::enqueue(common::ClientMessage&& message) {
    switch (message.payload.payload_case()) {
        case ::game::ClientMessage::kPing:
            return packet_handler_.enqueue(std::move(message));
        case ::game::ClientMessage::kInput:
            on_input(std::move(message));
            break;
        default:;
    }
    return false;
}

void Session::on_input(common::ClientMessage&& message) {
    const ::game::Input& input_message = message.payload.input();
    const std::uint32_t sequence_id = input_message.sequence_id();

    if (message.flag == common::MessageFlag::Reliable ||
        sequence_id > packet_handler_.last_sequence_id()) {
        packet_handler_.enqueue(std::move(message));
    }

    if (sequence_id > packet_handler_.last_sequence_id()) {
        packet_handler_.set_last_sequence_id(sequence_id);
    }
}

}  // namespace lit::net
