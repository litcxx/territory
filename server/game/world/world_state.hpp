#pragma once

#include <cstdint>
#include <unordered_map>

#include "server/game/state/unit.hpp"

namespace lit::sgame {
struct WorldState {
    std::uint32_t tick{};
    std::unordered_map<std::uint32_t, Unit> units;
};
}  // namespace lit::sgame
