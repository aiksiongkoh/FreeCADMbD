#include "DAngleXIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<DAngleXIeJe> DAngleXIeJe::With()
{
    auto inst = std::make_shared<DAngleXIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<DAngleXIeJe> DAngleXIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throwUnsupportedFrameCombination("DAngleXIeJe::With");
    auto inst = std::make_shared<DAngleXIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DAngleXIeJe::initialize()
{
    KinematicScalarIeJe::initialize();
    if (eFrmI || eFrmJ)
        init_aA23IeJe();
}

void DAngleXIeJe::init_aA23IeJe()
{
    // The scalar interface here supplies ordinary-frame quaternion derivatives.
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s()
        || std::dynamic_pointer_cast<EndFramet>(eFrmI)
        || std::dynamic_pointer_cast<EndFramet>(eFrmJ)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmI)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmJ)
        || (!eFrmI->has_qX() && !eFrmJ->has_qX()))
        throwUnsupportedFrameCombination("DAngleXIeJe::With");

    aA23IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 1, 2);
    aA23IeJe->owner = this;
}

void DAngleXIeJe::initializeLocally()
{
    if (!aA23IeJe)
        init_aA23IeJe();
    KinematicScalarIeJe::initializeLocally();
    aA23IeJe->initializeLocally();
}

void DAngleXIeJe::initializeGlobally()
{
    aA23IeJe->initializeGlobally();
}

void DAngleXIeJe::simUpdateAll()
{
    // Item's position, velocity, acceleration, static and dynamic update hooks
    // dispatch here. Refresh the owned cosine before consuming its caches.
    aA23IeJe->simUpdateAll();
    thex = -aA23IeJe->value();
    auto dI = aA23IeJe->pvaluepEI();
    auto dJ = aA23IeJe->pvaluepEJ();
    pthexpEI = dI ? dI->negated() : nullptr;
    pthexpEJ = dJ ? dJ->negated() : nullptr;
    ppthexpEIpEI = dI ? aA23IeJe->ppvaluepEIpEI()->negated() : nullptr;
    ppthexpEJpEJ = dJ ? aA23IeJe->ppvaluepEJpEJ()->negated() : nullptr;
    ppthexpEIpEJ = dI && dJ ? aA23IeJe->ppvaluepEIpEJ()->negated() : nullptr;
}

double DAngleXIeJe::value() { return thex; }
FRowDsptr DAngleXIeJe::pvaluepEI() { return pthexpEI; }
FRowDsptr DAngleXIeJe::pvaluepEJ() { return pthexpEJ; }
FMatDsptr DAngleXIeJe::ppvaluepEIpEI()
{
    return ppthexpEIpEI ? ppthexpEIpEI : KinematicScalarIeJe::ppvaluepEIpEI();
}
FMatDsptr DAngleXIeJe::ppvaluepEIpEJ()
{
    return ppthexpEIpEJ ? ppthexpEIpEJ : KinematicScalarIeJe::ppvaluepEIpEJ();
}
FMatDsptr DAngleXIeJe::ppvaluepEJpEJ()
{
    return ppthexpEJpEJ ? ppthexpEJpEJ : KinematicScalarIeJe::ppvaluepEJpEJ();
}
