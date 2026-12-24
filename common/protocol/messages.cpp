#include "common/protocol/messages.hpp"

#include <steam/steamnetworkingtypes.h>

#include <utility>

#include "common/utils/time.hpp"

namespace lit::common {
ServerMessage make_pong(std::uint32_t tick, std::uint32_t client_time_ms, HSteamNetConnection conn,
                        int send_flags) {
    ::game::ServerMessage payload;
    payload.set_server_tick(tick);
    ::game::Pong* pong = payload.mutable_pong();
    pong->set_client_time_ms(client_time_ms);
    return ServerMessage{.payload = std::move(payload), .send_flags = send_flags, .conn = conn};
}

ClientMessage make_ping(std::uint32_t tick, int send_flags) {
    ::game::ClientMessage payload;
    payload.set_client_tick(tick);
    ::game::Ping* ping = payload.mutable_ping();
    ping->set_client_time_ms(lit::common::current_time());
    return ClientMessage{.payload = std::move(payload), .send_flags = send_flags};
}

ClientMessage make_input(std::uint32_t tick, const common::Input& input, int send_flags) {
    ::game::ClientMessage payload;
    payload.set_client_tick(tick);
    ::game::Input* input_msg = payload.mutable_input();
    input_msg->set_move_x(input.move_x);
    input_msg->set_move_y(input.move_y);
    return ClientMessage{.payload = std::move(payload), .send_flags = send_flags};
}
}  // namespace lit::common
