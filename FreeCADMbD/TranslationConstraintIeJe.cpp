/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <algorithm>

#include "TranslationConstraintIeJe.h"
#include "DispCompiIeJeIe.h"
#include "TranslationConstraintIeqtJeq.h"
#include "TranslationConstraintIetJeq.h"
#include "System.h"
#include "EndFrameqt.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"
#include "TranslationConstraintIesJeqs.h"
#include "TranslationConstraintIeqsJes.h"
#include "TranslationConstraintIeqsJeqs.h"

using namespace MbD;

void TranslationConstraintIeJe::postStaticIteration()
{
    riIeJeIe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void TranslationConstraintIeJe::preStatic()
{
    riIeJeIe->preStatic();
    ConstraintIeJe::preStatic();
}

std::shared_ptr<TranslationConstraintIeJe> TranslationConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi)
{
    const auto factoryName = "TranslationConstraintIeJe::With";
    if (!frmi || !frmj) throw SimulationStoppingError("Translation constraint requires two end frames.");
    if (frmi->has_s() || frmj->has_s()) {
        if (frmi->has_qX() && frmj->has_qX()) return TranslationConstraintIeqsJeqs::With(frmi,frmj,axisi);
        if (frmi->has_qX()) return TranslationConstraintIeqsJes::With(frmi,frmj,axisi);
        if (frmj->has_qX()) return TranslationConstraintIesJeqs::With(frmi,frmj,axisi);
        throwUnsupportedFrameCombination(factoryName);
    }
    std::shared_ptr<TranslationConstraintIeJe> inst;
    if (std::dynamic_pointer_cast<EndFrameqt>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeqtJeq>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeqJeq>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeqJe>(frmi, frmj, axisi);
        }
    }
    else if (std::dynamic_pointer_cast<EndFramet>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIetJeq>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrame>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJeq>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    assert(inst);
    inst->initialize();
    return inst;
}

void TranslationConstraintIeJe::simUpdateAll()
{
    ConstraintIeJe::simUpdateAll();
}

void TranslationConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2)
        throw SimulationStoppingError("Translation constraint requires two end frames and axis 0, 1, or 2.");
    if (eFrmI->has_s() || eFrmJ->has_s())
        throw SimulationStoppingError("Construct a parameterized translation constraint for contact frames.");
    ConstraintIeJe::initialize();
    initriIeJeIe();
}

void TranslationConstraintIeJe::initializeLocally()
{
    riIeJeIe->initializeLocally();
}

void TranslationConstraintIeJe::initializeGlobally()
{
    riIeJeIe->initializeGlobally();
}

void TranslationConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    riIeJeIe->useUniqueDispIeJeO();
}

void MbD::TranslationConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    riIeJeIe->useUniqueDispIeJeKe();
}

void TranslationConstraintIeJe::initriIeJeIe()
{
    riIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, axisI);
    riIeJeIe->owner = this;
}

void TranslationConstraintIeJe::postInput()
{
    riIeJeIe->postInput();
    ConstraintIeJe::postInput();
}

void TranslationConstraintIeJe::calcG()
{
    aG = riIeJeIe->value() - aConstant;
}

void TranslationConstraintIeJe::prePosIC()
{
    riIeJeIe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void TranslationConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    // Do nothing.
}

void TranslationConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    // Do nothing.
}

ConstraintType TranslationConstraintIeJe::type()
{
    return displacement;
}

void TranslationConstraintIeJe::postDynPredictor()
{
    riIeJeIe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void TranslationConstraintIeJe::postDynCorrectorIteration()
{
    riIeJeIe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void TranslationConstraintIeJe::preDynOutput()
{
    riIeJeIe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void TranslationConstraintIeJe::preDyn()
{
    // Do nothing.
}

void TranslationConstraintIeJe::postDynOutput()
{
    riIeJeIe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void TranslationConstraintIeJe::postPosICIteration()
{
    riIeJeIe->postPosICIteration();
    Item::postPosICIteration();
}

void TranslationConstraintIeJe::preVelIC()
{
    riIeJeIe->preVelIC();
    Item::preVelIC();
}

void TranslationConstraintIeJe::preAccIC()
{
    riIeJeIe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void TranslationConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    // Do nothing.
}

void TranslationConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    // Do nothing.
}

void TranslationConstraintIeJe::addToJointForceI(FColDsptr col)
{
    // Do nothing.
}

void TranslationConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    // Do nothing.
}

void TranslationConstraintIeJe::addToJointForceJ(FColDsptr col)
{
    // Do nothing.
}

void TranslationConstraintIeJe::addToJointTorqueJ(FColDsptr col)
{
    // Do nothing.
}

std::string TranslationConstraintIeJe::constraintSpec()
{
    return "TranslationConstraintIeJe";
}

void TranslationConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    // Do nothing.
}
