#include "ASMTrIJ.h"
#include "DistIeJe.h"

using namespace MbD;

std::shared_ptr<ASMTrIJ> ASMTrIJ::With()
{
    auto inst = std::make_shared<ASMTrIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> MbD::ASMTrIJ::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    return DistIeJe::With(frmi, frmj);
}
