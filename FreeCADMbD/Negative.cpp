/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cassert>

#include "Negative.h"
#include "Constant.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

std::shared_ptr<Negative> Negative::With(Symsptr arg)
{
    auto sym = std::make_shared<Negative>(arg);
    sym->initialize();
    return sym;
}

double Negative::getValue()
{
    return -xx->getValue();
}

Symsptr Negative::differentiateWRTx()
{
    return sptrConstant(-1);
}

Symsptr Negative::integrateWRTx()
{
    return Symbolic::times(sptrConstant(-0.5), Symbolic::raisedTo(xx, sptrConstant(2.0)));
}

Symsptr Negative::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    auto expand = xx->expandUntil(xx, set);
    return Negative::With(expand);
}

Symsptr Negative::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    auto simple = xx->simplifyUntil(xx, set);
    if (simple->isConstant() && !detail::containsProtected(simple, set)) {
        const auto value = detail::CompensatedNumber() - detail::evaluateCompensated(simple);
        if (value.canFold()) return sptrConstant(value.value());
    }
    return Negative::With(simple);
}

Symsptr Negative::copyWith(Symsptr arg)
{
    return Negative::With(arg);
}

Symsptr Negative::clonesptr()
{
    return std::make_shared<Negative>(*this);
}

std::ostream& Negative::printOn(std::ostream& s) const
{
    s << "-(" << *xx << ")";
    return s;
}
