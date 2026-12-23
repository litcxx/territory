#pragma once

#include "state/input.hpp"
#include "state/unit.hpp"

namespace lit::common {
void move_unit(UnitBody& unit, const Input& input, float speed, float dt);
}  // namespace lit::common
