#include "OmeIeJeKe.h"
#include "EndFrame.h"

using namespace MbD;

namespace {
    // Differentiate the same local unit basis constructed by ContactFrameState.
    // Then project with the marker's actual rotation, preserving aAOe semantics
    // even away from the Euler-parameter normalization manifold.
    FMatDsptr referenceParameterDerivative(EndFrmsptr frame, FColDsptr worldVelocity)
    {
        if (!frame->has_s()) return nullptr;
        const auto geometry = frame->contactGeometry()->evaluate(frame->parameters());
        const auto n = frame->sSize();
        ContactDetail::Vector tangent{ContactDetail::Scalar(0,n),ContactDetail::Scalar(0,n),ContactDetail::Scalar(0,n)};
        auto transverse = tangent;
        for (size_t axis = 0; axis < 3; ++axis) {
            tangent[axis].value = geometry.first[0][axis];
            transverse[axis].value = n == 1 ? (axis == 2 ? 1 : 0) : geometry.first[1][axis];
            for (size_t s = 0; s < n; ++s) {
                tangent[axis].gradient[s] = geometry.second[0][s][axis];
                if (n == 2) transverse[axis].gradient[s] = geometry.second[1][s][axis];
            }
        }
        tangent = ContactDetail::unit(tangent);
        const auto normal = ContactDetail::unit(ContactDetail::cross(tangent,transverse));
        transverse = ContactDetail::cross(normal,tangent);
        const std::array<ContactDetail::Vector,3> basis{tangent,transverse,normal};
        const auto markerVelocity = frame->getMarkerFrame()->aAOm->transposeTimesFullColumn(worldVelocity);
        auto result = FullMatrix<double>::With(3,n);
        for (size_t axis = 0; axis < 3; ++axis)
            for (size_t s = 0; s < n; ++s) {
                double value = 0;
                for (size_t a = 0; a < 3; ++a) value += basis[axis][a].gradient[s]*markerVelocity->at(a);
                result->atijput(axis,s,value);
            }
        return result;
    }
}

OmeIeJeKe::OmeIeJeKe(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
    : KinematicVectorRateIeJe(i,j), eFrmK_(k ? k : i), worldVelocity_(OmeIeJeO::With(i,j))
{
    if (!eFrmK_->getMarkerFrame() || !eFrmK_->getPartFrame())
        throw SimulationStoppingError("Angular velocity reference frame K must be attached.");
    if (eFrmK_->root() != i->root())
        throw SimulationStoppingError("Angular velocity reference frame K must belong to the same system.");
    worldVelocity_->owner = this;
}

std::shared_ptr<OmeIeJeKe> OmeIeJeKe::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result = std::make_shared<OmeIeJeKe>(i,j,k);
    result->initialize();
    return result;
}

void OmeIeJeKe::simUpdateAll()
{
    worldVelocity_->simUpdateAll();
    velocity_ = eFrmK_->aAOe->transposeTimesFullColumn(worldVelocity_->getVector());
}

void OmeIeJeKe::calcVector()
{
    worldVelocity_->calcVector();
    velocity_ = eFrmK_->aAOe->transposeTimesFullColumn(worldVelocity_->getVector());
}

FColDsptr OmeIeJeKe::getVector() { return velocity_; }
void OmeIeJeKe::calcpVectorpXI() { worldVelocity_->calcpVectorpXI(); }
void OmeIeJeKe::calcpVectorpEI() { worldVelocity_->calcpVectorpEI(); }
void OmeIeJeKe::calcpVectorpXJ() { worldVelocity_->calcpVectorpXJ(); }
void OmeIeJeKe::calcpVectorpEJ() { worldVelocity_->calcpVectorpEJ(); }
void OmeIeJeKe::calcpVectorpEK() { pEK_ = eFrmK_->has_qX() ? eFrmK_->pAOeTpEtimesFullColumn(worldVelocity_->getVector()) : nullptr; }
FMatDsptr OmeIeJeKe::project(FMatDsptr matrix) const { return matrix ? eFrmK_->aAOe->transposeTimesFullMatrix(matrix) : nullptr; }
FMatDsptr OmeIeJeKe::getpVectorpXI() { return project(worldVelocity_->getpVectorpXI()); }
FMatDsptr OmeIeJeKe::getpVectorpEI() { return project(worldVelocity_->getpVectorpEI()); }
FMatDsptr OmeIeJeKe::getpVectorpXJ() { return project(worldVelocity_->getpVectorpXJ()); }
FMatDsptr OmeIeJeKe::getpVectorpEJ() { return project(worldVelocity_->getpVectorpEJ()); }
FMatDsptr OmeIeJeKe::getpVectorpEK()
{
    calcpVectorpEK();
    return pEK_;
}
FMatDsptr OmeIeJeKe::getpVectorpXdotI() { return project(worldVelocity_->getpVectorpXdotI()); }
FMatDsptr OmeIeJeKe::getpVectorpXdotJ() { return project(worldVelocity_->getpVectorpXdotJ()); }
FMatDsptr OmeIeJeKe::getpVectorpEdotI() { return project(worldVelocity_->getpVectorpEdotI()); }
FMatDsptr OmeIeJeKe::getpVectorpEdotJ() { return project(worldVelocity_->getpVectorpEdotJ()); }
FMatDsptr OmeIeJeKe::getpVectorpEdotK() { return eFrmK_->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

FMatDsptr OmeIeJeKe::getpVectorpE(SpatialContainerFrame* body)
{
    auto answer = KinematicVectorRateIeJe::getpVectorpE(body);
    if (eFrmK_->has_qX() && eFrmK_->getPartFrame() == body) {
        auto term = getpVectorpEK();
        answer = answer ? answer->plusFullMatrix(term) : term;
    }
    return answer;
}

FMatDsptr OmeIeJeKe::getpVectorpEdot(SpatialContainerFrame* body)
{
    auto answer = KinematicVectorRateIeJe::getpVectorpEdot(body);
    if (!answer && eFrmK_->has_qX() && eFrmK_->getPartFrame() == body) answer = getpVectorpEdotK();
    return answer;
}

FMatDsptr OmeIeJeKe::getpVectorpSI() { return project(worldVelocity_->getpVectorpSI()); }
FMatDsptr OmeIeJeKe::getpVectorpSJ() { return project(worldVelocity_->getpVectorpSJ()); }
FMatDsptr OmeIeJeKe::getpVectorpSK() { return referenceParameterDerivative(eFrmK_,worldVelocity_->getVector()); }
FMatDsptr OmeIeJeKe::getpVectorpSdotI() { return project(worldVelocity_->getpVectorpSdotI()); }
FMatDsptr OmeIeJeKe::getpVectorpSdotJ() { return project(worldVelocity_->getpVectorpSdotJ()); }
FMatDsptr OmeIeJeKe::getpVectorpSdotK() { return eFrmK_->has_s() ? FullMatrix<double>::With(3,eFrmK_->sSize()) : nullptr; }
