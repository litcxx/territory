#pragma once

#include "common/game/state/unit_body.hpp"
#include "common/protocol/types.hpp"

namespace lit::sgame {
struct Unit {
    common::UnitBody body;
    common::ClientInputMessage message;
};
}  // namespace lit::sgame
