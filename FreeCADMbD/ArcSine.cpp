/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ArcSine.h"
#include "SimulationStoppingError.h"
#include "Negative.h"
#include "Constant.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

namespace {
class ArcSinePrimitive : public FunctionX {
public:
    explicit ArcSinePrimitive(Symsptr argument) : FunctionX(argument) {}
    detail::CompensatedNumber compensatedValue()
    {
        const double x = xx->getValue();
        if (!std::isfinite(x) || x < -1 || x > 1)
            throw SimulationStoppingError("Arcsine primitive requires a finite argument in [-1, 1].");
        const double root = std::sqrt((1 - x) * (1 + x));
        const detail::CompensatedNumber value(x);
        // sqrt(1-x*x)-1 = -x*x/(1+sqrt(1-x*x)). Retain the
        // small area as a residue instead of cancelling two values near one.
        return detail::CompensatedNumber(1) + value *
            (detail::CompensatedNumber(std::asin(x)) - value / detail::CompensatedNumber(1 + root));
    }
    double getValue() override { return compensatedValue().value(); }
    Symsptr differentiateWRTx() override { return ArcSine::With(xx); }
    Symsptr copyWith(Symsptr argument) override { return std::make_shared<ArcSinePrimitive>(argument); }
    Symsptr clonesptr() override { return std::make_shared<ArcSinePrimitive>(*this); }
    std::ostream& printOn(std::ostream& stream) const override { return stream << "arcsinPrimitive(" << *xx << ")"; }
};
}

bool MbD::detail::arcSinePrimitiveValue(const Symsptr& expression, CompensatedNumber& result)
{
    auto primitive = std::dynamic_pointer_cast<ArcSinePrimitive>(expression);
    if (!primitive) return false;
    result = primitive->compensatedValue();
    return true;
}

ArcSine::ArcSine(Symsptr arg) : FunctionX(arg)
{
    if (!xx) throw SimulationStoppingError("Arcsine requires an argument.");
}

std::shared_ptr<ArcSine> ArcSine::With()
{
    auto inst = std::make_shared<ArcSine>();
    inst->initialize();
    return inst;
}

std::shared_ptr<ArcSine> ArcSine::With(Symsptr arg)
{
    auto inst = std::make_shared<ArcSine>(arg);
    inst->initialize();
    return inst;
}

double ArcSine::getValue()
{
    const double value = xx->getValue();
    if (!std::isfinite(value) || value < -1.0 || value > 1.0)
        throw SimulationStoppingError("Real arcsine requires a finite argument in [-1, 1].");
    return std::asin(value);
}

Symsptr ArcSine::clonesptr()
{
    return std::make_shared<ArcSine>(*this);
}

Symsptr ArcSine::differentiateWRTx()
{
    auto square = Symbolic::raisedTo(xx, sptrConstant(2.0));
    auto complement = Symbolic::sum(sptrConstant(1.0), Negative::With(square));
    return Symbolic::raisedTo(complement, sptrConstant(-0.5));
}

Symsptr ArcSine::integrateWRTx()
{
    return std::make_shared<ArcSinePrimitive>(xx);
}

Symsptr ArcSine::copyWith(Symsptr arg)
{
    return ArcSine::With(arg);
}

std::ostream& ArcSine::printOn(std::ostream& s) const
{
    s << "arcsin(" << *xx << ")";
    return s;
}
