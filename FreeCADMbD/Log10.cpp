/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <limits>

#include "Log10.h"
#include "SimulationStoppingError.h"
#include "Constant.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

namespace {
class Log10Derivative : public FunctionX
{
public:
    explicit Log10Derivative(Symsptr argument, size_t order = 1)
        : FunctionX(argument), order_(order) {}

    detail::ScaledNumber scaledValue()
    {
        const double value = xx->getValue();
        if (!(value > 0.0) || !std::isfinite(value))
            throw SimulationStoppingError("Base-10 logarithm derivative requires a positive, finite argument.");
        detail::ScaledNumber result;
        if (order_ == 1) result = detail::ScaledNumber(1.0 / std::log(10.0)) / detail::ScaledNumber(value);
        else if (order_ == 2) result = detail::ScaledNumber(-1.0 / std::log(10.0)) / detail::ScaledNumber(value) / detail::ScaledNumber(value);
        else {
            const double order = static_cast<double>(order_);
            result = detail::scaledExponential(std::lgamma(order) - std::log(std::log(10.0)) - order * std::log(value));
            if (order_ % 2 == 0) result = detail::ScaledNumber(-1.0) * result;
        }
        return result;
    }
    double getValue() override
    {
        const double result = scaledValue().value();
        if (!std::isfinite(result))
            throw SimulationStoppingError("Base-10 logarithm derivative exceeds the representable range.");
        return result;
    }
    Symsptr differentiateWRTx() override
    {
        if (order_ == std::numeric_limits<size_t>::max())
            throw SimulationStoppingError("Base-10 logarithm derivative order exceeds the representable range.");
        return std::make_shared<Log10Derivative>(xx, order_ + 1);
    }
    Symsptr copyWith(Symsptr argument) override
    { return std::make_shared<Log10Derivative>(argument, order_); }
    Symsptr clonesptr() override { return std::make_shared<Log10Derivative>(*this); }
    std::ostream& printOn(std::ostream& stream) const override
    { return stream << "log10Derivative(" << *xx << "," << order_ << ")"; }
private:
    size_t order_;
};
}

bool MbD::detail::log10DerivativeValue(const Symsptr& expression, ScaledNumber& result)
{
    auto derivative = std::dynamic_pointer_cast<Log10Derivative>(expression);
    if (!derivative) return false;
    result = derivative->scaledValue();
    return true;
}

Log10::Log10(Symsptr arg) : FunctionX(arg)
{
    if (!xx) throw SimulationStoppingError("Base-10 logarithm requires an argument.");
}

std::shared_ptr<Log10> Log10::With()
{
    auto inst = std::make_shared<Log10>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Log10> Log10::With(Symsptr arg)
{
    auto inst = std::make_shared<Log10>(arg);
    inst->initialize();
    return inst;
}

double Log10::getValue()
{
    const double value = xx->getValue();
    if (!(value > 0.0) || !std::isfinite(value))
        throw SimulationStoppingError("Base-10 logarithm requires a positive, finite argument.");
    return std::log10(value);
}

Symsptr Log10::clonesptr()
{
    return std::make_shared<Log10>(*this);
}

Symsptr Log10::differentiateWRTx()
{
    return std::make_shared<Log10Derivative>(xx);
}

Symsptr Log10::copyWith(Symsptr arg)
{
    return Log10::With(arg);
}

std::ostream& Log10::printOn(std::ostream& s) const
{
    s << "lg(" << *xx << ")";
    return s;
}
