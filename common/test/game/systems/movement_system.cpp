#include "common/game/systems/movement_system.hpp"

#include <gtest/gtest.h>

#include "common/game/state/input.hpp"
#include "common/game/state/unit_body.hpp"

namespace {
constexpr float dt = 0.0167f;
constexpr float speed = 1.f;
}  // namespace

TEST(MovementSystemTest, MoveOneTime) {
    // Arrange
    lit::common::UnitBody unit{.x = 0.f, .y = 0.f};
    lit::common::Input input{.move_x = 1, .move_y = 1};

    // Act
    lit::common::move_unit(unit, input, speed, dt);

    // Assert
    EXPECT_FLOAT_EQ(unit.x, dt);
    EXPECT_FLOAT_EQ(unit.y, dt);
}

TEST(MovementSystemTest, MoveMultipleTimes) {
    // Arrange
    const std::size_t count = 1000;
    lit::common::UnitBody unit{.x = 0.f, .y = 0.f};
    lit::common::Input input{.move_x = 1, .move_y = 1};

    // Act
    for (std::size_t i = 0; i < count; ++i) {
        lit::common::move_unit(unit, input, speed, dt);
    }

    // Assert
    EXPECT_NEAR(unit.x, dt * count, 1e-3f);
    EXPECT_NEAR(unit.y, dt * count, 1e-3f);
}
