/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselMbD.                                       *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ConstantGravity.h"
#include "System.h"
#include "Part.h"
#include "SimulationStoppingError.h"
#include "Units.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<ConstantGravity> ConstantGravity::With()
{
    auto inst = std::make_shared<ConstantGravity>();
    inst->initialize();
    return inst;
}

void ConstantGravity::nondimensionalize(const std::shared_ptr<Units>& units)
{
    if (conversionClosed)
        throw SimulationStoppingError("Gravity can only be converted once before local initialization.");
    if (!gXYZ || gXYZ->size() != 3)
        throw SimulationStoppingError("Gravity requires three acceleration components.");
    if (!units || !std::isfinite(units->length) || units->length <= 0.0 ||
        !std::isfinite(units->time) || units->time <= 0.0 ||
        !std::isfinite(units->acceleration) || units->acceleration <= 0.0 ||
        units->acceleration != units->length / units->time / units->time)
        throw SimulationStoppingError("Gravity requires a valid, consistent acceleration scale.");

    const double scale = units->acceleration;
    auto scaled = scale == 1.0 ? gXYZ : gXYZ->copy();
    for (size_t i = 0; i < 3; ++i) {
        const double value = gXYZ->at(i);
        const double result = value / scale;
        if (!std::isfinite(result) || (value != 0.0 && result == 0.0))
            throw SimulationStoppingError("Gravity has an unrepresentable acceleration component.");
        if (scaled != gXYZ) scaled->at(i) = result;
    }
    gXYZ = scaled;
    conversionClosed = true;
}

void ConstantGravity::initializeLocally()
{
    ForceTorqueItem::initializeLocally();
    conversionClosed = true;
}

void ConstantGravity::fillAccICIterError(FColDsptr col)
{
    fillDynError(col);
}

void ConstantGravity::fillDynError(FColDsptr col)
{
    for (auto part : *(root()->parts)) {
        col->atiplusFullColumntimes(part->iqX(), gXYZ, part->m);
    }
}

void ConstantGravity::fillStaticError(FColDsptr col)
{
    fillDynError(col);
}

void MbD::ConstantGravity::fillStaticJacob(SpMatDsptr mat)
{
    //Do nothing.
}

void ConstantGravity::postAccICIteration()
{
    //Do nothing.
}

void ConstantGravity::postDynCorrectorIteration()
{
    //Do nothing.
}

void ConstantGravity::preDynOutput()
{
    //Do nothing.
}

void ConstantGravity::postDynPredictor()
{
    //Do nothing.
}

void ConstantGravity::postInput()
{
    //Do nothing.
}

void ConstantGravity::postStaticIteration()
{
    //Do nothing.
}

void ConstantGravity::preAccIC()
{
    //Do nothing.
}

void ConstantGravity::postDynOutput()
{
    //Do nothing.
}

void ConstantGravity::preStatic()
{
    //Do nothing.
}
