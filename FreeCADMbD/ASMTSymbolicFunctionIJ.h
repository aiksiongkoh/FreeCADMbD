/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ASMTSymbolicFunction.h"
#include "KinematicScalarIeJe.h"

namespace MbD {
    class ASMTSymbolicFunctionIJ : public ASMTSymbolicFunction
    {
        //
    public:
        ASMTSymbolicFunctionIJ() {}
        ASMTSymbolicFunctionIJ(std::shared_ptr<ASMTItemIJ> itemIJ);
        static std::shared_ptr<ASMTSymbolicFunctionIJ> With();

        virtual std::shared_ptr<KinematicScalarIeJe> mbdClassNew();
        virtual std::shared_ptr<KinematicScalarIeJe> mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj);
        void createMbD() override;
        virtual double asmtUnit();
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;

        std::shared_ptr<ASMTItemIJ> geoIJ;
    };
}
