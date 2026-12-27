/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "PlanarJoint.h"
#include "AssemblyFrame.h"
#include "DirectionCosineConstraintIeJe.h"
#include "EndFrame.h"
#include "PositionAssemblyReport.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include "Units.h"

#include <cmath>
#include <sstream>
#include <typeinfo>

using namespace MbD;

namespace {
bool fixedOnAssembly(const EndFrmsptr& frame, const System& system)
{
    // Derived end frames may carry body, time or contact coordinates.
    const auto* end = frame.get();
    return end && typeid(*end) == typeid(EndFrame) && !end->endFramet && !end->has_s()
        && end->getMarkerFrame() && end->getPartFrame() == system.asmFrame.get();
}
}

std::shared_ptr<PlanarJoint> PlanarJoint::With()
{
    auto inst = std::make_shared<PlanarJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<PlanarJoint> PlanarJoint::With(const std::string& str)
{
    auto inst = std::make_shared<PlanarJoint>(str);
    inst->initialize();
    return inst;
}

void PlanarJoint::initializeGlobally()
{
    if (constraints->empty())
    {
        if (fixedOnAssembly(eFrmI, *root()) && fixedOnAssembly(eFrmJ, *root())) {
            verifyFixedGeometry();
            return;
        }
        createInPlaneConstraint();
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 2, 0));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 2, 1));
        root()->hasChanged = true;
    }
    else {
        JointIJ::initializeGlobally();
    }
}

void PlanarJoint::verifyFixedGeometry()
{
    // Global initialization precedes postInput, so the world poses may still be stale.
    for (const auto& end : {eFrmI, eFrmJ}) {
        end->getMarkerFrame()->simUpdateAll();
        end->simUpdateAll();
    }
    const auto normal = eFrmI->keO();
    const double gap = normal->dot(eFrmJ->rOeO->minusFullColumn(eFrmI->rOeO));
    const double length = root()->mbdUnits->length;
    const double reference = root()->positionReferenceLength();
    const double distanceError = (gap - offset) * length / reference;
    const double x = normal->dot(eFrmJ->ieO());
    const double y = normal->dot(eFrmJ->jeO());
    const auto satisfied = [](double value) {
        return std::isfinite(value) && std::abs(value) <= PositionAssemblyReport::tolerance;
    };
    if (std::isfinite(reference) && reference > 0.0 && satisfied(distanceError)
        && satisfied(x) && satisfied(y))
        return;

    std::ostringstream message;
    message.precision(17);
    message << "Inconsistent fixed-to-fixed planar joint '" << name
            << "'. Signed gap = " << gap * length << " m, required offset = " << offset * length
            << " m, normalized distance error = " << distanceError
            << ", normal alignment errors = (" << x << ", " << y
            << "), tolerance = " << PositionAssemblyReport::tolerance
            << ". Check the marker orientations and signed offset in metres. An omitted offset defaults to zero.";
    throw SimulationStoppingError(message.str());
}
