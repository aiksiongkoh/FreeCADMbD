/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "AtPointConstraintIeJeq.h"
#include "AtPointConstraintIesJeqs.h"
#include "EndFrameq.h"

using namespace MbD;

std::shared_ptr<AtPointConstraintIeJeq> AtPointConstraintIeJeq::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisO)
{
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s()))
        return AtPointConstraintIesJeqs::With(frmi,frmj,axisO);
    auto inst = std::make_shared<AtPointConstraintIeJeq>(frmi, frmj, axisO);
    inst->initialize();
    return inst;
}

void AtPointConstraintIeJeq::simUpdateAll()
{
    AtPointConstraintIeJe::simUpdateAll();
    calcpGpXJ();
    calcpGpEJ();
    calcppGpEJpEJ();
}

void AtPointConstraintIeJeq::initializeGlobally()
{
    AtPointConstraintIeJe::initializeGlobally();
}

void AtPointConstraintIeJeq::calcpGpXJ()
{
    // pGpXJ = [I];
    auto prIeJeOpXJ = dispIeJeO->getpVectorpXJ();
    pGpXJ = prIeJeOpXJ->at(axis);
}

void AtPointConstraintIeJeq::calcpGpEJ()
{
    auto prIeJeOpEJ = dispIeJeO->getpVectorpEJ();
    pGpEJ = prIeJeOpEJ->at(axis);
}

void AtPointConstraintIeJeq::calcppGpEJpEJ()
{
    // ppGpEJpEJ is constant for EndFrameq, but not for EndFrameqt.
    ppGpEJpEJ = dispIeJeO->getppCompipEJpEJ(axis);
}

void AtPointConstraintIeJeq::initializeLocally()
{
    AtPointConstraintIeJe::initializeLocally();
}

void AtPointConstraintIeJeq::useEquationNumbers()
{
    AtPointConstraintIeJe::useEquationNumbers();
    iqXJ = eFrmJ->iqX();
    iqEJ = eFrmJ->iqE();
}

void AtPointConstraintIeJeq::fillpFpy(SpMatDsptr mat)
{
    AtPointConstraintIeJe::fillpFpy(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void AtPointConstraintIeJeq::fillpFpydot(SpMatDsptr mat)
{
    AtPointConstraintIeJe::fillpFpydot(mat);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void AtPointConstraintIeJeq::addToJointForceI(FColDsptr col)
{
    // aFIeO = lam * pGpXI
    // frmIe does not have q, we use eFrmJeq
    // aFJeO = lam * pGpXJ
    // aFIeO = -aFJeO
    auto aFJeO = pGpXJ->transpose()->times(lam);
    col->equalSelfMinus(aFJeO);
}

void AtPointConstraintIeJeq::addToJointTorqueI(FColDsptr col)
{
    // aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
    // frmIe does not have q, we use eFrmJeq
    // aFJeO = lam * pGpXJ
    // aTJeO = 0.5 * aBOJp * (lam * pGpEJ - prOJeOpEJT * aFJeO)
    // aTJeO = 0.5 * aBOJp * (lam * pGpEJ - p(aAOJp * rJpJeJp)pEJT * aFJeO)
    // aTJeO = 0.5 * aBOJp * (lam * pGpEJ - (pAOJppEJ * rJpJeJp)T * aFJeO)
    // aTJeO = rIeJeO cross aFIeO - aTIeO
    // aTIeO = rJeIeO cross aFJeO - aTJeO

    auto aFJeOT = pGpXJ->times(lam);
    auto rJpJeJp = eFrmJ->rpep();
    auto pAOJppEJ = eFrmJ->pAOppE();
    auto aBOJp = eFrmJ->aBOp();
    auto prOJeOpEJTaFJeO = std::make_shared<FullColumn<double>>(4, 0.0); // prOJeOpEJT * aFJeO
    for (size_t i = 0; i < 4; i++)
    {
        auto prOJeOpEJTaFJeOi = aFJeOT->timesFullColumn(pAOJppEJ->at(i)->timesFullColumn(rJpJeJp));
        prOJeOpEJTaFJeO->atiput(i, prOJeOpEJTaFJeOi);
    }
    auto lampGpEJ = pGpEJ->transpose()->times(lam); // lam * pGpEJ
    auto aTJeO = aBOJp->timesFullColumn(lampGpEJ->minusFullColumn(prOJeOpEJTaFJeO))->times(0.5);
    auto rJeIeO = rIeJeO->negated();
    auto aFJeO = aFJeOT->transpose();
    auto aTIeO = rJeIeO->cross(aFJeO)->minusFullColumn(aTJeO);
    col->equalSelfPlus(aTIeO);
}

void AtPointConstraintIeJeq::fillPosICError(FColDsptr col)
{
    AtPointConstraintIeJe::fillPosICError(col);
    col->atiplusFullVectortimes(iqXJ, pGpXJ, lam);
    col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void AtPointConstraintIeJeq::fillPosICJacob(SpMatDsptr mat)
{
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());

    mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
}

void AtPointConstraintIeJeq::fillVelICJacob(SpMatDsptr mat)
{
    AtPointConstraintIeJe::fillVelICJacob(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullColumn(iqXJ, iG, pGpXJ->transpose());
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
    mat->atijplusFullColumn(iqEJ, iG, pGpEJ->transpose());
}

void AtPointConstraintIeJeq::fillPosKineJacob(SpMatDsptr mat)
{
    AtPointConstraintIeJe::fillPosKineJacob(mat);
    mat->atijplusFullRow(iG, iqXJ, pGpXJ);
    mat->atijplusFullRow(iG, iqEJ, pGpEJ);
}

void AtPointConstraintIeJeq::fillAccICIterError(FColDsptr col)
{
    AtPointConstraintIeJe::fillAccICIterError(col);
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
