/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DistxyIeJe.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<DistxyIeJe> DistxyIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj) throw SimulationStoppingError("Planar distance requires two end frames.");
    auto inst = std::make_shared<DistxyIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DistxyIeJe::initialize()
{
    Kinematic::initialize();
    hasCurrentResult_ = false;
    if (!eFrmI && !eFrmJ) return;
    if ((eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s()))
        throw SimulationStoppingError("Planar distance does not support contact parameters.");
    dispIeJeIe = DispIeJeIe::With(eFrmI, eFrmJ);
    dispIeJeIe->owner = this;
}

void DistxyIeJe::initializeLocally()
{
    if (!dispIeJeIe) initialize();
    KinematicScalarIeJe::initializeLocally();
}

void DistxyIeJe::useUniqueDispIeJeO() { dispIeJeIe->useUniqueDispIeJeO(); }

void DistxyIeJe::useUniqueDispIeJeKe()
{
    dispIeJeIe = root()->useUniqueDispIeJeIe(dispIeJeIe);
}

void DistxyIeJe::simUpdateAll()
{
    hasCurrentResult_ = false;
    planarUnit_.reset();
    if (!dispIeJeIe || !dispIeJeIe->getVector())
        throw SimulationStoppingError("Update the shared I-frame displacement before planar distance.");
    auto r = dispIeJeIe->getVector();
    distxy = std::hypot(r->at(0), r->at(1));
    if (!(distxy > 0.0) || !std::isfinite(distxy))
        throw SimulationStoppingError("Planar distance derivatives require finite, nonzero xy separation.");
    planarUnit_ = FullColumn<double>::With(3, 0.0);
    planarUnit_->at(0) = r->at(0) / distxy;
    planarUnit_->at(1) = r->at(1) / distxy;
    hasCurrentResult_ = true;
}

void DistxyIeJe::requireCurrentResult() const
{
    if (!hasCurrentResult_)
        throw SimulationStoppingError("Update planar distance at nonzero xy separation before querying results.");
}

double DistxyIeJe::value() { requireCurrentResult(); return distxy; }

FRowDsptr DistxyIeJe::gradient(FMatDsptr jacobian) const
{
    requireCurrentResult();
    return jacobian ? planarUnit_->transpose()->timesFullMatrix(jacobian) : nullptr;
}

FMatDsptr DistxyIeJe::hessian(FMatDsptr a, FMatDsptr b, FMatFColDsptr ab) const
{
    requireCurrentResult();
    if (!a || !b) return nullptr;
    auto ga = gradient(a), gb = gradient(b);
    auto answer = FullMatrix<double>::With(a->ncol(), b->ncol());
    for (size_t i = 0; i < a->ncol(); ++i) {
        for (size_t j = 0; j < b->ncol(); ++j) {
            double dot = 0.0;
            for (size_t k = 0; k < 2; ++k) dot += a->at(k)->at(i) * b->at(k)->at(j);
            double element = (dot - ga->at(i) * gb->at(j)) / distxy;
            if (ab) element += planarUnit_->dot(ab->at(i)->at(j));
            answer->atijput(i, j, element);
        }
    }
    return answer;
}

FRowDsptr DistxyIeJe::derivativeForBody(SpatialContainerFrame* partFrame,
                                      FRowDsptr (DistxyIeJe::*first)(), FRowDsptr (DistxyIeJe::*second)())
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

FRowDsptr DistxyIeJe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &DistxyIeJe::pvaluepXI, &DistxyIeJe::pvaluepXJ);
}

FRowDsptr DistxyIeJe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &DistxyIeJe::pvaluepEI, &DistxyIeJe::pvaluepEJ);
}

FRowDsptr DistxyIeJe::pvaluepXI()
{
    requireCurrentResult();
    return gradient(dispIeJeIe->getpVectorpXI());
}

FRowDsptr DistxyIeJe::pvaluepEI()
{
    requireCurrentResult();
    return gradient(dispIeJeIe->getpVectorpEI());
}

FRowDsptr DistxyIeJe::pvaluepXJ()
{
    requireCurrentResult();
    return gradient(dispIeJeIe->getpVectorpXJ());
}

FRowDsptr DistxyIeJe::pvaluepEJ()
{
    requireCurrentResult();
    return gradient(dispIeJeIe->getpVectorpEJ());
}

FMatDsptr DistxyIeJe::ppvaluepXIpXI()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXI(), dispIeJeIe->getpVectorpXI(), dispIeJeIe->getppVectorpXIpXI());
}

FMatDsptr DistxyIeJe::ppvaluepXIpEI()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXI(), dispIeJeIe->getpVectorpEI(), dispIeJeIe->getppVectorpXIpEI());
}

FMatDsptr DistxyIeJe::ppvaluepEIpEI()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpEI(), dispIeJeIe->getpVectorpEI(), dispIeJeIe->getppVectorpEIpEI());
}

FMatDsptr DistxyIeJe::ppvaluepXIpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXI(), dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getppVectorpXIpXJ());
}

FMatDsptr DistxyIeJe::ppvaluepXIpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXI(), dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getppVectorpXIpEJ());
}

FMatDsptr DistxyIeJe::ppvaluepEIpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpEI(), dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getppVectorpEIpXJ());
}

FMatDsptr DistxyIeJe::ppvaluepEIpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpEI(), dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getppVectorpEIpEJ());
}

FMatDsptr DistxyIeJe::ppvaluepXJpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getppVectorpXJpXJ());
}

FMatDsptr DistxyIeJe::ppvaluepXJpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getppVectorpXJpEJ());
}

FMatDsptr DistxyIeJe::ppvaluepEJpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getppVectorpEJpEJ());
}

double DistxyIeJe::pvaluept()
{
    requireCurrentResult();
    return planarUnit_->dot(dispIeJeIe->getpVectorpt());
}

double DistxyIeJe::ppvalueptpt()
{
    requireCurrentResult();
    auto rt = dispIeJeIe->getpVectorpt();
    const double dt = planarUnit_->dot(rt);
    return (rt->at(0)*rt->at(0) + rt->at(1)*rt->at(1) - dt*dt) / distxy
        + planarUnit_->dot(dispIeJeIe->getppVectorptpt());
}

FRowDsptr DistxyIeJe::mixedTimeDerivative(FMatDsptr a, FMatDsptr at) const
{
    requireCurrentResult();
    if (!a) return nullptr;
    auto rt = dispIeJeIe->getpVectorpt()->copy();
    rt->at(2) = 0.0;
    auto ut = rt->minusFullColumn(planarUnit_->times(planarUnit_->dot(rt)))->times(1.0 / distxy);
    auto answer = ut->transpose()->timesFullMatrix(a);
    if (at) answer = answer->plusFullRow(gradient(at));
    return answer;
}

FRowDsptr DistxyIeJe::ppvaluepXIpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeIe->getpVectorpXI(), dispIeJeIe->getppVectorpXIpt());
}

FRowDsptr DistxyIeJe::ppvaluepEIpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeIe->getpVectorpEI(), dispIeJeIe->getppVectorpEIpt());
}

FRowDsptr DistxyIeJe::ppvaluepXJpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeIe->getpVectorpXJ(), dispIeJeIe->getppVectorpXJpt());
}

FRowDsptr DistxyIeJe::ppvaluepEJpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeIe->getpVectorpEJ(), dispIeJeIe->getppVectorpEJpt());
}
