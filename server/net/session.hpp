#pragma once

#include <steam/steamnetworkingtypes.h>

#include "net/packet_handler.hpp"
#include "proto/types.hpp"

namespace lit::net {
class Session {
  public:
    explicit Session(HSteamNetConnection conn);
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    bool enqueue(common::ClientMessage&& message);

  private:
    void on_input(common::ClientMessage&& message);

    common::PacketHandler packet_handler_;
};
}  // namespace lit::net
