/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ASMTItemIJ.h"

namespace MbD {
    class ForceFunctionParser;
    class ASMTSymbolicFunctionIJ;

    class ASMTForceTorque : public ASMTItemIJ
    {
        //
    public:
        static std::shared_ptr<ASMTForceTorque> With();

        void updateFromMbD() override;
        std::shared_ptr<StateData> dataFromMbD() override;
        void compareResults2(AnalysisType type) override;
        void outputResults(AnalysisType type) override;
        void readForceTorqueSeries(std::vector<std::string>& lines);
        void storeOnLevel(std::ofstream& os, size_t level) override;
        void storeOnTimeSeries(std::ofstream& os) override;
        void createMbD() override;
        void deleteMbD() override;
        void nondimensionalizeInputs(const std::shared_ptr<Units>& units);
        std::shared_ptr<ForceFunctionParser> functionParser();
        bool isForceTorque() override;

    protected:
        void adoptInputs(ForceFunctionParser& parser);

    private:
        std::vector<std::weak_ptr<ASMTSymbolicFunctionIJ>> inputs;
        bool inputsFinalized = false;
    };
}

