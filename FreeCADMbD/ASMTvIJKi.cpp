#include "ASMTvIJKi.h"
#include "Units.h"
#include "VelCompiIeJeKe.h"

using namespace MbD;

std::shared_ptr<ASMTvIJKi> ASMTvIJKi::With()
{
    auto inst = std::make_shared<ASMTvIJKi>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTvIJKi::mbdClassNew()
{
    return VelCompiIeJeKe::With();
}

double ASMTvIJKi::asmtUnit()
{
    return asmtUnits()->velocity;
}

std::shared_ptr<KinematicScalarIeJe> ASMTvIJKi::kinematicWith(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk)
{
    return VelCompiIeJeKe::With(frmi, frmj, frmk, axisk);
}
