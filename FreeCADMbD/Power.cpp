/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "Power.h"
#include "Constant.h"
#include "Ln.h"
#include "Product.h"
#include "Sum.h"
#include "FunctionX.h"
#include "SymbolicEvaluation.h"
#include <cassert>
#include "SimulationStoppingError.h"

using namespace MbD;

namespace {
// Keep the falling-factorial coefficient together with the power. Evaluating
// either separately can overflow or underflow although their product is finite.
class ConstantPowerDerivative : public FunctionX
{
public:
    ConstantPowerDerivative(Symsptr argument, double exponent, size_t order = 1, Symsptr parameter = nullptr)
        : FunctionX(argument), exponent_(exponent), order_(order), parameter_(parameter) {}

    Symsptr parameter() const { return parameter_; }

    detail::ScaledNumber scaledValue()
    {
        const double base = xx->getValue();
        const double exponent = parameter_ ? parameter_->getValue() : exponent_;
        if (!std::isfinite(base) || !std::isfinite(exponent) ||
            (base < 0.0 && exponent != std::trunc(exponent)))
            throw SimulationStoppingError("Power derivative is outside its real domain.");
        detail::ScaledNumber coefficient(1.0);
        for (size_t i = 0; i < order_; ++i) {
            const double factor = exponent - static_cast<double>(i);
            if (factor == 0.0) return detail::ScaledNumber();
            coefficient = coefficient * detail::ScaledNumber(factor);
        }
        const double power = exponent - static_cast<double>(order_);
        if (base == 0.0 && power < 0.0)
            throw SimulationStoppingError("Power derivative is singular at zero.");
        auto result = coefficient * detail::scaledPower(base, power);
        if (base != 0.0) {
            // The derivative order can disappear when subtracted from a very
            // large exponent. Apply that exact subtraction residue separately.
            const auto exact = detail::CompensatedNumber(exponent) -
                detail::CompensatedNumber(static_cast<double>(order_));
            const double residue = (exact - detail::CompensatedNumber(power)).value();
            if (residue != 0.0) result = result * detail::scaledPower(base, residue);
        }
        return result;
    }
    double getValue() override
    {
        const double result = scaledValue().value();
        if (!std::isfinite(result))
            throw SimulationStoppingError("Power derivative exceeds the representable range.");
        return result;
    }
    Symsptr differentiateWRTx() override
    {
        if (order_ == std::numeric_limits<size_t>::max())
            throw SimulationStoppingError("Power derivative order exceeds the representable range.");
        if (!parameter_ && exponent_ >= 0.0 && exponent_ == std::trunc(exponent_) &&
            static_cast<double>(order_) >= exponent_) return sptrConstant(0.0);
        return std::make_shared<ConstantPowerDerivative>(xx, exponent_, order_ + 1, parameter_);
    }
    Symsptr differentiateWRT(Symsptr variable) override
    {
        if (this == variable.get()) return sptrConstant(1.0);
        auto stop = std::make_shared<std::unordered_set<Symsptr>>(); stop->insert(variable);
        if (!parameter_ || !detail::containsProtected(parameter_, stop) || parameter_->differentiateWRT(variable)->isZero())
            return FunctionX::differentiateWRT(variable);
        // Only varying the exponent requires the symbolic parameter formula.
        // Coordinate-only derivatives keep their coefficient and power together
        // so zero falling factors cancel before a singular power is evaluated.
        auto factors = std::make_shared<std::vector<Symsptr>>();
        for (size_t i = 0; i < order_; ++i)
            factors->push_back(Symbolic::sum(parameter_, sptrConstant(-static_cast<double>(i))));
        auto power = Symbolic::sum(parameter_, sptrConstant(-static_cast<double>(order_)));
        factors->push_back(Power::With(xx, power));
        return std::make_shared<Product>(factors)->differentiateWRT(variable);
    }
    Symsptr copyWith(Symsptr argument) override
    { return std::make_shared<ConstantPowerDerivative>(argument, exponent_, order_, parameter_); }
    Symsptr clonesptr() override { return std::make_shared<ConstantPowerDerivative>(*this); }
    std::ostream& printOn(std::ostream& stream) const override
    { return stream << "powerDerivative(" << *xx << "," << exponent_ << "," << order_ << ")"; }
private:
    double exponent_;
    size_t order_;
    Symsptr parameter_;
};
}

bool MbD::detail::powerDerivativeValue(const Symsptr& expression, ScaledNumber& result)
{
    auto derivative = std::dynamic_pointer_cast<ConstantPowerDerivative>(expression);
    if (!derivative) return false;
    result = derivative->scaledValue();
    return true;
}

Symsptr MbD::detail::powerDerivativeParameter(const Symsptr& expression)
{
    auto derivative = std::dynamic_pointer_cast<ConstantPowerDerivative>(expression);
    return derivative ? derivative->parameter() : nullptr;
}

Power::Power(Symsptr bse, Symsptr ex) : FunctionXY(bse, ex)
{
}

std::shared_ptr<Power> Power::With()
{
    auto inst = std::make_shared<Power>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Power> Power::With(Symsptr base, Symsptr exp)
{
    auto inst = std::make_shared<Power>(base, exp);
    inst->initialize();
    return inst;
}

Symsptr Power::differentiateWRTx()
{
    requireOperands();
    if (std::dynamic_pointer_cast<Constant>(y)) {
        const auto exponent = y->getValue();
        if (exponent == 0.0) return sptrConstant(0.0);
        if (exponent == 1.0) return sptrConstant(1.0);
        return std::make_shared<ConstantPowerDerivative>(x, exponent);
    }
    if (y->isConstant()) {
        return std::make_shared<ConstantPowerDerivative>(x, y->getValue(), 1, y);
    }
    return detail::quotient(std::make_shared<Product>(y, clonesptr()), x);
}

Symsptr Power::differentiateWRTy()
{
    requireOperands();
    auto lnterm = std::make_shared<Ln>(x);
    auto deriv = std::make_shared<Product>(clonesptr(), lnterm);
    return deriv;
}

void Power::requireOperands() const
{
    if (!x || !y) throw SimulationStoppingError("Power requires a base and exponent.");
}

Symsptr Power::differentiateWRT(Symsptr var)
{
    requireOperands();
    if (this == var.get()) return sptrConstant(1.0);
    auto operands = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{x, y});
    // Constant exponents avoid logarithms, including integer powers at x <= 0.
    if (auto literal = std::dynamic_pointer_cast<Constant>(y); literal && literal->isZero()) return sptrConstant(0.0);
    auto dx = x->differentiateWRT(var);
    operands->push_back(dx);
    dx = simplifyPreserving(dx, var, operands);
    Symsptr result;
    if (!dx->isZero()) result = std::make_shared<Product>(differentiateWRTx(), dx);
    auto coordinate = std::make_shared<std::unordered_set<Symsptr>>();
    coordinate->insert(var);
    if (!y->isConstant() || detail::containsProtected(y, coordinate)) {
        auto dy = y->differentiateWRT(var);
        operands->push_back(dy);
        dy = simplifyPreserving(dy, var, operands);
        if (!dy->isZero()) {
            Symsptr term = std::make_shared<Product>(differentiateWRTy(), dy);
            result = result ? std::make_shared<Sum>(result, term) : term;
        }
    }
    return result ? simplifyPreserving(result, var, operands) : sptrConstant(0.0);
}

Symsptr Power::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    requireOperands();
    if (set->count(sptr)) return sptr;
    auto exponent = set->count(y) ? y : y->expandUntil(y, set);
    if (!set->count(exponent)) exponent = exponent->simplifyUntil(exponent, set);
    if (exponent->isZero()) return sptrConstant(1.0);
    return With(set->count(x) ? x : x->expandUntil(x, set), exponent);
}

Symsptr Power::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    requireOperands();
    if (set->count(sptr)) return sptr;
    auto exponent = set->count(y) ? y : y->simplifyUntil(y, set);
    // The x^0 convention is 1, including at x = 0; do not evaluate discarded x.
    if (exponent->isZero()) return sptrConstant(1.0);
    auto base = set->count(x) ? x : x->simplifyUntil(x, set);
    // Keep the finite-base contract for live operands, including x^1.
    auto result = With(base, exponent);
    if (result->isConstant() && !detail::containsProtected(result, set)) {
        const auto value = detail::evaluateCompensated(result);
        if (value.canFold()) return sptrConstant(value.value());
    }
    return result;
}

Symsptr Power::clonesptr()
{
    return std::make_shared<Power>(*this);
}

void Power::createMbD()
{
    requireOperands();
    x->createMbD(); y->createMbD();
}

void Power::useUniqueDispIeJeO()
{
    requireOperands();
    x->useUniqueDispIeJeO(); y->useUniqueDispIeJeO();
}

void Power::useUniqueDispIeJeKe()
{
    requireOperands();
    x->useUniqueDispIeJeKe(); y->useUniqueDispIeJeKe();
}

void Power::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    requireOperands();
    x->fillKineIJs(items); y->fillKineIJs(items);
}

void Power::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    requireOperands();
    x->fillKinedotIJs(items); y->fillKinedotIJs(items);
}

void Power::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    requireOperands();
    x->fillJointForces(items); y->fillJointForces(items);
}

void Power::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    requireOperands();
    x->fillJointTorques(items); y->fillJointTorques(items);
}

double Power::getValue()
{
    requireOperands();
    const auto exponent = y->getValue();
    if (!std::isfinite(exponent)) throw SimulationStoppingError("Power requires a finite exponent.");
    if (y->isConstant() && exponent == 0.0) return 1.0;
    const auto base = x->getValue();
    if (!std::isfinite(base)) throw SimulationStoppingError("Power requires a finite base.");
    if ((base <= 0.0 && !y->isConstant()) ||
        (base < 0.0 && exponent != std::trunc(exponent)) ||
        (base == 0.0 && exponent < 0.0))
        throw SimulationStoppingError("Power is outside its real domain: variable exponents require a positive base; "
            "negative bases require integer exponents; zero cannot have a negative exponent.");
    const auto value = std::pow(base, exponent);
    if (!std::isfinite(value)) throw SimulationStoppingError("Power produced a nonfinite value.");
    return value;
}

std::ostream& Power::printOn(std::ostream& stream) const
{
    requireOperands();
    return stream << "(" << *x << ")^(" << *y << ")";
}
