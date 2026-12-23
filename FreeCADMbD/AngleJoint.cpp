/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "AngleJoint.h"
#include "System.h"
#include "DirectionCosineConstraintIeJe.h"
#include "SimulationStoppingError.h"
#include <cmath>
#include <limits>
#include <numbers>

using namespace MbD;

std::shared_ptr<AngleJoint> AngleJoint::With()
{
    auto inst = std::make_shared<AngleJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<AngleJoint> AngleJoint::With(const std::string& str)
{
    auto inst = std::make_shared<AngleJoint>(str);
    inst->initialize();
    return inst;
}

void AngleJoint::validateAngle(double radians, const std::string& jointName)
{
    if (!std::isfinite(radians))
        throw SimulationStoppingError("AngleJoint '" + jointName + "' requires a finite angle.");

    // Test the target itself. A nearby angle can also have a cosine rounded to +/-1.0.
    if (std::remainder(radians, std::numbers::pi) == 0.0)
        throw SimulationStoppingError("AngleJoint '" + jointName +
            "' cannot use 0.0 or 180.0 degrees or equivalent angles. Use ParallelAxesJoint instead.");
}

void AngleJoint::initializeGlobally()
{
    validateAngle(theIzJz, name);
    if (constraints->empty())
    {
        auto dirCosIzJz = DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 2, 2);
        dirCosIzJz->setConstant(std::cos(theIzJz));
        addConstraint(dirCosIzJz);
        this->root()->hasChanged = true;
    }
    else {
        JointIJ::initializeGlobally();
    }
}

void AngleJoint::postInput()
{
    JointIJ::postInput();
    // The rotational derivative is the cross product of the world marker Z axes.
    // Allow for roundoff in the composed frame rotations, independently of solver tolerances.
    const auto zi = eFrmI->aAjOe(2);
    const auto zj = eFrmJ->aAjOe(2);
    constexpr double roundoff = 64.0 * std::numeric_limits<double>::epsilon();
    if (zi->cross(zj)->length() <= roundoff) {
        const auto orientation = zi->dot(zj) < 0.0 ? "antiparallel" : "parallel";
        throw SimulationStoppingError("AngleJoint '" + name +
            "' has a singular initial orientation. The marker Z axes are " + orientation +
            ". Tilt one marker Z axis slightly away from alignment before assembly.");
    }
}
