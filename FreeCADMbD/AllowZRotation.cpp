/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "System.h"
#include "AllowZRotation.h"
#include "FullColumn.h"
#include "AllowZRotationConstraintIeJe.h"
#include "RedundantConstraint.h"

using namespace MbD;

AllowZRotation::AllowZRotation(const std::string& str) : PrescribedMotion(str) 
{
    //Do nothing.
}

std::shared_ptr<AllowZRotation> AllowZRotation::With()
{
    auto inst = std::make_shared<AllowZRotation>();
    inst->initialize();
    return inst;
}

std::shared_ptr<AllowZRotation> AllowZRotation::With(const std::string& str)
{
    auto inst = std::make_shared<AllowZRotation>(str);
    inst->initialize();
    return inst;
}

void AllowZRotation::initializeGlobally()
{
    if (constraints->empty()) {
        initMotions();
        addConstraint(AllowZRotationConstraintIeJe::With(eFrmI, eFrmJ, 1, 0));
        this->root()->hasChanged = true;
    }
    else {
        PrescribedMotion::initializeGlobally();
    }
}

void AllowZRotation::postPosIC()
{
    // The owner releases the temporary angular constraint after position
    // initialization so subsequent solves allow rotation about Z.
    for (size_t i = 0; i < constraints->size(); i++)
    {
        auto constraint = constraints->at(i);
        auto redunCon = RedundantConstraint::With();
        redunCon->constraint = constraint;
        redunCon->releasedAfterPosition = true;
        constraints->at(i) = redunCon;
    }
}
