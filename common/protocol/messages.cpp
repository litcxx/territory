#include "messages.hpp"

#include <steam/steamnetworkingtypes.h>

#include "utils/time.hpp"
#include "utils/types.hpp"

namespace {
::game::ServerMessage make_protobuf_pong(std::uint32_t client_time_ms) {
    ::game::ServerMessage msg;
    ::game::Pong* pong = msg.mutable_pong();
    pong->set_client_time_ms(client_time_ms);
    return msg;
}

::game::ClientMessage make_protobuf_ping() {
    ::game::ClientMessage msg;
    ::game::Ping* ping = msg.mutable_ping();
    ping->set_client_time_ms(lit::common::current_time());
    return msg;
}

}  // namespace

namespace lit::common {
Message<game::ServerMessage> make_pong(std::uint32_t client_time_ms, HSteamNetConnection conn,
                                       MessageFlag flag) {
    return {.payload = make_protobuf_pong(client_time_ms), .conn = conn, .flag = flag};
}

Message<game::ClientMessage> make_ping(HSteamNetConnection conn, MessageFlag flag) {
    return {.payload = make_protobuf_ping(), .conn = conn, .flag = flag};
}
}  // namespace lit::common
