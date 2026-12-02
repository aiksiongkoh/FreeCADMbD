#include "DAngleYIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<DAngleYIeJe> DAngleYIeJe::With()
{
    auto inst = std::make_shared<DAngleYIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<DAngleYIeJe> DAngleYIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throwUnsupportedFrameCombination("DAngleYIeJe::With");
    auto inst = std::make_shared<DAngleYIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DAngleYIeJe::initialize()
{
    KinematicScalarIeJe::initialize();
    if (eFrmI || eFrmJ)
        init_aA13IeJe();
}

void DAngleYIeJe::init_aA13IeJe()
{
    // The scalar interface here supplies ordinary-frame quaternion derivatives.
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s()
        || std::dynamic_pointer_cast<EndFramet>(eFrmI)
        || std::dynamic_pointer_cast<EndFramet>(eFrmJ)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmI)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmJ)
        || (!eFrmI->has_qX() && !eFrmJ->has_qX()))
        throwUnsupportedFrameCombination("DAngleYIeJe::With");

    aA13IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 0, 2);
    aA13IeJe->owner = this;
}

void DAngleYIeJe::initializeLocally()
{
    if (!aA13IeJe)
        init_aA13IeJe();
    KinematicScalarIeJe::initializeLocally();
    aA13IeJe->initializeLocally();
}

void DAngleYIeJe::initializeGlobally()
{
    aA13IeJe->initializeGlobally();
}

void DAngleYIeJe::simUpdateAll()
{
    // Item's position, velocity, acceleration, static and dynamic update hooks
    // dispatch here. Refresh the owned cosine before consuming its caches.
    aA13IeJe->simUpdateAll();
    they = aA13IeJe->value();
    auto dI = aA13IeJe->pvaluepEI();
    auto dJ = aA13IeJe->pvaluepEJ();
    ptheypEI = dI;
    ptheypEJ = dJ;
    pptheypEIpEI = dI ? aA13IeJe->ppvaluepEIpEI() : nullptr;
    pptheypEJpEJ = dJ ? aA13IeJe->ppvaluepEJpEJ() : nullptr;
    pptheypEIpEJ = dI && dJ ? aA13IeJe->ppvaluepEIpEJ() : nullptr;
}

double DAngleYIeJe::value() { return they; }
FRowDsptr DAngleYIeJe::pvaluepEI() { return ptheypEI; }
FRowDsptr DAngleYIeJe::pvaluepEJ() { return ptheypEJ; }
FMatDsptr DAngleYIeJe::ppvaluepEIpEI()
{
    return pptheypEIpEI ? pptheypEIpEI : KinematicScalarIeJe::ppvaluepEIpEI();
}
FMatDsptr DAngleYIeJe::ppvaluepEIpEJ()
{
    return pptheypEIpEJ ? pptheypEIpEJ : KinematicScalarIeJe::ppvaluepEIpEJ();
}
FMatDsptr DAngleYIeJe::ppvaluepEJpEJ()
{
    return pptheypEJpEJ ? pptheypEJpEJ : KinematicScalarIeJe::ppvaluepEJpEJ();
}
