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

// Small-angle X rotation: -A23 (Smalltalk's one-based axes).
namespace MbD {
    class DAngleXIeJe : public KinematicScalarIeJe
    {
    public:
        DAngleXIeJe() = default;
        DAngleXIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<DAngleXIeJe> With();
        static std::shared_ptr<DAngleXIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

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
        std::shared_ptr<DirectionCosineIeJe> aA23IeJe;

    private:
        void init_aA23IeJe();
        double thex = 0.0;
        FRowDsptr pthexpEI, pthexpEJ;
        FMatDsptr ppthexpEIpEI, ppthexpEIpEJ, ppthexpEJpEJ;
    };
}
