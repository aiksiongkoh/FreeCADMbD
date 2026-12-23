/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <sstream>
#include <string>

#include "Sum.h"
#include "Constant.h"
#include "Integral.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"
#include "Polynomial.h"

using namespace MbD;

std::shared_ptr<Sum> Sum::With()
{
    auto inst = std::make_shared<Sum>();
    inst->initialize();
    return inst;
}

Symsptr Sum::parseExpression(std::string& expression)
{
    std::istringstream iss(expression);
    auto sum = std::make_shared<Sum>();
    sum->parse(iss);
    return sum->simplified(sum);
}

void Sum::parse(std::istringstream& iss)
{
    iss >> std::ws;
    char c = iss.peek();
    if (c == '+') {
        parsePlusTerm(iss);
    }
    else    if (c == '-') {
        parseMinusTerm(iss);
    }
    else {
        parseTerm(iss);
    }
}

void Sum::parseTerm(std::istringstream&)
{
    throw SimulationStoppingError("To be implemented.");
}

void Sum::parsePlusTerm(std::istringstream&)
{
    throw SimulationStoppingError("Legacy Sum parsing is incomplete; use SymbolicParser.");
}

void Sum::parseMinusTerm(std::istringstream&)
{
    throw SimulationStoppingError("To be implemented.");
}

Symsptr Sum::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [sptr](Symsptr sym) {return sptr.get() == sym.get(); });
    if (itr != set->end()) {
        return sptr;
    }
    auto newTerms = std::make_shared<std::vector<Symsptr>>();
    for (const auto term : *terms) {
        auto newTerm = set->count(term) ? term : term->expandUntil(term, set);
        if (newTerm->isSum() && !set->count(newTerm)) {
            newTerms->insert(newTerms->end(), newTerm->getTerms()->begin(), newTerm->getTerms()->end());
        }
        else {
            newTerms->push_back(newTerm);
        }
    }
    auto newSize = newTerms->size();
    if (newSize == 0) {
        return sptrConstant(0.0);
    }
    else if (newSize == 1) {
        return newTerms->at(0);
    }
    else {
        auto answer = std::make_shared<Sum>();
        answer->terms = newTerms;
        return answer;
    }
}

Symsptr Sum::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    auto itr = std::find_if(set->begin(), set->end(), [this](Symsptr sym) {return this == (sym.get()); });
    if (itr != set->end()) {
        return sptr;
    }
    auto newTerms = std::make_shared<std::vector<Symsptr>>();
    auto allTerms = std::make_shared<std::vector<Symsptr>>();
    detail::CompensatedNumber accumulated;
    for (const auto term : *terms) {
        auto newTerm = set->count(term) ? term : term->simplifyUntil(term, set);
        allTerms->push_back(newTerm);
        if (newTerm->isConstant() && !detail::containsProtected(newTerm, set)) {
            accumulated = accumulated + detail::evaluateCompensated(newTerm);
        }
        else {
            newTerms->push_back(newTerm);
        }
    }
    if (!accumulated.canFold()) return std::make_shared<Sum>(allTerms);
    const double constant = accumulated.value();
    if (newTerms->size() == 0 && constant == 0.0) {
        return sptrConstant(0.0);
    }
    if (constant != 0.0) {
        newTerms->insert(newTerms->begin(), sptrConstant(constant));
    }
    if (newTerms->size() == 1) {
        return newTerms->at(0);
    }
    auto answer = std::make_shared<Sum>();
    answer->terms = newTerms;
    return answer;
}

bool Sum::isSum()
{
    return true;
}

double Sum::getValue()
{
    detail::CompensatedNumber answer;
    for (const auto& term : *terms) answer = answer + detail::evaluateCompensated(term);
    return answer.value();
}

Symsptr Sum::clonesptr()
{
    return std::make_shared<Sum>(terms);
}

Symsptr Sum::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    auto derivatives = std::make_shared<std::vector<Symsptr>>();
    for (const auto term : *terms) {
        auto deriv = term->differentiateWRT(var);
        derivatives->push_back(deriv);
    }
    auto answer = std::make_shared<Sum>();
    answer->terms = derivatives;
    auto operands = std::make_shared<std::vector<Symsptr>>(*terms);
    operands->insert(operands->end(), derivatives->begin(), derivatives->end());
    return simplifyPreserving(answer, var, operands);
}

Symsptr Sum::integrateWRT(Symsptr var)
{
    if (this == var.get()) {
        auto answer = std::make_shared<Integral>();
        answer->xx = var; answer->integrand = var;
        answer->expression = Polynomial::With(var,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, .5}));
        return answer;
    }
    auto simple = simplifyPreserving(clonesptr(), var, terms);
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = simple;
    if (simple->isSum()) {
        auto newTerms = simple->getTerms();
        auto integrals = std::make_shared<std::vector<Symsptr>>(newTerms->size());
        std::transform(newTerms->begin(),
            newTerms->end(),
            integrals->begin(),
            [var](Symsptr term) { return term->integrateWRT(var); }
        );
        auto sum = std::make_shared<Sum>();
        sum->terms = integrals;
        answer->expression = simplifyPreserving(sum, var, integrals);
    }
    else {
        answer->expression = simple->integrateWRT(var);
    }
    return answer;
}

std::ostream& Sum::printOn(std::ostream& s) const
{
    if (terms->empty()) return s << "0";
    s << "(";
    s << *(terms->at(0));
    for (size_t i = 1; i < terms->size(); i++)
    {
        s << " + " << *(terms->at(i));
    }
    s << ")";
    return s;
}
