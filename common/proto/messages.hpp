#pragma once

#include "game.pb.h"
#include "utils/types.hpp"

namespace lit::common {
net_msg<::game::ServerMessage> make_pong(std::uint32_t client_time_ms, HSteamNetConnection conn,
                                         net_flag flag);
net_msg<::game::ClientMessage> make_ping(HSteamNetConnection conn, net_flag flag);
}  // namespace lit::common
