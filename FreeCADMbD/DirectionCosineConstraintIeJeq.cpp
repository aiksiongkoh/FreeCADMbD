/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "DirectionCosineConstraintIeJeq.h"
#include "DirectionCosineConstraintIesJeqs.h"
#include "DirectionCosineIeJeq.h"
#include "EndFrameq.h"

using namespace MbD;

std::shared_ptr<DirectionCosineConstraintIeJeq> DirectionCosineConstraintIeJeq::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj)
{
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s()))
        return DirectionCosineConstraintIesJeqs::With(frmi,frmj,axisi,axisj);
    auto inst = std::make_shared<DirectionCosineConstraintIeJeq>(frmi, frmj, axisi, axisj);
    inst->initialize();
    return inst;
}

void DirectionCosineConstraintIeJeq::simUpdateAll()
{
    DirectionCosineConstraintIeJe::simUpdateAll();
    calcpGpEJ();
    calcppGpEJpEJ();
}

void DirectionCosineConstraintIeJeq::initaAijIeJe()
{
    if ((eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s()))
        throw SimulationStoppingError("Construct a parameterized direction-cosine constraint for contact frames.");
    aAijIeJe = DirectionCosineIeJeq::With(eFrmI, eFrmJ, axisI, axisJ);
}

void DirectionCosineConstraintIeJeq::calcpGpEJ()
{
    pGpEJ = aAijIeJe->pvaluepEJ();
}

void DirectionCosineConstraintIeJeq::calcppGpEJpEJ()
{
    ppGpEJpEJ = aAijIeJe->ppvaluepEJpEJ();
}

void DirectionCosineConstraintIeJeq::useEquationNumbers()
{
    DirectionCosineConstraintIeJe::useEquationNumbers();
    iqEJ = eFrmJ->iqE();
}

void DirectionCosineConstraintIeJeq::fillpFpy(SpMatDsptr mat)
{
    DirectionCosineConstraintIeJe::fillpFpy(mat);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void DirectionCosineConstraintIeJeq::fillpFpydot(SpMatDsptr mat)
{
    DirectionCosineConstraintIeJe::fillpFpydot(mat);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void DirectionCosineConstraintIeJeq::addToJointTorqueI(FColDsptr col)
{
    //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
    //frmIe does not have q, we use eFrmJeq
    //aFJeO = lam * pGpXJ = zero
    //aTJeO = 0.5 * aBOJp * (lam * pGpEJ)
    //aTIeO = rJeIeO cross aFJeO - aTJeO
    //aTIeO = -aTJeO

    auto aBOJp = eFrmJ->aBOp();
    auto lampGpEJ = pGpEJ->transpose()->times(lam);  //lam * pGpEJ
    auto aTJeO = aBOJp->timesFullColumn(lampGpEJ)->times(0.5);
    auto aTIeO = aTJeO->negated();
    col->equalSelfPlus(aTIeO);
}

void DirectionCosineConstraintIeJeq::fillPosICError(FColDsptr col)
{
    DirectionCosineConstraintIeJe::fillPosICError(col);
    col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void DirectionCosineConstraintIeJeq::fillPosICJacob(SpMatDsptr mat)
{
    DirectionCosineConstraintIeJe::fillPosICJacob(mat);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void DirectionCosineConstraintIeJeq::fillPosKineJacob(SpMatDsptr mat)
{
    DirectionCosineConstraintIeJe::fillPosKineJacob(mat);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
}

void DirectionCosineConstraintIeJeq::fillVelICJacob(SpMatDsptr mat)
{
    DirectionCosineConstraintIeJe::fillVelICJacob(mat);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void DirectionCosineConstraintIeJeq::fillAccICIterError(FColDsptr col)
{
    DirectionCosineConstraintIeJe::fillAccICIterError(col);
    col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
    auto eFrmJeq = std::static_pointer_cast<EndFrameq>(eFrmJ);
    auto qEdotJ = eFrmJeq->qEdot();
    double sum = pGpEJ->timesFullColumn(eFrmJeq->qEddot());
    sum += qEdotJ->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(qEdotJ));
    col->atiplusNumber(iG, sum);
}
