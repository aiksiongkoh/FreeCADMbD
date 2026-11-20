/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "Item.h"

namespace MbD {
    class CartesianFrame : public Item
    {
    public:
        CartesianFrame() {}
        CartesianFrame(const std::string& str);
        static std::shared_ptr<CartesianFrame> With(const std::string& str) = delete;
        void initialize() override = 0;
        virtual bool has_qX() const;
        virtual bool has_s() const;
        virtual size_t iqX() const;
        virtual size_t iqE() const;

    };
}

