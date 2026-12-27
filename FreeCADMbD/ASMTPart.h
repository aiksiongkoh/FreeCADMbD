/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ASMTSpatialContainer.h"

namespace MbD {
    class PosVelAccData;

    class ASMTPart : public ASMTSpatialContainer
    {
        //
    public:
        static std::shared_ptr<ASMTPart> With();

        void parseASMT(std::vector<std::string>& lines) override;
        void readFeatureOrder(std::vector<std::string>& lines);
        void readPrincipalMassMarker(std::vector<std::string>& lines);
        void readPartSeries(std::vector<std::string>& lines);
        void setPrincipalMassMarker(std::shared_ptr<ASMTPrincipalMassMarker> aJ);
        ASMTPart* part() override;
        void createMbD() override;
        void updateFromMbD() override;
        void updateMbDFromPosition3D(FColDsptr position3D);
        std::shared_ptr<StateData> dataFromMbD() override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;
        std::shared_ptr<EulerParameters<double>> qEp();
        FColDsptr rOcmO() override;
        FColDsptr vOcmO() override;
        FColDsptr omeOpO() override;
        void initialize() override;

        void storeOnLevel(std::ofstream& os, size_t level) override;
        void storeOnLevelMassMarker(std::ofstream& os, size_t level) const;
        void storeOnTimeSeries(std::ofstream& os) override;

        std::shared_ptr<std::vector<std::shared_ptr<PosVelAccData>>> partSeries;
        std::shared_ptr<ASMTPrincipalMassMarker> principalMassMarker = nullptr;

    private:
        // CAD definitions are preserved as text, indented relative to FeatureOrder.
        std::vector<std::string> featureOrderLines;
    };
}

