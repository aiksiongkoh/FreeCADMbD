/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ArcTan.h"
#include "MotionEvaluation.h"
#include "SimulationStoppingError.h"
#include "Constant.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

namespace {
// Keep the primitive as a unary object: differentiating its stable value
// formula symbolically would introduce cancellation that this identity avoids.
class ArcTanPrimitive : public FunctionX
{
public:
    explicit ArcTanPrimitive(Symsptr argument) : FunctionX(argument) {}
    detail::CompensatedNumber compensatedValue()
    {
        const double x = xx->getValue();
        if (!std::isfinite(x))
            throw SimulationStoppingError("Arctangent primitive requires a finite argument.");
        if (x == 0) return detail::CompensatedNumber();
        const auto scaled = detail::CompensatedNumber(x);
        if (std::abs(x) <= 1) {
            const double square = x * x;
            // log1p(z)/z tends to one, including when the scalar square
            // underflows. The scaled product retains the small primitive.
            const double logRatio = square == 0 ? 1 : std::log1p(square) / square;
            const double coefficient = std::atan(x) / x - .5 * logRatio;
            return scaled * scaled * detail::CompensatedNumber(coefficient);
        }
        // log(hypot(1,x)) = log(1+x*x)/2 without overflowing the square.
        return scaled * detail::CompensatedNumber(std::atan(x)) - detail::CompensatedNumber(std::log(std::hypot(1., x)));
    }
    double getValue() override
    {
        const double value = compensatedValue().value();
        if (!std::isfinite(value))
            throw SimulationStoppingError("Arctangent primitive exceeds the representable range.");
        return value;
    }
    Symsptr differentiateWRTx() override { return ArcTan::With(xx); }
    Symsptr copyWith(Symsptr argument) override { return std::make_shared<ArcTanPrimitive>(argument); }
    Symsptr clonesptr() override { return std::make_shared<ArcTanPrimitive>(*this); }
    std::ostream& printOn(std::ostream& stream) const override { return stream << "arctanPrimitive(" << *xx << ")"; }
};

// A = 1/(1+x*x), B = x/(1+x*x). Both can be evaluated without
// overflowing x*x, and their derivatives use only bounded factors.
class ArcTanDerivativeTerm : public FunctionX
{
public:
    ArcTanDerivativeTerm(Symsptr argument, bool weighted = false)
        : FunctionX(argument), weighted_(weighted) {}

    detail::ScaledNumber scaledValue()
    {
        const double value = xx->getValue();
        if (!std::isfinite(value))
            throw SimulationStoppingError("Arctangent derivative requires a finite argument.");
        if (std::abs(value) <= 1.0) {
            const double denominator = 1.0 + value * value;
            return detail::ScaledNumber(weighted_ ? value / denominator : 1.0 / denominator);
        }
        const auto inverse = detail::ScaledNumber(1.0) / detail::ScaledNumber(value);
        const auto weighted = inverse / (detail::ScaledNumber(1.0) + inverse * inverse);
        return weighted_ ? weighted : weighted * inverse;
    }
    double getValue() override { return scaledValue().value(); }

    Symsptr differentiateWRTx() override
    {
        auto a = std::make_shared<ArcTanDerivativeTerm>(xx);
        auto b = std::make_shared<ArcTanDerivativeTerm>(xx, true);
        if (weighted_)
            return Symbolic::sum(a, Symbolic::times(sptrConstant(-2.0), Symbolic::times(b, b)));
        return Symbolic::times(Symbolic::times(sptrConstant(-2.0), b), a);
    }
    Symsptr copyWith(Symsptr argument) override
    { return std::make_shared<ArcTanDerivativeTerm>(argument, weighted_); }
    Symsptr clonesptr() override { return std::make_shared<ArcTanDerivativeTerm>(*this); }
    std::ostream& printOn(std::ostream& stream) const override
    { return stream << (weighted_ ? "atanWeightedDerivative(" : "atanDerivative(") << *xx << ")"; }
private:
    bool weighted_;
};
}

bool MbD::detail::isArcTanDerivative(const Symbolic& expression)
{
    return typeid(expression) == typeid(ArcTanDerivativeTerm);
}

bool MbD::detail::arcTanDerivativeValue(const Symsptr& expression, ScaledNumber& result)
{
    auto derivative = std::dynamic_pointer_cast<ArcTanDerivativeTerm>(expression);
    if (!derivative) return false;
    result = derivative->scaledValue();
    return true;
}

bool MbD::detail::arcTanPrimitiveValue(const Symsptr& expression, CompensatedNumber& result)
{
    auto primitive = std::dynamic_pointer_cast<ArcTanPrimitive>(expression);
    if (!primitive) return false;
    result = primitive->compensatedValue();
    return true;
}

ArcTan::ArcTan(Symsptr arg) : FunctionX(arg)
{
    if (!xx) throw SimulationStoppingError("Arctangent requires an argument.");
}

std::shared_ptr<ArcTan> ArcTan::With()
{
    auto inst = std::make_shared<ArcTan>();
    inst->initialize();
    return inst;
}

std::shared_ptr<ArcTan> ArcTan::With(Symsptr arg)
{
    auto inst = std::make_shared<ArcTan>(arg);
    inst->initialize();
    return inst;
}

double ArcTan::getValue()
{
    const double value = xx->getValue();
    if (!std::isfinite(value)) throw SimulationStoppingError("Arctangent requires a finite argument.");
    return std::atan(value);
}

Symsptr ArcTan::clonesptr()
{
    return std::make_shared<ArcTan>(*this);
}

Symsptr ArcTan::differentiateWRTx()
{
    return std::make_shared<ArcTanDerivativeTerm>(xx);
}

Symsptr ArcTan::integrateWRTx()
{
    return std::make_shared<ArcTanPrimitive>(xx);
}

Symsptr ArcTan::copyWith(Symsptr arg)
{
    return ArcTan::With(arg);
}

std::ostream& ArcTan::printOn(std::ostream& s) const
{
    s << "arctan(" << *xx << ")";
    return s;
}
