#pragma once
#include "EndFrame.h"

namespace MbD {
    struct CurveCurveSeparationResult {
        double gap, parameterI, parameterJ;
        // Relative material velocity (J minus I) along I's normal.
        double normalVelocity;
    };
    // Local normal-aligned gap for smooth profiles with parallel support planes.
    // Starts from the frames' current parameters; commits them only on success.
    // Does not classify solid interiors or search for distant contact branches.
    class CurveCurveSeparation {
    public:
        CurveCurveSeparation(EndFrmsptr i, EndFrmsptr j) : i_(std::move(i)), j_(std::move(j)) {}
        double calculate();
        // Pure query: trial event searches must not change parameter seeds.
        CurveCurveSeparationResult evaluate() const;
    private:
        EndFrmsptr i_, j_;
    };
}
