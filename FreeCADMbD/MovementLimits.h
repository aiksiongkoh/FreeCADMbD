#pragma once

namespace MbD {
    class System;
    class SystemSolver;
    class IntegratorInterface;
    class PartFrame;

    namespace detail {
        void checkMotionTarget(const System& model, double target);
        double angularStepLimit(PartFrame& frame, double speed, double limit);
        double initialMovementLimit(const SystemSolver& solver);
        double prescribedStep(const IntegratorInterface& integrator, double proposal, bool quasiStatic);
    }
}
