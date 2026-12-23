/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/


#include "Polynomial.h"
#include "Constant.h"
#include "Sum.h"
#include "Integral.h"
#include "Product.h"
#include "Reciprocal.h"
#include "SymbolicEvaluation.h"
#include "SimulationStoppingError.h"

using namespace MbD;

Polynomial::Polynomial(Symsptr var, std::shared_ptr<std::vector<double>> coefficients)
{
    if (!var || !coefficients || coefficients->empty())
        throw SimulationStoppingError("Polynomial requires a variable and a nonempty coefficient list.");
    xx = var;
    coeffs->resize(coefficients->size());
    std::transform(coefficients->begin(), coefficients->end(), coeffs->begin(),
        [&](auto coeff) { return sptrConstant(coeff); }
    );
}
Polynomial::Polynomial(Symsptr var, std::shared_ptr<std::vector<Symsptr>> coefficients)
{
    if (!var || !coefficients || coefficients->empty() ||
        std::any_of(coefficients->begin(), coefficients->end(), [](const Symsptr& value) { return !value; }))
        throw SimulationStoppingError("Polynomial requires a variable and a nonempty list of valid coefficients.");
    xx = var;
    coeffs->insert(coeffs->end(), coefficients->begin(), coefficients->end());
}

std::shared_ptr<Polynomial> Polynomial::With()
{
    auto inst = std::make_shared<Polynomial>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Polynomial> Polynomial::With(Symsptr var, std::shared_ptr<std::vector<double>> coeffs)
{
    auto inst = std::make_shared<Polynomial>(var, coeffs);
    inst->initialize();
    return inst;
}

std::shared_ptr<Polynomial> Polynomial::With(Symsptr var, std::shared_ptr<std::vector<Symsptr>> coeffs)
{
    auto inst = std::make_shared<Polynomial>(var, coeffs);
    inst->initialize();
    return inst;
}

Symsptr Polynomial::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto newCoeffs = std::make_shared<std::vector<Symsptr>>();
    for (size_t i = 0; i < coeffs->size(); i++)
    {
        auto coeff = coeffs->at(i);
        auto newCoeff = coeff->expandUntil(coeff, set);
        newCoeffs->push_back(newCoeff);
    }
    return Polynomial::With(xx, newCoeffs);
}

Symsptr Polynomial::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto newCoeffs = std::make_shared<std::vector<Symsptr>>();
    for (size_t i = 0; i < coeffs->size(); i++)
    {
        auto coeff = coeffs->at(i);
        auto newCoeff = coeff->simplifyUntil(coeff, set);
        newCoeffs->push_back(newCoeff);
    }
    return Polynomial::With(xx, newCoeffs);
}

Symsptr Polynomial::differentiateWRTx()
{
    return differentiateWRT(xx);
}

Symsptr Polynomial::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    auto operands = std::make_shared<std::vector<Symsptr>>(*coeffs);
    operands->push_back(xx);
    // dP/dq = sum(dc_i/dq * x^i) + sum(i*c_i*x^(i-1)) * dx/dq.
    auto coefficientDerivatives = std::make_shared<std::vector<Symsptr>>();
    bool zeroCoefficientDerivative = true;
    for (const auto& coefficient : *coeffs) {
        auto derivative = coefficient->differentiateWRT(var);
        operands->push_back(derivative);
        derivative = simplifyPreserving(derivative, var, operands);
        if (!derivative->isZero()) zeroCoefficientDerivative = false;
        coefficientDerivatives->push_back(derivative);
    }
    Symsptr result;
    if (!zeroCoefficientDerivative) result = With(xx, coefficientDerivatives);
    auto dx = xx == var ? sptrConstant(1.0) : xx->differentiateWRT(var);
    operands->push_back(dx);
    dx = simplifyPreserving(dx, var, operands);
    if (!dx->isZero() && coeffs->size() > 1) {
        auto powerCoefficients = std::make_shared<std::vector<Symsptr>>();
        bool zeroPowerDerivative = true;
        for (size_t i = 1; i < coeffs->size(); ++i) {
            Symsptr coefficient = std::make_shared<Product>(sptrConstant(static_cast<double>(i)), coeffs->at(i));
            coefficient = simplifyPreserving(coefficient, var, operands);
            if (!coefficient->isZero()) zeroPowerDerivative = false;
            powerCoefficients->push_back(coefficient);
        }
        if (!zeroPowerDerivative) {
            Symsptr term = std::make_shared<Product>(With(xx, powerCoefficients), dx);
            result = result ? std::make_shared<Sum>(result, term) : term;
        }
    }
    return result ? simplifyPreserving(result, var, operands) : sptrConstant(0.0);
}

Symsptr Polynomial::integrateWRT(Symsptr var)
{
    auto coordinateDerivative = xx == var ? sptrConstant(1.0) : xx->differentiateWRT(var);
    auto scale = detail::evaluateScaled(coordinateDerivative);
    if (!detail::independentOf(coordinateDerivative, var) || detail::mayJumpWith(xx, var) || !scale.isFinite() || scale.isZero())
        throw SimulationStoppingError("Polynomial integration requires its stored variable or a finite, nonzero affine coordinate derivative.");
    for (const auto& coefficient : *coeffs) {
        if (!detail::independentOf(coefficient, var))
            throw SimulationStoppingError("Polynomial integration requires coefficients independent of the integration variable.");
    }
    auto operands = std::make_shared<std::vector<Symsptr>>(*coeffs);
    operands->push_back(xx);
    auto simple = simplifyPreserving(clonesptr(), var, operands);
    auto answer = std::make_shared<Integral>();
    answer->xx = var;
    answer->integrand = simple;
    auto newCoeffs = std::make_shared<std::vector<Symsptr>>();
    newCoeffs->push_back(sptrConstant(0.0));
    for (size_t i = 0; i < coeffs->size(); i++)
    {
        auto coefficient = Symbolic::times(coeffs->at(i), sptrConstant(1.0 / (i + 1)));
        newCoeffs->push_back(simplifyPreserving(coefficient, var, operands));
    }
    answer->expression = std::make_shared<Polynomial>(xx, newCoeffs);
    if (!coordinateDerivative->isOne())
        answer->expression = detail::quotient(answer->expression, coordinateDerivative);
    return answer;
}

double Polynomial::getValue()
{
    return detail::polynomialValue(xx, *coeffs).value();
}

Symsptr Polynomial::clonesptr()
{
    return std::make_shared<Polynomial>(*this);
}

bool Polynomial::isConstant()
{
    return xx->isConstant() && std::all_of(coeffs->begin(), coeffs->end(),
        [](const Symsptr& coefficient) { return coefficient->isConstant(); });
}

void Polynomial::createMbD()
{
    xx->createMbD();
    for (const auto& coefficient : *coeffs) coefficient->createMbD();
}

void Polynomial::useUniqueDispIeJeO()
{
    xx->useUniqueDispIeJeO();
    for (const auto& coefficient : *coeffs) coefficient->useUniqueDispIeJeO();
}

void Polynomial::useUniqueDispIeJeKe()
{
    xx->useUniqueDispIeJeKe();
    for (const auto& coefficient : *coeffs) coefficient->useUniqueDispIeJeKe();
}

void Polynomial::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKineIJs(items);
    for (const auto& coefficient : *coeffs) coefficient->fillKineIJs(items);
}

void Polynomial::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKinedotIJs(items);
    for (const auto& coefficient : *coeffs) coefficient->fillKinedotIJs(items);
}

void Polynomial::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointForces(items);
    for (const auto& coefficient : *coeffs) coefficient->fillJointForces(items);
}

void Polynomial::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointTorques(items);
    for (const auto& coefficient : *coeffs) coefficient->fillJointTorques(items);
}

std::ostream& Polynomial::printOn(std::ostream& s) const
{
    s << "Polynomial(";
    s << *xx << ", ";
    s << "coeffs{";
    s << *coeffs->at(0);
    for (size_t i = 1; i < coeffs->size(); i++)
    {
        s << ", " << *coeffs->at(i);
    }
    s << "})";
    return s;
}
