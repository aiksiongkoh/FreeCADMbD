/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ExpressionX.h"
#include "Constant.h"
#include <cassert>

using namespace MbD;

std::shared_ptr<ExpressionX> ExpressionX::With()
{
    auto inst = std::make_shared<ExpressionX>();
    inst->initialize();
    return inst;
}

void ExpressionX::xexpression(Symsptr arg, Symsptr func)
{
    //"
    //Future modification :
    //Check that func is a function of arg.
    //No need for self to be dependent of arg since self is dependent of func which is indirectly
    //dependent of of arg.
    //"

    xx = arg;
    expression = func;
}

void ExpressionX::createMbD()
{
    expression->createMbD();
}

Symsptr ExpressionX::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto copy = std::make_shared<ExpressionX>(*this);
    copy->expression = expression->expandUntil(expression, set);
    return copy;
}

Symsptr ExpressionX::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto copy = std::make_shared<ExpressionX>(*this);
    copy->expression = expression->simplifyUntil(expression, set);
    return copy;
}

bool ExpressionX::isConstant()
{
    return expression->isConstant();
}

Symsptr ExpressionX::differentiateWRTx()
{
    return expression->differentiateWRT(xx);
}

Symsptr ExpressionX::differentiateWRT(Symsptr var)
{
    if (this == var.get()) return sptrConstant(1.0);
    return expression->differentiateWRT(var);
}

double ExpressionX::getValue()
{
    return expression->getValue();
}

void ExpressionX::useUniqueDispIeJeO()
{
    expression->useUniqueDispIeJeO();
}

void ExpressionX::useUniqueDispIeJeKe()
{
    expression->useUniqueDispIeJeKe();
}

void ExpressionX::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    expression->fillKineIJs(items);
}

void ExpressionX::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    expression->fillKinedotIJs(items);
}

void ExpressionX::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    expression->fillJointForces(items);
}

void ExpressionX::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    expression->fillJointTorques(items);
}
