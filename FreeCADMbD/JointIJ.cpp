/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "JointIJ.h"
#include "SimulationStoppingError.h"
#include "Units.h"
#include <cmath>

using namespace MbD;

double JointIJ::scaledLength(double value, const std::shared_ptr<Units>& units) const
{
    if (!units || !std::isfinite(units->length) || units->length <= 0.0 || !std::isfinite(value))
        throw SimulationStoppingError("Joint '" + name + "' requires a finite length and a positive length scale.");
    const double scaled = value / units->length;
    if (!std::isfinite(scaled) || (value != 0.0 && scaled == 0.0))
        throw SimulationStoppingError("Joint '" + name + "' has an unrepresentable scaled length.");
    return scaled;
}

std::shared_ptr<JointIJ> JointIJ::With()
{
    auto inst = std::make_shared<JointIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<JointIJ> JointIJ::With(const std::string& str)
{
    auto inst = std::make_shared<JointIJ>(str);
    inst->initialize();
    return inst;
}
