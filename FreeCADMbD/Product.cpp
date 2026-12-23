/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <iterator>

#include "Product.h"
#include "Sum.h"
#include "Constant.h"
#include "Integral.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"
#include "Polynomial.h"

using namespace MbD;

std::shared_ptr<Product> Product::With()
{
    auto inst = std::make_shared<Product>();
    inst->initialize();
    return inst;
}

Symsptr Product::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    //"Apply chain rule of differentiation."
    //    "(xyz)' := x'yz + xy'z + xyz'."

    auto derivatives = std::make_shared<std::vector<Symsptr>>();
    for (const auto term : *terms) {
        auto deriv = term->differentiateWRT(var);
        derivatives->push_back(deriv);
    }
    auto operands = std::make_shared<std::vector<Symsptr>>(*terms);
    operands->insert(operands->end(), derivatives->begin(), derivatives->end());
    auto derivativeTerms = std::make_shared<std::vector<Symsptr>>();
    for (size_t i = 0; i < terms->size(); i++)
    {
        auto derivative = derivatives->at(i);
        auto newTermFunctions = std::make_shared<std::vector<Symsptr>>(*terms);
        newTermFunctions->at(i) = derivative;
        auto newTerm = std::make_shared<Product>();
        newTerm->terms = newTermFunctions;
        derivativeTerms->push_back(simplifyPreserving(newTerm, var, operands));
    }
    auto answer = std::make_shared<Sum>();
    answer->terms = derivativeTerms;
    operands->insert(operands->end(), derivativeTerms->begin(), derivativeTerms->end());
    return simplifyPreserving(answer, var, operands);
}

Symsptr Product::integrateWRT(Symsptr var)
{
    if (this == var.get()) {
        auto answer = std::make_shared<Integral>();
        answer->xx = var; answer->integrand = var;
        answer->expression = Polynomial::With(var,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5}));
        return answer;
    }
    auto simple = simplifyPreserving(clonesptr(), var, terms);
    if (!simple->isProduct()) return simple->integrateWRT(var);
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = simple;
    if (detail::independentOf(simple, var)) {
        answer->expression = Symbolic::times(simple, var);
        return answer;
    }
    auto newTerms = std::make_shared<std::vector<Symsptr>>();
    auto constants = std::make_shared<std::vector<Symsptr>>();
    for (const auto term : *simple->getTerms()) {
        if (detail::independentOf(term, var)) {
            constants->push_back(term);
        }
        else {
            newTerms->push_back(term);
        }
    }
    // General products require integration rules beyond constant scaling.
    if (newTerms->size() != 1)
        throw SimulationStoppingError("Symbolic product integration requires exactly one nonconstant factor.");
    Symsptr soleIntegral = newTerms->front() == var ?
        Polynomial::With(var, std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5})) :
        newTerms->front()->integrateWRT(var);
    auto integral = std::make_shared<Product>(constants);
    integral->terms->push_back(soleIntegral);
    auto operands = std::make_shared<std::vector<Symsptr>>(*constants);
    operands->push_back(soleIntegral);
    answer->expression = simplifyPreserving(integral, var, operands);
    return answer;
}

Symsptr Product::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [sptr](Symsptr sym) {return sptr.get() == sym.get(); });
    if (itr != set->end()) {
        return sptr;
    }
    auto sumTerms = std::make_shared<std::vector<Symsptr>>();
    auto productTerms = std::make_shared<std::vector<Symsptr>>();
    for (const auto term : *terms) {
        auto newTerm = set->count(term) ? term : term->expandUntil(term, set);
        if (newTerm->isSum()) {
            sumTerms->push_back(newTerm);
        }
        else if (newTerm->isProduct() && !set->count(newTerm)) {
            productTerms->insert(productTerms->end(), newTerm->getTerms()->begin(), newTerm->getTerms()->end());
        }
        else {
            productTerms->push_back(newTerm);
        }
    }
    auto factor = std::make_shared<Product>();
    factor->terms = productTerms;
    //sumOfProductsOfSums = (a + b + ...)*(c + d + ...)
    Symsptr sumOfProductsOfSums = std::make_shared<Sum>(sptrConstant(1));
    for (const auto term : *sumTerms) {
        sumOfProductsOfSums = Symbolic::times(sumOfProductsOfSums, term);
    }
    return Symbolic::times(factor, sumOfProductsOfSums);
}

Symsptr Product::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [this](Symsptr sym) {return this == (sym.get()); });
    if (itr != set->end()) {
        return sptr;
    }
    auto newTerms = std::make_shared<std::vector<Symsptr>>();
    auto allTerms = std::make_shared<std::vector<Symsptr>>();
    detail::CompensatedNumber accumulated(1.0);
    for (const auto term : *terms) {
        auto newTerm = set->count(term) ? term : term->simplifyUntil(term, set);
        allTerms->push_back(newTerm);
        if (newTerm->isConstant() && !detail::containsProtected(newTerm, set)) {
            accumulated = accumulated * detail::evaluateCompensated(newTerm);
        }
        else {
            newTerms->push_back(newTerm);
        }
    }
    if (!accumulated.canFold()) return std::make_shared<Product>(allTerms);
    const double factor = accumulated.value();
    if (factor == 0.0) {
        return sptrConstant(0.0);
    }
    if (factor != 1.0) {
        newTerms->insert(newTerms->begin(), sptrConstant(factor));
    }
    auto newSize = newTerms->size();
    if (newSize == 0) {
        return sptrConstant(1.0);
    }
    else if (newSize == 1) {
        return newTerms->at(0);
    }
    else {
        auto answer = std::make_shared<Product>();
        answer->terms = newTerms;
        return answer;
    }
}

std::ostream& Product::printOn(std::ostream& s) const
{
    if (terms->empty()) return s << "1";
    s << "(";
    s << *(terms->at(0));
    for (size_t i = 1; i < terms->size(); i++)
    {
        s << "*" << *(terms->at(i));
    }
    s << ")";
    return s;
}

bool Product::isProduct()
{
    return true;
}

double Product::getValue()
{
    detail::CompensatedNumber answer(1.0);
    for (const auto& term : *terms) answer = answer * detail::evaluateCompensated(term);
    return answer.value();
}

Symsptr Product::clonesptr()
{
    return std::make_shared<Product>(terms);
}
