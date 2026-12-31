/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "LimitIJ.h"
#include "Constraint.h"
#include "SimulationStoppingError.h"
#include "Units.h"
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace MbD;

double LimitIJ::characteristicScale(const std::shared_ptr<Units>&) const
{
    throw SimulationStoppingError("Limit '" + name + "' has no defined characteristic scale.");
}

void LimitIJ::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || !constraints || !constraints->empty())
        throw SimulationStoppingError("Limit '" + name + "' must be converted once before constraint creation.");
    if (!units || (type != "=<" && type != "=>"))
        throw SimulationStoppingError("Limit '" + name + "' requires units and a valid inequality.");
    const double scale = characteristicScale(units);
    if (!std::isfinite(scale) || scale <= 0.0)
        throw SimulationStoppingError("Limit '" + name + "' requires a finite positive scale.");
    if (!std::isfinite(limit) || limit == std::numeric_limits<double>::max() ||
        !std::isfinite(tol) || tol == std::numeric_limits<double>::max() || tol < 0.0)
        throw SimulationStoppingError("Limit '" + name + "' requires a finite bound and nonnegative tolerance.");

    // Preserve the strict comparisons in satisfied(), including an explicit zero tolerance.
    const double bound = limit / scale;
    const double tolerance = tol / scale;
    if (!std::isfinite(bound) || (limit != 0.0 && bound == 0.0) ||
        !std::isfinite(tolerance) || (tol != 0.0 && tolerance == 0.0))
        throw SimulationStoppingError("Limit '" + name + "' has an unrepresentable bound or tolerance.");
    limit = bound;
    tol = tolerance;
    nondimensionalized = true;
}

void LimitIJ::verifyTravel(const Units& units, double seconds) const
{
    // Unlike dragging, scheduled analysis never activates a stop as an
    // equality. Read the current marker geometry, not the cached drag error.
    if (!constraints || constraints->size() != 1 || !constraints->front())
        throw SimulationStoppingError("Mechanical travel limit '" + name + "' requires one position equation.");
    const auto residual = constraints->front()->positionResidual();
    const bool length = residual.unit == PositionUnit::Metre;
    const double scale = length ? units.length : units.angle;
    const double excess = type == "=<" ? residual.value : -residual.value;
    // Bound and tolerance were converted together in nondimensionalize().
    // The boundary itself is admissible, including for zero tolerance.
    if (nondimensionalized && (length || residual.unit == PositionUnit::Radian)
        && std::isfinite(seconds) && std::isfinite(excess) && excess <= tol)
        return;
    const char* suffix = length ? " m" : " rad";
    std::ostringstream out;
    out << std::setprecision(17) << "Mechanical travel limit '" << name
        << "' failed at " << seconds << " s, position = " << (limit + residual.value) * scale
        << suffix << ", bound " << type << " " << limit * scale << suffix
        << ", signed excess = " << excess * scale << suffix << ", tolerance = " << tol * scale << suffix;
    throw SimulationStoppingError(out.str());
}

bool LimitIJ::satisfied() const
{
    auto constraint = constraints->front();
    if (type == "=<") {
        return constraint->aG < tol;
    }
    else if (type == "=>") {
        return constraint->aG > -tol;
    }
    throw SimulationStoppingError("To be implemented.");
}

void LimitIJ::deactivate()
{
    active = false;
}

void LimitIJ::activate()
{
    active = true;
}
