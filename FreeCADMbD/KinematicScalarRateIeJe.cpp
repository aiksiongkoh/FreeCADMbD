/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "KinematicScalarRateIeJe.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<KinematicScalarRateIeJe> KinematicScalarRateIeJe::With()
{
    auto inst = std::make_shared<KinematicScalarRateIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarRateIeJe> KinematicScalarRateIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    throw SimulationStoppingError("To be implemented.");
    auto inst = std::make_shared<KinematicScalarRateIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void KinematicScalarRateIeJe::simUpdateAll()
{
    //Do nothing.
}

void MbD::KinematicScalarRateIeJe::postStaticIteration()
{
    //Do nothing.
}

bool KinematicScalarRateIeJe::isKineIJ()
{
    return false;
}

bool KinematicScalarRateIeJe::isKinedotIJ()
{
    return true;
}

FRowDsptr KinematicScalarRateIeJe::pvaluepXdot(SpatialContainerFrame* partFrame)
{
    if (partFrame == prtFrmI)
    {
        return pvaluepXdotI();
    }
    else if (partFrame == prtFrmJ)
    {
        return pvaluepXdotJ();
    }
    return FRowDsptr();
}

FRowDsptr KinematicScalarRateIeJe::pvaluepEdot(SpatialContainerFrame* partFrame)
{
    if (partFrame == prtFrmI)
    {
        return pvaluepEdotI();
    }
    else if (partFrame == prtFrmJ)
    {
        return pvaluepEdotJ();
    }
    return FRowDsptr();
}

FRowDsptr KinematicScalarRateIeJe::pvaluepEdotI()
{
    return FRowDsptr();
}

FRowDsptr KinematicScalarRateIeJe::pvaluepEdotJ()
{
    return FRowDsptr();
}

FRowDsptr KinematicScalarRateIeJe::pvaluepEdotK()
{
    return FullRow<double>::With(0);
}

FRowDsptr KinematicScalarRateIeJe::pvaluepXdotI()
{
    return FRowDsptr();
}

FRowDsptr KinematicScalarRateIeJe::pvaluepXdotJ()
{
    return FRowDsptr();
}
