/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "DispIeqJeqKe.h"

namespace MbD {
    class DispIeqJeqKeq : public DispIeqJeqKe
    {
        //prIeJeOpXJ prIeJeOpEJ pprIeJeOpEJpEJ 
    public:
        DispIeqJeqKeq() {}
        DispIeqJeqKeq(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeqJeqKe(frmi, frmj) {}
        DispIeqJeqKeq(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk) : DispIeqJeqKe(frmi, frmj, frmk) {}
        static std::shared_ptr<DispIeqJeqKeq> With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk = nullptr);

        void simUpdateAll() override;
        void calcpVectorpEK() override;
        void calcppVectorpXIpEK() override;
        void calcppVectorpEIpEK() override;
        void calcppVectorpXJpEK() override;
        void calcppVectorpEJpEK() override;
        void calcppVectorpEKpEK() override;
        FMatDsptr getpVectorpEK() override;
        FMatFColDsptr getppVectorpXIpEK() override;
        FMatFColDsptr getppVectorpEIpEK() override;
        FMatFColDsptr getppVectorpXJpEK() override;
        FMatFColDsptr getppVectorpEJpEK() override;
        FMatFColDsptr getppVectorpEKpEK() override;
        FMatDsptr prIeJeKepEK;
        FMatFColDsptr pprIeJeKepXIpEK;
        FMatFColDsptr pprIeJeKepEIpEK;
        FMatFColDsptr pprIeJeKepXJpEK;
        FMatFColDsptr pprIeJeKepEJpEK;
        FMatFColDsptr pprIeJeKepEKpEK;

    };
}

