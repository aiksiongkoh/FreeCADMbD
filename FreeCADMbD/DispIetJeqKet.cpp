/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIetJeqKet.h"
#include <typeinfo>
#include "EndFrameq.h"

using namespace MbD;

std::shared_ptr<DispIetJeqKet> DispIetJeqKet::With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk)
{
    auto inst = DispIeJeKe::With(frmi, frmj, frmk);
    if (typeid(*inst) != typeid(DispIetJeqKet))
        throw SimulationStoppingError("DispIetJeqKet received an incompatible end-frame combination.");
    return std::static_pointer_cast<DispIetJeqKet>(inst);
}

FColDsptr DispIetJeqKet::getppVectorptpt()
{
    return pprIeJeKeptpt;
}

void DispIetJeqKet::preVelIC()
{
    DispIeJeqKe::preVelIC();
}

void DispIetJeqKet::preAccIC()
{
    DispIeJeqKe::preAccIC();
}

void DispIetJeqKet::simUpdateAll()
{
    DispIeJeqKe::simUpdateAll();
    calcpVectorpt();
    calcppVectorpXJpt();
    calcppVectorpEJpt();
    calcppVectorptpt();
}

void DispIetJeqKet::calcpVectorpt()
{
    // rIeJeKe = aAOKeT * (rOJeO - rOIeO)
    prIeJeKept = eFrmK->getpAOept()->transposeTimesFullColumn(rIeJeO)->minusFullColumn(
        aAOKe->transposeTimesFullColumn(eFrmI->getprOeOpt()));
}

void DispIetJeqKet::calcppVectorpXJpt()
{
    // rIeJeKe = aAOKeT * rIeJeO
    // prIeJeKept = pAOKeTpt * rIeJeO + aAOKeT * prIeJeOpt
    // pprIeJeKepXJpt = pAOKeTpt * prIeJeOpXJ + aAOKeT * pprIeJeOpXJpt
    // pprIeJeKepXJpt = pAOKeTpt * prIeJeOpXJ + aAOKeT * 0
    pprIeJeKepXJpt = eFrmK->getpAOept()->transposeTimesFullMatrix(dispIeJeO->getpVectorpXJ());
}

void DispIetJeqKet::calcppVectorpEJpt()
{
    // rIeJeKe = aAOKeT * rIeJeO
    // prIeJeKept = pAOKeTpt * rIeJeO + aAOKeT * prIeJeOpt
    // pprIeJeKepEJpt = pAOKeTpt * prIeJeOpEJ + aAOKeT * pprIeJeOpEJpt
    // pprIeJeKepEJpt = pAOKeTpt * prIeJeOpEJ + aAOKeT * 0
    pprIeJeKepEJpt = eFrmK->getpAOept()->transposeTimesFullMatrix(dispIeJeO->getpVectorpEJ());
}

void DispIetJeqKet::calcppVectorptpt()
{
    // rIeJeKe = aAOKeT * rIeJeO
    // prIeJeKept = pAOKeTpt * rIeJeO + aAOKeT * prIeJeOpt
    // pprIeJeKeptpt = ppAOKeTptpt * rIeJeO + 2 * pAOKeTpt * prIeJeOpt + aAOKeT * pprIeJeOptpt
    auto term1 = eFrmK->getppAOeptpt()->transposeTimesFullColumn(rIeJeO);
    auto term2 = eFrmK->getpAOept()->transposeTimesFullColumn(dispIeJeO->getpVectorpt())->times(2.0);
    auto term3 = eFrmK->aAOe->transposeTimesFullColumn(dispIeJeO->getppVectorptpt());
    pprIeJeKeptpt = term1->plusFullColumn(term2->plusFullColumn(term3));
}

FColDsptr DispIetJeqKet::getpVectorpt()
{
    return prIeJeKept;
}

FMatDsptr DispIetJeqKet::getppVectorpXJpt()
{
    return pprIeJeKepXJpt;
}

FMatDsptr DispIetJeqKet::getppVectorpEJpt()
{
    return pprIeJeKepEJpt;
}
