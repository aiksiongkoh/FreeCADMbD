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
#include "Units.h"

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
        void nondimensionalize(const std::shared_ptr<Units>& units);
        static void nondimensionalizeAll(const std::vector<std::weak_ptr<ASMTSymbolicFunctionIJ>>& inputs,
                                        const std::shared_ptr<Units>& units);
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;

        std::shared_ptr<ASMTItemIJ> geoIJ;

    protected:
        virtual double characteristicScale(const std::shared_ptr<Units>& units) const;
        void bindQuantity(const std::shared_ptr<KinematicScalarIeJe>& quantity);

    private:
        Symsptr scaledExpression(const std::shared_ptr<Units>& units) const;
        bool scaleFinalized = false;
    };
}
