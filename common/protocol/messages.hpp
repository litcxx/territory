#pragma once

#include "game.pb.h"
#include "utils/types.hpp"

namespace lit::common {
Message<::game::ServerMessage> make_pong(std::uint32_t client_time_ms, HSteamNetConnection conn,
                                         MessageFlag flag);
Message<::game::ClientMessage> make_ping(HSteamNetConnection conn, MessageFlag flag);
}  // namespace lit::common
