#pragma once

#include "common/game/state/input.hpp"
#include "common/protocol/types.hpp"

namespace lit::common {
ServerMessage make_pong(std::uint32_t tick, std::uint32_t client_time_ms, HSteamNetConnection conn,
                        int send_flags);
ClientMessage make_ping(std::uint32_t tick, int send_flags);
ClientMessage make_input(std::uint32_t tick, const Input& input, int send_flags);
}  // namespace lit::common
