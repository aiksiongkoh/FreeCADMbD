/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "PiecewiseFunction.h"
#include "Integral.h"
#include "Constant.h"
#include "Negative.h"
#include "Polynomial.h"
#include "Power.h"
#include "Product.h"
#include "Sum.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

namespace {
void validatePiecewise(Symsptr variable, const vecSymsptr& branches, const vecSymsptr& transitions)
{
    if (!variable || !branches || !transitions || branches->empty() || branches->size() != transitions->size() + 1 ||
        std::any_of(branches->begin(), branches->end(), [](const Symsptr& branch) { return !branch; }) ||
        std::any_of(transitions->begin(), transitions->end(), [](const Symsptr& transition) { return !transition; }))
        throw SimulationStoppingError("Piecewise function requires a variable and one more valid branch than transitions.");
    for (size_t i = 0; i < transitions->size(); ++i) {
        const auto& transition = transitions->at(i);
        if (transition->isConstant() && !std::isfinite(transition->getValue()))
            throw SimulationStoppingError("Piecewise transitions must be finite.");
        if (i && transition->isConstant() && transitions->at(i - 1)->isConstant() &&
            transitions->at(i - 1)->getValue() >= transition->getValue())
            throw SimulationStoppingError("Piecewise transitions must be strictly increasing.");
    }
}

// Rebuild the existing primitive objects at a boundary without changing the
// integration variable. Independent parameters keep their original identity.
Symsptr primitiveAtBoundary(Symsptr expression, Symsptr variable, Symsptr boundary)
{
    if (expression == variable) return boundary;
    if (expression->isConstant() && detail::independentOf(expression, variable)) return expression;
    if (detail::isQuotient(expression)) {
        auto terms = expression->getTerms();
        auto numerator = primitiveAtBoundary(terms->at(0), variable, boundary);
        auto denominator = primitiveAtBoundary(terms->at(1), variable, boundary);
        if (numerator == terms->at(0) && denominator == terms->at(1)) return expression;
        return detail::quotient(numerator, denominator);
    }
    if (auto integral = std::dynamic_pointer_cast<Integral>(expression)) {
        auto body = primitiveAtBoundary(integral->expression, variable, boundary);
        auto constant = primitiveAtBoundary(integral->integrationConstant, variable, boundary);
        if (body == integral->expression && constant == integral->integrationConstant) return expression;
        return Symbolic::sum(body, constant);
    }
    if (expression->isSum() || expression->isProduct()) {
        auto terms = std::make_shared<std::vector<Symsptr>>();
        bool changed = false;
        for (const auto& term : *expression->getTerms()) {
            auto replacement = primitiveAtBoundary(term, variable, boundary);
            changed = changed || replacement != term;
            terms->push_back(replacement);
        }
        if (!changed) return expression;
        if (expression->isSum()) return std::make_shared<Sum>(terms);
        return std::make_shared<Product>(terms);
    }
    if (auto polynomial = std::dynamic_pointer_cast<Polynomial>(expression)) {
        auto coefficients = std::make_shared<std::vector<Symsptr>>();
        bool changed = false;
        for (const auto& coefficient : *polynomial->coeffs) {
            auto replacement = primitiveAtBoundary(coefficient, variable, boundary);
            changed = changed || replacement != coefficient;
            coefficients->push_back(replacement);
        }
        auto argument = primitiveAtBoundary(polynomial->xx, variable, boundary);
        if (!changed && argument == polynomial->xx) return expression;
        return Polynomial::With(argument, coefficients);
    }
    if (auto power = std::dynamic_pointer_cast<Power>(expression)) {
        auto base = primitiveAtBoundary(power->x, variable, boundary);
        auto exponent = primitiveAtBoundary(power->y, variable, boundary);
        if (base == power->x && exponent == power->y) return expression;
        return Power::With(base, exponent);
    }
    if (auto piecewise = std::dynamic_pointer_cast<PiecewiseFunction>(expression)) {
        auto branches = std::make_shared<std::vector<Symsptr>>();
        auto transitions = std::make_shared<std::vector<Symsptr>>();
        bool changed = false;
        for (const auto& branch : *piecewise->functions) {
            auto replacement = primitiveAtBoundary(branch, variable, boundary);
            changed = changed || replacement != branch;
            branches->push_back(replacement);
        }
        for (const auto& transition : *piecewise->transitions) {
            auto replacement = primitiveAtBoundary(transition, variable, boundary);
            changed = changed || replacement != transition;
            transitions->push_back(replacement);
        }
        auto argument = primitiveAtBoundary(piecewise->xx, variable, boundary);
        if (!changed && argument == piecewise->xx) return expression;
        return PiecewiseFunction::With(argument, branches, transitions);
    }
    auto derivative = expression->differentiateWRT(variable);
    if (derivative->simplified(derivative)->isZero()) return expression;
    if (auto unary = std::dynamic_pointer_cast<FunctionX>(expression))
        return unary->copyWith(primitiveAtBoundary(unary->xx, variable, boundary));
    throw SimulationStoppingError("Piecewise integration cannot evaluate this primitive symbolically at a transition.");
}
}

PiecewiseFunction::PiecewiseFunction(Symsptr var, std::shared_ptr<std::vector<Symsptr>> funcs, std::shared_ptr<std::vector<Symsptr>> trans)
{
    validatePiecewise(var, funcs, trans);
    xx = var;
    functions->clear();
    functions->insert(functions->end(), funcs->begin(), funcs->end());
    transitions->clear();
    transitions->insert(transitions->end(), trans->begin(), trans->end());
}

std::shared_ptr<PiecewiseFunction> PiecewiseFunction::With()
{
    auto inst = std::make_shared<PiecewiseFunction>();
    inst->initialize();
    return inst;
}

std::shared_ptr<PiecewiseFunction> PiecewiseFunction::With(Symsptr var, std::shared_ptr<std::vector<Symsptr>> funcs, std::shared_ptr<std::vector<Symsptr>> trans)
{
    auto inst = std::make_shared<PiecewiseFunction>(var, funcs, trans);
    inst->initialize();
    return inst;
}

Symsptr PiecewiseFunction::withBranches(const std::shared_ptr<std::vector<Symsptr>>& branches)
{
    auto result = With(xx, branches, transitions);
    result->segment = segment;
    return result;
}

Symsptr PiecewiseFunction::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto expansions = std::make_shared<std::vector<Symsptr>>(functions->size());
    std::transform(functions->begin(),
        functions->end(),
        expansions->begin(),
        [&](auto func) { return func->expandUntil(func, set); }
    );
    return withBranches(expansions);
}

Symsptr PiecewiseFunction::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto simplifications = std::make_shared<std::vector<Symsptr>>(functions->size());
    std::transform(functions->begin(),
        functions->end(),
        simplifications->begin(),
        [&](auto func) { return func->simplifyUntil(func, set); }
    );
    return withBranches(simplifications);
}

Symsptr PiecewiseFunction::differentiateWRTx()
{
    return differentiateWRT(xx);
}

Symsptr PiecewiseFunction::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    // Ordinary branch derivatives, away from transition discontinuities.
    auto derivatives = std::make_shared<std::vector<Symsptr>>(functions->size());
    std::transform(functions->begin(),
        functions->end(),
        derivatives->begin(),
        [&](auto func) { return func->differentiateWRT(var); }
    );
    if (std::all_of(derivatives->begin(), derivatives->end(),
        [](const Symsptr& derivative) { return derivative->isZero(); }))
        return sptrConstant(0.0);
    return withBranches(derivatives);
}

Symsptr PiecewiseFunction::integrateWRT(Symsptr var)
{
    if (xx != var)
        throw SimulationStoppingError("Piecewise integration requires its stored variable.");
    for (const auto& transition : *transitions) {
        if (!detail::independentOf(transition, var))
            throw SimulationStoppingError("Piecewise integration requires transitions independent of the integration variable.");
    }
    auto simple = simplified();
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = simple;
    auto integrals = std::make_shared<std::vector<Symsptr>>();
    for (const auto func : *functions) {
        integrals->push_back(func->integrateWRT(var));
    }
    for (size_t i = 0; i < transitions->size(); i++)
    {
        auto left = primitiveAtBoundary(integrals->at(i), var, transitions->at(i));
        auto right = primitiveAtBoundary(integrals->at(i + 1), var, transitions->at(i));
        // Retain eager rejection of statically singular boundaries without
        // sampling live parameters or rebuilding independent parameter nodes.
        for (const auto& value : {left, right})
            if (value->isConstant() && !std::isfinite(value->getValue()))
                throw SimulationStoppingError("Piecewise primitive requires finite boundary values.");
        auto correction = Symbolic::sum(left, Negative::With(right));
        auto corrected = Symbolic::sum(integrals->at(i + 1), correction);
        // Each primitive already preserves its operands. Rebuilding it here
        // would erase composite parameters needed by later partial derivatives.
        integrals->at(i + 1) = corrected;
    }
    answer->expression = std::make_shared<PiecewiseFunction>(var, integrals, transitions);
    return answer;
}

double PiecewiseFunction::getValue()
{
    return selectedBranch()->getValue();
}

Symsptr PiecewiseFunction::selectedBranch()
{
    auto xval = xx->getValue();
    if (!std::isfinite(xval))
        throw SimulationStoppingError("Piecewise evaluation requires a finite coordinate.");
    // Live transitions must satisfy the same invariant as constant ones.
    // Validate every transition before selecting or evaluating a branch.
    std::vector<double> values;
    values.reserve(transitions->size());
    for (const auto& transition : *transitions) {
        const double value = transition->getValue();
        if (!std::isfinite(value) || (!values.empty() && !(values.back() < value)))
            throw SimulationStoppingError("Piecewise transitions must be finite and strictly increasing.");
        values.push_back(value);
    }
    for (const auto& bound : {segment->start, segment->end})
        if (bound && xval == bound->argument) return functions->at(bound->branch);
    for (size_t i = 0; i < transitions->size(); i++)
    {
        if (xval < values.at(i)) {
            return functions->at(i);
        }
    }
    return functions->back();
}

void PiecewiseFunction::arguments(Symsptr args)
{
    auto array = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!array || !array->terms || array->terms->size() != 3)
        throw SimulationStoppingError("Piecewise function requires exactly three operands.");
    auto branches = std::dynamic_pointer_cast<FunctionWithManyArgs>(array->terms->at(1));
    auto boundaries = std::dynamic_pointer_cast<FunctionWithManyArgs>(array->terms->at(2));
    if (!branches || !boundaries)
        throw SimulationStoppingError("Piecewise function requires branch and transition lists.");
    auto variable = array->terms->at(0);
    validatePiecewise(variable, branches->terms, boundaries->terms);
    auto newBranches = std::make_shared<std::vector<Symsptr>>(*branches->terms);
    auto newTransitions = std::make_shared<std::vector<Symsptr>>(*boundaries->terms);
    xx = variable;
    functions = newBranches;
    transitions = newTransitions;
}

Symsptr PiecewiseFunction::clonesptr()
{
    return std::make_shared<PiecewiseFunction>(*this);
}

bool PiecewiseFunction::isConstant()
{
    return xx->isConstant() &&
        std::all_of(functions->begin(), functions->end(), [](const Symsptr& branch) { return branch->isConstant(); }) &&
        std::all_of(transitions->begin(), transitions->end(), [](const Symsptr& transition) { return transition->isConstant(); });
}

void PiecewiseFunction::createMbD()
{
    xx->createMbD();
    for (const auto& branch : *functions) branch->createMbD();
    for (const auto& transition : *transitions) transition->createMbD();
}

void PiecewiseFunction::useUniqueDispIeJeO()
{
    xx->useUniqueDispIeJeO();
    for (const auto& branch : *functions) branch->useUniqueDispIeJeO();
    for (const auto& transition : *transitions) transition->useUniqueDispIeJeO();
}

void PiecewiseFunction::useUniqueDispIeJeKe()
{
    xx->useUniqueDispIeJeKe();
    for (const auto& branch : *functions) branch->useUniqueDispIeJeKe();
    for (const auto& transition : *transitions) transition->useUniqueDispIeJeKe();
}

void PiecewiseFunction::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKineIJs(items);
    for (const auto& branch : *functions) branch->fillKineIJs(items);
    for (const auto& transition : *transitions) transition->fillKineIJs(items);
}

void PiecewiseFunction::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKinedotIJs(items);
    for (const auto& branch : *functions) branch->fillKinedotIJs(items);
    for (const auto& transition : *transitions) transition->fillKinedotIJs(items);
}

void PiecewiseFunction::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointForces(items);
    for (const auto& branch : *functions) branch->fillJointForces(items);
    for (const auto& transition : *transitions) transition->fillJointForces(items);
}

void PiecewiseFunction::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointTorques(items);
    for (const auto& branch : *functions) branch->fillJointTorques(items);
    for (const auto& transition : *transitions) transition->fillJointTorques(items);
}

std::ostream& PiecewiseFunction::printOn(std::ostream& s) const
{
    s << "PiecewiseFunction(";
    if (xx) s << *xx;
    else s << "<unbound>";
    s << ", " << std::endl;
    s << "functions{" << std::endl;
    for (size_t i = 0; i < functions->size(); i++)
    {
        s << *functions->at(i) << std::endl;
    }
    s << "}, " << std::endl;
    s << "transitions{" << std::endl;
    for (size_t i = 0; i < transitions->size(); i++)
    {
        s << *transitions->at(i) << std::endl;
    }
    s << "})" << std::endl;
    return s;
}
