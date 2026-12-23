/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once
#include <initializer_list>
#include <memory>
#include <optional>

#include "ConstraintSet.h"
#include "EulerAngles.h"

namespace MbD {
    class Symbolic;
    class SymTime;
    using Symsptr = std::shared_ptr<Symbolic>;
    class EndFrame;

    class PrescribedMotion : public ConstraintSet
    {
    public:
        PrescribedMotion() {}
        PrescribedMotion(const std::string& str) : ConstraintSet(str) {}
        static std::shared_ptr<PrescribedMotion> With(const std::string& str);
        void initialize() override;

        void connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj) override;
        virtual void initMotions();
        // Positive rad/s when a single drive rate can be established from SI inputs.
        virtual std::optional<double> characteristicAngularFrequency(const SymTime&) const
        {
            return std::nullopt;
        }

        // SI displacements remain available for scale selection and reinitialization.
        std::shared_ptr<FullColumn<Symsptr>> dispIJIBlks;
        std::shared_ptr<EulerAngles<Symsptr>> eulerAngleIJJBlks;

    protected:
        enum class Component { Angle, Displacement };
        std::optional<double> componentFrequency(const SymTime& clock, Component kind,
                                                 std::size_t axis) const;
        std::optional<double> combinedFrequency(const SymTime& clock,
            std::initializer_list<Component> components, std::optional<std::size_t> axis = std::nullopt) const;

    private:
        std::shared_ptr<FullColumn<Symsptr>> dimensionlessDisplacementBlocks() const;
    };
}

