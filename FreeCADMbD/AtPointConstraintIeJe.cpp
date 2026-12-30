/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "AtPointConstraintIeJe.h"
#include "ConstraintRate.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "EndFrames.h"
#include "EndFrameqs.h"
#include "DispIeqsJeqsO.h"
#include "DispIesJeqsO.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<AtPointConstraintIeJe> AtPointConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisO)
{
    auto inst = std::make_shared<AtPointConstraintIeJe>(frmi, frmj, axisO);
    inst->initialize();
    return inst;
}

void AtPointConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || axis > 2)
        throw SimulationStoppingError("At-point constraint requires two end frames and axis 0, 1, or 2.");
    if (hasContactParameters()) {
        const auto supported = [](const EndFrmsptr& frame) {
            return frame->has_s() && (frame->has_qX()
                ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                : bool(std::dynamic_pointer_cast<EndFrames>(frame)));
        };
        if (!supported(eFrmI) || !supported(eFrmJ) ||
            (!eFrmI->has_qX() && !eFrmJ->has_qX()))
            throw SimulationStoppingError("Unsupported parameterized at-point frame type.");
    }
    // The displacement factory validates the supported ordinary/prescribed pairs
    // and the contact supports and System. It retains endpoint specialization.
    ConstraintIeJe::initialize();
    if (hasContactParameters()) parameters_.frames(eFrmI,eFrmJ);
}

void AtPointConstraintIeJe::initializeGlobally()
{
    ConstraintIeJe::initializeGlobally();
    if (hasContactParameters()) {
        simUpdateAll();
        return;
    }
    // Ordinary world initialization supplies constant derivatives; values and
    // variable gradients become current during the subsequent update phase.
    if (eFrmI->has_qX()) {
        calcpGpXI();
        calcppGpEIpEI();
    }
    if (eFrmJ->has_qX()) {
        calcpGpXJ();
        calcppGpEJpEJ();
    }
}

void AtPointConstraintIeJe::simUpdateAll()
{
    if (hasContactParameters() && !updateContactParameters()) {
        // Retired contacts retain values without querying numbered derivatives.
        ConstraintIeJe::simUpdateAll();
        return;
    }
    ConstraintIeJe::simUpdateAll();
    if (eFrmI->has_qX()) {
        calcpGpXI();
        calcpGpEI();
        calcppGpEIpEI();
    }
    if (eFrmJ->has_qX()) {
        calcpGpXJ();
        calcpGpEJ();
        calcppGpEJpEJ();
    }
}

void AtPointConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI = eFrmI->has_qX() ? eFrmI->iqX() : SIZE_MAX;
    iqEI = eFrmI->has_qX() ? eFrmI->iqE() : SIZE_MAX;
    iqXJ = eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ = eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
    if (hasContactParameters()) simUpdateAll();
}

void AtPointConstraintIeJe::calcG()
{
    aG = rIeJeO->at(axis) - aConstant;
}

ConstraintType AtPointConstraintIeJe::type()
{
    return hasContactParameters() || hasPrescribedTime() ? essential : displacement;
}

std::string AtPointConstraintIeJe::constraintSpec()
{
    if (hasContactParameters()) {
        if (!eFrmI->has_qX()) return "AtPointConstraintIesJeqs";
        return eFrmJ->has_qX() ? "AtPointConstraintIeqsJeqs" : "AtPointConstraintIeqsJes";
    }
    return "AtPointConstraintIeJe";
}

void AtPointConstraintIeJe::calcpGpXI()
{
    pGpXI = dispIeJeO->getpVectorpXI()->at(axis);
}

void AtPointConstraintIeJe::calcpGpEI()
{
    pGpEI = dispIeJeO->getpVectorpEI()->at(axis);
}

void AtPointConstraintIeJe::calcpGpXJ()
{
    pGpXJ = dispIeJeO->getpVectorpXJ()->at(axis);
}

void AtPointConstraintIeJe::calcpGpEJ()
{
    pGpEJ = dispIeJeO->getpVectorpEJ()->at(axis);
}

void AtPointConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = dispIeJeO->getppCompipEIpEI(axis);
}

void AtPointConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = dispIeJeO->getppCompipEJpEJ(axis);
}

void AtPointConstraintIeJe::addBodyResidual(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        col->atiplusFullVectortimes(iqXI, pGpXI, lam);
        col->atiplusFullVectortimes(iqEI, pGpEI, lam);
    }
    if (eFrmJ->has_qX()) {
        col->atiplusFullVectortimes(iqXJ, pGpXJ, lam);
        col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
    }
}

void AtPointConstraintIeJe::fillPosICError(FColDsptr col)
{
    if (hasContactParameters()) parameters_.addResidual(col,lam);
    ConstraintIeJe::fillPosICError(col);
    addBodyResidual(col);
}

void AtPointConstraintIeJe::assembleJacobian(SpMatDsptr mat,
    bool row, bool transpose, bool hessian)
{
    // Validate contact numbering before writing any body contributions.
    if (hasContactParameters()) parameters_.addJacobian(mat,iG,lam,row,transpose,hessian);
    const auto body = [&](size_t x, size_t e, const FRowDsptr& gx,
                          const FRowDsptr& ge, const FMatDsptr& hee) {
        if (row) {
            mat->atijplusFullRow(iG,x,gx);
            mat->atijplusFullRow(iG,e,ge);
        }
        if (transpose) {
            mat->atijplusFullColumn(x,iG,gx->transpose());
            mat->atijplusFullColumn(e,iG,ge->transpose());
        }
        if (hessian) mat->atijplusFullMatrixtimes(e,e,hee,lam);
    };
    // World separation is affine in translations and additive in the I/J roles.
    // Only each endpoint's own rotational Hessian can be nonzero. Shared-body
    // roles accumulate into the same equations, without deduplicating endpoints.
    if (eFrmI->has_qX()) body(iqXI,iqEI,pGpXI,pGpEI,ppGpEIpEI);
    if (eFrmJ->has_qX()) body(iqXJ,iqEJ,pGpXJ,pGpEJ,ppGpEJpEJ);
}

void AtPointConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void AtPointConstraintIeJe::fillConstraintRate(ConstraintRate& rate) const
{
    rate.block(iqEI, iqEI, ppGpEIpEI);
    rate.block(iqEJ, iqEJ, ppGpEJpEJ);
    if (!hasPrescribedTime()) return;
    rate.explicitRate = dispIeJeO->getpVectorpt()->at(axis);
    if (iqEI != SIZE_MAX)
        rate.timePartial(iqEI, dispIeJeO->getppVectorpEIpt()->at(axis));
}

void AtPointConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void AtPointConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void AtPointConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void AtPointConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

void AtPointConstraintIeJe::preVelIC()
{
    ConstraintIeJe::preVelIC();
    pGpt = hasPrescribedTime() ? dispIeJeO->getpVectorpt()->at(axis) : 0.0;
}

void AtPointConstraintIeJe::fillVelICError(FColDsptr col)
{
    if (hasPrescribedTime()) col->atiminusNumber(iG,pGpt);
}

void AtPointConstraintIeJe::preAccIC()
{
    ConstraintIeJe::preAccIC();
    if (hasPrescribedTime()) {
        ppGpEIpt = eFrmI->has_qX() ? dispIeJeO->getppVectorpEIpt()->at(axis) : nullptr;
        ppGptpt = dispIeJeO->getppVectorptpt()->at(axis);
    }
}

void AtPointConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    if (hasContactParameters()) parameters_.addAccelerationError(col,iG,lam);
    addBodyResidual(col);
    double sum = 0.0;
    if (eFrmI->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmI);
        const auto ed = frame->qEdot();
        sum += pGpXI->timesFullColumn(frame->qXddot());
        sum += pGpEI->timesFullColumn(frame->qEddot());
        sum += ed->transposeTimesFullColumn(ppGpEIpEI->timesFullColumn(ed));
        if (hasPrescribedTime()) sum += 2.0 * ppGpEIpt->timesFullColumn(ed);
    }
    if (eFrmJ->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmJ);
        const auto ed = frame->qEdot();
        sum += pGpXJ->timesFullColumn(frame->qXddot());
        sum += pGpEJ->timesFullColumn(frame->qEddot());
        sum += ed->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(ed));
    }
    if (hasPrescribedTime()) sum += ppGptpt;
    col->atiplusNumber(iG,sum);
}

void AtPointConstraintIeJe::addToJointForceJ(FColDsptr col)
{
    col->atiplusNumber(axis,lam);
}

void AtPointConstraintIeJe::addToJointTorqueJ(FColDsptr col)
{
    if (eFrmJ->has_qX()) {
        if (!hasContactParameters()) return; // Ordinary point force has no couple.
        auto force = FullColumn<double>::With(3,0);
        addToJointForceJ(force);
        const auto generalized = pGpEJ->transpose()->times(lam);
        const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
        col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
            generalized->minusFullColumn(forceMoment))->times(0.5));
    }
    else {
        auto forceI = FullColumn<double>::With(3,0), torqueI = FullColumn<double>::With(3,0);
        addToJointForceI(forceI);
        addToJointTorqueI(torqueI);
        col->equalSelfPlus(rIeJeO->cross(forceI)->minusFullColumn(torqueI));
    }
}

bool AtPointConstraintIeJe::hasContactParameters() const
{
    return (eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s());
}

bool AtPointConstraintIeJe::hasPrescribedTime() const
{
    return bool(std::dynamic_pointer_cast<EndFrameqt>(eFrmI)) ||
           bool(std::dynamic_pointer_cast<EndFramet>(eFrmI));
}

bool AtPointConstraintIeJe::updateContactParameters()
{
    if (!parameters_.useEquationNumbers()) return false;
    const auto update = [&](const auto& displacement) {
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("At-point constraint requires a matching parameterized displacement.");
        parameters_.update(displacement->component(axis));
    };
    if (eFrmI->has_qX()) update(std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO));
    else update(std::dynamic_pointer_cast<DispIesJeqsO>(dispIeJeO));
    return true;
}
void AtPointConstraintIeJe::addToJointForceI(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        //aFIeO = lam * pGpXI
        col->equalSelfPlusFullVectortimes(pGpXI, lam);
    }
    else if (eFrmJ->has_qX()) {
        //aFIeO = lam * pGpXI
        //frmIe does not have q, we use eFrmJeq
        //aFJeO = lam * pGpXJ
        //aFIeO = -aFJeO
        auto aFJeO = pGpXJ->transpose()->times(lam);
        col->equalSelfMinus(aFJeO);
    }
}

void AtPointConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
        auto aFIeOT = pGpXI->times(lam);
        auto rIpIeIp = eFrmI->rpep();
        auto pAOIppEI = eFrmI->pAOppE();
        auto aBOIp = eFrmI->aBOp();
        auto prOIeOpEITaFIeO = std::make_shared<FullColumn<double>>(4, 0.0);    //prOIeOpEIT * aFIeO
        for (size_t i = 0; i < 4; i++)
        {
            auto prOIeOpEIi = pAOIppEI->at(i)->timesFullColumn(rIpIeIp);
            auto prOIeOpEITaFIeOi = aFIeOT->timesFullColumn(prOIeOpEIi);
            prOIeOpEITaFIeO->atiput(i, prOIeOpEITaFIeOi);
        }
        auto lampGpEI = pGpEI->transpose()->times(lam);  //lam * pGpEI
        auto aTIeO = aBOIp->timesFullColumn(lampGpEI->minusFullColumn(prOIeOpEITaFIeO))->times(0.5);
        col->equalSelfPlus(aTIeO);
    }
    else if (eFrmJ->has_qX()) {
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
}
