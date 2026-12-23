/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "Part.h"
#include "PartFrame.h"
#include "System.h"
#include "EulerParameters.h"
#include "PosVelAccData.h"
#include "FullColumn.h"
#include "FullMatrix.h"
#include "DiagonalMatrix.h"
#include "SimulationStoppingError.h"

#include <algorithm>
#include <cmath>

using namespace MbD;

void Part::postStaticIteration()
{
    partFrame->postStaticIteration();
    Item::postStaticIteration();
}

std::shared_ptr<Part> Part::With()
{
    auto inst = std::make_shared<Part>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Part> Part::With(const std::string &str)
{
    auto inst = std::make_shared<Part>(str);
    inst->initialize();
    return inst;
}

void Part::initialize()
{
    partFrame = PartFrame::With();
    partFrame->setPart(this);
    pTpE = std::make_shared<FullColumn<double>>(4);
    ppTpEpE = FullMatrix<double>::With(4, 4);
    ppTpEpEdot = FullMatrix<double>::With(4, 4);
}

void Part::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || mX || mE)
        throw SimulationStoppingError("Part '" + name + "' must be converted once before initialization.");
    if (!partFrame || !units)
        throw SimulationStoppingError("Part '" + name + "' requires a frame and valid characteristic units.");
    units->validate();

    const auto convert = [&](double value, double scale, const char* quantity) {
        if (!std::isfinite(value) || value < 0.0 || !std::isfinite(scale) || scale <= 0.0)
            throw SimulationStoppingError("Part '" + name + "' has invalid " + quantity + " or scale.");
        const double result = value / scale;
        if (!std::isfinite(result) || (value != 0.0 && result == 0.0))
            throw SimulationStoppingError("Part '" + name + "' has unrepresentable scaled " + quantity + ".");
        return result;
    };
    const double mass = convert(m, units->mass, "mass");
    if (!aJ || aJ->size() != 3)
        throw SimulationStoppingError("Part '" + name + "' requires three principal moments of inertia.");
    auto inertia = units->aJ == 1.0 ? aJ : DiagonalMatrix<double>::With(3);
    for (size_t i = 0; i < 3; ++i) {
        const double moment = convert(aJ->at(i), units->aJ, "principal inertia");
        if (inertia != aJ) inertia->at(i) = moment;
    }

    // All remaining assignments are nonthrowing once the frame conversion succeeds.
    partFrame->nondimensionalize(*units);
    m = mass;
    aJ = inertia;
    nondimensionalized = true;
}

std::optional<double> Part::massDistributionRadius() const
{
    if (!std::isfinite(m) || m < 0.0)
        throw SimulationStoppingError("Part '" + name + "' requires finite, nonnegative mass.");
    if (m == 0.0) return std::nullopt;
    if (!aJ || aJ->size() != 3)
        throw SimulationStoppingError("Part '" + name + "' requires three principal moments of inertia.");

    double largest = 0.0;
    for (double moment : *aJ) {
        if (!std::isfinite(moment) || moment < 0.0)
            throw SimulationStoppingError("Part '" + name + "' requires finite, nonnegative principal moments of inertia.");
        largest = std::max(largest, moment);
    }
    if (largest == 0.0) return std::nullopt;

    // Normalize the trace before testing the principal-moment triangle inequality.
    const double trace = aJ->at(0) / largest + aJ->at(1) / largest + aJ->at(2) / largest;
    constexpr double triangleTolerance = 1.0e-10;
    if (2.0 > (1.0 + triangleTolerance) * trace)
        throw SimulationStoppingError("Part '" + name + "' violates the principal-moment triangle inequality.");

    // trace(J) = 2 m r^2. Taking roots first avoids forming an unrepresentable r^2.
    const double radius = std::sqrt(largest) * std::sqrt(0.5 * trace) / std::sqrt(m);
    if (!std::isfinite(radius) || radius <= 0.0)
        throw SimulationStoppingError("Part '" + name + "' mass distribution radius is outside the positive finite range.");
    return radius;
}

System *Part::root()
{
    return system;
}

void Part::initializeLocally()
{
    partFrame->initializeLocally();
    if (m > 0)
    {
        mX = DiagonalMatrix<double>::With(3, m);
    }
    else
    {
        mX = DiagonalMatrix<double>::With(3, 0.0);
    }
}

void Part::initializeGlobally()
{
    partFrame->initializeGlobally();
}

void Part::setqX(FColDsptr x) const
{
    partFrame->setqX(x);
}

FColDsptr Part::getqX() const
{
    return partFrame->getqX();
}

void Part::setaAap(FMatDsptr mat)
{
    partFrame->setaAap(mat);
}

void Part::setqE(FColDsptr x)
{
    partFrame->setqE(x);
}

FColDsptr Part::getqE()
{
    return partFrame->getqE();
}

void Part::setqXdot(FColDsptr x)
{
    partFrame->setqXdot(x);
}

FColDsptr Part::getqXdot()
{
    return partFrame->getqXdot();
}

void Part::setomeOpO(FColDsptr x)
{
    partFrame->setomeOpO(x);
}

FColDsptr Part::getomeOpO()
{
    return partFrame->getomeOpO();
}

void Part::setqXddot(FColDsptr x)
{
    partFrame->setqXddot(x);
}

FColDsptr Part::getqXddot()
{
    return partFrame->getqXddot();
}

void Part::setqEddot(FColDsptr x)
{
    partFrame->setqEddot(x);
}

FColDsptr Part::getqEddot()
{
    return partFrame->getqEddot();
}

void Part::qX(FColDsptr x)
{
    partFrame->qXState = x;
}

FColDsptr Part::qX()
{
    return partFrame->qXState;
}

void Part::qE(std::shared_ptr<EulerParameters<double>> x)
{
    partFrame->qEState = x;
    partFrame->qEdotState->qE = x;
}

std::shared_ptr<EulerParameters<double>> Part::qE()
{
    return partFrame->qEState;
}

void Part::qXdot(FColDsptr x)
{
    partFrame->qXdotState = x;
}

FColDsptr Part::qXdot()
{
    return partFrame->qXdotState;
}

void Part::omeOpO(FColDsptr x)
{
    partFrame->setomeOpO(x);
}

FColDsptr Part::omeOpO()
{
    return partFrame->omeOpO();
}

void Part::qXddot(FColDsptr x)
{
    partFrame->qXddotState = x;
}

FColDsptr Part::qXddot()
{
    return partFrame->qXddotState;
}

void Part::qEddot(FColDsptr x)
{
    // ToDo: Should store EulerParametersDDot
    // ToDo: Need alpOpO too
    partFrame->qEddotState = x;
}

FColDsptr Part::qEddot()
{
    return partFrame->qEddotState;
}

FMatDsptr Part::aAOp()
{
    return partFrame->aAOp();
}

FColDsptr Part::alpOpO()
{
    return partFrame->alpOpO();
}

void Part::setSystem(System *sys)
{
    system = sys;
}

void Part::postInput()
{
    partFrame->postInput();
    Item::postInput();
}

void Part::simUpdateAll()
{
    calcmE();
    calcmEdot();
    calcpTpE();
    calcppTpEpE();
    calcppTpEpEdot();
}

void Part::prePosIC()
{
    partFrame->prePosIC();
}

void Part::prePosKine()
{
    partFrame->prePosKine();
}

void MbD::Part::preStatic()
{
    partFrame->preStatic();
    Item::preStatic();
}

size_t Part::iqX() const
{
    return partFrame->iqXState;
}

size_t Part::iqE() const
{
    return partFrame->iqEState;
}

void Part::iqX(size_t eqnNo)
{
    partFrame->iqXState = eqnNo;
}

void Part::iqE(size_t eqnNo)
{
    partFrame->iqEState = eqnNo;
}

void Part::fillEssenConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> essenConstraints)
{
    partFrame->fillEssenConstraints(essenConstraints);
}

void Part::fillRedundantConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> redunConstraints)
{
    partFrame->fillRedundantConstraints(redunConstraints);
}

void Part::fillConstraints(std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allConstraints)
{
    partFrame->fillConstraints(allConstraints);
}

void Part::fillqsu(FColDsptr col)
{
    partFrame->fillqsu(col);
}

void Part::fillqsuWeights(DiagMatDsptr mat)
{
    //"Map wqX and wqE according to inertias. (0 to maximum inertia) map to (minw to maxw)"
    //"When the inertias are zero, they are set to a small number for positive definiteness."
    //"They are not set to zero because inertialess part may be underconstrained."
    //"Avoid having two kinds of singularities to confuse redundant constraint removal."
    //"Redundant constraint removal likes equal weights."
    //"wqE(4) = 0.0d is ok because there is always the euler parameter constraint."

    auto mMax = root()->maximumMass();
    auto aJiMax = root()->maximumMomentOfInertia();
    double minw = 1.0e3;
    double maxw = 1.0e6;
    auto wqX = DiagonalMatrix<double>::With(3);
    auto wqE = DiagonalMatrix<double>::With(4);
    if (mMax == 0)
    {
        mMax = 1.0;
    }
    for (size_t i = 0; i < 3; i++)
    {
        wqX->at(i) = (maxw * m / mMax) + minw;
    }
    if (aJiMax == 0)
    {
        aJiMax = 1.0;
    }
    for (size_t i = 0; i < 3; i++)
    {
        auto aJi = aJ->at(i);
        wqE->at(i) = (maxw * aJi / aJiMax) + minw;
    }
    wqE->at(3) = minw;
    mat->atiputDiagonalMatrix(partFrame->iqXState, wqX);
    mat->atiputDiagonalMatrix(partFrame->iqEState, wqE);
    partFrame->fillqsuWeights(mat);
}

void Part::fillqsuddotlam(FColDsptr col)
{
    partFrame->fillqsuddotlam(col);
}

void Part::fillqsulam(FColDsptr col)
{
    partFrame->fillqsulam(col);
}

void Part::fillpqsumu(FColDsptr col)
{
    col->atiputFullColumn(ipX, pX);
    col->atiputFullColumn(ipE, pE);
    partFrame->fillpqsumu(col);
}

void Part::fillpqsumudot(FColDsptr col)
{
    col->atiputFullColumn(ipX, pXdot);
    col->atiputFullColumn(ipE, pEdot);
    partFrame->fillpqsumudot(col);
}

void Part::fillqsudot(FColDsptr col)
{
    partFrame->fillqsudot(col);
}

void Part::fillqsudotWeights(DiagMatDsptr mat)
{
    //"wqXdot and wqEdot are set to their respective inertias."
    //"When the inertias are zero, they are set to a small number for positive definiteness."
    //"They are not set to zero because inertialess part may be underconstrained."
    //"wqEdot(4) = 0.0d is ok because there is always the euler parameter constraint."

    //| mMax aJiMax maxInertia minw maxw aJi wqXdot wqEdot |
    auto mMax = root()->maximumMass();
    auto aJiMax = root()->maximumMomentOfInertia();
    double maxInertia = std::max(mMax, aJiMax);
    if (maxInertia == 0)
        maxInertia = 1.0;
    double minw = 1.0e-12 * maxInertia;
    double maxw = maxInertia;
    auto wqXdot = DiagonalMatrix<double>::With(3);
    auto wqEdot = DiagonalMatrix<double>::With(4);
    for (size_t i = 0; i < 3; i++)
    {
        wqXdot->at(i) = (maxw * m / maxInertia) + minw;
        auto aJi = aJ->at(i);
        wqEdot->at(i) = (maxw * aJi / maxInertia) + minw;
    }
    wqEdot->at(3) = minw;
    mat->atiputDiagonalMatrix(partFrame->iqXState, wqXdot);
    mat->atiputDiagonalMatrix(partFrame->iqEState, wqEdot);
    partFrame->fillqsudotWeights(mat);
}

void Part::useEquationNumbers()
{
    partFrame->useEquationNumbers();
}

void Part::setqsu(FColDsptr col)
{
    partFrame->setqsu(col);
}

void Part::setqsulam(FColDsptr col)
{
    partFrame->setqsulam(col);
}

void Part::setqsudot(FColDsptr col)
{
    partFrame->setqsudot(col);
}

void Part::setqsudotlam(FColDsptr col)
{
    partFrame->setqsudotlam(col);
}

void Part::postPosICIteration()
{
    partFrame->postPosICIteration();
}

void Part::fillPosICError(FColDsptr col)
{
    partFrame->fillPosICError(col);
}

void Part::fillPosICJacob(SpMatDsptr mat)
{
    partFrame->fillPosICJacob(mat);
}

void Part::removeRedundantConstraints(std::shared_ptr<std::vector<size_t>> redundantEqnNos)
{
    partFrame->removeRedundantConstraints(redundantEqnNos);
}

void Part::reactivateRedundantConstraints()
{
    partFrame->reactivateRedundantConstraints();
}

void Part::constraintsReport()
{
    partFrame->constraintsReport();
}

void Part::postPosIC()
{
    partFrame->postPosIC();
    calcmE();
}

void Part::preDyn()
{
    partFrame->preDyn();
}

void Part::storeDynState()
{
    partFrame->storeDynState();
}

void Part::fillPosKineError(FColDsptr col)
{
    partFrame->fillPosKineError(col);
}

void Part::fillPosKineJacob(SpMatDsptr mat)
{
    partFrame->fillPosKineJacob(mat);
}

void Part::preVelIC()
{
    partFrame->preVelIC();
}

void Part::postVelIC()
{
    partFrame->postVelIC();
    calcp();
    calcmEdot();
    calcpTpE();
    calcppTpEpE();
    calcppTpEpEdot();
}

void Part::fillVelICError(FColDsptr col)
{
    partFrame->fillVelICError(col);
}

void Part::fillVelICJacob(SpMatDsptr mat)
{
    partFrame->fillVelICJacob(mat);
}

void MbD::Part::fillStaticError(FColDsptr col)
{
    partFrame->fillStaticError(col);
}

void MbD::Part::fillStaticJacob(SpMatDsptr mat)
{
    partFrame->fillStaticJacob(mat);
}

void Part::preAccIC()
{
    partFrame->preAccIC();
    Item::preAccIC();
}

void Part::calcp()
{
    pX = mX->timesFullColumn(partFrame->qXdotState);
    pE = mE->timesFullColumn(partFrame->qEdotState);
}

void Part::calcpdot()
{
    pXdot = mX->timesFullColumn(partFrame->qXddotState);
    pEdot = mEdot->timesFullColumn(partFrame->qEdotState)->plusFullColumn(mE->timesFullColumn(partFrame->qEddotState));
}

void Part::calcmEdot()
{
    auto aC = partFrame->aC();
    auto aCdot = partFrame->aCdot();
    auto a4J = aJ->times(4.0);
    auto term1 = aC->transposeTimesFullMatrix(a4J->timesFullMatrix(aCdot));
    auto term2 = term1->transpose();
    mEdot = term1->plusFullMatrix(term2);
}

void Part::calcpTpE()
{
    //"pTpE is a column vector."
    auto qEdot = partFrame->qEdotState;
    auto aC = partFrame->aC();
    auto pCpEtimesqEdot = EulerParameters<double>::pCpEtimesColumn(qEdot);
    pTpE = (pCpEtimesqEdot->transposeTimesFullColumn(aJ->timesFullColumn(aC->timesFullColumn(qEdot))))->times(4.0);
}

void Part::calcppTpEpE()
{
    auto qEdot = partFrame->qEdotState;
    auto pCpEtimesqEdot = EulerParameters<double>::pCpEtimesColumn(qEdot);
    auto a4J = aJ->times(4.0);
    ppTpEpE = pCpEtimesqEdot->transposeTimesFullMatrix(a4J->timesFullMatrix(pCpEtimesqEdot));
}

void Part::calcppTpEpEdot()
{
    //| qEdot aC a4J term1 pCpEtimesqEdot term2 |
    auto qEdot = partFrame->qEdotState;
    auto aC = partFrame->aC();
    auto a4J = aJ->times(4.0);
    auto term1 = EulerParameters<double>::pCTpEtimesColumn(a4J->timesFullColumn(aC->timesFullColumn(qEdot)));
    auto pCpEtimesqEdot = EulerParameters<double>::pCpEtimesColumn(qEdot);
    auto term2 = aC->transposeTimesFullMatrix(a4J->timesFullMatrix(pCpEtimesqEdot));
    ppTpEpEdot = term1->plusFullMatrix(term2)->transpose();
}

void Part::calcmE()
{
    auto aC = partFrame->aC();
    mE = aC->transposeTimesFullMatrix(aJ->timesFullMatrix(aC))->times(4.0);
}

void Part::fillAccICIterError(FColDsptr col)
{
    // ToDo: Check for Units effect.
    auto iqX = partFrame->iqXState;
    auto iqE = partFrame->iqEState;
    col->atiminusFullColumn(iqX, mX->timesFullColumn(partFrame->qXddotState));
    col->atiminusFullColumn(iqE, mEdot->timesFullColumn(partFrame->qEdotState));
    col->atiminusFullColumn(iqE, mE->timesFullColumn(partFrame->qEddotState));
    col->atiplusFullColumn(iqE, pTpE);
    partFrame->fillAccICIterError(col);
}

void Part::fillAccICIterJacob(SpMatDsptr mat)
{
    // ToDo: Check for Units effect.
    auto iqX = partFrame->iqXState;
    auto iqE = partFrame->iqEState;
    mat->atijminusDiagonalMatrix(iqX, iqX, mX);
    mat->atijminusFullMatrix(iqE, iqE, mE);
    partFrame->fillAccICIterJacob(mat);
}

std::shared_ptr<EulerParametersDot<double>> Part::qEdot()
{
    return partFrame->qEdotState;
}

void Part::setqsuddotlam(FColDsptr col)
{
    partFrame->setqsuddotlam(col);
}

std::shared_ptr<StateData> Part::stateData()
{
    //"
    // P : = part frame.
    // p : = principal frame at cm.
    // rOcmO : = rOPO + aAOP * rPcmP.
    // aAOp : = aAOP * aAPp.
    // vOcmO : = vOPO + aAdotOP * rPcmP
    //: = vOPO + (omeOPO cross : aAOP * rPcmP).
    // omeOpO : = omeOPO.
    // aOcmO : = aOPO + aAddotOP * rPcmP
    //: = aOPO + (alpOPO cross : aAOP * rPcmP) + (omeOPO cross : (omeOPO cross : aAOP * rPcmP)).
    // alpOpO : = alpOPO.

    // Therefore
    // aAOP : = aAOp * aAPpT
    // rOPO : = rOcmO - aAOP * rPcmP.
    // omeOPO : = omeOpO.
    // vOPO : = vOcmO - (omeOPO cross : aAOP * rPcmP).
    // alpOPO : = alpOpO.
    // aOPO : = aOcmO - (alpOPO cross : aAOP * rPcmP) - (omeOPO cross : (omeOPO cross :
    // aAOP * rPcmP)).
    //"

    auto rOpO = qX();
    auto aAOp = this->aAOp();
    auto vOpO = qXdot();
    auto omeOpO = this->omeOpO();
    auto aOpO = qXddot();
    auto alpOpO = this->alpOpO();
    auto answer = std::make_shared<PosVelAccData>();
    answer->rFfF = rOpO;
    answer->aAFf = aAOp;
    answer->vFfF = vOpO;
    answer->omeFfF = omeOpO;
    answer->aFfF = aOpO;
    answer->alpFfF = alpOpO;
    return answer;
}

double Part::suggestSmallerOrAcceptDynStepSize(double hnew)
{
    auto hnew2 = hnew;
    hnew2 = partFrame->suggestSmallerOrAcceptDynStepSize(hnew2);
    return hnew2;
}

void Part::postDynStep()
{
    partFrame->postDynStep();
}

void Part::postAccIC()
{
    calcpdot();
}

void Part::setpqsumu(FColDsptr col)
{
    pX->equalFullColumnAt(col, ipX);
    pE->equalFullColumnAt(col, ipE);
    partFrame->setpqsumu(col);
}

void Part::setpqsumudot(FColDsptr col)
{
    pXdot->equalFullColumnAt(col, ipX);
    pEdot->equalFullColumnAt(col, ipE);
    partFrame->setpqsumudot(col);
}

void Part::setpqsumuddot(FColDsptr col)
{
    partFrame->setpqsumuddot(col);
}

void Part::postDynPredictor()
{
    partFrame->postDynPredictor();
    Item::postDynPredictor();
}

void Part::fillDynError(FColDsptr col)
{
    partFrame->fillDynError(col);
    // ToDo: Check for Units effect.
    col->atiplusFullColumn(ipX, pX->minusFullColumn(mX->timesFullColumn(partFrame->qXdotState)));
    col->atiplusFullColumn(ipE, pE->minusFullColumn(mE->timesFullColumn(partFrame->qEdotState)));
    col->atiminusFullColumn(partFrame->iqXState, pXdot);
    col->atiminusFullColumn(partFrame->iqEState, pEdot->minusFullColumn(pTpE));
}

void Part::fillpFpy(SpMatDsptr mat)
{
    mat->atijplusDiagonalMatrix(ipX, ipX, DiagonalMatrix<double>::Identity3by3);
    mat->atijplusDiagonalMatrix(ipE, ipE, DiagonalMatrix<double>::Identity4by4);
    auto iqE = partFrame->iqEState;
    // ToDo: Check for Units effect.
    mat->atijminusTransposeFullMatrix(ipE, iqE, ppTpEpEdot);
    mat->atijplusFullMatrix(iqE, iqE, ppTpEpE);
    partFrame->fillpFpy(mat);
}

void Part::fillpFpydot(SpMatDsptr mat)
{
    auto iqX = partFrame->iqXState;
    auto iqE = partFrame->iqEState;
    // ToDo: Check for Units effect.
    mat->atijminusDiagonalMatrix(ipX, iqX, mX);
    mat->atijminusFullMatrix(ipE, iqE, mE);
    mat->atijminusDiagonalMatrix(iqX, ipX, DiagonalMatrix<double>::Identity3by3);
    mat->atijminusDiagonalMatrix(iqE, ipE, DiagonalMatrix<double>::Identity4by4);
    mat->atijplusFullMatrix(iqE, iqE, ppTpEpEdot);
    partFrame->fillpFpydot(mat);
}

void Part::postDynCorrectorIteration()
{
    partFrame->postDynCorrectorIteration();
    Item::postDynCorrectorIteration();
}

void Part::preDynOutput()
{
    partFrame->preDynOutput();
    Item::preDynOutput();
}

void Part::postDynOutput()
{
    partFrame->postDynOutput();
    Item::postDynOutput();
}
