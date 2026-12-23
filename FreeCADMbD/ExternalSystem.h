/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include <memory>
#include "enum.h"
#include <string>

//#include "CADSystem.h"
//#include "ASMTAssembly.h"

namespace MbD {
    class CADSystem;
    class ASMTAssembly;
    class System;
    class SolverStatistics;

    class ExternalSystem
    {
        //
    public:
        static std::shared_ptr<ExternalSystem> With();
        static void noop();
        void initialize();

        void preMbDrun(std::shared_ptr<System> mbdSys);
        void nondimensionalizeInputs(const System& model);
        void discardFailedPreparation(const System& model);
        void updateFromMbD();
        void outputFor(AnalysisType type);
        void logString(const std::string& str);
        void logString(double value);
        void runOndselPiston();
        void runPiston();
        void postMbDrun();
        // The integrator retains solver coordinates. Only the progress text uses seconds.
        void useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats, double secondsPerUnit = 1.0);
        void useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats, double secondsPerUnit = 1.0);

        CADSystem* cadSystem = nullptr;
        ASMTAssembly* asmtAssembly = nullptr;

        // Direct createMbD() callers can build an input graph without an output target.
        std::weak_ptr<ASMTAssembly> inputAssembly;

    };
}

