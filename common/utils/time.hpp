#pragma once

#include <chrono>
#include <cstdint>

namespace lit::common {
inline std::uint32_t current_time() noexcept {
    using namespace std::chrono;
    return static_cast<std::uint32_t>(
        duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}
}  // namespace lit::common
