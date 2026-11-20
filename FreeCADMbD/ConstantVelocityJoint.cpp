/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ConstantVelocityJoint.h"
#include "System.h"
#include "ConstVelConstraintIeJe.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<ConstantVelocityJoint> ConstantVelocityJoint::With()
{
    auto inst = std::make_shared<ConstantVelocityJoint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<ConstantVelocityJoint> ConstantVelocityJoint::With(const std::string& str)
{
    auto inst = std::make_shared<ConstantVelocityJoint>(str);
    inst->initialize();
    return inst;
}

void ConstantVelocityJoint::initializeGlobally()
{
    if (constraints->empty())
    {
        createAtPointConstraints();
        auto constVelIJ = ConstVelConstraintIeJe::With(eFrmI, eFrmJ);
        constVelIJ->setConstant(0.0);
        addConstraint(constVelIJ);
        root()->hasChanged = true;
    }
    else {
        JointIJ::initializeGlobally();
    }
}

void ConstantVelocityJoint::connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj)
{
    //"Subsequent prescribed motions may make frmi, frmj become prescribed end frames."
    //"Use newCopyEndFrameq to prevent efrms from becoming EndFrameqt."

    if (!frmi || !frmj) throw SimulationStoppingError("Joint endpoints must not be null.");
    frmi->validateCopyEndFrameq();
    frmj->validateCopyEndFrameq();
    eFrmI = frmi->newCopyEndFrameq();
    eFrmJ = frmj->newCopyEndFrameq();
}
