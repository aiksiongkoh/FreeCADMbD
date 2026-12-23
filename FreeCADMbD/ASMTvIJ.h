/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ASMTSymbolicFunctionIJ.h"

namespace MbD {
    class ASMTvIJ : public ASMTSymbolicFunctionIJ
    {
        //
    protected:
        double characteristicScale(const std::shared_ptr<Units>& units) const override { return units->velocity; }

    public:
        static std::shared_ptr<ASMTvIJ> With();
        std::shared_ptr<KinematicScalarIeJe> mbdClassNew() override;
        void createMbD() override;
        std::shared_ptr<KinematicScalarIeJe> mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj) override;

    };
}

