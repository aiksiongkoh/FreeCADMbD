/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicScalarIeJe.h"

namespace MbD {
    // Scalar quantity depending on coordinates and coordinate rates. Rate does
    // not imply a total derivative of a quantity expressed in a moving frame.
    class KinematicScalarRateIeJe : public KinematicScalarIeJe
    {
        //
    public:
        KinematicScalarRateIeJe() {}
        KinematicScalarRateIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<KinematicScalarRateIeJe> With();
        static std::shared_ptr<KinematicScalarRateIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void simUpdateAll() override;
        void postStaticIteration() override;
        bool isKineIJ() override;
        bool isKinedotIJ() override;
        virtual FRowDsptr pvaluepXdot(SpatialContainerFrame* partFrame);
        virtual FRowDsptr pvaluepEdot(SpatialContainerFrame* partFrame);
        virtual FRowDsptr pvaluepEdotI();
        virtual FRowDsptr pvaluepEdotJ();
        virtual FRowDsptr pvaluepEdotK();
        virtual FRowDsptr pvaluepXdotI();
        virtual FRowDsptr pvaluepXdotJ();

    };
}

