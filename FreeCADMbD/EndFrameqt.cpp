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
    if (!rmemBlks)
    {
        rmem->zeroSelf();
        prmempt->zeroSelf();
        pprmemptpt->zeroSelf();
    }
    if (!the1x2y3zBlks)
    {
        aAme->identity();
        pAmept->zeroSelf();
        ppAmeptpt->zeroSelf();
    }
}

void EndFrameqt::initializeGlobally()
{
    EndFrameq::initializeGlobally();
    if (rmemBlks)
    {
        initprmemptBlks();
        initpprmemptptBlks();
    }
    if (the1x2y3zBlks)
    {
        initpthe1x2y3zptBlks();
        initppthe1x2y3zptptBlks();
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

void EndFrameqt::initpthe1x2y3zptBlks()
{
    auto mbdTime = root()->time;
    auto eulerAngles = rotationAngles();
    pthe1x2y3zptBlks = eulerAngles->differentiateWRT(mbdTime);
}

void EndFrameqt::initppthe1x2y3zptptBlks()
{
    auto mbdTime = root()->time;
    auto eulerAnglesDot = std::static_pointer_cast<EulerAnglesDot<Symsptr>>(pthe1x2y3zptBlks);
    ppthe1x2y3zptptBlks = eulerAnglesDot->differentiateWRT(mbdTime);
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
    evalrmem();
    if (the1x2y3zBlks) evalAme();
    if (prmemptBlks) evalprmempt();
    if (pprmemptptBlks) evalpprmemptpt();
    if (pthe1x2y3zptBlks) evalpAmept();
    if (ppthe1x2y3zptptBlks) evalppAmeptpt();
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
    if (!the1x2y3zBlks) return;
    auto eulerAngles = rotationAngles();
    eulerAngles->calc();
    aAme = eulerAngles->aA;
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
    if (!pthe1x2y3zptBlks) return;
    auto eulerAnglesDot = std::static_pointer_cast<EulerAnglesDot<Symsptr>>(pthe1x2y3zptBlks);
    eulerAnglesDot->calc();
    pAmept = eulerAnglesDot->aAdot;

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
    if (!ppthe1x2y3zptptBlks) return;
    auto eulerAnglesDDot = std::static_pointer_cast<EulerAnglesDDot<Symsptr>>(ppthe1x2y3zptptBlks);
    eulerAnglesDDot->calc();
    ppAmeptpt = eulerAnglesDDot->aAddot;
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

std::shared_ptr<EulerAngles<Symsptr>> EndFrameqt::rotationAngles()
{
    // Legacy columns mean X-Y-Z; a supplied EulerAngles retains its axis order.
    auto angles = std::dynamic_pointer_cast<EulerAngles<Symsptr>>(the1x2y3zBlks);
    if (!angles) {
        angles = EulerAngles<Symsptr>::With(the1x2y3zBlks);
        the1x2y3zBlks = angles;
    }
    return angles;
}
