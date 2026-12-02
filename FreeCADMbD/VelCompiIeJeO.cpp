#include "VelCompiIeJeO.h"

using namespace MbD;

std::shared_ptr<VelCompiIeJeO> VelCompiIeJeO::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Velocity requires two attached end frames.");
    auto inst = std::make_shared<VelCompiIeJeO>(frmi, frmj, axis);
    inst->initialize();
    return inst;
}

void VelCompiIeJeO::initialize()
{
    Kinematic::initialize();
    if (axis >= 3)
        throw SimulationStoppingError("Velocity component axis must be less than three.");
    velIeJeO = VelIeJeO::With(eFrmI, eFrmJ);
    velIeJeO->owner = this;
}

void VelCompiIeJeO::simUpdateAll()
{
    velIeJeO->simUpdateAll();
}

double VelCompiIeJeO::value()
{
    return velIeJeO->getVector()->at(axis);
}

FRowDsptr VelCompiIeJeO::componentRowFrom(FMatDsptr matrix) const
{
    return matrix ? matrix->at(axis)->copy() : nullptr;
}

FRowDsptr VelCompiIeJeO::pvaluepX(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeO->getpVectorpX(partFrame));
}

FRowDsptr VelCompiIeJeO::pvaluepE(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeO->getpVectorpE(partFrame));
}

FRowDsptr VelCompiIeJeO::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeO->getpVectorpXdot(partFrame));
}

FRowDsptr VelCompiIeJeO::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(velIeJeO->getpVectorpEdot(partFrame));
}

FRowDsptr VelCompiIeJeO::pvaluepXI()
{
    return componentRowFrom(velIeJeO->getpVectorpXI());
}

FRowDsptr VelCompiIeJeO::pvaluepEI()
{
    return componentRowFrom(velIeJeO->getpVectorpEI());
}

FRowDsptr VelCompiIeJeO::pvaluepXJ()
{
    return componentRowFrom(velIeJeO->getpVectorpXJ());
}

FRowDsptr VelCompiIeJeO::pvaluepEJ()
{
    return componentRowFrom(velIeJeO->getpVectorpEJ());
}

FRowDsptr VelCompiIeJeO::pvaluepEK()
{
    return componentRowFrom(velIeJeO->getpVectorpEK());
}

FRowDsptr VelCompiIeJeO::pvaluepXdotI()
{
    return componentRowFrom(velIeJeO->getpVectorpXdotI());
}

FRowDsptr VelCompiIeJeO::pvaluepXdotJ()
{
    return componentRowFrom(velIeJeO->getpVectorpXdotJ());
}

FRowDsptr VelCompiIeJeO::pvaluepEdotI()
{
    return componentRowFrom(velIeJeO->getpVectorpEdotI());
}

FRowDsptr VelCompiIeJeO::pvaluepEdotJ()
{
    return componentRowFrom(velIeJeO->getpVectorpEdotJ());
}

FRowDsptr VelCompiIeJeO::pvaluepEdotK()
{
    return componentRowFrom(velIeJeO->getpVectorpEdotK());
}
