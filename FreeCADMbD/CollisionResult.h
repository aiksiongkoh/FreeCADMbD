#pragma once
#include <cstddef>

namespace MbD {
    struct CollisionResult {
        double compressionImpulse = 0;
        double normalImpulse = 0;
        double incomingNormalVelocity = 0;
        double outgoingNormalVelocity = 0;
        size_t acceptedSteps = 0;
    };
}
