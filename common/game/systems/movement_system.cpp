#include "movement_system.hpp"

namespace lit::common {
void move_unit(UnitBody& unit, const Input& input, float speed, float dt) {
    unit.x += static_cast<float>(input.move_x) * speed * dt;
    unit.y += static_cast<float>(input.move_y) * speed * dt;
}
}  // namespace lit::common
