/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ASMTdAngleIJx.h"
#include "DAngleXIeJe.h"

using namespace MbD;

std::shared_ptr<ASMTdAngleIJx> ASMTdAngleIJx::With()
{
    auto inst = std::make_shared<ASMTdAngleIJx>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTdAngleIJx::mbdClassNew()
{
    return DAngleXIeJe::With();
}

std::shared_ptr<KinematicScalarIeJe> ASMTdAngleIJx::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    return DAngleXIeJe::With(frmi, frmj);
}
