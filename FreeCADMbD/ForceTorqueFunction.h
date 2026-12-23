/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ForceTorqueItem.h"
#include "MbDSymbolicFunction.h"

namespace MbD {
    class ForceTorqueFunction : public ForceTorqueItem
    {
        //
    public:
        static std::shared_ptr<ForceTorqueFunction> With();
        void initialize() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;

        void simUpdateAll() override;
        Symsptr getformula();
        void setformula(Symsptr function);
        double forTor();
        double value();
        FRowDsptr pvaluepX(SpatialContainerFrame* partFrame);
        FRowDsptr pvaluepE(SpatialContainerFrame* partFrame);
        FRowDsptr pvaluepXdot(SpatialContainerFrame* partFrame);
        FRowDsptr pvaluepEdot(SpatialContainerFrame* partFrame);
        void initializeGlobally() override;
        void initializeLocally() override;
        void postAccICIteration() override;
        void postCollisionCorrectorIteration() override;
        void postCollisionPredictor() override;
        void postDynCorrectorIteration() override;
        void postDynOutput() override;
        void postDynPredictor() override;
        void postInput() override;
        void postStaticIteration() override;
        void preAccIC() override;
        void preDynOutput() override;
        void preStatic() override;
        FColDsptr pFTpkineIJs();
        FColDsptr pFTpkinedotIJs();
        FColDsptr pFTpJtActs();

        std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> kineIJs;
        std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> kinedotIJs;
        std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> jointActions;
        Symsptr forTorFunc;
        std::shared_ptr<std::vector<Symsptr>> pFTpkineIJFuncs;
        std::shared_ptr<std::vector<Symsptr>> pFTpkinedotIJFuncs;
        std::shared_ptr<std::vector<Symsptr>> pFTpJtActFuncs;

    private:
        friend class ForceTorqueIJ;
        Symsptr scaledOutput(double scale) const;
        void installScaledOutput(Symsptr formula) noexcept;
        bool outputFinalized = false;
    };
}
