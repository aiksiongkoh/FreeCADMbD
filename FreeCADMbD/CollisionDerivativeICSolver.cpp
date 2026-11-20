#include "CollisionDerivativeICSolver.h"
#include "CollisionIntegrator.h"
#include "GESpMatParPvPrecise.h"
#include "SparseMatrix.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void CollisionDerivativeICSolver::run() {
    auto matrix = std::make_shared<SparseMatrix<double>>(collision_->neqn,collision_->neqn);
    collision_->fillpFpydot(matrix);
    const auto forcing = collision_->unitContactImpulse();
    const auto derivative = GESpMatParPvPrecise::With()->solvewithsaveOriginal(matrix,forcing->negated(),true);
    const auto residual = matrix->timesFullColumn(derivative)->plusFullColumn(forcing);
    if (!std::isfinite(residual->maxMagnitude()) || residual->maxMagnitude() > 1e-8*std::max(1.0,forcing->maxMagnitude()))
        throw SimulationStoppingError("Collision derivative initial conditions failed the residual check.");
    const double mobility = forcing->dot(derivative);
    if (!std::isfinite(mobility) || mobility <= 0)
        throw SimulationStoppingError("Collision contact has no positive constrained normal mobility.");
    collision_->ydot(derivative);
}
