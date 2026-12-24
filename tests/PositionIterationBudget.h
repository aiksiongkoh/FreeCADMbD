#pragma once

#include "EulerConstraint.h"
#include "Part.h"
#include "PartFrame.h"
#include "PosICNewtonRaphson.h"
#include "System.h"
#include "SystemSolver.h"

namespace regression {
// Install at INPUT on the first graph only. The scheduler reconstructs a
// fresh, unmodified graph on retry. Keep the physical Euler equation intact.
inline void restrictPositionIterations(MbD::System& model)
{
    class LimitedEuler final : public MbD::EulerConstraint {
    public:
        LimitedEuler(const MbD::EulerConstraint& equation, MbD::SystemSolver& owner)
            : EulerConstraint(equation), solver(owner) {}

        void prePosIC() override
        {
            EulerConstraint::prePosIC();
            auto& position = dynamic_cast<MbD::PosICNewtonRaphson&>(*solver.icTypeSolver);
            position.iterMax = 1; // Zero-based iterations 0 and 1.
        }

    private:
        MbD::SystemSolver& solver;
    };

    auto& equation = model.parts->front()->partFrame->aGeu;
    equation = std::make_shared<LimitedEuler>(
        dynamic_cast<const MbD::EulerConstraint&>(*equation), *model.systemSolver);
}
}
