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
    class ASMTrIJKi : public ASMTSymbolicFunctionIJKi
    {
        //
    protected:
        double characteristicScale(const std::shared_ptr<Units>& units) const override { return units->length; }

    public:
        static std::shared_ptr<ASMTrIJKi> With();
        std::shared_ptr<KinematicScalarIeJe> mbdClassNew() override;

    };
}

