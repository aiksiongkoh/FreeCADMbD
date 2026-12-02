#include "OmeCompiIeJeKe.h"

using namespace MbD;

std::shared_ptr<OmeCompiIeJeKe> OmeCompiIeJeKe::With()
{
    auto inst = std::make_shared<OmeCompiIeJeKe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<OmeCompiIeJeKe> OmeCompiIeJeKe::With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Angular velocity requires two attached end frames.");
    if (axisk >= 3)
        throw SimulationStoppingError("Angular velocity component axis must be less than three.");
    auto inst = std::make_shared<OmeCompiIeJeKe>(frmi, frmj, frmk, axisk);
    inst->initialize();
    return inst;
}

void OmeCompiIeJeKe::initialize()
{
    Kinematic::initialize();
    // Preserve the empty factory used by ASMT's mbdClassNew().
    if (!eFrmI && !eFrmJ) return;
    if (axisK >= 3)
        throw SimulationStoppingError("Angular velocity component axis must be less than three.");
    omeIeJeKe = OmeIeJeKe::With(eFrmI, eFrmJ, eFrmK);
    eFrmK = omeIeJeKe->geteFrmK();
    omeIeJeKe->owner = this;
}

void OmeCompiIeJeKe::simUpdateAll()
{
    // This vector is owned by the component, unlike System's shared displacements.
    omeIeJeKe->simUpdateAll();
}

double OmeCompiIeJeKe::value()
{
    return omeIeJeKe->getVector()->at(axisK);
}

FRowDsptr OmeCompiIeJeKe::componentRowFrom(FMatDsptr matrix) const
{
    return matrix ? matrix->at(axisK)->copy() : nullptr;
}

FRowDsptr OmeCompiIeJeKe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeKe->getpVectorpX(partFrame));
}

FRowDsptr OmeCompiIeJeKe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeKe->getpVectorpE(partFrame));
}

FRowDsptr OmeCompiIeJeKe::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeKe->getpVectorpXdot(partFrame));
}

FRowDsptr OmeCompiIeJeKe::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    return componentRowFrom(omeIeJeKe->getpVectorpEdot(partFrame));
}

FRowDsptr OmeCompiIeJeKe::pvaluepXI()
{
    return componentRowFrom(omeIeJeKe->getpVectorpXI());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEI()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEI());
}

FRowDsptr OmeCompiIeJeKe::pvaluepXJ()
{
    return componentRowFrom(omeIeJeKe->getpVectorpXJ());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEJ()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEJ());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEK()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEK());
}

FRowDsptr OmeCompiIeJeKe::pvaluepXdotI()
{
    return componentRowFrom(omeIeJeKe->getpVectorpXdotI());
}

FRowDsptr OmeCompiIeJeKe::pvaluepXdotJ()
{
    return componentRowFrom(omeIeJeKe->getpVectorpXdotJ());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEdotI()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEdotI());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEdotJ()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEdotJ());
}

FRowDsptr OmeCompiIeJeKe::pvaluepEdotK()
{
    return componentRowFrom(omeIeJeKe->getpVectorpEdotK());
}
