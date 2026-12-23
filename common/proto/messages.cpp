#include "messages.hpp"

#include <steam/steamnetworkingtypes.h>

#include <utility>

#include "utils/time.hpp"

namespace lit::common {
ServerMessage make_pong(std::uint32_t client_time_ms, HSteamNetConnection conn, int send_flags) {
    ::game::ServerMessage payload;
    ::game::Pong* pong = payload.mutable_pong();
    pong->set_client_time_ms(client_time_ms);
    return ServerMessage{.payload = std::move(payload), .send_flags = send_flags, .conn = conn};
}

ClientMessage make_ping(int send_flags) {
    ::game::ClientMessage payload;
    ::game::Ping* ping = payload.mutable_ping();
    ping->set_client_time_ms(lit::common::current_time());
    return ClientMessage{.payload = std::move(payload), .send_flags = send_flags};
}

ClientMessage make_input(std::uint32_t tick, const common::Input& command, int send_flags) {
    ::game::ClientMessage payload;
    ::game::Input* input = payload.mutable_input();
    input->set_client_tick(tick);
    input->set_move_x(command.move_x);
    input->set_move_y(command.move_y);
    return ClientMessage{.payload = std::move(payload), .send_flags = send_flags};
}
}  // namespace lit::common
