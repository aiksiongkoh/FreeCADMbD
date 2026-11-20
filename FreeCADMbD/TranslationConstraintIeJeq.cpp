/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "TranslationConstraintIeJeq.h"
#include "TranslationConstraintIesJeqs.h"
#include "EndFrameq.h"

using namespace MbD;

std::shared_ptr<TranslationConstraintIeJeq> TranslationConstraintIeJeq::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi)
{
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s()))
        return TranslationConstraintIesJeqs::With(frmi,frmj,axisi);
    auto inst = std::make_shared<TranslationConstraintIeJeq>(frmi, frmj, axisi);
    inst->initialize();
    return inst;
}

void TranslationConstraintIeJeq::simUpdateAll()
{
    TranslationConstraintIeJe::simUpdateAll();
    calcpGpXJ();
    calcpGpEJ();
    calcppGpEJpEJ();
}

void TranslationConstraintIeJeq::useEquationNumbers()
{
    TranslationConstraintIeJe::useEquationNumbers();
    iqXJ = eFrmJ->iqX();
    iqEJ = eFrmJ->iqE();
}

void TranslationConstraintIeJeq::fillpFpy(SpMatDsptr mat)
{
    TranslationConstraintIeJe::fillpFpy(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void TranslationConstraintIeJeq::fillpFpydot(SpMatDsptr mat)
{
    TranslationConstraintIeJe::fillpFpydot(mat);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void TranslationConstraintIeJeq::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    //frmIe does not have q, we use eFrmJeq
    //aFJeO = lam * pGpXJ
    //aFIeO = -aFJeO
    auto aFJeO = pGpXJ->transpose()->times(lam);
    col->equalSelfMinus(aFJeO);
}

void TranslationConstraintIeJeq::addToJointTorqueI(FColDsptr col)
{
    //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
    //frmIe does not have q, we use eFrmJeq
    //aFJeO = lam * pGpXJ
    //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - prOJeOpEJT * aFJeO)
    //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - p(aAOJp * rJpJeJp)pEJT * aFJeO)
    //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - (pAOJppEJ * rJpJeJp)T * aFJeO)
    //aTJeO = rIeJeO cross aFIeO - aTIeO
    //aTIeO = rJeIeO cross aFJeO - aTJeO

    auto aFJeOT = pGpXJ->times(lam);
    auto rJpJeJp = eFrmJ->rpep();
    auto pAOJppEJ = eFrmJ->pAOppE();
    auto aBOJp = eFrmJ->aBOp();
    auto prOJeOpEJTaFJeO = std::make_shared<FullColumn<double>>(4, 0.0);    //prOJeOpEJT * aFJeO
    for (size_t i = 0; i < 4; i++)
    {
        auto prOJeOpEJTaFJeOi = aFJeOT->timesFullColumn(pAOJppEJ->at(i)->timesFullColumn(rJpJeJp));
        prOJeOpEJTaFJeO->atiput(i, prOJeOpEJTaFJeOi);
    }
    auto lampGpEJ = pGpEJ->transpose()->times(lam);  //lam * pGpEJ
    auto aTJeO = aBOJp->timesFullColumn(lampGpEJ->minusFullColumn(prOJeOpEJTaFJeO))->times(0.5);
    auto rJeIeO = rIeJeO->negated();
    auto aFJeO = aFJeOT->transpose();
    auto aTIeO = rJeIeO->cross(aFJeO)->minusFullColumn(aTJeO);
    col->equalSelfPlus(aTIeO);
}

void TranslationConstraintIeJeq::fillPosICError(FColDsptr col)
{
    TranslationConstraintIeJe::fillPosICError(col);
    col->atiplusFullVectortimes(iqXJ, pGpXJ, lam);
    col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void TranslationConstraintIeJeq::fillPosICJacob(SpMatDsptr mat)
{
    TranslationConstraintIeJe::fillPosICJacob(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void TranslationConstraintIeJeq::fillPosKineJacob(SpMatDsptr mat)
{
    TranslationConstraintIeJe::fillPosKineJacob(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
}

void TranslationConstraintIeJeq::fillVelICJacob(SpMatDsptr mat)
{
    TranslationConstraintIeJe::fillVelICJacob(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void TranslationConstraintIeJeq::calcppGpEJpEJ()
{
    ppGpEJpEJ = riIeJeIe->ppvaluepEJpEJ();
}

void TranslationConstraintIeJeq::fillAccICIterError(FColDsptr col)
{
    TranslationConstraintIeJe::fillAccICIterError(col);
    col->atiplusFullVectortimes(iqXJ, pGpXJ, lam);
    col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
    auto eFrmJeq = std::static_pointer_cast<EndFrameq>(eFrmJ);
    auto qXdotJ = eFrmJeq->qXdot();
    auto qEdotJ = eFrmJeq->qEdot();
    double sum = pGpXJ->timesFullColumn(eFrmJeq->qXddot());
    sum += pGpEJ->timesFullColumn(eFrmJeq->qEddot());
    sum += qEdotJ->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(qEdotJ));
    col->atiplusNumber(iG, sum);
}

void TranslationConstraintIeJeq::calcpGpXJ()
{
    pGpXJ = riIeJeIe->pvaluepXJ();
    // auto prIeJeIepXJ = dispIeJeIe->getpVectorpXJ();
    // pGpXJ = prIeJeIepXJ->at(axisI);
}

void TranslationConstraintIeJeq::calcpGpEJ()
{
    pGpEJ = riIeJeIe->pvaluepEJ();
}
