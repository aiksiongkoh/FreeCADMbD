/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ASMTSymbolicFunctionIJKi.h"

namespace MbD {
    class ASMTOmegaIJKi : public ASMTSymbolicFunctionIJKi
    {
        //
    protected:
        double characteristicScale(const std::shared_ptr<Units>& units) const override { return units->omega; }

    public:
        static std::shared_ptr<ASMTOmegaIJKi> With();
        std::shared_ptr<KinematicScalarIeJe> mbdClassNew() override;
        std::shared_ptr<KinematicScalarIeJe> kinematicWith(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk) override;


    };
}
