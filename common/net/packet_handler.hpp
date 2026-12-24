#pragma once

#include <cstdint>

#include "common/protocol/types.hpp"

namespace lit::common {
class PacketHandler {
  public:
    bool enqueue(ClientMessage&& message);
    ClientMessage try_dequeue();

    [[nodiscard]]
    std::uint32_t tick() const noexcept {
        return tick_;
    }

  private:
    std::uint32_t tick_{};
    ClientQueue incoming_queue_;
};
}  // namespace lit::common
