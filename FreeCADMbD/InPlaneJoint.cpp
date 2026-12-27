/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "InPlaneJoint.h"
#include "TranslationConstraintIeJe.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void InPlaneJoint::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || !constraints || !constraints->empty())
        throw SimulationStoppingError("Joint '" + name + "' must be converted once before constraint creation.");
    offset = scaledLength(offset, units);
    nondimensionalized = true;
}

void InPlaneJoint::initializeGlobally()
{
    //Subclasses must implement.
    throw SimulationStoppingError("To be implemented.");
}

void InPlaneJoint::createInPlaneConstraint()
{
    auto tranCon = TranslationConstraintIeJe::With(eFrmI, eFrmJ, 2);
    tranCon->setConstant(offset);
    addConstraint(tranCon);
}
