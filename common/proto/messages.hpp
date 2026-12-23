#pragma once

#include "game/state/input.hpp"
#include "types.hpp"

namespace lit::common {
ServerMessage make_pong(std::uint32_t client_time_ms, HSteamNetConnection conn, int send_flags);
ClientMessage make_ping(int send_flags);
ClientMessage make_input(std::uint32_t tick, const common::Input& command, int send_flags);
}  // namespace lit::common
