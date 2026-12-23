/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "GearJoint.h"
#include "GearConstraintIeJe.h"
#include "System.h"
#include "SimulationStoppingError.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<GearJoint> GearJoint::With()
{
    auto inst = std::make_shared<GearJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<GearJoint> GearJoint::With(const std::string& str)
{
    auto inst = std::make_shared<GearJoint>(str);
    inst->initialize();
    return inst;
}

void GearJoint::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || !constraints || !constraints->empty())
        throw SimulationStoppingError("Gear joint '" + name + "' must be converted once before constraint creation.");
    if (radiusI == 0.0 || radiusJ == 0.0 || radiusI == std::numeric_limits<double>::min() ||
        radiusJ == std::numeric_limits<double>::min())
        throw SimulationStoppingError("Gear joint '" + name + "' requires two nonzero radii.");

    // Keep the signs and commit both lengths only after checking the constraint's ratio.
    const double i = scaledLength(radiusI, units);
    const double j = scaledLength(radiusJ, units);
    const double ratio = i / j;
    if (!std::isfinite(ratio) || ratio == 0.0)
        throw SimulationStoppingError("Gear joint '" + name + "' has an unrepresentable ratio.");
    radiusI = i;
    radiusJ = j;
    nondimensionalized = true;
}

void GearJoint::initializeGlobally()
{
    if (constraints->empty())
    {
        auto gearIJ = GearConstraintIeJe::With(eFrmI, eFrmJ);
        gearIJ->radiusI = radiusI;
        gearIJ->radiusJ = radiusJ;
        gearIJ->setConstant(std::numeric_limits<double>::min());
        addConstraint(gearIJ);
        root()->hasChanged = true;
    }
    else {
        JointIJ::initializeGlobally();
    }
}
