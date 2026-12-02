/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include <numbers>

#include <iostream>
#include "AngleZIeJe.h"
#include "Numeric.h"
#include "EndFrameqt.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void AngleZIeJe::postStaticIteration()
{
    aA00IeJe->postStaticIteration();
    aA10IeJe->postStaticIteration();
    KinematicScalarIeJe::postStaticIteration();
}

void AngleZIeJe::preStatic()
{
    aA00IeJe->preStatic();
    aA10IeJe->preStatic();
    KinematicScalarIeJe::preStatic();
}

std::shared_ptr<AngleZIeJe> AngleZIeJe::With()
{
    auto inst = std::make_shared<AngleZIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<AngleZIeJe> AngleZIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throwUnsupportedFrameCombination("AngleZIeJe::With");
    auto inst = std::make_shared<AngleZIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void AngleZIeJe::initialize()
{
    KinematicScalarIeJe::initialize();
    if (eFrmI || eFrmJ)
        init_aAijIeJe();
}

void AngleZIeJe::simUpdateAll()
{
    // thezIeJe = atan2(sthez, cthez)
    // thezIeJe = atan2(aA10IeJe, aA00IeJe)
    auto cthez = aA00IeJe->value();
    auto sthez = aA10IeJe->value();
    auto sumOfSquares = cthez * cthez + (sthez * sthez);
    auto diffOfSquares = sthez * sthez - (cthez * cthez);
    auto sumOfSquaresSquared = sumOfSquares * sumOfSquares;
    auto thez0to2pi = Numeric::arcTan0to2piYoverX(sthez, cthez);
    thez = std::round((thez - thez0to2pi) / (2.0 * std::numbers::pi)) * (2.0 * std::numbers::pi) + thez0to2pi;
    cosOverSSq = cthez / sumOfSquares;
    sinOverSSq = sthez / sumOfSquares;
    twoCosSinOverSSqSq = 2.0 * cthez * sthez / sumOfSquaresSquared;
    dSqOverSSqSq = diffOfSquares / sumOfSquaresSquared;

    auto dcI = aA00IeJe->pvaluepEI(), dsI = aA10IeJe->pvaluepEI();
    auto dcJ = aA00IeJe->pvaluepEJ(), dsJ = aA10IeJe->pvaluepEJ();
    if (pthezpEI) {
        calcGradient(pthezpEI, dcI, dsI);
        calcHessian(ppthezpEIpEI, dcI, dsI, dcI, dsI,
            aA00IeJe->ppvaluepEIpEI(), aA10IeJe->ppvaluepEIpEI());
    }
    if (pthezpEJ) {
        calcGradient(pthezpEJ, dcJ, dsJ);
        calcHessian(ppthezpEJpEJ, dcJ, dsJ, dcJ, dsJ,
            aA00IeJe->ppvaluepEJpEJ(), aA10IeJe->ppvaluepEJpEJ());
    }
    if (ppthezpEIpEJ)
        calcHessian(ppthezpEIpEJ, dcI, dsI, dcJ, dsJ,
            aA00IeJe->ppvaluepEIpEJ(), aA10IeJe->ppvaluepEIpEJ());
}

void AngleZIeJe::init_aAijIeJe()
{
    // Preserve ordinary-frame support even though the cosine factory also
    // supports some prescribed and contact frame combinations.
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s()
        || std::dynamic_pointer_cast<EndFramet>(eFrmI)
        || std::dynamic_pointer_cast<EndFramet>(eFrmJ)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmI)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmJ))
        throwUnsupportedFrameCombination("AngleZIeJe::With");
    const bool movingI = bool(std::dynamic_pointer_cast<EndFrameq>(eFrmI));
    const bool movingJ = bool(std::dynamic_pointer_cast<EndFrameq>(eFrmJ));
    if (!movingI && !movingJ)
        throwUnsupportedFrameCombination("AngleZIeJe::With");

    aA00IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 0, 0);
    aA10IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 1, 0);
    aA00IeJe->owner = this;
    aA10IeJe->owner = this;
    pthezpEI = movingI ? FullRow<double>::With(4) : nullptr;
    pthezpEJ = movingJ ? FullRow<double>::With(4) : nullptr;
    ppthezpEIpEI = movingI ? FullMatrix<double>::With(4, 4) : nullptr;
    ppthezpEJpEJ = movingJ ? FullMatrix<double>::With(4, 4) : nullptr;
    ppthezpEIpEJ = movingI && movingJ ? FullMatrix<double>::With(4, 4) : nullptr;
}

void AngleZIeJe::initializeGlobally()
{
    aA00IeJe->initializeGlobally();
    aA10IeJe->initializeGlobally();
}

void AngleZIeJe::initializeLocally()
{
    KinematicScalarIeJe::initializeLocally();
    if (!aA00IeJe)
        init_aAijIeJe();
    aA00IeJe->initializeLocally();
    aA10IeJe->initializeLocally();
}

void AngleZIeJe::postInput()
{
    aA00IeJe->postInput();
    aA10IeJe->postInput();
    if (thez == std::numeric_limits<double>::min())
    {
        auto cthez = aA00IeJe->value();
        auto sthez = aA10IeJe->value();
        if (cthez > 0.0)
        {
            thez = std::atan2(sthez, cthez);
        }
        else
        {
            thez = Numeric::arcTan0to2piYoverX(sthez, cthez);
        }
    }
    KinematicScalarIeJe::postInput();
}

void AngleZIeJe::postPosICIteration()
{
    aA00IeJe->postPosICIteration();
    aA10IeJe->postPosICIteration();
    KinematicScalarIeJe::postPosICIteration();
}

void AngleZIeJe::preAccIC()
{
    aA00IeJe->preAccIC();
    aA10IeJe->preAccIC();
    KinematicScalarIeJe::preAccIC();
}

void AngleZIeJe::prePosIC()
{
    aA00IeJe->prePosIC();
    aA10IeJe->prePosIC();
    assert(thez != std::numeric_limits<double>::min());
    KinematicScalarIeJe::prePosIC();
}

void AngleZIeJe::preVelIC()
{
    aA00IeJe->preVelIC();
    aA10IeJe->preVelIC();
    KinematicScalarIeJe::preVelIC();
}

double AngleZIeJe::value()
{
    return thez;
}

void AngleZIeJe::postDynPredictor()
{
    aA00IeJe->postDynPredictor();
    aA10IeJe->postDynPredictor();
    KinematicScalarIeJe::postDynPredictor();
}

void AngleZIeJe::postDynCorrectorIteration()
{
    aA00IeJe->postDynCorrectorIteration();
    aA10IeJe->postDynCorrectorIteration();
    KinematicScalarIeJe::postDynCorrectorIteration();
}

void AngleZIeJe::preDynOutput()
{
    aA00IeJe->preDynOutput();
    aA10IeJe->preDynOutput();
    KinematicScalarIeJe::preDynOutput();
}

void AngleZIeJe::postDynOutput()
{
    aA00IeJe->postDynOutput();
    aA10IeJe->postDynOutput();
    KinematicScalarIeJe::postDynOutput();
}

void AngleZIeJe::calcGradient(FRowDsptr result, FRowDsptr dc, FRowDsptr ds)
{
    for (size_t i = 0; i < 4; ++i)
        result->atiput(i, cosOverSSq * ds->at(i) - sinOverSSq * dc->at(i));
}

void AngleZIeJe::calcHessian(FMatDsptr result, FRowDsptr dcU, FRowDsptr dsU,
    FRowDsptr dcV, FRowDsptr dsV, FMatDsptr ddc, FMatDsptr dds)
{
    // Chain rule for atan2(s, c), for diagonal and mixed derivative blocks.
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 4; ++j)
            result->atijput(i, j,
                cosOverSSq * dds->at(i)->at(j) - sinOverSSq * ddc->at(i)->at(j)
                + twoCosSinOverSSqSq * (dcU->at(i) * dcV->at(j) - dsU->at(i) * dsV->at(j))
                + dSqOverSSqSq * (dsU->at(i) * dcV->at(j) + dcU->at(i) * dsV->at(j)));
}

FRowDsptr AngleZIeJe::pvaluepEI() { return pthezpEI; }
FRowDsptr AngleZIeJe::pvaluepEJ() { return pthezpEJ; }
FMatDsptr AngleZIeJe::ppvaluepEIpEI()
{
    return ppthezpEIpEI ? ppthezpEIpEI : KinematicScalarIeJe::ppvaluepEIpEI();
}
FMatDsptr AngleZIeJe::ppvaluepEIpEJ()
{
    return ppthezpEIpEJ ? ppthezpEIpEJ : KinematicScalarIeJe::ppvaluepEIpEJ();
}
FMatDsptr AngleZIeJe::ppvaluepEJpEJ()
{
    return ppthezpEJpEJ ? ppthezpEJpEJ : KinematicScalarIeJe::ppvaluepEJpEJ();
}
