#include "ASMTvrIJ.h"
#include "Units.h"
#include "VelRadIeJe.h"

using namespace MbD;

std::shared_ptr<ASMTvrIJ> ASMTvrIJ::With()
{
    auto inst = std::make_shared<ASMTvrIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTvrIJ::mbdClassNew()
{
    return VelRadIeJe::With();
}

double ASMTvrIJ::asmtUnit()
{
    return asmtUnits()->velocity;
}

std::shared_ptr<KinematicScalarIeJe> MbD::ASMTvrIJ::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    return VelRadIeJe::With(frmi, frmj);
}
