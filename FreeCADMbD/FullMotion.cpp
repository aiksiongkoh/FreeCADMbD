/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "FullMotion.h"
#include "System.h"
#include "TranslationConstraintIeJe.h"
#include "DirectionCosineConstraintIeJe.h"
#include "SimulationStoppingError.h"

using namespace MbD;

FullMotion::FullMotion(const std::string&)
{
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<FullMotion> FullMotion::With()
{
    auto inst = std::make_shared<FullMotion>();
    inst->initialize();
    return inst;
}

std::shared_ptr<FullMotion> FullMotion::With(const std::string& str)
{
    auto inst = std::make_shared<FullMotion>(str);
    inst->initialize();
    return inst;
}

std::optional<double> FullMotion::characteristicAngularFrequency(const SymTime& clock) const
{
    return combinedFrequency(clock, {Component::Displacement, Component::Angle});
}

void FullMotion::initializeGlobally()
{
    if (constraints->empty()) {
        initMotions();
        addConstraint(TranslationConstraintIeJe::With(eFrmI, eFrmJ, 0));
        addConstraint(TranslationConstraintIeJe::With(eFrmI, eFrmJ, 1));
        addConstraint(TranslationConstraintIeJe::With(eFrmI, eFrmJ, 2));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 1, 0));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 2, 0));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI, eFrmJ, 2, 1));
        root()->hasChanged = true;
    }
    else {
        PrescribedMotion::initializeGlobally();
    }
}
