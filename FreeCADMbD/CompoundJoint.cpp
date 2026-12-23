/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "CompoundJoint.h"
#include "SimulationStoppingError.h"
#include "Units.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<CompoundJoint> CompoundJoint::With()
{
    auto inst = std::make_shared<CompoundJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<CompoundJoint> CompoundJoint::With(const std::string& str)
{
    auto inst = std::make_shared<CompoundJoint>(str);
    inst->initialize();
    return inst;
}

void CompoundJoint::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || !constraints || !constraints->empty())
        throw SimulationStoppingError("Compound joint '" + name + "' must be converted once before constraint creation.");
    if (!units || !std::isfinite(units->length) || units->length <= 0.0 ||
        !std::isfinite(distanceIJ) || distanceIJ < 0.0)
        throw SimulationStoppingError("Compound joint '" + name + "' requires a nonnegative distance and a positive length scale.");

    // Both distance equations take a length. The planar constraint squares it internally.
    const double scaled = distanceIJ / units->length;
    if (!std::isfinite(scaled) || (distanceIJ != 0.0 && scaled == 0.0))
        throw SimulationStoppingError("Compound joint '" + name + "' has an unrepresentable scaled distance.");
    distanceIJ = scaled;
    nondimensionalized = true;
}
