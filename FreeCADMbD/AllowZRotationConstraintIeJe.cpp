/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <numbers>
#include "AllowZRotationConstraintIeJe.h"
#include "MarkerFrame.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "Symbolic.h"
#include "Constant.h"
#include "EulerAngles.h"
#include "SimulationStoppingError.h"

using namespace MbD;

AllowZRotationConstraintIeJe::AllowZRotationConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj) :
    DirectionCosineConstraintIeJe(frmi, frmj, axisi, axisj)
{
    //Do nothing.
}

std::shared_ptr<AllowZRotationConstraintIeJe> AllowZRotationConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj)
{
    auto inst = std::make_shared<AllowZRotationConstraintIeJe>(frmi, frmj, axisi, axisj);
    inst->initialize();
    return inst;
}

void AllowZRotationConstraintIeJe::initialize()
{
    if (!std::dynamic_pointer_cast<EndFrameqt>(eFrmI) &&
        !std::dynamic_pointer_cast<EndFramet>(eFrmI))
        throw SimulationStoppingError("Allow-Z-rotation constraint requires a prescribed I frame.");
    DirectionCosineConstraintIeJe::initialize();
}

void AllowZRotationConstraintIeJe::postInput()
{
    // Prescribed-angle storage belongs to two separate frame branches.
    // Select it here while keeping initial-angle capture common to both.
    const auto movingI = std::dynamic_pointer_cast<EndFrameqt>(eFrmI);
    const auto stationaryI = std::dynamic_pointer_cast<EndFramet>(eFrmI);
    const auto angles = movingI ? movingI->the1x2y3zBlks
        : stationaryI ? stationaryI->the1x2y3zBlks : nullptr;
    if (!angles || angles->size() != 3)
        throw SimulationStoppingError("Initialize the prescribed angle blocks before capturing allowed Z rotation.");

    const auto relative = eFrmI->getMarkerFrame()->aAOm->transposeTimesFullMatrix(eFrmJ->aAOe);
    const auto eulerAngles = relative->eulerAngles();
    const auto middleAngle = eulerAngles->at(1);
    const auto zAngle = eulerAngles->at(2);
    const auto initialZ = std::abs(middleAngle) < std::numbers::pi / 2.0
        ? zAngle : std::numbers::pi + zAngle;
    angles->at(2) = std::make_shared<Constant>(initialZ);
    eFrmI->postInput();
    DirectionCosineConstraintIeJe::postInput();
}

std::string AllowZRotationConstraintIeJe::constraintSpec()
{
    return "AllowZRotationConstraintIJ";
}
