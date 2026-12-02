/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "KinematicScalarIeJe.h"
#include "EndFrame.h"
#include "SpatialContainerFrame.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<KinematicScalarIeJe> KinematicScalarIeJe::With()
{
    auto inst = std::make_shared<KinematicScalarIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> KinematicScalarIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<KinematicScalarIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

bool KinematicScalarIeJe::isKineIJ()
{
    return true;
}

void KinematicScalarIeJe::calcpvaluepXI()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcpvaluepEI()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpXI()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpEI()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEIpEI()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcpvaluepXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcpvaluepEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEIpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEIpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXJpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXJpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEJpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcpvaluepEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEIpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXJpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEJpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEKpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcpvaluept()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvalueptpt()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcvalue()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXIpt()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEIpt()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepXJpt()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEJpt()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::calcppvaluepEKpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::pvaluepX(SpatialContainerFrame* partFrame)
{
    if (partFrame == prtFrmI)
    {
        return pvaluepXI();
    }
    else if (partFrame == prtFrmJ)
    {
        return pvaluepXJ();
    }
    return FRowDsptr();
}

FRowDsptr KinematicScalarIeJe::pvaluepE(SpatialContainerFrame* partFrame)
{
    if (partFrame == prtFrmI)
    {
        return pvaluepEI();
    }
    else if (partFrame == prtFrmJ)
    {
        return pvaluepEJ();
    }
    return FRowDsptr();
}

FRowDsptr KinematicScalarIeJe::pvaluepXI()
{
    return FRowDsptr();
}

FRowDsptr KinematicScalarIeJe::pvaluepEI()
{
    return FRowDsptr();
}

FMatDsptr KinematicScalarIeJe::ppvaluepXIpXI()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepXIpEI()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEIpEI()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::pvaluepXJ()
{
    return FRowDsptr();
}

FRowDsptr KinematicScalarIeJe::pvaluepEJ()
{
    return FRowDsptr();
}

FMatDsptr KinematicScalarIeJe::ppvaluepXIpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepXIpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEIpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEIpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepXJpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepXJpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEJpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::pvaluepEK()
{
    return FRowDsptr();
}

FMatDsptr KinematicScalarIeJe::ppvaluepXIpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEIpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepXJpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEJpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::ppvaluepEKpEK()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::puIeJeOpEI()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::puIeJeOpXI()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::puIeJeOpEJ()
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr KinematicScalarIeJe::puIeJeOpXJ()
{
    throw SimulationStoppingError("To be implemented.");
}

double KinematicScalarIeJe::pvaluept()
{
    throw SimulationStoppingError("To be implemented.");
}

double KinematicScalarIeJe::ppvalueptpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::ppvaluepXIpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::ppvaluepEIpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::ppvaluepXJpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::ppvaluepEJpt()
{
    throw SimulationStoppingError("To be implemented.");
}

FRowDsptr KinematicScalarIeJe::ppvaluepEKpt()
{
    throw SimulationStoppingError("To be implemented.");
}

double KinematicScalarIeJe::value()
{
    throw SimulationStoppingError("To be implemented.");
}

void KinematicScalarIeJe::initializeLocally()
{
    prtFrmI = eFrmI->getPartFrame();
    prtFrmJ = eFrmJ->getPartFrame();
    has_qI = eFrmI->has_qX();
    has_qJ = eFrmJ->has_qX();
}

void KinematicScalarIeJe::initializeGlobally()
{
}

SpatialContainerFrame* KinematicScalarIeJe::partFrameI()
{
    return prtFrmI;
}

SpatialContainerFrame* KinematicScalarIeJe::partFrameJ()
{
    return prtFrmJ;
}
