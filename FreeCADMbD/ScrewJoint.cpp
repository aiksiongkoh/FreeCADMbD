/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ScrewJoint.h"
#include "System.h"
#include "ScrewConstraintIeJe.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<ScrewJoint> ScrewJoint::With()
{
    auto inst = std::make_shared<ScrewJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<ScrewJoint> ScrewJoint::With(const std::string& str)
{
    auto inst = std::make_shared<ScrewJoint>(str);
    inst->initialize();
    return inst;
}

void ScrewJoint::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (nondimensionalized || !constraints || !constraints->empty())
        throw SimulationStoppingError("Joint '" + name + "' must be converted once before constraint creation.");
    pitch = scaledLength(pitch, units);
    nondimensionalized = true;
}

void ScrewJoint::initializeGlobally()
{
    if (constraints->empty())
    {
        auto screwIJ = ScrewConstraintIeJe::With(eFrmI, eFrmJ);
        screwIJ->setConstant(std::numeric_limits<double>::min());
        screwIJ->pitch = pitch;
        addConstraint(screwIJ);
        root()->hasChanged = true;
    }
    else {
        JointIJ::initializeGlobally();
    }
}

void ScrewJoint::connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj)
{
    //"Subsequent prescribed motions may make frmi, frmj become prescribed end frames."
    //"Use newCopyEndFrameq to prevent efrms from becoming EndFrameqt."

    if (!frmi || !frmj) throw SimulationStoppingError("Joint endpoints must not be null.");
    frmi->validateCopyEndFrameq();
    frmj->validateCopyEndFrameq();
    eFrmI = frmi->newCopyEndFrameq();
    eFrmJ = frmj->newCopyEndFrameq();
}
