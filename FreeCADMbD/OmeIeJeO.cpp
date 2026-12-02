#include "OmeIeJeO.h"
#include "OmeIeJeqO.h"
#include "OmeIeqJeO.h"
#include "OmeIeqJeqO.h"
#include "EndFrame.h"
#include "SpatialContainerFrame.h"

using namespace MbD;

namespace {
    FMatDsptr orientationDerivative(EndFrmsptr frame, double sign)
    {
        if (!frame->has_qX()) return nullptr;
        auto result = frame->getPartFrame()->pomeOpOpE()->copy();
        if (const auto explicitRotation = frame->getpAOept()) {
            const auto mixedRotation = frame->getppAOepEpt();
            const auto orientation = frame->getpAOepE();
            // Differentiate the prescribed spin (partial A/partial t)*A^T.
            for (size_t a = 0; a < 4; ++a) {
                const auto spin = mixedRotation->at(a)->timesTransposeFullMatrix(frame->aAOe)
                    ->plusFullMatrix(explicitRotation->timesTransposeFullMatrix(orientation->at(a)));
                result->at(0)->at(a) += (spin->at(2)->at(1)-spin->at(1)->at(2))/2;
                result->at(1)->at(a) += (spin->at(0)->at(2)-spin->at(2)->at(0))/2;
                result->at(2)->at(a) += (spin->at(1)->at(0)-spin->at(0)->at(1))/2;
            }
        }
        return sign < 0 ? result->negated() : result;
    }

    FMatDsptr parameterDerivative(EndFrmsptr frame)
    {
        return frame->has_s() ? FullMatrix<double>::With(3,frame->sSize()) : nullptr;
    }
}

OmeIeJeO::OmeIeJeO(EndFrmsptr i, EndFrmsptr j) : KinematicVectorRateIeJe(i,j)
{
    if (!i || !j || !i->getMarkerFrame() || !j->getMarkerFrame()
        || !i->getPartFrame() || !j->getPartFrame())
        throw SimulationStoppingError("Angular velocity requires two attached end frames.");
    if (i->root() != j->root())
        throw SimulationStoppingError("Angular velocity end frames must belong to the same system.");
}

std::shared_ptr<OmeIeJeO> OmeIeJeO::With(EndFrmsptr i, EndFrmsptr j)
{
    if (!i || !j)
        throw SimulationStoppingError("Angular velocity requires two attached end frames.");
    if (i->has_qX()) {
        if (j->has_qX()) return OmeIeqJeqO::With(i,j);
        return OmeIeqJeO::With(i,j);
    }
    if (j->has_qX()) return OmeIeJeqO::With(i,j);
    auto result = std::make_shared<OmeIeJeO>(i,j);
    result->initialize();
    return result;
}

void OmeIeJeO::simUpdateAll()
{
    calcVector();
    calcpVectorpXI(); calcpVectorpEI(); calcpVectorpXJ(); calcpVectorpEJ();
}

void OmeIeJeO::calcVector() { velocity_ = eFrmJ->omeOeO()->minusFullColumn(eFrmI->omeOeO()); }
FColDsptr OmeIeJeO::getVector() { return velocity_; }
void OmeIeJeO::calcpVectorpXI() { pXI_ = eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
void OmeIeJeO::calcpVectorpXJ() { pXJ_ = eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
void OmeIeJeO::calcpVectorpEI() { pEI_ = orientationDerivative(eFrmI,-1); }
void OmeIeJeO::calcpVectorpEJ() { pEJ_ = orientationDerivative(eFrmJ,1); }
FMatDsptr OmeIeJeO::getpVectorpXI() { return pXI_; }
FMatDsptr OmeIeJeO::getpVectorpXJ() { return pXJ_; }
FMatDsptr OmeIeJeO::getpVectorpEI() { return pEI_; }
FMatDsptr OmeIeJeO::getpVectorpEJ() { return pEJ_; }
FMatDsptr OmeIeJeO::getpVectorpXdotI() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr OmeIeJeO::getpVectorpXdotJ() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr OmeIeJeO::getpVectorpEdotI() { return eFrmI->has_qX() ? eFrmI->getPartFrame()->pomeOpOpEdot()->negated() : nullptr; }
FMatDsptr OmeIeJeO::getpVectorpEdotJ() { return eFrmJ->has_qX() ? eFrmJ->getPartFrame()->pomeOpOpEdot()->copy() : nullptr; }
FMatDsptr OmeIeJeO::getpVectorpSI() { return parameterDerivative(eFrmI); }
FMatDsptr OmeIeJeO::getpVectorpSJ() { return parameterDerivative(eFrmJ); }
FMatDsptr OmeIeJeO::getpVectorpSdotI() { return parameterDerivative(eFrmI); }
FMatDsptr OmeIeJeO::getpVectorpSdotJ() { return parameterDerivative(eFrmJ); }
