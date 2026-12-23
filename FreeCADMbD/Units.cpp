/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "Units.h"
#include "SimulationStoppingError.h"

#include <cmath>
#include <string>

using namespace MbD;

namespace {
    double checkedScale(double value, const char* quantity)
    {
        if (!std::isfinite(value) || value <= 0.0)
            throw SimulationStoppingError(std::string("Invalid ") + quantity + " scale: expected a finite positive value.");
        return value;
    }

    void requireScale(double actual, double expected, const char* quantity)
    {
        if (actual != expected)
            throw SimulationStoppingError(std::string("Inconsistent ") + quantity + " scale. Recalculate derived units.");
    }
}

Units::Units(double unitTime, double unitMass, double unitLength, double unitAngle) : time(unitTime), mass(unitMass), length(unitLength), angle(unitAngle)
{
    calc();
}

std::shared_ptr<Units> Units::With()
{
    auto inst = std::make_shared<Units>();
    inst->initialize();
    return inst;
}

void Units::initialize()
{
    //Do nothing.
}

void Units::calc()
{
    checkedScale(time, "time");
    checkedScale(mass, "mass");
    checkedScale(length, "length");
    if (angle != 1.0)
        throw SimulationStoppingError("Angular scale must be 1.0 rad.");

    // Avoid forming length squared or time squared before applying other factors.
    const double inertiaScale = checkedScale(mass * length * length, "inertia");
    const double speedScale = checkedScale(length / time, "velocity");
    const double omegaScale = checkedScale(angle / time, "angular velocity");
    const double accelerationScale = checkedScale(speedScale / time, "acceleration");
    const double alphaScale = checkedScale(omegaScale / time, "angular acceleration");
    const double forceScale = checkedScale(mass * accelerationScale, "force");
    const double torqueScale = checkedScale(forceScale * length, "torque");
    const double impulseScale = checkedScale(mass * speedScale, "linear impulse");
    const double angularImpulseScale = checkedScale(inertiaScale / time, "angular impulse");

    aJ = inertiaScale;
    velocity = speedScale;
    omega = omegaScale;
    acceleration = accelerationScale;
    alpha = alphaScale;
    force = forceScale;
    torque = torqueScale;
    impulse = impulseScale;
    angularImpulse = angularImpulseScale;
}

void Units::validate() const
{
    const Units expected(time, mass, length, angle);
    requireScale(aJ, expected.aJ, "inertia");
    requireScale(velocity, expected.velocity, "velocity");
    requireScale(omega, expected.omega, "angular velocity");
    requireScale(acceleration, expected.acceleration, "acceleration");
    requireScale(alpha, expected.alpha, "angular acceleration");
    requireScale(force, expected.force, "force");
    requireScale(torque, expected.torque, "torque");
    requireScale(impulse, expected.impulse, "linear impulse");
    requireScale(angularImpulse, expected.angularImpulse, "angular impulse");
}
