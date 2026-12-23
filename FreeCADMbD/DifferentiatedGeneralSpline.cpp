/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "DifferentiatedGeneralSpline.h"
#include "GeneralSpline.h"
#include "SimulationStoppingError.h"
#include "Constant.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

DifferentiatedGeneralSpline::DifferentiatedGeneralSpline(Symsptr arg, Symsptr spline, size_t derivOrder) : AnyGeneralSpline(arg), generalSpline(spline), derivativeOrder(derivOrder)
{
}

DifferentiatedGeneralSpline::DifferentiatedGeneralSpline(Symsptr arg) : AnyGeneralSpline(arg)
{
}

std::shared_ptr<DifferentiatedGeneralSpline> DifferentiatedGeneralSpline::With()
{
    auto inst = std::make_shared<DifferentiatedGeneralSpline>();
    inst->initialize();
    return inst;
}

std::shared_ptr<DifferentiatedGeneralSpline> DifferentiatedGeneralSpline::With(Symsptr arg)
{
    auto inst = std::make_shared<DifferentiatedGeneralSpline>(arg);
    inst->initialize();
    return inst;
}

std::shared_ptr<DifferentiatedGeneralSpline> DifferentiatedGeneralSpline::With(Symsptr arg, Symsptr spline, size_t derivOrder)
{
    auto inst = std::make_shared<DifferentiatedGeneralSpline>(arg, spline, derivOrder);
    inst->initialize();
    return inst;
}

double DifferentiatedGeneralSpline::getValue()
{
    return std::static_pointer_cast<GeneralSpline>(generalSpline)->derivativeAt(derivativeOrder, xx->getValue());
}

Symsptr DifferentiatedGeneralSpline::differentiateWRTx()
{
    if (derivativeOrder >= std::static_pointer_cast<GeneralSpline>(generalSpline)->degree)
        return sptrConstant(0.0);
    auto deriv = std::make_shared<DifferentiatedGeneralSpline>(xx, generalSpline, derivativeOrder + 1);
    return deriv;
}

Symsptr DifferentiatedGeneralSpline::clonesptr()
{
    return std::make_shared<DifferentiatedGeneralSpline>(*this);
}

Symsptr DifferentiatedGeneralSpline::copyWith(Symsptr arg)
{
    return With(arg, generalSpline, derivativeOrder);
}

bool MbD::detail::splineDerivativeValue(const Symsptr& expression, ScaledNumber& result)
{
    if (typeid(*expression) != typeid(DifferentiatedGeneralSpline)) return false;
    auto derivative = std::static_pointer_cast<DifferentiatedGeneralSpline>(expression);
    auto spline = std::static_pointer_cast<GeneralSpline>(derivative->generalSpline);
    result = spline->scaledDerivativeAt(derivative->derivativeOrder, derivative->xx->getValue());
    return true;
}

Symsptr DifferentiatedGeneralSpline::integrateWRTx()
{
    auto spline = std::static_pointer_cast<GeneralSpline>(generalSpline);
    if (derivativeOrder > spline->degree) return sptrConstant(0.0);
    if (derivativeOrder == 1) return spline->copyWith(xx);
    if (derivativeOrder > 1)
        return With(xx, generalSpline, derivativeOrder - 1);
    // Order zero is the fitted spline evaluated at this wrapper's argument.
    // FunctionX handles any affine substitution around this outer primitive.
    return std::static_pointer_cast<GeneralSpline>(spline->copyWith(xx))->integrateWRTx();
}

std::ostream& DifferentiatedGeneralSpline::printOn(std::ostream& s) const
{
    s << "deriv(" << *generalSpline << ", " << derivativeOrder << ")";
    return s;
}

Symsptr DifferentiatedGeneralSpline::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>>)
{
    return sptr;
}

Symsptr DifferentiatedGeneralSpline::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>>)
{
    return sptr;
}
