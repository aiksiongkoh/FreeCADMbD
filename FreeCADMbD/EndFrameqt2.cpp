/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "EndFrameqt2.h"
#include "MarkerFrame.h"
#include "System.h"
#include "Symbolic.h"
#include "SymTime.h"
#include "EulerParameters.h"
#include "EulerAngles.h"
#include "EulerAnglesDot.h"
#include "EulerAnglesDDot.h"

using namespace MbD;

std::shared_ptr<EndFrameqt2> EndFrameqt2::With(const std::string& str)
{
    auto inst = std::make_shared<EndFrameqt2>(str);
    inst->initialize();
    return inst;
}

void EndFrameqt2::initpthe1x2y3zptBlks()
{
    auto mbdTime = root()->time;
    auto eulerAngles = std::static_pointer_cast<EulerAngles<Symsptr>>(the1x2y3zBlks);
    pthe1x2y3zptBlks = eulerAngles->differentiateWRT(mbdTime);
}

void EndFrameqt2::initppthe1x2y3zptptBlks()
{
    auto mbdTime = root()->time;
    auto eulerAnglesDot = std::static_pointer_cast<EulerAnglesDot<Symsptr>>(pthe1x2y3zptBlks);
    ppthe1x2y3zptptBlks = eulerAnglesDot->differentiateWRT(mbdTime);
}

void EndFrameqt2::evalAme()
{
    if (!the1x2y3zBlks) return;
    auto eulerAngles = std::static_pointer_cast<EulerAngles<Symsptr>>(the1x2y3zBlks);
    eulerAngles->calc();
    aAme = eulerAngles->aA;
}

void EndFrameqt2::evalpAmept()
{
    if (!pthe1x2y3zptBlks) return;
    auto eulerAnglesDot = std::static_pointer_cast<EulerAnglesDot<Symsptr>>(pthe1x2y3zptBlks);
    eulerAnglesDot->calc();
    pAmept = eulerAnglesDot->aAdot;

}

void EndFrameqt2::evalppAmeptpt()
{
    if (!ppthe1x2y3zptptBlks) return;
    auto eulerAnglesDDot = std::static_pointer_cast<EulerAnglesDDot<Symsptr>>(ppthe1x2y3zptptBlks);
    eulerAnglesDDot->calc();
    ppAmeptpt = eulerAnglesDDot->aAddot;
}
