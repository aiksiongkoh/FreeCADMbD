/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "FunctionX.h"
#include "Constant.h"
#include "Sum.h"
#include "Arguments.h"
#include "Reciprocal.h"
#include "Integral.h"
#include "Product.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"
#include "Polynomial.h"

using namespace MbD;

std::shared_ptr<FunctionX> FunctionX::With()
{
    auto inst = std::make_shared<FunctionX>();
    inst->initialize();
    return inst;
}

void FunctionX::arguments(Symsptr args)
{
    auto arguments = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!arguments || !arguments->terms || arguments->terms->size() != 1 || !arguments->terms->front())
        throw SimulationStoppingError("A unary function requires exactly one operand.");
    xx = arguments->terms->front();
}

Symsptr FunctionX::copyWith(Symsptr)
{
    throw SimulationStoppingError("To be implemented.");
}

Symsptr FunctionX::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [sptr](Symsptr sym) {return sptr.get() == sym.get(); });
    if (itr != set->end()) return sptr;
    auto newx = set->count(xx) ? xx : xx->expandUntil(xx, set);
    auto copy = copyWith(newx);
    if (newx->isConstant() && !detail::containsProtected(copy, set)) {
        const auto value = detail::evaluateCompensated(copy);
        if (value.canFold()) return sptrConstant(value.value());
        return copy;
    }
    else {
        return copy;
    }
}

Symsptr FunctionX::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [sptr](Symsptr sym) {return sptr.get() == sym.get(); });
    if (itr != set->end()) return sptr;
    auto newx = set->count(xx) ? xx : xx->simplifyUntil(xx, set);
    auto copy = copyWith(newx);
    if (newx->isConstant() && !detail::containsProtected(copy, set)) {
        const auto value = detail::evaluateCompensated(copy);
        if (value.canFold()) return sptrConstant(value.value());
        return copy;
    }
    else {
        return copy;
    }
}

Symsptr FunctionX::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    auto operands = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{xx});
    auto dxdvar = xx->differentiateWRT(var);
    // The child has already built its derivative with its own coordinates.
    // Do not rebuild that subtree while normalizing the parent's chain rule.
    operands->push_back(dxdvar);
    dxdvar = simplifyPreserving(dxdvar, var, operands);
    // Independent arguments contribute zero, including constant boundary values
    // whose formal outer derivative is singular (for example asin(1)).
    if (dxdvar->isZero()) return sptrConstant(0.0);
    auto dfdx = differentiateWRTx();
    auto answer = std::make_shared<Product>(dfdx, dxdvar);
    return simplifyPreserving(answer, var, operands);
}

Symsptr FunctionX::integrateWRT(Symsptr var)
{
    //Integration is complex. Build up capabilities with time.
    if (this == var.get()) {
        // A wrapper selected as the formal coordinate integrates like that
        // coordinate itself, including model time with a solver-time scale.
        auto answer = std::make_shared<Integral>();
        answer->xx = var;
        answer->integrand = var;
        answer->expression = Polynomial::With(var,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5}));
        return answer;
    }
    auto stop = std::make_shared<std::unordered_set<Symsptr>>();
    stop->insert(var);
    stop->insert(xx);
    auto expanded = Symbolic::expandUntil(stop);
    auto simple = expanded->simplifyUntil(expanded, stop);
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = simple;
    // Retain the expression, including subnormal or extended intermediates.
    // Reintegrating a constant wrapper would recurse; sampling it would round.
    if (detail::independentOf(simple, var)) {
        answer->expression = Symbolic::times(simple, var);
        return answer;
    }
    if (xx == var) {
        answer->expression = integrateWRTx();
    }
    else {
        auto dxdvar = xx->differentiateWRT(var);
        const auto rate = detail::evaluateScaled(dxdvar);
        if (!detail::independentOf(dxdvar, var) || detail::mayJumpWith(xx, var) || !rate.isFinite() || rate.isZero())
            throw SimulationStoppingError("Symbolic unary integration requires a constant integrand "
                "or an affine argument with a finite, nonzero derivative.");
        auto integdx = integrateWRTx();
        auto reciprocal = std::make_shared<Reciprocal>(dxdvar);
        auto integral = Symbolic::times(integdx, reciprocal);
        answer->expression = simplifyPreserving(integral, var,
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{xx, integdx, dxdvar}));
    }
    return answer;
}

Symsptr FunctionX::differentiateWRTx()
{
    throw SimulationStoppingError("To be implemented.");
}

Symsptr FunctionX::integrateWRTx()
{
    throw SimulationStoppingError("To be implemented.");
}

void FunctionX::createMbD()
{
    xx->createMbD();
}

void FunctionX::useUniqueDispIeJeO()
{
    xx->useUniqueDispIeJeO();
}

void FunctionX::useUniqueDispIeJeKe()
{
    xx->useUniqueDispIeJeKe();
}

void FunctionX::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKineIJs(items);
}

void FunctionX::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKinedotIJs(items);
}

void FunctionX::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointForces(items);
}

void FunctionX::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointTorques(items);
}

double FunctionX::getValue()
{
    throw SimulationStoppingError("To be implemented.");
}

bool FunctionX::isConstant()
{
    return xx->isConstant();
}
