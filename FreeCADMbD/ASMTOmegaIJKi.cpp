#include "ASMTOmegaIJKi.h"
#include "Units.h"
#include "OmeCompiIeJeKe.h"

using namespace MbD;

std::shared_ptr<ASMTOmegaIJKi> ASMTOmegaIJKi::With()
{
    auto inst = std::make_shared<ASMTOmegaIJKi>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTOmegaIJKi::mbdClassNew()
{
    return OmeCompiIeJeKe::With();
}

std::shared_ptr<KinematicScalarIeJe> ASMTOmegaIJKi::kinematicWith(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk)
{
    return OmeCompiIeJeKe::With(frmi, frmj, frmk, axisk);
}

double ASMTOmegaIJKi::asmtUnit()
{
    return asmtUnits()->omega;
}
