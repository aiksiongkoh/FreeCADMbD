/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeJeqIe.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"
#include <typeinfo>

using namespace MbD;

std::shared_ptr<DispIeJeqIe> DispIeJeqIe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = DispIeJeIe::With(frmi, frmj);
    if (typeid(*inst) != typeid(DispIeJeqIe))
        throw SimulationStoppingError("DispIeJeqIe received incompatible end frames.");
    return std::static_pointer_cast<DispIeJeqIe>(inst);
}

void DispIeJeqIe::simUpdateAll()
{
    DispIeJeIe::simUpdateAll();
    calcpVectorpXJ();
    calcpVectorpEJ();
    calcppVectorpEJpEJ();
}

void DispIeJeqIe::calcpVectorpXJ()
{
    prIeJeIepXJ = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpXJ());
}

void DispIeJeqIe::calcpVectorpEJ()
{
    prIeJeIepEJ = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpEJ());
}

void DispIeJeqIe::calcppVectorpEJpEJ()
{
    pprIeJeIepEJpEJ = projectHessian(dispIeJeO->getppVectorpEJpEJ());
}
