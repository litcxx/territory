#pragma once

#include <steam/steamnetworkingtypes.h>

#include "proto/types.hpp"

namespace lit::common {
class PacketHandler {
  public:
    explicit PacketHandler(HSteamNetConnection conn);

    bool enqueue(ClientMessage&& message);
    ClientMessage try_dequeue();

    [[nodiscard]]
    std::uint32_t last_sequence_id() const noexcept;
    void set_last_sequence_id(std::uint32_t id) noexcept { last_sequence_id_ = id; }
    [[nodiscard]]
    HSteamNetConnection connection() const {
        return connection_;
    }

  private:
    HSteamNetConnection connection_;
    std::uint32_t last_sequence_id_{};
    ClientQueue incoming_queue_;
};
}  // namespace lit::common
