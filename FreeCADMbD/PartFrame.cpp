/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <algorithm>

#include "PartFrame.h"
#include "Part.h"
#include "EulerConstraint.h"
#include "MarkerFrame.h"
#include "MarkerFrameq.h"
#include "EulerParameters.h"
#include "EulerParametersDot.h"
#include "EulerParametersDDot.h"
#include "RedundantConstraint.h"
#include "System.h"

using namespace MbD;

void PartFrame::postStaticIteration()
{
    SpatialContainerFrame::postStaticIteration();
    aGeu->postStaticIteration();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postStaticIteration(); });
}

void PartFrame::preStatic()
{
    qXdotState->zeroSelf();
    qEdotState->zeroSelf();
    SpatialContainerFrame::preStatic();
    aGeu->preStatic();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->preStatic(); });
}

PartFrame::PartFrame(const std::string &str) : SpatialContainerFrame(str)
{
    // The base constructor preserves the supplied name.
}

std::shared_ptr<PartFrame> PartFrame::With()
{
    auto inst = std::make_shared<PartFrame>();
    inst->initialize();
    return inst;
}

std::shared_ptr<PartFrame> PartFrame::With(const std::string &str)
{
    auto inst = std::make_shared<PartFrame>(str);
    inst->initialize();
    return inst;
}

void PartFrame::initialize()
{
    SpatialContainerFrame::initialize();
    qEdotState->qE = qEState;
    aGeu = EulerConstraint::With();
    aGeu->owner = this;
    aGabs = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
}

bool PartFrame::has_qX() const
{
    return true;
}

MkrFrmsptr PartFrame::createMarkerFrame(const std::string &str)
{
    return MarkerFrameq::With(str);
}

System *PartFrame::root()
{
    return part->root();
}

void PartFrame::initializeLocally()
{
    SpatialContainerFrame::initializeLocally();
    aGeu->initializeLocally();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->initializeLocally(); });
}

void PartFrame::initializeGlobally()
{
    SpatialContainerFrame::initializeGlobally();
    aGeu->initializeGlobally();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->initializeGlobally(); });
}

void PartFrame::setqX(FColDsptr x) const
{
    qXState->copyElementsFrom(x);
}

FColDsptr PartFrame::getqX() const
{
    return qXState;
}

void PartFrame::setqE(FColDsptr x) const
{
    qEState->copyElementsFrom(x);
}

void PartFrame::setaAap(FMatDsptr mat)
{
    qEState = mat->asEulerParameters();
    qEdotState->qE = qEState;
}

FColDsptr PartFrame::getqE() const
{
    return qEState;
}

void PartFrame::setqXdot(FColDsptr x)
{
    qXdotState = x;
}

FColDsptr PartFrame::getqXdot() const
{
    return qXdotState;
}

void PartFrame::setomeOpO(FColDsptr omeOpO)
{
    qEdotState = EulerParametersDot<double>::FromqEOpAndOmegaOpO(qEState, omeOpO);
}

FColDsptr PartFrame::getomeOpO() const
{
    return qEdotState->omeOpO();
}

void PartFrame::setqXddot(FColDsptr x)
{
    qXddotState = x;
}

FColDsptr PartFrame::getqXddot() const
{
    return qXddotState;
}

void PartFrame::setqEddot(FColDsptr x)
{
    qEddotState = x;
}

FColDsptr PartFrame::getqEddot() const
{
    return qEddotState;
}

FColDsptr PartFrame::omeOpO()
{
    return qEdotState->omeOpO();
}

void PartFrame::setPart(Part *x)
{
    part = x;
}

Part *PartFrame::getPart() const
{
    return part;
}

void PartFrame::aGabsDo(const std::function<void(std::shared_ptr<Constraint>)> &f) const
{
    for (const auto aGab : *aGabs)
        f(aGab);
}

void PartFrame::removeRedundantConstraints(std::shared_ptr<std::vector<size_t>> redundantEqnNos)
{
    if (std::find(redundantEqnNos->begin(), redundantEqnNos->end(), aGeu->iG) != redundantEqnNos->end())
    {
        auto redunCon = RedundantConstraint::With();
        redunCon->constraint = aGeu;
        aGeu = redunCon;
    }
    for (size_t i = 0; i < aGabs->size(); i++)
    {
        auto constraint = aGabs->at(i);
        if (std::find(redundantEqnNos->begin(), redundantEqnNos->end(), constraint->iG) != redundantEqnNos->end())
        {
            auto redunCon = RedundantConstraint::With();
            redunCon->constraint = constraint;
            aGabs->at(i) = redunCon;
        }
    }
}

void PartFrame::reactivateRedundantConstraints()
{
    if (aGeu->isRedundant())
        aGeu = std::dynamic_pointer_cast<RedundantConstraint>(aGeu)->constraint;
    for (size_t i = 0; i < aGabs->size(); i++)
    {
        auto con = aGabs->at(i);
        if (con->isRedundant())
        {
            aGabs->at(i) = std::static_pointer_cast<RedundantConstraint>(con)->constraint;
        }
    }
}

void PartFrame::constraintsReport()
{
    auto redunCons = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    aGabsDo([&](std::shared_ptr<Constraint> con)
            {
        if (con->isRedundant()) {
            redunCons->push_back(con);
        } });
    if (aGeu->isRedundant())
        redunCons->push_back(aGeu);
    if (redunCons->size() > 0)
    {
        std::string str = "MbD: " + part->classname() + std::string(" ") + part->name + " has the following constraint(s) removed: ";
        logString(str);
        for (const auto con : *redunCons)
        {
            str = "MbD: " + std::string("    ") + std::string(typeid(*con).name());
            logString(str);
        }
    }
}

void PartFrame::prePosIC()
{
    iqXState = SIZE_MAX;
    iqEState = SIZE_MAX;
    SpatialContainerFrame::prePosIC();
    aGeu->prePosIC();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->prePosIC(); });
}

void PartFrame::prePosKine()
{
    iqXState = SIZE_MAX;
    iqEState = SIZE_MAX;
    SpatialContainerFrame::prePosKine();
    aGeu->prePosKine();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->prePosKine(); });
}

FColDsptr PartFrame::rOpO() const
{
    return qXState;
}

FMatDsptr PartFrame::aAOp()
{
    return qEState->aA;
}

FMatDsptr PartFrame::aC()
{
    return qEState->aC;
}

FMatDsptr PartFrame::aCdot()
{
    return qEdotState->aCdot;
}

FColDsptr PartFrame::alpOpO()
{
    auto aB = qEState->aB;
    auto aBdot = qEdotState->aBdot;
    return aBdot->timesFullColumn(qEdotState)->plusFullColumn(aB->timesFullColumn(qEddotState))->times(2.0);
}

FColFMatDsptr PartFrame::pAOppE()
{
    return qEState->pApE;
}

FColFMatDsptr PartFrame::pAdotOppE()
{
    return qEdotState->pAdotpE;
}

FMatDsptr PartFrame::pomeOpOpE()
{
    return qEdotState->pomeOpOpE();
}

FMatDsptr PartFrame::pomeOpOpEdot()
{
    return qEdotState->pomeOpOpEdot();
}

FColDsptr PartFrame::vOpO()
{
    return qXdotState;
}

FMatDsptr PartFrame::aAdotOp()
{
    return qEdotState->aAdot;
}

FColDsptr PartFrame::aOpO()
{
    return qXddotState;
}

FMatDsptr PartFrame::aAddotOp()
{
    auto qEddotOp = EulerParametersDDot<double>::With();
    qEddotOp->equalFullColumn(qEddotState);
    qEddotOp->qEdot = qEdotState;
    qEddotOp->calcAddotBddotCddot();
    return qEddotOp->aAddot;
}

void PartFrame::fillEssenConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> essenConstraints)
{
    aGeu->fillEssenConstraints(essenConstraints);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillEssenConstraints(essenConstraints); });
}

void PartFrame::fillRedundantConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> redunConstraints)
{
    aGeu->fillRedundantConstraints(redunConstraints);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillRedundantConstraints(redunConstraints); });
}

void PartFrame::fillConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allConstraints)
{
    aGeu->fillConstraints(allConstraints);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillConstraints(allConstraints); });
}

void PartFrame::fillqsu(FColDsptr col)
{
    col->atiputFullColumn(iqXState, qXState);
    col->atiputFullColumn(iqEState, qEState);
    SpatialContainerFrame::fillqsu(col);
}

void PartFrame::fillqsuddotlam(FColDsptr col)
{
    col->atiputFullColumn(iqXState, qXddotState);
    col->atiputFullColumn(iqEState, qEddotState);
    SpatialContainerFrame::fillqsuddotlam(col);
    aGeu->fillqsuddotlam(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillqsuddotlam(col); });
}

void PartFrame::fillqsulam(FColDsptr col)
{
    col->atiputFullColumn(iqXState, qXState);
    col->atiputFullColumn(iqEState, qEState);
    SpatialContainerFrame::fillqsulam(col);
    aGeu->fillqsulam(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillqsulam(col); });
}

void PartFrame::fillpqsumu(FColDsptr col)
{
    //"Fill q, s and lam into col."
    col->atiputFullColumn(iqXState, qXState);
    col->atiputFullColumn(iqEState, qEState);
    SpatialContainerFrame::fillpqsumu(col);
    aGeu->fillpqsumu(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillpqsumu(col); });
}

void PartFrame::fillpqsumudot(FColDsptr col)
{
    col->atiputFullColumn(iqXState, qXdotState);
    col->atiputFullColumn(iqEState, qEdotState);
    SpatialContainerFrame::fillpqsumudot(col);
    aGeu->fillpqsumudot(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillpqsumudot(col); });
}

void PartFrame::fillqsudot(FColDsptr col)
{
    col->atiputFullColumn(iqXState, qXdotState);
    col->atiputFullColumn(iqEState, qEdotState);
    SpatialContainerFrame::fillqsudot(col);
}

void PartFrame::useEquationNumbers()
{
    SpatialContainerFrame::useEquationNumbers();
    aGeu->useEquationNumbers();
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->useEquationNumbers(); });
}

void PartFrame::setqsu(FColDsptr col)
{
    qXState->equalFullColumnAt(col, iqXState);
    qEState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setqsu(col);
    aGeu->setqsu(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setqsu(col); });
}

void PartFrame::setqsulam(FColDsptr col)
{
    qXState->equalFullColumnAt(col, iqXState);
    qEState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setqsulam(col);
    aGeu->setqsulam(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setqsulam(col); });
}

void PartFrame::setqsudotlam(FColDsptr col)
{
    qXdotState->equalFullColumnAt(col, iqXState);
    qEdotState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setqsudotlam(col);
    aGeu->setqsudotlam(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setqsudotlam(col); });
}

void PartFrame::setqsudot(FColDsptr col)
{
    qXdotState->equalFullColumnAt(col, iqXState);
    qEdotState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setqsudot(col);
}

void PartFrame::postPosICIteration()
{
    SpatialContainerFrame::postPosICIteration();
    aGeu->postPosICIteration();
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->postPosICIteration(); });
}

void PartFrame::fillPosICError(FColDsptr col)
{
    SpatialContainerFrame::fillPosICError(col);
    aGeu->fillPosICError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillPosICError(col); });
}

void PartFrame::fillPosICJacob(SpMatDsptr mat)
{
    SpatialContainerFrame::fillPosICJacob(mat);
    aGeu->fillPosICJacob(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillPosICJacob(mat); });
}

void PartFrame::postPosIC()
{
    SpatialContainerFrame::postPosIC();
    aGeu->postPosIC();
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->postPosIC(); });
}

void PartFrame::preDyn()
{
    SpatialContainerFrame::preDyn();
    aGeu->preDyn();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->preDyn(); });
}

void PartFrame::storeDynState()
{
    SpatialContainerFrame::storeDynState();
    aGeu->storeDynState();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->storeDynState(); });
}

void PartFrame::fillPosKineError(FColDsptr col)
{
    SpatialContainerFrame::fillPosKineError(col);
    aGeu->fillPosKineError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillPosKineError(col); });
}

void PartFrame::preVelIC()
{
    SpatialContainerFrame::preVelIC();
    aGeu->preVelIC();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->preVelIC(); });
}

void PartFrame::postVelIC()
{
    qEdotState->calcAdotBdotCdot();
    qEdotState->calcpAdotpE();
    SpatialContainerFrame::postVelIC();
    aGeu->postVelIC();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postVelIC(); });
}

void PartFrame::fillVelICError(FColDsptr col)
{
    SpatialContainerFrame::fillVelICError(col);
    aGeu->fillVelICError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillVelICError(col); });
}

void PartFrame::fillVelICJacob(SpMatDsptr mat)
{
    SpatialContainerFrame::fillVelICJacob(mat);
    aGeu->fillVelICJacob(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillVelICJacob(mat); });
}

void PartFrame::preAccIC()
{
    qXddotState = std::make_shared<FullColumn<double>>(3, 0.0);
    qEddotState = std::make_shared<FullColumn<double>>(4, 0.0);
    SpatialContainerFrame::preAccIC();
    aGeu->preAccIC();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->preAccIC(); });
}

void PartFrame::fillAccICIterError(FColDsptr col)
{
    SpatialContainerFrame::fillAccICIterError(col);
    aGeu->fillAccICIterError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillAccICIterError(col); });
}

void PartFrame::fillAccICIterJacob(SpMatDsptr mat)
{
    SpatialContainerFrame::fillAccICIterJacob(mat);
    aGeu->fillAccICIterJacob(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillAccICIterJacob(mat); });
}

void MbD::PartFrame::fillStaticError(FColDsptr col)
{
    SpatialContainerFrame::fillStaticError(col);
    aGeu->fillStaticError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillStaticError(col); });
}

void MbD::PartFrame::fillStaticJacob(SpMatDsptr mat)
{
    SpatialContainerFrame::fillStaticJacob(mat);
    aGeu->fillStaticJacob(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillStaticJacob(mat); });
}

void PartFrame::setqsuddotlam(FColDsptr col)
{
    qXddotState->equalFullColumnAt(col, iqXState);
    qEddotState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setqsuddotlam(col);
    aGeu->setqsuddotlam(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setqsuddotlam(col); });
}

FMatDsptr PartFrame::aBOp() const
{
    return qEState->aB;
}

void PartFrame::fillPosKineJacob(SpMatDsptr mat)
{
    SpatialContainerFrame::fillPosKineJacob(mat);
    aGeu->fillPosKineJacob(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillPosKineJacob(mat); });
}

double PartFrame::suggestSmallerOrAcceptDynStepSize(double hnew)
{
    auto hnew2 = hnew;
    auto speed = qXdotState->length();
    double htran;
    if (speed < 1.0e-15)
    {
        htran = 1.0e99;
    }
    else
    {
        htran = root()->translationLimit() / speed;
    }
    if (hnew2 > htran)
    {
        logString("MbD: Time step limited by translation limit per step.");
        hnew2 = htran;
    }
    auto omegaMagnitude = qEdotState->omeOpO()->length();
    double hrot;
    if (omegaMagnitude < 1.0e-15)
    {
        hrot = 1.0e99;
    }
    else
    {
        hrot = root()->rotationLimit() / omegaMagnitude;
    }
    if (hnew2 > hrot)
    {
        logString("MbD: Time step limited by rotation limit per step.");
        hnew2 = hrot;
    }
    markerFramesDo([&](MkrFrmsptr markerFrame)
                   { hnew2 = markerFrame->suggestSmallerOrAcceptDynStepSize(hnew2); });
    hnew2 = aGeu->suggestSmallerOrAcceptDynStepSize(hnew2);
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { hnew2 = aGab->suggestSmallerOrAcceptDynStepSize(hnew2); });
    return hnew2;
}

void PartFrame::postDynStep()
{
    SpatialContainerFrame::postDynStep();
    aGeu->postDynStep();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postDynStep(); });
}

void PartFrame::setpqsumu(FColDsptr col)
{
    qXState->equalFullColumnAt(col, iqXState);
    qEState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setpqsumu(col);
    aGeu->setpqsumu(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setpqsumu(col); });
}

void PartFrame::setpqsumudot(FColDsptr col)
{
    qXdotState->equalFullColumnAt(col, iqXState);
    qEdotState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setpqsumudot(col);
    aGeu->setpqsumudot(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setpqsumudot(col); });
}

void PartFrame::setpqsumuddot(FColDsptr col)
{
    qXddotState->equalFullColumnAt(col, iqXState);
    qEddotState->equalFullColumnAt(col, iqEState);
    SpatialContainerFrame::setpqsumuddot(col);
    aGeu->setpqsumuddot(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->setpqsumuddot(col); });
}

void PartFrame::postDynPredictor()
{
    SpatialContainerFrame::postDynPredictor();
    aGeu->postDynPredictor();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postDynPredictor(); });
}

void PartFrame::fillDynError(FColDsptr col)
{
    SpatialContainerFrame::fillDynError(col);
    aGeu->fillDynError(col);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillDynError(col); });
}

void PartFrame::fillpFpy(SpMatDsptr mat)
{
    // markerFramesDo([&](MkrFrmsptr markerFrame) {
    //  markerFrame->fillpFpy(mat);
    //  });
    aGeu->fillpFpy(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillpFpy(mat); });
}

void PartFrame::fillpFpydot(SpMatDsptr mat)
{
    // markerFramesDo([&](MkrFrmsptr markerFrame) {
    //  markerFrame->fillpFpydot(mat);
    //  });
    aGeu->fillpFpydot(mat);
    aGabsDo([&](std::shared_ptr<Constraint> con)
            { con->fillpFpydot(mat); });
}

void PartFrame::postDynCorrectorIteration()
{
    SpatialContainerFrame::postDynCorrectorIteration();
    aGeu->postDynCorrectorIteration();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postDynCorrectorIteration(); });
}

void PartFrame::preDynOutput()
{
    SpatialContainerFrame::preDynOutput();
    aGeu->preDynOutput();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->preDynOutput(); });
}

void PartFrame::postDynOutput()
{
    SpatialContainerFrame::postDynOutput();
    aGeu->postDynOutput();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postDynOutput(); });
}

void PartFrame::postInput()
{
    qXddotState = std::make_shared<FullColumn<double>>(3, 0.0);
    qEddotState = std::make_shared<FullColumn<double>>(4, 0.0);
    SpatialContainerFrame::postInput();
    aGeu->postInput();
    aGabsDo([&](std::shared_ptr<Constraint> aGab)
            { aGab->postInput(); });
}

void PartFrame::simUpdateAll()
{
    // rOpO = qXState
    // aAOp = qEState->aA
    qEdotState->qE = qEState;
    qEState->calcABC();
    qEState->calcpApE();
    qEdotState->calcAdotBdotCdot();
    qEdotState->calcpAdotpE();
}
