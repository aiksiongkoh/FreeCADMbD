/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "AngleZConstraintIeJe.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void AngleZConstraintIeJe::preStatic()
{
    thezIeJe->preStatic();
    ConstraintIeJe::preStatic();
}

std::shared_ptr<AngleZConstraintIeJe> AngleZConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("AngleZConstraintIeJe requires two end frames.");
    auto inst = std::make_shared<AngleZConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void AngleZConstraintIeJe::simUpdateAll()
{
    // aG = thezIeJe - C
    auto thez = thezIeJe->value();
    aG = thez - aConstant;
    calcpGpEI();
    calcpGpEJ();
    calcppGpEIpEI();
    calcppGpEIpEJ();
    calcppGpEJpEJ();
}

void AngleZConstraintIeJe::addToJointForceI(FColDsptr col)
{
    // aFIeO = lam * pGpXI
    // aFIeO = lam * zero
    // Do nothing.
}

void AngleZConstraintIeJe::initthezIeJe()
{
    thezIeJe = AngleZIeJe::With(eFrmI, eFrmJ);
    thezIeJe->owner = this;
}

void AngleZConstraintIeJe::initialize()
{
    ConstraintIeJe::initialize();
    this->initthezIeJe();
}

void AngleZConstraintIeJe::initializeGlobally()
{
    thezIeJe->initializeGlobally();
}

void AngleZConstraintIeJe::initializeLocally()
{
    thezIeJe->initializeLocally();
}

void AngleZConstraintIeJe::postInput()
{
    assert(aConstant != std::numeric_limits<double>::min());
    thezIeJe->postInput();
    ConstraintIeJe::postInput();
}

void AngleZConstraintIeJe::postPosICIteration()
{
    thezIeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void AngleZConstraintIeJe::preAccIC()
{
    thezIeJe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void AngleZConstraintIeJe::prePosIC()
{
    thezIeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void AngleZConstraintIeJe::preVelIC()
{
    thezIeJe->preVelIC();
    ConstraintIeJe::preVelIC();
}

ConstraintType AngleZConstraintIeJe::type()
{
    return essential;
}

std::string AngleZConstraintIeJe::constraintSpec()
{
    return "AngleZConstraintIeJe";
}

void AngleZConstraintIeJe::calcpGpEI() { pGpEI = thezIeJe->pvaluepEI(); }
void AngleZConstraintIeJe::calcpGpEJ() { pGpEJ = thezIeJe->pvaluepEJ(); }
void AngleZConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = pGpEI ? thezIeJe->ppvaluepEIpEI() : nullptr;
}
void AngleZConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = pGpEI && pGpEJ ? thezIeJe->ppvaluepEIpEJ() : nullptr;
}
void AngleZConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = pGpEJ ? thezIeJe->ppvaluepEJpEJ() : nullptr;
}

void AngleZConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqEI = eFrmI->has_qX() ? eFrmI->iqE() : SIZE_MAX;
    iqEJ = eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void AngleZConstraintIeJe::addBodyResidual(FColDsptr col)
{
    if (pGpEI) col->atiplusFullVectortimes(iqEI, pGpEI, lam);
    if (pGpEJ) col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void AngleZConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    addBodyResidual(col);
}

void AngleZConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool transpose, bool hessian)
{
    const auto gradient = [&](size_t index, const FRowDsptr& block) {
        mat->atijplusFullRow(iG, index, block);
        if (transpose) mat->atijplusFullColumn(index, iG, block->transpose());
    };
    if (pGpEI) {
        gradient(iqEI, pGpEI);
        if (hessian) mat->atijplusFullMatrixtimes(iqEI, iqEI, ppGpEIpEI, lam);
    }
    if (pGpEJ) {
        gradient(iqEJ, pGpEJ);
        if (hessian) mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
    }
    if (hessian && ppGpEIpEJ) {
        const auto mixed = ppGpEIpEJ->times(lam);
        // Add both role contributions even when I and J share a body.
        mat->atijplusFullMatrix(iqEI, iqEJ, mixed);
        mat->atijplusTransposeFullMatrix(iqEJ, iqEI, mixed);
    }
}

void AngleZConstraintIeJe::fillPosICJacob(SpMatDsptr mat) { assembleJacobian(mat, true, true); }
void AngleZConstraintIeJe::fillPosKineJacob(SpMatDsptr mat) { assembleJacobian(mat, false, false); }
void AngleZConstraintIeJe::fillVelICJacob(SpMatDsptr mat) { assembleJacobian(mat, true, false); }

void AngleZConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    addBodyResidual(col);
    double sum = 0;
    if (pGpEI) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmI);
        const auto rate = frame->qEdot();
        sum += pGpEI->timesFullColumn(frame->qEddot());
        sum += rate->transposeTimesFullColumn(ppGpEIpEI->timesFullColumn(rate));
    }
    if (pGpEJ) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmJ);
        const auto rate = frame->qEdot();
        sum += pGpEJ->timesFullColumn(frame->qEddot());
        sum += rate->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(rate));
    }
    if (ppGpEIpEJ)
        sum += 2 * std::static_pointer_cast<EndFrameq>(eFrmI)->qEdot()->transposeTimesFullColumn(
            ppGpEIpEJ->timesFullColumn(std::static_pointer_cast<EndFrameq>(eFrmJ)->qEdot()));
    col->atiplusNumber(iG, sum);
}

void AngleZConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    if (pGpEI)
        col->equalSelfPlus(eFrmI->aBOp()->timesFullColumn(pGpEI->transpose()->times(lam))->times(0.5));
    else if (pGpEJ)
        col->equalSelfMinus(eFrmJ->aBOp()->timesFullColumn(pGpEJ->transpose()->times(lam))->times(0.5));
}

void AngleZConstraintIeJe::postDynPredictor()
{
    thezIeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}
void AngleZConstraintIeJe::postDynCorrectorIteration()
{
    thezIeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}
void AngleZConstraintIeJe::preDynOutput()
{
    thezIeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}
void AngleZConstraintIeJe::postDynOutput()
{
    thezIeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}
void AngleZConstraintIeJe::postStaticIteration()
{
    thezIeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}
