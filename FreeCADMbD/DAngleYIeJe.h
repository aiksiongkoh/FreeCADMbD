/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once
#include "KinematicScalarIeJe.h"
#include "DirectionCosineIeJe.h"

// Small-angle Y rotation: +A13 (Smalltalk's one-based axes).
namespace MbD {
    class DAngleYIeJe : public KinematicScalarIeJe
    {
    public:
        DAngleYIeJe() = default;
        DAngleYIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<DAngleYIeJe> With();
        static std::shared_ptr<DAngleYIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void initialize() override;
        void initializeLocally() override;
        void initializeGlobally() override;
        void simUpdateAll() override;
        double value() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepEJ() override;
        FMatDsptr ppvaluepEIpEI() override;
        FMatDsptr ppvaluepEIpEJ() override;
        FMatDsptr ppvaluepEJpEJ() override;

        // Owned, unregistered collaborator; endpoint caches must be current.
        std::shared_ptr<DirectionCosineIeJe> aA13IeJe;

    private:
        void init_aA13IeJe();
        double they = 0.0;
        FRowDsptr ptheypEI, ptheypEJ;
        FMatDsptr pptheypEIpEI, pptheypEIpEJ, pptheypEJpEJ;
    };
}
