/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "Exponential.h"
#include "SimulationStoppingError.h"

using namespace MbD;

Exponential::Exponential(Symsptr arg) : FunctionX(arg)
{
    if (!xx) throw SimulationStoppingError("Exponential requires an argument.");
}

std::shared_ptr<Exponential> Exponential::With()
{
    auto inst = std::make_shared<Exponential>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Exponential> Exponential::With(Symsptr arg)
{
    auto inst = std::make_shared<Exponential>(arg);
    inst->initialize();
    return inst;
}

double Exponential::getValue()
{
    const double argument = xx->getValue();
    if (!std::isfinite(argument)) throw SimulationStoppingError("Exponential requires a finite argument.");
    const double value = std::exp(argument);
    if (!std::isfinite(value)) throw SimulationStoppingError("Exponential produced a nonfinite value.");
    return value;
}

Symsptr Exponential::clonesptr()
{
    return std::make_shared<Exponential>(*this);
}

Symsptr Exponential::differentiateWRTx()
{
    return clonesptr();
}

Symsptr Exponential::copyWith(Symsptr arg)
{
    return Exponential::With(arg);
}

std::ostream& Exponential::printOn(std::ostream& s) const
{
    s << "exp(" << *xx << ")";
    return s;
}
