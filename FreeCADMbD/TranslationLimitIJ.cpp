/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "TranslationLimitIJ.h"
#include "TranslationConstraintIeJe.h"
#include "System.h"
#include "Units.h"

using namespace MbD;

std::shared_ptr<TranslationLimitIJ> TranslationLimitIJ::With()
{
    auto translationLimit = std::make_shared<TranslationLimitIJ>();
    translationLimit->initialize();
    return translationLimit;
}

double TranslationLimitIJ::characteristicScale(const std::shared_ptr<Units>& units) const
{
    return units->length;
}

void TranslationLimitIJ::initializeGlobally()
{
    if (constraints->empty()) {
        auto transConIJ = TranslationConstraintIeJe::With(eFrmI, eFrmJ, 2);
        transConIJ->setConstant(limit);
        addConstraint(transConIJ);
        this->root()->hasChanged = true;
    }
    else {
        LimitIJ::initializeGlobally();
    }
}
