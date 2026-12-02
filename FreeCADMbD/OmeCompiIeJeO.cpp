#include "OmeCompiIeJeO.h"

using namespace MbD;

std::shared_ptr<OmeCompiIeJeO> OmeCompiIeJeO::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Angular velocity requires two attached end frames.");
    auto inst = std::make_shared<OmeCompiIeJeO>(frmi, frmj, axis);
    inst->initialize();
    return inst;
}

void OmeCompiIeJeO::initialize()
{
    Kinematic::initialize();
    if (axis >= 3)
        throw SimulationStoppingError("Angular velocity component axis must be less than three.");
    omeIeJeO = OmeIeJeO::With(eFrmI, eFrmJ);
    omeIeJeO->owner = this;
}

void OmeCompiIeJeO::simUpdateAll()
{
    omeIeJeO->simUpdateAll();
}

double OmeCompiIeJeO::value()
{
    return omeIeJeO->getVector()->at(axis);
}

FRowDsptr OmeCompiIeJeO::componentRowFrom(FMatDsptr matrix) const
{
    return matrix ? matrix->at(axis)->copy() : nullptr;
}

FRowDsptr OmeCompiIeJeO::pvaluepX(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeO->getpVectorpX(partFrame));
}

FRowDsptr OmeCompiIeJeO::pvaluepE(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeO->getpVectorpE(partFrame));
}

FRowDsptr OmeCompiIeJeO::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeO->getpVectorpXdot(partFrame));
}

FRowDsptr OmeCompiIeJeO::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeO->getpVectorpEdot(partFrame));
}

FRowDsptr OmeCompiIeJeO::pvaluepXI()
{
    return componentRowFrom(omeIeJeO->getpVectorpXI());
}

FRowDsptr OmeCompiIeJeO::pvaluepEI()
{
    return componentRowFrom(omeIeJeO->getpVectorpEI());
}

FRowDsptr OmeCompiIeJeO::pvaluepXJ()
{
    return componentRowFrom(omeIeJeO->getpVectorpXJ());
}

FRowDsptr OmeCompiIeJeO::pvaluepEJ()
{
    return componentRowFrom(omeIeJeO->getpVectorpEJ());
}

FRowDsptr OmeCompiIeJeO::pvaluepEK()
{
    return componentRowFrom(omeIeJeO->getpVectorpEK());
}

FRowDsptr OmeCompiIeJeO::pvaluepXdotI()
{
    return componentRowFrom(omeIeJeO->getpVectorpXdotI());
}

FRowDsptr OmeCompiIeJeO::pvaluepXdotJ()
{
    return componentRowFrom(omeIeJeO->getpVectorpXdotJ());
}

FRowDsptr OmeCompiIeJeO::pvaluepEdotI()
{
    return componentRowFrom(omeIeJeO->getpVectorpEdotI());
}

FRowDsptr OmeCompiIeJeO::pvaluepEdotJ()
{
    return componentRowFrom(omeIeJeO->getpVectorpEdotJ());
}

FRowDsptr OmeCompiIeJeO::pvaluepEdotK()
{
    return componentRowFrom(omeIeJeO->getpVectorpEdotK());
}
