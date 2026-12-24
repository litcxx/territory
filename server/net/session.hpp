#pragma once

#include <steam/steamnetworkingtypes.h>

#include "common/net/packet_handler.hpp"
#include "common/protocol/types.hpp"

namespace lit::snet {
class Session {
  public:
    explicit Session(HSteamNetConnection conn);
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    ~Session() = default;
    bool enqueue(common::ClientMessage&& message);

  private:
    bool on_input(common::ClientMessage&& message);

    HSteamNetConnection conn_;
    common::PacketHandler packet_handler_;
};
}  // namespace lit::snet
