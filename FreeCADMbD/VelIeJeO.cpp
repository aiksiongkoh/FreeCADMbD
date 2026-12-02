#include "VelIeJeO.h"
#include "VelIeJeqO.h"
#include "VelIeqJeO.h"
#include "VelIeqJeqO.h"
#include "EndFrame.h"
#include "SpatialContainerFrame.h"
#include "EulerParametersDot.h"

using namespace MbD;

namespace {
    FMatDsptr orientationDerivative(EndFrmsptr frame, double sign)
    {
        if (!frame->has_qX()) return nullptr;
        const auto hessian = frame->getpprOeOpEpE();
        if (!hessian) throw SimulationStoppingError("Initialize endpoint derivatives before velocity derivatives.");
        const auto rates = frame->getPartFrame()->qEdot();
        const auto explicitMotion = frame->getpprOeOpEpt();
        auto result = FullMatrix<double>::With(3,4);
        for (size_t a = 0; a < 4; ++a)
            for (size_t axis = 0; axis < 3; ++axis) {
                double value = explicitMotion ? explicitMotion->at(axis)->at(a) : 0;
                for (size_t b = 0; b < 4; ++b) value += hessian->at(a)->at(b)->at(axis)*rates->at(b);
                result->atijput(axis,a,sign*value);
            }
        return result;
    }

    FMatDsptr parameterDerivative(EndFrmsptr frame, double sign)
    {
        if (!frame->has_s()) return nullptr;
        auto result = FullMatrix<double>::With(3,frame->sSize());
        if (!frame->has_qX()) return result;
        const auto geometry = frame->contactGeometry()->evaluate(frame->parameters());
        const auto rotationRate = frame->getPartFrame()->aAdotOp()->timesFullMatrix(frame->getMarkerFrame()->aApm);
        for (size_t s = 0; s < frame->sSize(); ++s) {
            auto tangent = std::make_shared<FullColumn<double>>(std::vector<double>{geometry.first[s][0],geometry.first[s][1],geometry.first[s][2]});
            result->atijputFullColumn(0,s,rotationRate->timesFullColumn(tangent)->times(sign));
        }
        return result;
    }
}

VelIeJeO::VelIeJeO(EndFrmsptr i, EndFrmsptr j) : KinematicVectorRateIeJe(i,j)
{
    if (!i || !j || !i->getMarkerFrame() || !j->getMarkerFrame()
        || !i->getPartFrame() || !j->getPartFrame())
        throw SimulationStoppingError("Velocity requires two attached end frames.");
    if (i->root() != j->root())
        throw SimulationStoppingError("Velocity end frames must belong to the same system.");
}

std::shared_ptr<VelIeJeO> VelIeJeO::With(EndFrmsptr i, EndFrmsptr j)
{
    if (!i || !j)
        throw SimulationStoppingError("Velocity requires two attached end frames.");
    if (i->has_qX()) {
        if (j->has_qX()) return VelIeqJeqO::With(i,j);
        return VelIeqJeO::With(i,j);
    }
    if (j->has_qX()) return VelIeJeqO::With(i,j);
    auto result = std::make_shared<VelIeJeO>(i,j);
    result->initialize();
    return result;
}

void VelIeJeO::simUpdateAll()
{
    calcVector();
    calcpVectorpXI(); calcpVectorpEI(); calcpVectorpXJ(); calcpVectorpEJ();
}

void VelIeJeO::calcVector() { velocity_ = eFrmJ->vOeO()->minusFullColumn(eFrmI->vOeO()); }
FColDsptr VelIeJeO::getVector() { return velocity_; }
void VelIeJeO::calcpVectorpXI() { pXI_ = eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
void VelIeJeO::calcpVectorpXJ() { pXJ_ = eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
void VelIeJeO::calcpVectorpEI() { pEI_ = orientationDerivative(eFrmI,-1); }
void VelIeJeO::calcpVectorpEJ() { pEJ_ = orientationDerivative(eFrmJ,1); }
FMatDsptr VelIeJeO::getpVectorpXI() { return pXI_; }
FMatDsptr VelIeJeO::getpVectorpXJ() { return pXJ_; }
FMatDsptr VelIeJeO::getpVectorpEI() { return pEI_; }
FMatDsptr VelIeJeO::getpVectorpEJ() { return pEJ_; }
FMatDsptr VelIeJeO::getpVectorpXdotI() { return eFrmI->has_qX() ? FullMatrix<double>::identitysptr(3)->negated() : nullptr; }
FMatDsptr VelIeJeO::getpVectorpXdotJ() { return eFrmJ->has_qX() ? FullMatrix<double>::identitysptr(3) : nullptr; }
FMatDsptr VelIeJeO::getpVectorpEdotI() { return eFrmI->has_qX() ? eFrmI->getprOeOpE()->negated() : nullptr; }
FMatDsptr VelIeJeO::getpVectorpEdotJ() { return eFrmJ->has_qX() ? eFrmJ->getprOeOpE()->copy() : nullptr; }
FMatDsptr VelIeJeO::getpVectorpSI() { return parameterDerivative(eFrmI,-1); }
FMatDsptr VelIeJeO::getpVectorpSJ() { return parameterDerivative(eFrmJ,1); }
FMatDsptr VelIeJeO::getpVectorpSdotI() { return eFrmI->has_s() ? FullMatrix<double>::With(3,eFrmI->sSize()) : nullptr; }
FMatDsptr VelIeJeO::getpVectorpSdotJ() { return eFrmJ->has_s() ? FullMatrix<double>::With(3,eFrmJ->sSize()) : nullptr; }
