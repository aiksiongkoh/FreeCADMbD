/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "Abs.h"
#include "Constant.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"
#include "PiecewiseFunction.h"
#include "Polynomial.h"

using namespace MbD;

namespace {
// The derivative is sign(x) away from zero. Evaluating it directly avoids
// overflow from forming 1/abs(x), especially for subnormal arguments.
class AbsDerivative : public FunctionX
{
public:
    explicit AbsDerivative(Symsptr argument) : FunctionX(argument) {}

    double getValue() override
    {
        const auto value = detail::evaluateScaled(xx);
        if (!value.isFinite() || value.isZero())
            throw SimulationStoppingError("Absolute-value derivative requires a finite, nonzero argument.");
        return std::copysign(1.0, value.value());
    }

    Symsptr differentiateWRTx() override { return sptrConstant(0.0); }
    Symsptr integrateWRTx() override { return Abs::With(xx); }
    Symsptr copyWith(Symsptr argument) override { return std::make_shared<AbsDerivative>(argument); }
    Symsptr clonesptr() override { return std::make_shared<AbsDerivative>(*this); }
    std::ostream& printOn(std::ostream& stream) const override { return stream << "sign(" << *xx << ")"; }
};
}

Symsptr MbD::detail::absDerivativeArgument(const Symsptr& expression)
{
    auto derivative = std::dynamic_pointer_cast<AbsDerivative>(expression);
    return derivative ? derivative->xx : nullptr;
}

Abs::Abs(Symsptr arg) : FunctionX(arg)
{
    //Do nothing.
}

std::shared_ptr<Abs> Abs::With()
{
    auto inst = std::make_shared<Abs>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Abs> Abs::With(Symsptr arg)
{
    auto inst = std::make_shared<Abs>(arg);
    inst->initialize();
    return inst;
}

double Abs::getValue()
{
    return std::abs(detail::evaluateScaled(xx).value());
}

Symsptr Abs::copyWith(Symsptr arg)
{
    return Abs::With(arg);
}

Symsptr Abs::differentiateWRTx()
{
    return std::make_shared<AbsDerivative>(xx);
}

Symsptr Abs::integrateWRTx()
{
    // The piecewise polynomial has derivative |x| even at zero. Building
    // x*abs(x)/2 directly would retain an undefined sign(0) in its derivative.
    auto negative = Polynomial::With(xx,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, -.5}));
    auto positive = Polynomial::With(xx,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5}));
    return PiecewiseFunction::With(xx,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{negative, positive}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{sptrConstant(0)}));
}

Symsptr Abs::clonesptr()
{
    return std::make_shared<Abs>(*this);
}

std::ostream& Abs::printOn(std::ostream& s) const
{
    s << "abs(" << *xx << ")";
    return s;
}
