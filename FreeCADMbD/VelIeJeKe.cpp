#include "VelIeJeKe.h"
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

VelIeJeKe::VelIeJeKe(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
    : KinematicVectorRateIeJe(i,j), eFrmK_(k ? k : i), worldVelocity_(VelIeJeO::With(i,j))
{
    if (!eFrmK_->getMarkerFrame() || !eFrmK_->getPartFrame())
        throw SimulationStoppingError("Velocity reference frame K must be attached.");
    if (eFrmK_->root() != i->root())
        throw SimulationStoppingError("Velocity reference frame K must belong to the same system.");
    worldVelocity_->owner = this;
}

std::shared_ptr<VelIeJeKe> VelIeJeKe::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result = std::make_shared<VelIeJeKe>(i,j,k);
    result->initialize();
    return result;
}

void VelIeJeKe::simUpdateAll()
{
    worldVelocity_->simUpdateAll();
    velocity_ = eFrmK_->aAOe->transposeTimesFullColumn(worldVelocity_->getVector());
}

void VelIeJeKe::calcVector()
{
    worldVelocity_->calcVector();
    velocity_ = eFrmK_->aAOe->transposeTimesFullColumn(worldVelocity_->getVector());
}

FColDsptr VelIeJeKe::getVector() { return velocity_; }
void VelIeJeKe::calcpVectorpXI() { worldVelocity_->calcpVectorpXI(); }
void VelIeJeKe::calcpVectorpEI() { worldVelocity_->calcpVectorpEI(); }
void VelIeJeKe::calcpVectorpXJ() { worldVelocity_->calcpVectorpXJ(); }
void VelIeJeKe::calcpVectorpEJ() { worldVelocity_->calcpVectorpEJ(); }
void VelIeJeKe::calcpVectorpEK() { pEK_ = eFrmK_->has_qX() ? eFrmK_->pAOeTpEtimesFullColumn(worldVelocity_->getVector()) : nullptr; }
FMatDsptr VelIeJeKe::project(FMatDsptr matrix) const { return matrix ? eFrmK_->aAOe->transposeTimesFullMatrix(matrix) : nullptr; }
FMatDsptr VelIeJeKe::getpVectorpXI() { return project(worldVelocity_->getpVectorpXI()); }
FMatDsptr VelIeJeKe::getpVectorpEI() { return project(worldVelocity_->getpVectorpEI()); }
FMatDsptr VelIeJeKe::getpVectorpXJ() { return project(worldVelocity_->getpVectorpXJ()); }
FMatDsptr VelIeJeKe::getpVectorpEJ() { return project(worldVelocity_->getpVectorpEJ()); }
FMatDsptr VelIeJeKe::getpVectorpEK()
{
    calcpVectorpEK();
    return pEK_;
}
FMatDsptr VelIeJeKe::getpVectorpXdotI() { return project(worldVelocity_->getpVectorpXdotI()); }
FMatDsptr VelIeJeKe::getpVectorpXdotJ() { return project(worldVelocity_->getpVectorpXdotJ()); }
FMatDsptr VelIeJeKe::getpVectorpEdotI() { return project(worldVelocity_->getpVectorpEdotI()); }
FMatDsptr VelIeJeKe::getpVectorpEdotJ() { return project(worldVelocity_->getpVectorpEdotJ()); }
FMatDsptr VelIeJeKe::getpVectorpEdotK() { return eFrmK_->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

FMatDsptr VelIeJeKe::getpVectorpE(SpatialContainerFrame* body)
{
    auto answer = KinematicVectorRateIeJe::getpVectorpE(body);
    if (eFrmK_->has_qX() && eFrmK_->getPartFrame() == body) {
        auto term = getpVectorpEK();
        answer = answer ? answer->plusFullMatrix(term) : term;
    }
    return answer;
}

FMatDsptr VelIeJeKe::getpVectorpEdot(SpatialContainerFrame* body)
{
    auto answer = KinematicVectorRateIeJe::getpVectorpEdot(body);
    if (!answer && eFrmK_->has_qX() && eFrmK_->getPartFrame() == body) answer = getpVectorpEdotK();
    return answer;
}

FMatDsptr VelIeJeKe::getpVectorpSI() { return project(worldVelocity_->getpVectorpSI()); }
FMatDsptr VelIeJeKe::getpVectorpSJ() { return project(worldVelocity_->getpVectorpSJ()); }
FMatDsptr VelIeJeKe::getpVectorpSK() { return referenceParameterDerivative(eFrmK_,worldVelocity_->getVector()); }
FMatDsptr VelIeJeKe::getpVectorpSdotI() { return project(worldVelocity_->getpVectorpSdotI()); }
FMatDsptr VelIeJeKe::getpVectorpSdotJ() { return project(worldVelocity_->getpVectorpSdotJ()); }
FMatDsptr VelIeJeKe::getpVectorpSdotK() { return eFrmK_->has_s() ? FullMatrix<double>::With(3,eFrmK_->sSize()) : nullptr; }
