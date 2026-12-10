#pragma once

#include <steam/steamnetworkingtypes.h>

#include "utils/types.hpp"

namespace lit::common {
class Session {
  public:
    bool enqueue(ClientMessage&& value);

    [[nodiscard]]
    std::uint32_t last_sequence_id();
    [[nodiscard]]
    HSteamNetConnection connection();

  private:
    std::uint32_t last_sequence_id_;
    HSteamNetConnection connnection_;
    ClientQueue incoming_queue_;
};
}  // namespace lit::common
