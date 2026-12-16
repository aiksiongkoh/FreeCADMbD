/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <iostream>    
#include <memory>
#include <typeinfo>
#include <assert.h>

#include "PrescribedMotion.h"
#include "EndFramet.h"
#include "EndFrameqt.h"
#include "EulerAngles.h"
#include "Constant.h"

using namespace MbD;

std::shared_ptr<PrescribedMotion> PrescribedMotion::With(const std::string& str)
{
    auto inst = std::make_shared<PrescribedMotion>(str);
    inst->initialize();
    return inst;
}

void PrescribedMotion::initialize()
{
    ConstraintSet::initialize();
    dispIJIBlks = FullColumn<Symsptr>::With(3, Constant::With(0.0));
    eulerAngleIJJBlks = EulerAngles<Symsptr>::With(3, Constant::With(0.0));
}

void PrescribedMotion::initMotions()
{
    auto eFrmIet = std::dynamic_pointer_cast<EndFramet>(eFrmI);
    auto eFrmIeqt = std::dynamic_pointer_cast<EndFrameqt>(eFrmI);
    if (eFrmIet && !eFrmIeqt) {
        eFrmIet->rmemBlks = dispIJIBlks;
        eFrmIet->eulerAnglesBlks = eulerAngleIJJBlks;
    }
    else if (!eFrmIet && eFrmIeqt) {
        eFrmIeqt->rmemBlks = dispIJIBlks;
        eFrmIeqt->eulerAnglesBlks = eulerAngleIJJBlks;
    }
}

void PrescribedMotion::connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj)
{
    ConstraintSet::connectsItoJ(frmi, frmj);
    eFrmI->initEndFrameqt();
}
