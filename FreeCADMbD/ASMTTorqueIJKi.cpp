#include "ASMTTorqueIJKi.h"
#include "Units.h"

using namespace MbD;

std::shared_ptr<ASMTTorqueIJKi> ASMTTorqueIJKi::With()
{
    auto inst = std::make_shared<ASMTTorqueIJKi>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTTorqueIJKi::mbdClassNew()
{
    return std::shared_ptr<KinematicScalarIeJe>();
}

double ASMTTorqueIJKi::asmtUnit()
{
    return asmtUnits()->torque;
}
