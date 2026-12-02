#include "VelRadIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<VelRadIeJe> VelRadIeJe::With()
{
    auto inst = std::make_shared<VelRadIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<VelRadIeJe> VelRadIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Radial velocity requires two attached end frames.");
    auto inst = std::make_shared<VelRadIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void VelRadIeJe::initialize()
{
    Kinematic::initialize();
    hasCurrentResult_ = false;
    // Preserve empty construction for ASMT's mbdClassNew().
    if (!eFrmI && !eFrmJ) return;
    if ((eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s()))
        throw SimulationStoppingError("This kinematic quantity does not support contact parameters. Use a parameterized displacement.");
    if (std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmI) ||
        (std::dynamic_pointer_cast<EndFrameqt>(eFrmI) && !std::dynamic_pointer_cast<EndFrameq>(eFrmJ)))
        throwUnsupportedFrameCombination("VelRadIeJe::With");
    velIeJeO = VelIeJeO::With(eFrmI, eFrmJ);
    velIeJeO->owner = this;
    dispIeJeO = DispIeJeO::With(eFrmI, eFrmJ);
    dispIeJeO->owner = this;
}

void MbD::VelRadIeJe::useUniqueDispIeJeO()
{
    auto system = root();
    auto dispIeJeOs = system->dispIeJeOs;
    auto it = std::find_if(dispIeJeOs->begin(), dispIeJeOs->end(), [&](auto disp) {return disp->hasSameEndFrms(dispIeJeO); });
    if (it == dispIeJeOs->end()) {
        dispIeJeOs->push_back(dispIeJeO);
    }
    else {
        dispIeJeO = *it;
    }
    // Registered displacements outlive the client that first created them.
    dispIeJeO->owner = system;
}

void MbD::VelRadIeJe::useUniqueDispIeJeKe()
{
}

void VelRadIeJe::simUpdateAll()
{
    hasCurrentResult_ = false;
    if (!dispIeJeO || !dispIeJeO->getVector())
        throw SimulationStoppingError("Update the shared displacement before radial velocity.");
    rIeJeO = dispIeJeO->getVector();
    rIeJe = rIeJeO->length();
    if (rIeJe == 0.0)
        throw SimulationStoppingError("Radial velocity is undefined at zero separation.");
    velIeJeO->simUpdateAll();
    uIeJeO = rIeJeO->times(1.0 / rIeJe);
    vIeJeO = velIeJeO->getVector();
    vIeJe = vIeJeO->dot(uIeJeO);
    directionGradient_ = vIeJeO->minusFullColumn(uIeJeO->times(vIeJe))->times(1.0 / rIeJe);
    hasCurrentResult_ = true;
}

void VelRadIeJe::requireCurrentResult() const
{
    if (!hasCurrentResult_)
        throw SimulationStoppingError("Update radial velocity at nonzero separation before querying results.");
}

double VelRadIeJe::value()
{
    requireCurrentResult();
    return vIeJe;
}

FRowDsptr VelRadIeJe::coordinateDerivative(FMatDsptr displacement, FMatDsptr velocity) const
{
    auto answer = rateDerivative(velocity);
    if (displacement) {
        auto term = directionGradient_->transpose()->timesFullMatrix(displacement);
        answer = answer ? answer->plusFullRow(term) : term;
    }
    return answer;
}

FRowDsptr VelRadIeJe::rateDerivative(FMatDsptr velocity) const
{
    return velocity ? uIeJeO->transpose()->timesFullMatrix(velocity) : nullptr;
}

FRowDsptr VelRadIeJe::derivativeForBody(SpatialContainerFrame* partFrame,
                                      FRowDsptr (VelRadIeJe::*first)(),
                                      FRowDsptr (VelRadIeJe::*second)())
{
    requireCurrentResult();
    FRowDsptr answer;
    if (eFrmI->has_qX() && eFrmI->getPartFrame() == partFrame) answer = (this->*first)();
    if (eFrmJ->has_qX() && eFrmJ->getPartFrame() == partFrame) {
        auto term = (this->*second)();
        if (term) answer = answer ? answer->plusFullRow(term) : term;
    }
    return answer;
}

FRowDsptr VelRadIeJe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &VelRadIeJe::pvaluepXI, &VelRadIeJe::pvaluepXJ);
}

FRowDsptr VelRadIeJe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &VelRadIeJe::pvaluepEI, &VelRadIeJe::pvaluepEJ);
}

FRowDsptr VelRadIeJe::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &VelRadIeJe::pvaluepXdotI, &VelRadIeJe::pvaluepXdotJ);
}

FRowDsptr VelRadIeJe::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &VelRadIeJe::pvaluepEdotI, &VelRadIeJe::pvaluepEdotJ);
}

FRowDsptr VelRadIeJe::pvaluepXI()
{
    requireCurrentResult();
    return coordinateDerivative(dispIeJeO->getpVectorpXI(), velIeJeO->getpVectorpXI());
}

FRowDsptr VelRadIeJe::pvaluepEI()
{
    requireCurrentResult();
    return coordinateDerivative(dispIeJeO->getpVectorpEI(), velIeJeO->getpVectorpEI());
}

FRowDsptr VelRadIeJe::pvaluepXJ()
{
    requireCurrentResult();
    return coordinateDerivative(dispIeJeO->getpVectorpXJ(), velIeJeO->getpVectorpXJ());
}

FRowDsptr VelRadIeJe::pvaluepEJ()
{
    requireCurrentResult();
    return coordinateDerivative(dispIeJeO->getpVectorpEJ(), velIeJeO->getpVectorpEJ());
}

FRowDsptr VelRadIeJe::pvaluepXdotI()
{
    requireCurrentResult();
    return rateDerivative(velIeJeO->getpVectorpXdotI());
}

FRowDsptr VelRadIeJe::pvaluepXdotJ()
{
    requireCurrentResult();
    return rateDerivative(velIeJeO->getpVectorpXdotJ());
}

FRowDsptr VelRadIeJe::pvaluepEdotI()
{
    requireCurrentResult();
    return rateDerivative(velIeJeO->getpVectorpEdotI());
}

FRowDsptr VelRadIeJe::pvaluepEdotJ()
{
    requireCurrentResult();
    return rateDerivative(velIeJeO->getpVectorpEdotJ());
}
