#pragma once

#include "game/state/unit.hpp"
#include "proto/types.hpp"

namespace lit::sgame {
struct Unit {
    common::UnitBody body;
    common::ClientInputMessage message;
};
}  // namespace lit::sgame
