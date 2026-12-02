/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DistIeJe.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<DistIeJe> DistIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Distance requires two end frames.");
    auto inst = std::make_shared<DistIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DistIeJe::initialize()
{
    Kinematic::initialize();
    hasCurrentResult_ = false;
    if (!eFrmI && !eFrmJ) return;
    if ((eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s()))
        throw SimulationStoppingError("This kinematic quantity does not support contact parameters. Use a parameterized displacement.");
    dispIeJeO = DispIeJeO::With(eFrmI, eFrmJ);
    dispIeJeO->owner = this;
}

void DistIeJe::initializeLocally()
{
    if (!dispIeJeO) initialize();
    KinematicScalarIeJe::initializeLocally();
}

void MbD::DistIeJe::useUniqueDispIeJeO()
{
    auto system = root();
    auto dispIeJeOs = system->dispIeJeOs;
    auto it = std::find_if(dispIeJeOs->begin(), dispIeJeOs->end(), [&](auto disp) {return disp->hasSameEndFrms(dispIeJeO); });
    if (it == dispIeJeOs->end()) {
        dispIeJeOs->push_back(dispIeJeO);
    }
    else {
        dispIeJeO = *it;
    }
    // Registered displacements outlive the client that first created them.
    dispIeJeO->owner = system;
}

void MbD::DistIeJe::useUniqueDispIeJeKe()
{
}

void DistIeJe::simUpdateAll()
{
    hasCurrentResult_ = false;
    // Clear public caches too, so a failed update cannot leave stale directions.
    uIeJeO.reset();
    muIeJeO.reset();
    if (!dispIeJeO || !dispIeJeO->getVector())
        throw SimulationStoppingError("Update the shared displacement before distance.");
    rIeJeO = dispIeJeO->getVector();
    rIeJe = rIeJeO->length();
    calcPrivate();
    hasCurrentResult_ = true;
}

void DistIeJe::calcPrivate()
{
    if (!(rIeJe > 0.0) || !std::isfinite(rIeJe))
        throw SimulationStoppingError("Distance direction and derivatives require finite, nonzero separation.");
    uIeJeO = rIeJeO->times(1.0 / rIeJe);
    muIeJeO = uIeJeO->negated();
}

void DistIeJe::requireCurrentResult() const
{
    if (!hasCurrentResult_)
        throw SimulationStoppingError("Update distance at nonzero separation before querying results.");
}

double DistIeJe::value()
{
    requireCurrentResult();
    return rIeJe;
}

FRowDsptr DistIeJe::gradient(FMatDsptr jacobian) const
{
    requireCurrentResult();
    return jacobian ? uIeJeO->transpose()->timesFullMatrix(jacobian) : nullptr;
}

FMatDsptr DistIeJe::directionDerivative(FMatDsptr jacobian) const
{
    auto g = gradient(jacobian);
    if (!jacobian) return nullptr;
    auto answer = FullMatrix<double>::With(3, jacobian->ncol());
    for (size_t k = 0; k < 3; ++k)
        for (size_t a = 0; a < jacobian->ncol(); ++a)
            answer->atijput(k, a, (jacobian->at(k)->at(a) - uIeJeO->at(k) * g->at(a)) / rIeJe);
    return answer;
}

FMatDsptr DistIeJe::hessian(FMatDsptr a, FMatDsptr b, FMatFColDsptr ab) const
{
    requireCurrentResult();
    if (!a || !b) return nullptr; // An endpoint coordinate block is absent.
    auto ga = gradient(a), gb = gradient(b);
    auto answer = FullMatrix<double>::With(a->ncol(), b->ncol());
    // d_ab = (r_a dot r_b - d_a*d_b)/d + u dot r_ab.
    for (size_t i = 0; i < a->ncol(); ++i) {
        for (size_t j = 0; j < b->ncol(); ++j) {
            double dot = 0.0;
            for (size_t k = 0; k < 3; ++k) dot += a->at(k)->at(i) * b->at(k)->at(j);
            double element = (dot - ga->at(i) * gb->at(j)) / rIeJe;
            if (ab) element += uIeJeO->dot(ab->at(i)->at(j));
            answer->atijput(i, j, element);
        }
    }
    return answer;
}

FRowDsptr DistIeJe::derivativeForBody(SpatialContainerFrame* partFrame,
                                     FRowDsptr (DistIeJe::*first)(),
                                     FRowDsptr (DistIeJe::*second)())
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

FMatDsptr DistIeJe::directionDerivativeForBody(SpatialContainerFrame* partFrame,
                                     FMatDsptr (DistIeJe::*first)(),
                                     FMatDsptr (DistIeJe::*second)())
{
    requireCurrentResult();
    FMatDsptr answer;
    if (eFrmI->has_qX() && eFrmI->getPartFrame() == partFrame) answer = (this->*first)();
    if (eFrmJ->has_qX() && eFrmJ->getPartFrame() == partFrame) {
        auto term = (this->*second)();
        if (term) {
            if (answer) answer->equalSelfPlus(term);
            else answer = term;
        }
    }
    return answer;
}

FRowDsptr DistIeJe::pvaluepX(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &DistIeJe::pvaluepXI, &DistIeJe::pvaluepXJ);
}

FMatDsptr DistIeJe::puIeJeOpX(SpatialContainerFrame* partFrame)
{
    return directionDerivativeForBody(partFrame, &DistIeJe::puIeJeOpXI, &DistIeJe::puIeJeOpXJ);
}

FRowDsptr DistIeJe::pvaluepE(SpatialContainerFrame* partFrame)
{
    return derivativeForBody(partFrame, &DistIeJe::pvaluepEI, &DistIeJe::pvaluepEJ);
}

FMatDsptr DistIeJe::puIeJeOpE(SpatialContainerFrame* partFrame)
{
    return directionDerivativeForBody(partFrame, &DistIeJe::puIeJeOpEI, &DistIeJe::puIeJeOpEJ);
}

FRowDsptr DistIeJe::pvaluepXI()
{
    requireCurrentResult();
    return gradient(dispIeJeO->getpVectorpXI());
}

FMatDsptr DistIeJe::puIeJeOpXI()
{
    requireCurrentResult();
    return directionDerivative(dispIeJeO->getpVectorpXI());
}

FRowDsptr DistIeJe::pvaluepEI()
{
    requireCurrentResult();
    return gradient(dispIeJeO->getpVectorpEI());
}

FMatDsptr DistIeJe::puIeJeOpEI()
{
    requireCurrentResult();
    return directionDerivative(dispIeJeO->getpVectorpEI());
}

FRowDsptr DistIeJe::pvaluepXJ()
{
    requireCurrentResult();
    return gradient(dispIeJeO->getpVectorpXJ());
}

FMatDsptr DistIeJe::puIeJeOpXJ()
{
    requireCurrentResult();
    return directionDerivative(dispIeJeO->getpVectorpXJ());
}

FRowDsptr DistIeJe::pvaluepEJ()
{
    requireCurrentResult();
    return gradient(dispIeJeO->getpVectorpEJ());
}

FMatDsptr DistIeJe::puIeJeOpEJ()
{
    requireCurrentResult();
    return directionDerivative(dispIeJeO->getpVectorpEJ());
}

FMatDsptr DistIeJe::ppvaluepXIpXI()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXI(), dispIeJeO->getpVectorpXI(),
                   dispIeJeO->getppVectorpXIpXI());
}

FMatDsptr DistIeJe::ppvaluepXIpEI()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXI(), dispIeJeO->getpVectorpEI(),
                   dispIeJeO->getppVectorpXIpEI());
}

FMatDsptr DistIeJe::ppvaluepEIpEI()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpEI(), dispIeJeO->getpVectorpEI(),
                   dispIeJeO->getppVectorpEIpEI());
}

FMatDsptr DistIeJe::ppvaluepXIpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXI(), dispIeJeO->getpVectorpXJ(),
                   dispIeJeO->getppVectorpXIpXJ());
}

FMatDsptr DistIeJe::ppvaluepXIpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXI(), dispIeJeO->getpVectorpEJ(),
                   dispIeJeO->getppVectorpXIpEJ());
}

FMatDsptr DistIeJe::ppvaluepEIpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpEI(), dispIeJeO->getpVectorpXJ(),
                   dispIeJeO->getppVectorpEIpXJ());
}

FMatDsptr DistIeJe::ppvaluepEIpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpEI(), dispIeJeO->getpVectorpEJ(),
                   dispIeJeO->getppVectorpEIpEJ());
}

FMatDsptr DistIeJe::ppvaluepXJpXJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXJ(), dispIeJeO->getpVectorpXJ(),
                   dispIeJeO->getppVectorpXJpXJ());
}

FMatDsptr DistIeJe::ppvaluepXJpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpXJ(), dispIeJeO->getpVectorpEJ(),
                   dispIeJeO->getppVectorpXJpEJ());
}

FMatDsptr DistIeJe::ppvaluepEJpEJ()
{
    requireCurrentResult();
    return hessian(dispIeJeO->getpVectorpEJ(), dispIeJeO->getpVectorpEJ(),
                   dispIeJeO->getppVectorpEJpEJ());
}

double DistIeJe::pvaluept()
{
    requireCurrentResult();
    return uIeJeO->dot(dispIeJeO->getpVectorpt());
}

double DistIeJe::ppvalueptpt()
{
    requireCurrentResult();
    auto rt = dispIeJeO->getpVectorpt();
    double dt = uIeJeO->dot(rt);
    return (rt->dot(rt) - dt * dt) / rIeJe + uIeJeO->dot(dispIeJeO->getppVectorptpt());
}

FRowDsptr DistIeJe::mixedTimeDerivative(FMatDsptr a, FMatDsptr at) const
{
    requireCurrentResult();
    if (!a) return nullptr;
    auto rt = dispIeJeO->getpVectorpt();
    auto ut = rt->minusFullColumn(uIeJeO->times(uIeJeO->dot(rt)))->times(1.0 / rIeJe);
    auto answer = ut->transpose()->timesFullMatrix(a);
    if (at) answer = answer->plusFullRow(gradient(at));
    return answer;
}

FRowDsptr DistIeJe::ppvaluepXIpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeO->getpVectorpXI(), dispIeJeO->getppVectorpXIpt());
}

FRowDsptr DistIeJe::ppvaluepEIpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeO->getpVectorpEI(), dispIeJeO->getppVectorpEIpt());
}

FRowDsptr DistIeJe::ppvaluepXJpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeO->getpVectorpXJ(), dispIeJeO->getppVectorpXJpt());
}

FRowDsptr DistIeJe::ppvaluepEJpt()
{
    requireCurrentResult();
    return mixedTimeDerivative(dispIeJeO->getpVectorpEJ(), dispIeJeO->getppVectorpEJpt());
}

