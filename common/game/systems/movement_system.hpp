#pragma once

#include "common/game/state/input.hpp"
#include "common/game/state/unit_body.hpp"

namespace lit::common {
void move_unit(UnitBody& unit, const Input& input, float speed, float dt);
}  // namespace lit::common
