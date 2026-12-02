/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include <numbers>

#include "OrbitAngleZIeJe.h"
#include "Numeric.h"
#include "SimulationStoppingError.h"
#include "EndFrame.h"
#include "EndFrameqt.h"
#include "EndFramet.h"

using namespace MbD;

void OrbitAngleZIeJe::postStaticIteration()
{
    xIeJeIe->postStaticIteration();
    yIeJeIe->postStaticIteration();
    KinematicScalarIeJe::postStaticIteration();
}

void OrbitAngleZIeJe::preStatic()
{
    xIeJeIe->preStatic();
    yIeJeIe->preStatic();
    KinematicScalarIeJe::preStatic();
}

std::shared_ptr<OrbitAngleZIeJe> OrbitAngleZIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Orbit angle requires two end frames.");
    auto inst = std::make_shared<OrbitAngleZIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void OrbitAngleZIeJe::initialize()
{
    KinematicScalarIeJe::initialize();
    hasCurrentResult_ = false;
    if (eFrmI || eFrmJ) init_xyIeJeIe();
}

void OrbitAngleZIeJe::simUpdateAll()
{
    hasCurrentResult_ = false;
    const double radius = projectedRadius();
    auto x = xIeJeIe->value();
    auto y = yIeJeIe->value();
    auto thez0to2pi = Numeric::arcTan0to2piYoverX(y, x);
    thez = std::round((thez - thez0to2pi) / (2.0 * std::numbers::pi)) * (2.0 * std::numbers::pi) + thez0to2pi;
    const double ux = x / radius, uy = y / radius;
    cosOverSSq = ux / radius;
    sinOverSSq = uy / radius;
    twoCosSinOverSSqSq = (2.0 * ux * uy / radius) / radius;
    dSqOverSSqSq = ((uy * uy - ux * ux) / radius) / radius;
    hasCurrentResult_ = true;
}

void OrbitAngleZIeJe::init_xyIeJeIe()
{
    // Endpoint specialization belongs to the composed I-frame displacement.
    // Prescribed and contact frames need derivative contracts beyond this scalar.
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s()
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmI)
        || std::dynamic_pointer_cast<EndFrameqt>(eFrmJ)
        || std::dynamic_pointer_cast<EndFramet>(eFrmI)
        || std::dynamic_pointer_cast<EndFramet>(eFrmJ))
        throwUnsupportedFrameCombination("OrbitAngleZIeJe::With");
    xIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 0);
    yIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 1);
    xIeJeIe->owner = this;
    yIeJeIe->owner = this;
}

void OrbitAngleZIeJe::initializeGlobally()
{
    xIeJeIe->initializeGlobally();
    yIeJeIe->initializeGlobally();
}

void OrbitAngleZIeJe::initializeLocally()
{
    KinematicScalarIeJe::initializeLocally();
    if (!xIeJeIe) init_xyIeJeIe();
    xIeJeIe->initializeLocally();
    yIeJeIe->initializeLocally();
}

void OrbitAngleZIeJe::useUniqueDispIeJeO()
{
    xIeJeIe->useUniqueDispIeJeO();
    yIeJeIe->useUniqueDispIeJeO();
}

void OrbitAngleZIeJe::useUniqueDispIeJeKe()
{
    xIeJeIe->useUniqueDispIeJeKe();
    yIeJeIe->useUniqueDispIeJeKe();
}

void OrbitAngleZIeJe::postInput()
{
    hasCurrentResult_ = false;
    xIeJeIe->postInput();
    yIeJeIe->postInput();
    projectedRadius();
    if (thez == std::numeric_limits<double>::min())
    {
        auto x = xIeJeIe->value();
        auto y = yIeJeIe->value();
        if (x > 0.0)
        {
            thez = std::atan2(y, x);
        }
        else
        {
            thez = Numeric::arcTan0to2piYoverX(y, x);
        }
    }
    KinematicScalarIeJe::postInput();
}

void OrbitAngleZIeJe::postPosICIteration()
{
    xIeJeIe->postPosICIteration();
    yIeJeIe->postPosICIteration();
    KinematicScalarIeJe::postPosICIteration();
}

void OrbitAngleZIeJe::preAccIC()
{
    if (thez == std::numeric_limits<double>::min())
        prePosIC();
    xIeJeIe->preAccIC();
    yIeJeIe->preAccIC();
    KinematicScalarIeJe::preAccIC();
}

void OrbitAngleZIeJe::prePosIC()
{
    xIeJeIe->prePosIC();
    yIeJeIe->prePosIC();
    assert(thez != std::numeric_limits<double>::min());
    KinematicScalarIeJe::prePosIC();
}

void OrbitAngleZIeJe::preVelIC()
{
    xIeJeIe->preVelIC();
    yIeJeIe->preVelIC();
    KinematicScalarIeJe::preVelIC();
}

double OrbitAngleZIeJe::value()
{
    requireCurrentResult();
    return thez;
}

void OrbitAngleZIeJe::postDynPredictor()
{
    xIeJeIe->postDynPredictor();
    yIeJeIe->postDynPredictor();
    KinematicScalarIeJe::postDynPredictor();
}

void OrbitAngleZIeJe::postDynCorrectorIteration()
{
    xIeJeIe->postDynCorrectorIteration();
    yIeJeIe->postDynCorrectorIteration();
    KinematicScalarIeJe::postDynCorrectorIteration();
}

void OrbitAngleZIeJe::preDynOutput()
{
    xIeJeIe->preDynOutput();
    yIeJeIe->preDynOutput();
    KinematicScalarIeJe::preDynOutput();
}

void OrbitAngleZIeJe::postDynOutput()
{
    xIeJeIe->postDynOutput();
    yIeJeIe->postDynOutput();
    KinematicScalarIeJe::postDynOutput();
}

double OrbitAngleZIeJe::projectedRadius() const
{
    if (!xIeJeIe || !yIeJeIe || !xIeJeIe->dispIeJeIe->getVector()
        || !yIeJeIe->dispIeJeIe->getVector())
        throw SimulationStoppingError("Update the shared I-frame displacement before orbit angle.");
    const double radius = std::hypot(xIeJeIe->value(), yIeJeIe->value());
    if (!(radius > 0.0) || !std::isfinite(radius))
        throw SimulationStoppingError("Orbit angle requires finite, nonzero xy separation.");
    return radius;
}

void OrbitAngleZIeJe::requireCurrentResult() const
{
    if (!hasCurrentResult_)
        throw SimulationStoppingError("Update orbit angle at nonzero xy separation before querying results.");
}

FRowDsptr OrbitAngleZIeJe::gradient(FRowDsptr dx, FRowDsptr dy) const
{
    requireCurrentResult();
    if (!dx || !dy) return nullptr;
    return dy->times(cosOverSSq)->minusFullRow(dx->times(sinOverSSq));
}

FMatDsptr OrbitAngleZIeJe::hessian(FRowDsptr dxA, FRowDsptr dyA, FRowDsptr dxB, FRowDsptr dyB,
                                   FMatDsptr ddx, FMatDsptr ddy) const
{
    requireCurrentResult();
    if (!dxA || !dyA || !dxB || !dyB) return nullptr;
    auto answer = FullMatrix<double>::With(dxA->size(), dxB->size());
    for (size_t a = 0; a < dxA->size(); ++a)
        for (size_t b = 0; b < dxB->size(); ++b)
            answer->atijput(a, b,
                (ddy ? cosOverSSq * ddy->at(a)->at(b) : 0.0)
                - (ddx ? sinOverSSq * ddx->at(a)->at(b) : 0.0)
                + twoCosSinOverSSqSq * (dxA->at(a) * dxB->at(b) - dyA->at(a) * dyB->at(b))
                + dSqOverSSqSq * (dyA->at(a) * dxB->at(b) + dxA->at(a) * dyB->at(b)));
    return answer;
}

FRowDsptr OrbitAngleZIeJe::derivativeForBody(SpatialContainerFrame* partFrame,
    FRowDsptr (OrbitAngleZIeJe::*first)(), FRowDsptr (OrbitAngleZIeJe::*second)())
{
    requireCurrentResult();
    FRowDsptr answer;
    if (eFrmI->has_qX() && eFrmI->getPartFrame() == partFrame) answer = (this->*first)();
    if (eFrmJ->has_qX() && eFrmJ->getPartFrame() == partFrame) {
        auto term = (this->*second)();
        if (term) answer = answer ? answer->plusFullRow(term) : term;
    }
    return answer;
}

FRowDsptr OrbitAngleZIeJe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &OrbitAngleZIeJe::pvaluepXI, &OrbitAngleZIeJe::pvaluepXJ);
}

FRowDsptr OrbitAngleZIeJe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &OrbitAngleZIeJe::pvaluepEI, &OrbitAngleZIeJe::pvaluepEJ);
}

FRowDsptr OrbitAngleZIeJe::pvaluepXI()
{
    requireCurrentResult();
    return gradient(xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI());
}

FRowDsptr OrbitAngleZIeJe::pvaluepEI()
{
    requireCurrentResult();
    return gradient(xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI());
}

FRowDsptr OrbitAngleZIeJe::pvaluepXJ()
{
    requireCurrentResult();
    return gradient(xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ());
}

FRowDsptr OrbitAngleZIeJe::pvaluepEJ()
{
    requireCurrentResult();
    return gradient(xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXIpXI()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI(),
                   xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI(),
                   xIeJeIe->ppvaluepXIpXI(), yIeJeIe->ppvaluepXIpXI());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXIpEI()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI(),
                   xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI(),
                   xIeJeIe->ppvaluepXIpEI(), yIeJeIe->ppvaluepXIpEI());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepEIpEI()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI(),
                   xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI(),
                   xIeJeIe->ppvaluepEIpEI(), yIeJeIe->ppvaluepEIpEI());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXIpXJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI(),
                   xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ(),
                   xIeJeIe->ppvaluepXIpXJ(), yIeJeIe->ppvaluepXIpXJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXIpEJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXI(), yIeJeIe->pvaluepXI(),
                   xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ(),
                   xIeJeIe->ppvaluepXIpEJ(), yIeJeIe->ppvaluepXIpEJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepEIpXJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI(),
                   xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ(),
                   xIeJeIe->ppvaluepEIpXJ(), yIeJeIe->ppvaluepEIpXJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepEIpEJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepEI(), yIeJeIe->pvaluepEI(),
                   xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ(),
                   xIeJeIe->ppvaluepEIpEJ(), yIeJeIe->ppvaluepEIpEJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXJpXJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ(),
                   xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ(),
                   xIeJeIe->ppvaluepXJpXJ(), yIeJeIe->ppvaluepXJpXJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepXJpEJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepXJ(), yIeJeIe->pvaluepXJ(),
                   xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ(),
                   xIeJeIe->ppvaluepXJpEJ(), yIeJeIe->ppvaluepXJpEJ());
}

FMatDsptr OrbitAngleZIeJe::ppvaluepEJpEJ()
{
    requireCurrentResult();
    return hessian(xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ(),
                   xIeJeIe->pvaluepEJ(), yIeJeIe->pvaluepEJ(),
                   xIeJeIe->ppvaluepEJpEJ(), yIeJeIe->ppvaluepEJpEJ());
}
