/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "Reciprocal.h"
#include "Negative.h"
#include "Power.h"
#include "Constant.h"
#include "Ln.h"
#include "Abs.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

std::shared_ptr<Reciprocal> Reciprocal::With()
{
    auto inst = std::make_shared<Reciprocal>();
    inst->initialize();
    return inst;
}

std::shared_ptr<Reciprocal> Reciprocal::With(Symsptr arg)
{
    auto inst = std::make_shared<Reciprocal>(arg);
    inst->initialize();
    return inst;
}

double Reciprocal::getValue()
{
    return (detail::CompensatedNumber(1) / detail::evaluateCompensated(xx)).value();
}

Symsptr Reciprocal::differentiateWRTx()
{
    auto mtwo = sptrConstant(-2);
    auto sq = std::make_shared<Power>(xx, mtwo);
    return Negative::With(sq);
}

Symsptr Reciprocal::integrateWRTx()
{
    return Ln::With(Abs::With(xx));
}

Symsptr Reciprocal::copyWith(Symsptr arg)
{
    return Reciprocal::With(arg);
}

Symsptr Reciprocal::clonesptr()
{
    return std::make_shared<Reciprocal>(*this);
}

void Reciprocal::useUniqueDispIeJeO()
{
    xx->useUniqueDispIeJeO();
}

void Reciprocal::useUniqueDispIeJeKe()
{
    xx->useUniqueDispIeJeKe();
}

void Reciprocal::fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKineIJs(items);
}

void Reciprocal::fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillKinedotIJs(items);
}

void Reciprocal::fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointForces(items);
}

void Reciprocal::fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items)
{
    xx->fillJointTorques(items);
}

std::ostream& Reciprocal::printOn(std::ostream& s) const
{
    s << "/(" << *xx << ")";
    return s;
}
