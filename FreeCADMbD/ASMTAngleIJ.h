/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ASMTSymbolicFunctionIJ.h"

namespace MbD {
    class ASMTAngleIJ : public ASMTSymbolicFunctionIJ
    {
        //
    protected:
        double characteristicScale(const std::shared_ptr<Units>& units) const override { return units->angle; }

    public:
        static std::shared_ptr<ASMTAngleIJ> With();

    };
}

