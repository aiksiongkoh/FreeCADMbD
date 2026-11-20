/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicIeJe.h"
#include "DispIeJeO.h"

namespace MbD {
    class DistIeJe : public KinematicIeJe
    {
    public:
        DistIeJe() {}
        DistIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicIeJe(frmi, frmj) {}
        static std::shared_ptr<DistIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void initialize() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void simUpdateAll() override;
        virtual void calcPrivate();
        double value() override;
        virtual FMatDsptr puIeJeOpX(SpatialContainerFrame* partFrame);
        virtual FMatDsptr puIeJeOpE(SpatialContainerFrame* partFrame);
        FMatDsptr puIeJeOpEI() override;
        FMatDsptr puIeJeOpXI() override;
        FMatDsptr puIeJeOpEJ() override;
        FMatDsptr puIeJeOpXJ() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepXI() override;
        
        // dispIeJeO is updated at global level
        std::shared_ptr<DispIeJeO> dispIeJeO; 
        double rIeJe = std::numeric_limits<double>::min();
        FColDsptr rIeJeO, uIeJeO, muIeJeO;
    };
}

