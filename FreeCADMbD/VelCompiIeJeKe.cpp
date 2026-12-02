#include "VelCompiIeJeKe.h"

using namespace MbD;

std::shared_ptr<VelCompiIeJeKe> VelCompiIeJeKe::With()
{
    auto inst = std::make_shared<VelCompiIeJeKe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<VelCompiIeJeKe> VelCompiIeJeKe::With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Velocity requires two attached end frames.");
    if (axisk >= 3)
        throw SimulationStoppingError("Velocity component axis must be less than three.");
    auto inst = std::make_shared<VelCompiIeJeKe>(frmi, frmj, frmk, axisk);
    inst->initialize();
    return inst;
}

void VelCompiIeJeKe::initialize()
{
    Kinematic::initialize();
    // Preserve the empty factory used by ASMT's mbdClassNew().
    if (!eFrmI && !eFrmJ) return;
    if (axisK >= 3)
        throw SimulationStoppingError("Velocity component axis must be less than three.");
    velIeJeKe = VelIeJeKe::With(eFrmI, eFrmJ, eFrmK);
    eFrmK = velIeJeKe->geteFrmK();
    velIeJeKe->owner = this;
}

void VelCompiIeJeKe::simUpdateAll()
{
    // This vector is owned by the component, unlike System's shared displacements.
    velIeJeKe->simUpdateAll();
}

double VelCompiIeJeKe::value()
{
    return velIeJeKe->getVector()->at(axisK);
}

FRowDsptr VelCompiIeJeKe::componentRowFrom(FMatDsptr matrix) const
{
    return matrix ? matrix->at(axisK)->copy() : nullptr;
}

FRowDsptr VelCompiIeJeKe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeKe->getpVectorpX(partFrame));
}

FRowDsptr VelCompiIeJeKe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeKe->getpVectorpE(partFrame));
}

FRowDsptr VelCompiIeJeKe::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeKe->getpVectorpXdot(partFrame));
}

FRowDsptr VelCompiIeJeKe::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeKe->getpVectorpEdot(partFrame));
}

FRowDsptr VelCompiIeJeKe::pvaluepXI()
{
    return componentRowFrom(velIeJeKe->getpVectorpXI());
}

FRowDsptr VelCompiIeJeKe::pvaluepEI()
{
    return componentRowFrom(velIeJeKe->getpVectorpEI());
}

FRowDsptr VelCompiIeJeKe::pvaluepXJ()
{
    return componentRowFrom(velIeJeKe->getpVectorpXJ());
}

FRowDsptr VelCompiIeJeKe::pvaluepEJ()
{
    return componentRowFrom(velIeJeKe->getpVectorpEJ());
}

FRowDsptr VelCompiIeJeKe::pvaluepEK()
{
    return componentRowFrom(velIeJeKe->getpVectorpEK());
}

FRowDsptr VelCompiIeJeKe::pvaluepXdotI()
{
    return componentRowFrom(velIeJeKe->getpVectorpXdotI());
}

FRowDsptr VelCompiIeJeKe::pvaluepXdotJ()
{
    return componentRowFrom(velIeJeKe->getpVectorpXdotJ());
}

FRowDsptr VelCompiIeJeKe::pvaluepEdotI()
{
    return componentRowFrom(velIeJeKe->getpVectorpEdotI());
}

FRowDsptr VelCompiIeJeKe::pvaluepEdotJ()
{
    return componentRowFrom(velIeJeKe->getpVectorpEdotJ());
}

FRowDsptr VelCompiIeJeKe::pvaluepEdotK()
{
    return componentRowFrom(velIeJeKe->getpVectorpEdotK());
}
