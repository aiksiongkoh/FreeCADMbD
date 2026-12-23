/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "Ln.h"
#include "Reciprocal.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

namespace {
class LnDerivative : public FunctionX {
public:
    explicit LnDerivative(Symsptr argument, size_t order = 1) : FunctionX(argument), order_(order) {}
    detail::ScaledNumber scaledValue()
    {
        const double value = xx->getValue();
        if (!(value > 0.0) || !std::isfinite(value))
            throw SimulationStoppingError("Real logarithm derivative requires a positive, finite argument.");
        const detail::ScaledNumber argument(value);
        auto result = detail::ScaledNumber(1) / argument;
        for (size_t i = 1; i < order_; ++i)
            result = result * detail::ScaledNumber(-static_cast<double>(i)) / argument;
        return result;
    }
    double getValue() override { return scaledValue().value(); }
    Symsptr differentiateWRTx() override
    {
        if (order_ == std::numeric_limits<size_t>::max())
            throw SimulationStoppingError("Logarithm derivative order exceeds the representable range.");
        return std::make_shared<LnDerivative>(xx, order_ + 1);
    }
    Symsptr copyWith(Symsptr argument) override { return std::make_shared<LnDerivative>(argument, order_); }
    Symsptr clonesptr() override { return std::make_shared<LnDerivative>(*this); }
    std::ostream& printOn(std::ostream& stream) const override
    { return stream << "lnDerivative(" << *xx << "," << order_ << ")"; }
private:
    size_t order_;
};
}

bool MbD::detail::lnDerivativeValue(const Symsptr& expression, ScaledNumber& result)
{
    auto derivative = std::dynamic_pointer_cast<LnDerivative>(expression);
    if (!derivative) return false;
    result = derivative->scaledValue();
    return true;
}

Ln::Ln(Symsptr arg) : FunctionX(arg)
{
    if (!xx) throw SimulationStoppingError("Logarithm requires an argument.");
}

std::shared_ptr<Ln> Ln::With()
{
    auto inst = std::make_shared<Ln>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Ln> Ln::With(Symsptr arg)
{
    auto inst = std::make_shared<Ln>(arg);
    inst->initialize();
    return inst;
}

double Ln::getValue()
{
    const auto value = xx->getValue();
    if (!(value > 0.0) || !std::isfinite(value))
        throw SimulationStoppingError("Real logarithm requires a positive, finite argument.");
    return std::log(value);
}

Symsptr Ln::copyWith(Symsptr arg)
{
    return Ln::With(arg);
}

Symsptr Ln::differentiateWRTx()
{
    return std::make_shared<LnDerivative>(xx);
}

Symsptr Ln::clonesptr()
{
    return std::make_shared<Ln>(*this);
}

std::ostream& Ln::printOn(std::ostream& stream) const
{
    return stream << "ln(" << *xx << ")";
}
