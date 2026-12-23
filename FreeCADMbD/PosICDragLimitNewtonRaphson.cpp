/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "PosICDragLimitNewtonRaphson.h"
#include "SystemSolver.h"
#include "SimulationStoppingError.h"
#include "Part.h"
#include "Constraint.h"

using namespace MbD;

std::shared_ptr<PosICDragLimitNewtonRaphson> PosICDragLimitNewtonRaphson::With()
{
    auto newtonRaphson = std::make_shared<PosICDragLimitNewtonRaphson>();
    newtonRaphson->initialize();
    return newtonRaphson;
}

void PosICDragLimitNewtonRaphson::preRun()
{
    std::string str("MbD: Assembling system with limits. ");
    system->logString(str);
    system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) { 
        item->prePosIC(); 
        });

}

void PosICDragLimitNewtonRaphson::initializeGlobally()
{
    AnyPosICNewtonRaphson::initializeGlobally();
    iterMax = system->iterMaxPosKine;
    dxTol = system->errorTolPosKine;
}

void PosICDragLimitNewtonRaphson::setdragParts(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts)
{
    (void) dragParts;
    throw SimulationStoppingError("To be implemented.");
}

void PosICDragLimitNewtonRaphson::run()
{
    preRun();
    system->deactivateLimits();
    if (system->limitsSatisfied()) {
        std::string str("MbD: No limits reached. ");
        system->logString(str);
        return;
    }
    const auto limits = system->limits();
    for (const auto& limit : *limits) {
        if (limit->satisfied()) continue;
        limit->activate();
        try {
            preRun();
            initializeLocally();
            initializeGlobally();
            iterate();
            postRun();
        }
        catch (...) {
            limit->deactivate();
            throw;
        }
        limit->deactivate();
        if (system->limitsSatisfied()) return;
    }
    throw SimulationStoppingError("Limits cannot be satisfied.");
}

void PosICDragLimitNewtonRaphson::iterate()
{
    //VectorNewtonRaphson::iterate();    //Inlined to help debugging
    iterNo = SIZE_MAX;
    fillY();
    calcyNorm();
    yNorms->push_back(yNorm);

    while (true) {
        incrementIterNo();
        fillPyPx();
        //outputSpreadsheet();
        solveEquations();
        calcDXNormImproveRootCalcYNorm();
        if (isConverged()) {
            //std::cout << "iterNo = " << iterNo << std::endl;
            break;
        }
    }
}
