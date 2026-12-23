/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "RotationLimitIJ.h"
#include "AngleZConstraintIeJe.h"
#include "System.h"
#include "Units.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<RotationLimitIJ> RotationLimitIJ::With()
{
    auto rotationLimit = std::make_shared<RotationLimitIJ>();
    rotationLimit->initialize();
    return rotationLimit;
}

double RotationLimitIJ::characteristicScale(const std::shared_ptr<Units>& units) const
{
    if (units->angle != 1.0)
        throw SimulationStoppingError("Rotation limit '" + name + "' requires an angular scale of 1.0 rad.");
    return units->angle;
}

void RotationLimitIJ::initializeGlobally()
{
    if (constraints->empty()) {
        auto angleZConIJ = AngleZConstraintIeJe::With(eFrmI, eFrmJ);
        angleZConIJ->setConstant(limit);
        addConstraint(angleZConIJ);
        this->root()->hasChanged = true;
    }
    else {
        LimitIJ::initializeGlobally();
    }
}
