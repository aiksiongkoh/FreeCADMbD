/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeqJeqIeq.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"
#include <typeinfo>

using namespace MbD;

std::shared_ptr<DispIeqJeqIeq> DispIeqJeqIeq::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = DispIeJeIe::With(frmi, frmj);
    if (typeid(*inst) != typeid(DispIeqJeqIeq))
        throw SimulationStoppingError("DispIeqJeqIeq received incompatible end frames.");
    return std::static_pointer_cast<DispIeqJeqIeq>(inst);
}

void DispIeqJeqIeq::simUpdateAll()
{
    DispIeqJeIeq::simUpdateAll();
    calcpVectorpXJ();
    calcpVectorpEJ();
    calcppVectorpEIpXJ();
    calcppVectorpEIpEJ();
    calcppVectorpEJpEJ();
}

void DispIeqJeqIeq::calcpVectorpXJ()
{
    prIeJeIepXJ = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpXJ());
}

void DispIeqJeqIeq::calcpVectorpEJ()
{
    prIeJeIepEJ = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpEJ());
}

void DispIeqJeqIeq::calcppVectorpEIpXJ()
{
    // Store the EI-by-XJ block directly, rather than a separate XJ-by-K block.
    auto basis = eFrmI->getpAOepE();
    auto world = dispIeJeO->getpVectorpXJ();
    pprIeJeIepEIpXJ = FullMatrix<FColDsptr>::With(4, 3);
    for (size_t a = 0; a < 4; ++a)
        for (size_t b = 0; b < 3; ++b)
            pprIeJeIepEIpXJ->atijput(a, b, basis->at(a)->transposeTimesFullColumn(world->column(b)));
}

void DispIeqJeqIeq::calcppVectorpEIpEJ()
{
    auto basis = eFrmI->getpAOepE();
    auto world = dispIeJeO->getpVectorpEJ();
    pprIeJeIepEIpEJ = FullMatrix<FColDsptr>::With(4, 4);
    for (size_t a = 0; a < 4; ++a)
        for (size_t b = 0; b < 4; ++b)
            pprIeJeIepEIpEJ->atijput(a, b, basis->at(a)->transposeTimesFullColumn(world->column(b)));
}

void DispIeqJeqIeq::calcppVectorpEJpEJ()
{
    pprIeJeIepEJpEJ = projectHessian(dispIeJeO->getppVectorpEJpEJ());
}
