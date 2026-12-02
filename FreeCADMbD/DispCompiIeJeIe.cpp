/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispCompiIeJeIe.h"
#include "EndFrame.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<DispCompiIeJeIe> DispCompiIeJeIe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis)
{
    auto inst = std::make_shared<DispCompiIeJeIe>(frmi, frmj, axis);
    inst->initialize();
    return inst;
}

void DispCompiIeJeIe::initialize()
{
    Kinematic::initialize();
    dispIeJeIe = DispIeJeIe::With(eFrmI, eFrmJ);
    dispIeJeIe->owner = this;
}

void DispCompiIeJeIe::useUniqueDispIeJeKe()
{
    dispIeJeIe = root()->useUniqueDispIeJeIe(dispIeJeIe);
}

std::shared_ptr<KinematicVectorIeJe> DispCompiIeJeIe::kineVector() const
{
    return dispIeJeIe;
}

FColDsptr DispCompiIeJeIe::currentVector() const
{
    return dispIeJeIe->getVector();
}
