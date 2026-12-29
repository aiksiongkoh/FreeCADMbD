#include "SpatialContainerFrame.h"
/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <memory>

#include "EndFrameqt.h"
#include "MotionEvaluation.h"
#include "Variable.h"
#include "MarkerFrameq.h"
#include "EndFrameqccq.h"
#include "EndFrameqt.h"
#include "MarkerFrameq.h"
#include "System.h"
#include "Symbolic.h"
#include "SymTime.h"
#include "EulerParameters.h"
#include "EulerAngles.h"
#include "EulerAnglesDot.h"
#include "EulerAnglesDDot.h"

using namespace MbD;

void EndFrameqt::preStatic()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    Item::preStatic();
}

std::shared_ptr<EndFrameqt> EndFrameqt::With()
{
    auto inst = std::make_shared<EndFrameqt>();
    inst->initialize();
    return inst;
}

std::shared_ptr<EndFrameqt> EndFrameqt::With(const std::string &str)
{
    auto inst = std::make_shared<EndFrameqt>(str);
    inst->initialize();
    return inst;
}

void EndFrameqt::initialize()
{
    detail::MotionEvaluation::invalidate();
    EndFrameq::initialize();
    rmem = std::make_shared<FullColumn<double>>(3);
    prmempt = std::make_shared<FullColumn<double>>(3);
    pprmemptpt = std::make_shared<FullColumn<double>>(3);
    aAme = FullMatrix<double>::identitysptr(3);
    pAmept = FullMatrix<double>::With(3, 3);
    ppAmeptpt = FullMatrix<double>::With(3, 3);
    prOeOpt = FullColumn<double>::With(3, 0.0);
    pAOept = FullMatrix<double>::With(3, 3);
    pprOeOpEpt = FullMatrix<double>::With(3, 4);
    pprOeOptpt = std::make_shared<FullColumn<double>>(3);
    ppAOepEpt = std::make_shared<FullColumn<FMatDsptr>>(4);
    ppAOeptpt = FullMatrix<double>::With(3, 3);
}

void EndFrameqt::initializeLocally()
{
    EndFrameq::initializeLocally();
    if (!rmemBlks) clearPrescribedTranslation();
    if (!eulerAnglesBlks) clearPrescribedRotation();
}

void EndFrameqt::clearPrescribedTranslation()
{
    detail::MotionEvaluation::invalidate();
    prmemptBlks.reset();
    pprmemptptBlks.reset();
    rmem->zeroSelf();
    prmempt->zeroSelf();
    pprmemptpt->zeroSelf();
}

void EndFrameqt::clearPrescribedRotation()
{
    detail::MotionEvaluation::invalidate();
    eulerAnglesDDotBlks.reset();
    eulerAnglesDotBlks.reset();
    // The previous matrices can still be shared with the old Euler objects.
    aAme = FullMatrix<double>::identitysptr(3);
    pAmept = FullMatrix<double>::With(3, 3);
    ppAmeptpt = FullMatrix<double>::With(3, 3);
}

void EndFrameqt::initializeGlobally()
{
    detail::MotionEvaluation::invalidate();
    if (!rmemBlks && (prmemptBlks || pprmemptptBlks)) clearPrescribedTranslation();
    if (!eulerAnglesBlks && eulerAnglesDotBlks) clearPrescribedRotation();
    EndFrameq::initializeGlobally();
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

void EndFrameqt::initprmemptBlks()
{
    auto mbdTime = root()->time;
    prmemptBlks = std::make_shared<FullColumn<Symsptr>>(3);
    for (size_t i = 0; i < 3; i++)
    {
        auto disp = rmemBlks->at(i);
        auto var = disp->differentiateWRT(mbdTime);
        auto vel = var->simplified(var);
        prmemptBlks->at(i) = vel;
    }
}

void EndFrameqt::initpprmemptptBlks()
{
    auto mbdTime = root()->time;
    pprmemptptBlks = std::make_shared<FullColumn<Symsptr>>(3);
    for (size_t i = 0; i < 3; i++)
    {
        auto vel = prmemptBlks->at(i);
        auto var = vel->differentiateWRT(mbdTime);
        auto acc = var->simplified(var);
        pprmemptptBlks->at(i) = acc;
    }
}

void EndFrameqt::initEulerAnglesDotBlks()
{
    eulerAnglesDotBlks = eulerAnglesBlks->differentiateWRT(root()->time);
}

void EndFrameqt::initEulerAnglesDDotBlks()
{
    eulerAnglesDDotBlks = eulerAnglesDotBlks->differentiateWRT(root()->time);
}

void EndFrameqt::postInput()
{
    evalrmem();
    evalAme();
    Item::postInput();
}

void EndFrameqt::simUpdateAll()
{
    // rOeO = rOmO + aAOm*rmem(t)
    // aAOe = aAOm*aAme(t);
    detail::MotionEvaluation::update(*this);
    EndFrameq::simUpdateAll();
    const auto aAOm = markerFrame->aAOm;
    prOeOpt = aAOm->timesFullColumn(prmempt);
    pprOeOptpt = aAOm->timesFullColumn(pprmemptpt);
    pAOept = aAOm->timesFullMatrix(pAmept);
    ppAOeptpt = aAOm->timesFullMatrix(ppAmeptpt);
    auto marker = static_cast<MarkerFrameq*>(markerFrame);
    for (size_t i = 0; i < 4; ++i) {
        pprOeOpEpt->atijputFullColumn(0,i,marker->pAOmpE->at(i)->timesFullColumn(prmempt));
        ppAOepEpt->at(i) = marker->pAOmpE->at(i)->timesFullMatrix(pAmept);
    }
    auto rpep = markerFrame->rpmp->plusFullColumn(markerFrame->aApm->timesFullColumn(rmem));
    pprOeOpEpE = EulerParameters<double>::ppApEpEtimesColumn(rpep);
    auto aApe = markerFrame->aApm->timesFullMatrix(aAme);
    ppAOepEpE = EulerParameters<double>::ppApEpEtimesMatrix(aApe);
}

FRowDsptr EndFrameqt::ppriOeOpEpt(size_t i) const
{
    return pprOeOpEpt->at(i);
}

FMatDsptr EndFrameqt::ppAjOepETpt(size_t jj) const
{
    auto answer = FullMatrix<double>::With(4, 3);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto ppAOepEipt = ppAOepEpt->at(i);
        for (size_t j = 0; j < 3; j++)
        {
            auto answerij = ppAOepEipt->at(j)->at(jj);
            answeri->atiput(j, answerij);
        }
    }
    return answer;
}

void EndFrameqt::prePosIC()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrameq::prePosIC();
}

void EndFrameqt::evalrmem() const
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

void EndFrameqt::evalAme()
{
    if (!eulerAnglesBlks) return;
    eulerAnglesBlks->calc();
    aAme = eulerAnglesBlks->aA;
}

void EndFrameqt::preVelIC()
{
    time = root()->mbdTimeValue();
    simUpdateAll();
}

void EndFrameqt::postVelIC()
{
    simUpdateAll();
}

FColDsptr EndFrameqt::pAjOept(size_t j) const
{
    return pAOept->column(j);
}

FMatDsptr EndFrameqt::ppAjOepETpt(size_t jj)
{
    auto answer = FullMatrix<double>::With(4, 3);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto ppAOepEipt = ppAOepEpt->at(i);
        for (size_t j = 0; j < 3; j++)
        {
            auto answerij = ppAOepEipt->at(j)->at(jj);
            answeri->atiput(j, answerij);
        }
    }
    return answer;
}

FColDsptr EndFrameqt::ppAjOeptpt(size_t j) const
{
    return ppAOeptpt->column(j);
}

double EndFrameqt::priOeOpt(size_t i) const
{
    return prOeOpt->at(i);
}

FRowDsptr EndFrameqt::ppriOeOpEpt(size_t i)
{
    return pprOeOpEpt->at(i);
}

double EndFrameqt::ppriOeOptpt(size_t i) const
{
    return pprOeOptpt->at(i);
}

void EndFrameqt::evalprmempt() const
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

void EndFrameqt::evalpAmept()
{
    if (!eulerAnglesDotBlks) return;
    if (!detail::MotionEvaluation::tryRotationRate(*this)) eulerAnglesDotBlks->calc();
    pAmept = eulerAnglesDotBlks->aAdot;
}

void EndFrameqt::evalpprmemptpt() const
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

void EndFrameqt::evalppAmeptpt()
{
    if (!eulerAnglesDDotBlks) return;
    if (!detail::MotionEvaluation::tryRotationAcceleration(*this)) eulerAnglesDDotBlks->calc();
    ppAmeptpt = eulerAnglesDDotBlks->aAddot;
}

FColDsptr EndFrameqt::rmeO()
{
    return markerFrame->aAOm->timesFullColumn(rmem);
}

FColDsptr EndFrameqt::rpep()
{
    auto rpmp = markerFrame->rpmp;
    auto aApm = markerFrame->aApm;
    auto rpep = rpmp->plusFullColumn(aApm->timesFullColumn(rmem));
    return rpep;
}

void EndFrameqt::preAccIC()
{
    time = root()->mbdTimeValue();
    simUpdateAll();
}

bool EndFrameqt::isEndFrameq()
{
    return false;
}

void EndFrameqt::postDynPredictor()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrameq::postDynPredictor();
}

void EndFrameqt::preDynOutput()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrameq::preDynOutput();
}

void EndFrameqt::postDynOutput()
{
    time = root()->mbdTimeValue();
    evalrmem();
    evalAme();
    EndFrameq::postDynOutput();
}

FColDsptr EndFrameqt::getprOeOpt() const
{
    return prOeOpt;
}

FMatDsptr EndFrameqt::getpprOeOpEpt() const
{
    return pprOeOpEpt;
}

FColDsptr EndFrameqt::getpprOeOptpt() const
{
    return pprOeOptpt;
}

FMatDsptr EndFrameqt::getpAOept() const
{
    return pAOept;
}

FColFMatDsptr EndFrameqt::getppAOepEpt() const
{
    return ppAOepEpt;
}

FMatDsptr EndFrameqt::getppAOeptpt() const
{
    return ppAOeptpt;
}

FMatDsptr EndFrameqt::ppAOeTpEpttimesFullColumn(FColDsptr col) const
{
    auto answer = FullMatrix<double>::With(3, 4);
    for (size_t j = 0; j < 4; j++)
    {
        auto ppAOepEjpt = ppAOepEpt->at(j);
        auto answerCol = ppAOepEjpt->transposeTimesFullColumn(col);
        answer->atijputFullColumn(0, j, answerCol);
    }
    return answer;
}

FColDsptr EndFrameqt::vOeO() const
{
    return EndFrameq::vOeO()->plusFullColumn(markerFrame->aAOm->timesFullColumn(prmempt));
}
FColDsptr EndFrameqt::aOeO() const
{
    auto result = EndFrameq::aOeO()->plusFullColumn(markerFrame->aAOm->timesFullColumn(pprmemptpt));
    if (has_qX()) result->equalSelfPlus(getPartFrame()->aAdotOp()->timesFullColumn(markerFrame->aApm->timesFullColumn(prmempt))->times(2));
    return result;
}
