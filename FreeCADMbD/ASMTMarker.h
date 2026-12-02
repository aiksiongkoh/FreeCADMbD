/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ASMTSpatialItem.h"
#include "FullColumn.h"
#include "FullMatrix.h"
#include "ASMTPart.h"

namespace MbD {
    class ASMTMarker : public ASMTSpatialItem
    {
        //
    public:
        static std::shared_ptr<ASMTMarker> With();

        void parseASMT(std::vector<std::string>& lines) override;
        // P is the ASMTPart frame; p is the MbD::Part principal mass frame.
        // Displacement from p to marker m, expressed in p, in ASMT length units.
        virtual FColDsptr rpmp();
        // Orientation of marker m relative to p: A_Pm = A_Pp * A_pm.
        virtual FMatDsptr aApm();
        void createMbD() override;
        void storeOnLevel(std::ofstream& os, size_t level) override;
        void updateFromInputState();

    };
}

