#include "CollisionIntegrator.h"
#include "IntermittentCVCVContact.h"
#include "SystemSolver.h"
#include "Part.h"
#include "PartFrame.h"
#include "Constraint.h"
#include "BasicIntegrator.h"
#include "SparseMatrix.h"
#include <algorithm>
#include <cmath>

using namespace MbD;

std::shared_ptr<CollisionIntegrator> CollisionIntegrator::With(std::shared_ptr<IntermittentCVCVContact> contact) {
    auto collision = std::make_shared<CollisionIntegrator>();
    collision->initialize();
    collision->contact_ = std::move(contact);
    return collision;
}

void CollisionIntegrator::assignEquationNumbers() {
    size_t next = 0;
    for (auto part : *system->parts()) {
        part->iqX(next); next += 3;
        part->iqE(next); next += 4;
    }
    next = system->numberContactParameters(next);
    const auto constraints = system->allConstraints();
    for (auto constraint : *constraints) constraint->iG = next++;
    neqn = next;
}

void CollisionIntegrator::prepare() {
    assignEquationNumbers();
    system->partsJointsMotionsLimitsDo([](auto item) { item->useEquationNumbers(); });
    state_ = FullColumn<double>::With(neqn,0);
    derivative_ = FullColumn<double>::With(neqn,0);
    system->partsJointsMotionsLimitsDo([&](auto item) { item->fillqsudot(state_); });
    incomingState_ = state_->copy();
    result_.incomingNormalVelocity = contact_->materialNormalVelocity();
    if (!(result_.incomingNormalVelocity < -1e-6))
        throw SimulationStoppingError("Collision integration requires closing material normal velocity.");
}

void CollisionIntegrator::run() {
    try { DAEIntegrator::run(); }
    catch (...) {
        y(incomingState_);
        throw;
    }
}

void CollisionIntegrator::initializeGlobally() {
    DAEIntegrator::initializeGlobally();
    tstart = 0;
    direction = 1;
    tout = tend = hout = 1e100;
    hmax = system->collisionMaxStep;
    hmin = 4*std::numeric_limits<double>::epsilon();
}

void CollisionIntegrator::fillY(FColDsptr col) { col->copyElementsFrom(state_); }
void CollisionIntegrator::fillYdot(FColDsptr col) { col->copyElementsFrom(derivative_); }
void CollisionIntegrator::ydot(FColDsptr col) { derivative_ = col->copy(); }

void CollisionIntegrator::y(FColDsptr col) {
    state_ = col->copy();
    system->partsJointsMotionsLimitsDo([&](auto item) { item->setqsudot(state_); });
    // Refresh velocity caches without advancing physical time or configuration.
    system->partsJointsMotionsLimitsDo([](auto item) { item->postDynOutput(); });
}

FColDsptr CollisionIntegrator::unitContactImpulse() const {
    auto result = FullColumn<double>::With(neqn,0);
    const auto i = contact_->geteFrmI(), j = contact_->geteFrmJ();
    const auto normal = i->keO();
    for (auto frame : {i,j}) {
        if (!frame->has_qX()) continue;
        const auto direction = normal->times(frame == i ? -1.0 : 1.0);
        result->atiplusFullColumn(frame->iqX(),direction);
        result->atiplusFullColumn(frame->iqE(),frame->getprOeOpE()->transposeTimesFullColumn(direction));
    }
    return result;
}

void CollisionIntegrator::fillpFpydot(SpMatDsptr matrix) {
    // Each body supplies its physical inertia; each retained constraint supplies
    // its velocity Jacobian. Finite forces do not act over instantaneous impact.
    for (auto part : *system->parts()) {
        matrix->atijminusDiagonalMatrix(part->iqX(),part->iqX(),part->mX);
        matrix->atijminusFullMatrix(part->iqE(),part->iqE(),part->mE);
    }
    const auto constraints = system->allConstraints();
    for (auto constraint : *constraints) constraint->fillVelICJacob(matrix);
}

void CollisionIntegrator::fillF(FColDsptr col) {
    auto matrix = std::make_shared<SparseMatrix<double>>(neqn,neqn);
    fillpFpydot(matrix);
    col->equalSelfPlus(matrix->timesFullColumn(derivative_));
    col->equalSelfPlus(unitContactImpulse());
}

double CollisionIntegrator::suggestSmallerOrAcceptFirstStepSize(double step) {
    return std::min(step,system->collisionMaxStep);
}
double CollisionIntegrator::suggestSmallerOrAcceptStepSize(double step) {
    if (step < hmin) throw SimulationStoppingError("Collision impulse step fell below the numerical minimum.");
    return std::min(step,system->collisionMaxStep);
}

double CollisionIntegrator::normalVelocityAt(double impulse) {
    const auto saved = state_;
    y(integrator->yDerivat(0,impulse));
    const double velocity = contact_->materialNormalVelocity();
    y(saved);
    return velocity;
}

void CollisionIntegrator::postDAEFirstStep() { postDAEStep(); }
void CollisionIntegrator::postDAEStep() {
    if (++result_.acceptedSteps > 10000)
        throw SimulationStoppingError("Collision did not finish within 10000 impulse steps.");
    checkForDiscontinuity();
}

void CollisionIntegrator::checkForDiscontinuity() {
    const double current = integrator->t;
    if (!std::isfinite(terminalImpulse_) && contact_->materialNormalVelocity() >= 0) {
        double lo = integrator->tprevious(), hi = current;
        if (normalVelocityAt(lo) > 1e-6)
            throw SimulationStoppingError("Collision maximum compression was not bracketed.");
        // Locate zero impact velocity in dense impulse output, rather than
        // assuming a constant derivative and calculating the impulse directly.
        for (size_t iteration=0; iteration<80; ++iteration) {
            const double mid = lo+(hi-lo)*0.5;
            if (mid == lo || mid == hi) break;
            if (normalVelocityAt(mid) < 0) lo = mid; else hi = mid;
            if (std::abs(hi-lo) <= 1e-11*std::max(1.0,std::abs(mid))) break;
        }
        result_.compressionImpulse = hi;
        terminalImpulse_ = (1+contact_->coefficientOfRestitution())*hi;
    }
    if (std::isfinite(terminalImpulse_) && terminalImpulse_ <= current) {
        y(integrator->yDerivat(0,terminalImpulse_));
        ydot(integrator->yDerivat(1,terminalImpulse_));
        result_.normalImpulse = terminalImpulse_;
        result_.outgoingNormalVelocity = contact_->materialNormalVelocity();
        integrator->_continue = false;
    }
}
