#include "SpatialContainerFrame.h"
/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "EndFramet.h"
#include "MotionEvaluation.h"
#include "MarkerFrame.h"
#include "System.h"
#include "Symbolic.h"
#include "SymTime.h"
#include "EulerAngles.h"
#include "EulerAnglesDot.h"
#include "EulerAnglesDDot.h"

using namespace MbD;

void EndFramet::preStatic()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    Item::preStatic();
}

std::shared_ptr<EndFramet> EndFramet::With(const std::string &str)
{
    auto inst = std::make_shared<EndFramet>(str);
    inst->initialize();
    return inst;
}

void EndFramet::initialize()
{
    detail::MotionEvaluation::invalidate();
    EndFrame::initialize();
    rmem = std::make_shared<FullColumn<double>>(3);
    prmempt = std::make_shared<FullColumn<double>>(3);
    pprmemptpt = std::make_shared<FullColumn<double>>(3);
    aAme = FullMatrix<double>::identitysptr(3);
    pAmept = FullMatrix<double>::With(3, 3);
    ppAmeptpt = FullMatrix<double>::With(3, 3);
    prOeOpt = FullColumn<double>::With(3, 0.0);
    pAOept = FullMatrix<double>::With(3, 3);
    pprOeOptpt = std::make_shared<FullColumn<double>>(3);
    ppAOeptpt = FullMatrix<double>::With(3, 3);
}

void EndFramet::initializeLocally()
{
    if (!rmemBlks) clearPrescribedTranslation();
    if (!eulerAnglesBlks) clearPrescribedRotation();
}

void EndFramet::clearPrescribedTranslation()
{
    detail::MotionEvaluation::invalidate();
    prmemptBlks.reset();
    pprmemptptBlks.reset();
    rmem->zeroSelf();
    prmempt->zeroSelf();
    pprmemptpt->zeroSelf();
}

void EndFramet::clearPrescribedRotation()
{
    detail::MotionEvaluation::invalidate();
    eulerAnglesDDotBlks.reset();
    eulerAnglesDotBlks.reset();
    // The previous matrices can still be shared with the old Euler objects.
    aAme = FullMatrix<double>::identitysptr(3);
    pAmept = FullMatrix<double>::With(3, 3);
    ppAmeptpt = FullMatrix<double>::With(3, 3);
}

void EndFramet::initializeGlobally()
{
    detail::MotionEvaluation::invalidate();
    if (!rmemBlks && (prmemptBlks || pprmemptptBlks)) clearPrescribedTranslation();
    if (!eulerAnglesBlks && eulerAnglesDotBlks) clearPrescribedRotation();
    if (rmemBlks)
    {
        initprmemptBlks();
        initpprmemptptBlks();
    }
    if (eulerAnglesBlks)
    {
        initEulerAnglesDotBlks();
        initEulerAnglesDDotBlks();
    }
}

void EndFramet::initprmemptBlks()
{
    auto mbdTime = root()->time;
    prmemptBlks = std::make_shared<FullColumn<Symsptr>>(3);
    for (size_t i = 0; i < 3; i++)
    {
        auto disp = rmemBlks->at(i);
        auto var = disp->differentiateWRT(std::static_pointer_cast<Symbolic>(mbdTime));
        auto vel = var->simplified(var);
        prmemptBlks->at(i) = vel;
    }
}

void EndFramet::initpprmemptptBlks()
{
    auto mbdTime = root()->time;
    pprmemptptBlks = std::make_shared<FullColumn<Symsptr>>(3);
    for (size_t i = 0; i < 3; i++)
    {
        auto vel = prmemptBlks->at(i);
        auto var = vel->differentiateWRT(std::static_pointer_cast<Symbolic>(mbdTime));
        auto acc = var->simplified(var);
        pprmemptptBlks->at(i) = acc;
    }
}

void EndFramet::initEulerAnglesDotBlks()
{
    eulerAnglesDotBlks = eulerAnglesBlks->differentiateWRT(root()->time);
}

void EndFramet::initEulerAnglesDDotBlks()
{
    eulerAnglesDDotBlks = eulerAnglesDotBlks->differentiateWRT(root()->time);
}

void EndFramet::postInput()
{
    evalrmem();
    evalAme();
    Item::postInput();
}

void EndFramet::prePosIC()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrame::prePosIC();
}

void EndFramet::evalrmem() const
{
    if (rmemBlks)
    {
        for (size_t i = 0; i < 3; i++)
        {
            auto expression = rmemBlks->at(i);
            double value = expression->getValue();
            rmem->at(i) = value;
        }
    }
}

void EndFramet::evalAme()
{
    if (!eulerAnglesBlks) return;
    eulerAnglesBlks->calc();
    aAme = eulerAnglesBlks->aA;
}

void EndFramet::preVelIC()
{
    time = root()->mbdTimeValue();
    simUpdateAll();
}

FColDsptr EndFramet::pAjOept(size_t j) const
{
    return pAOept->column(j);
}

FColDsptr EndFramet::ppAjOeptpt(size_t j) const
{
    return ppAOeptpt->column(j);
}

double EndFramet::priOeOpt(size_t i) const
{
    return prOeOpt->at(i);
}

double EndFramet::ppriOeOptpt(size_t i) const
{
    return pprOeOptpt->at(i);
}

void EndFramet::evalprmempt() const
{
    if (rmemBlks)
    {
        for (size_t i = 0; i < 3; i++)
        {
            auto derivative = prmemptBlks->at(i);
            auto value = derivative->getValue();
            prmempt->at(i) = value;
        }
    }
}

void EndFramet::evalpAmept()
{
    if (!eulerAnglesDotBlks) return;
    if (!detail::MotionEvaluation::tryRotationRate(*this)) eulerAnglesDotBlks->calc();
    pAmept = eulerAnglesDotBlks->aAdot;
}

void EndFramet::evalpprmemptpt() const
{
    if (rmemBlks)
    {
        for (size_t i = 0; i < 3; i++)
        {
            auto secondDerivative = pprmemptptBlks->at(i);
            auto value = secondDerivative->getValue();
            pprmemptpt->atiput(i, value);
        }
    }
}

void EndFramet::evalppAmeptpt()
{
    if (!eulerAnglesDDotBlks) return;
    if (!detail::MotionEvaluation::tryRotationAcceleration(*this)) eulerAnglesDDotBlks->calc();
    ppAmeptpt = eulerAnglesDDotBlks->aAddot;
}

// FColDsptr EndFramet::rpep()
//{
//     return FColDsptr();
// }

void EndFramet::preAccIC()
{
    time = root()->mbdTimeValue();
    simUpdateAll();
}

void EndFramet::postDynPredictor()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrame::postDynPredictor();
}

void EndFramet::preDynOutput()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrame::preDynOutput();
}

void EndFramet::postDynOutput()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrame::postDynOutput();
}

void EndFramet::simUpdateAll()
{
    // rOeO = rOmO + aAOm*rmem(t)
    // aAOe = aAOm*aAme(t);
    detail::MotionEvaluation::update(*this);
    EndFrame::simUpdateAll();
    // Explicit time derivatives hold the support's body coordinates fixed.
    const auto aAOm = markerFrame->aAOm;
    prOeOpt = aAOm->timesFullColumn(prmempt);
    pprOeOptpt = aAOm->timesFullColumn(pprmemptpt);
    pAOept = aAOm->timesFullMatrix(pAmept);
    ppAOeptpt = aAOm->timesFullMatrix(ppAmeptpt);
}

FColDsptr EndFramet::getprOeOpt() const
{
    return prOeOpt;
}

FColDsptr EndFramet::getpprOeOptpt() const
{
    return pprOeOptpt;
}

FMatDsptr EndFramet::getpAOept() const
{
    return pAOept;
}

FMatDsptr EndFramet::getppAOeptpt() const
{
    return ppAOeptpt;
}

FColDsptr EndFramet::vOeO() const
{
    return EndFrame::vOeO()->plusFullColumn(markerFrame->aAOm->timesFullColumn(prmempt));
}
FColDsptr EndFramet::aOeO() const
{
    auto result = EndFrame::aOeO()->plusFullColumn(markerFrame->aAOm->timesFullColumn(pprmemptpt));
    if (has_qX()) result->equalSelfPlus(getPartFrame()->aAdotOp()->timesFullColumn(markerFrame->aApm->timesFullColumn(prmempt))->times(2));
    return result;
}
