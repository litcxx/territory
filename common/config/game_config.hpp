#pragma once

#include <cstdint>

namespace lit::common {
struct game_config {
    std::uint8_t tick_rate;
    std::uint8_t snapshot_rate;
};
}  // namespace lit::common
