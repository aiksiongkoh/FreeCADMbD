#include "KinematicMagnitudeRateIeJe.h"
#include "SimulationStoppingError.h"

using namespace MbD;

KinematicMagnitudeRateIeJe::KinematicMagnitudeRateIeJe(std::shared_ptr<KinematicVectorRateIeJe> vector)
    : vector_(vector)
{
    if (!vector || !vector->eFrmI || !vector->eFrmJ)
        throw SimulationStoppingError("A rate magnitude requires a vector with two end frames.");
    eFrmI = vector->eFrmI;
    eFrmJ = vector->eFrmJ;
}

std::shared_ptr<KinematicMagnitudeRateIeJe> KinematicMagnitudeRateIeJe::With(std::shared_ptr<KinematicVectorRateIeJe> vector)
{
    auto result = std::make_shared<KinematicMagnitudeRateIeJe>(vector);
    result->initialize();
    return result;
}

void KinematicMagnitudeRateIeJe::initialize()
{
    Kinematic::initialize();
    current_ = false;
    vector_->owner = this;
}

void KinematicMagnitudeRateIeJe::initializeLocally()
{
    current_ = false;
    KinematicScalarRateIeJe::initializeLocally();
    vector_->initializeLocally();
}

void KinematicMagnitudeRateIeJe::initializeGlobally()
{
    current_ = false;
    KinematicScalarRateIeJe::initializeGlobally();
    vector_->initializeGlobally();
}

void KinematicMagnitudeRateIeJe::simUpdateAll()
{
    current_ = false;
    vector_->simUpdateAll();
    auto value = vector_->getVector();
    if (!value || value->size() != 3)
        throw SimulationStoppingError("A rate magnitude requires a three-dimensional vector.");
    for (double component : *value)
        if (!std::isfinite(component)) throw SimulationStoppingError("A rate magnitude requires finite components.");
    magnitude_ = std::hypot(value->at(0), value->at(1), value->at(2));
    if (!std::isfinite(magnitude_)) throw SimulationStoppingError("Rate magnitude exceeds the representable range.");
    direction_ = FullColumn<double>::With(3, 0.0);
    if (magnitude_ != 0) {
        const double scale = std::max({std::abs(value->at(0)), std::abs(value->at(1)), std::abs(value->at(2))});
        const double length = std::hypot(value->at(0) / scale, value->at(1) / scale, value->at(2) / scale);
        for (size_t i = 0; i < 3; ++i) direction_->at(i) = (value->at(i) / scale) / length;
    }
    current_ = true;
}

void KinematicMagnitudeRateIeJe::requireCurrentResult() const
{
    if (!current_) throw SimulationStoppingError("Update the rate magnitude successfully before querying results.");
}

double KinematicMagnitudeRateIeJe::value() { requireCurrentResult(); return magnitude_; }

FRowDsptr KinematicMagnitudeRateIeJe::projected(FMatDsptr jacobian) const
{
    requireCurrentResult();
    if (!jacobian) return nullptr;
    if (magnitude_ == 0) return FullRow<double>::With(jacobian->at(0)->size(), 0.0);
    return direction_->transpose()->timesFullMatrix(jacobian);
}

FRowDsptr KinematicMagnitudeRateIeJe::pvaluepX(SpatialContainerFrame* body) { requireCurrentResult(); return projected(vector_->getpVectorpX(body)); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepE(SpatialContainerFrame* body) { requireCurrentResult(); return projected(vector_->getpVectorpE(body)); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepXdot(SpatialContainerFrame* body) { requireCurrentResult(); return projected(vector_->getpVectorpXdot(body)); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEdot(SpatialContainerFrame* body) { requireCurrentResult(); return projected(vector_->getpVectorpEdot(body)); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepXI() { requireCurrentResult(); return projected(vector_->getpVectorpXI()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEI() { requireCurrentResult(); return projected(vector_->getpVectorpEI()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepXJ() { requireCurrentResult(); return projected(vector_->getpVectorpXJ()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEJ() { requireCurrentResult(); return projected(vector_->getpVectorpEJ()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEK() { requireCurrentResult(); return projected(vector_->getpVectorpEK()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepXdotI() { requireCurrentResult(); return projected(vector_->getpVectorpXdotI()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepXdotJ() { requireCurrentResult(); return projected(vector_->getpVectorpXdotJ()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEdotI() { requireCurrentResult(); return projected(vector_->getpVectorpEdotI()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEdotJ() { requireCurrentResult(); return projected(vector_->getpVectorpEdotJ()); }
FRowDsptr KinematicMagnitudeRateIeJe::pvaluepEdotK() { requireCurrentResult(); return projected(vector_->getpVectorpEdotK()); }
