#pragma once
#include "Solver.h"

namespace MbD {
    class CollisionIntegrator;
    // Initial derivative solve for the fixed-configuration frictionless model.
    class CollisionDerivativeICSolver : public Solver {
    public:
        explicit CollisionDerivativeICSolver(std::shared_ptr<CollisionIntegrator> collision) : collision_(std::move(collision)) {}
        void run() override;
    private:
        std::shared_ptr<CollisionIntegrator> collision_;
    };
}
