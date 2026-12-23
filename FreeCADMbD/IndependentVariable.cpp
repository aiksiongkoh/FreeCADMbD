/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "IndependentVariable.h"
#include "Constant.h"
#include "Integral.h"
#include "Polynomial.h"

using namespace MbD;

std::shared_ptr<IndependentVariable> IndependentVariable::With()
{
    auto inst = std::make_shared<IndependentVariable>();
    inst->initialize();
    return inst;
}

Symsptr IndependentVariable::differentiateWRT(Symsptr var)
{
    if (this == var.get()) {
        return sptrConstant(1.0);
    }
    else {
        return sptrConstant(0.0);
    }
}

Symsptr IndependentVariable::integrateWRT(Symsptr var)
{
    if (this != var.get()) return Symbolic::integrateWRT(var);
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = var;
    answer->expression = Polynomial::With(var,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5}));
    return answer;
}
