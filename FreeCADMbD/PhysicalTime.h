#pragma once

#include "ExpressionX.h"

namespace MbD {
    // SI time is a dependent coordinate. Only the solver clock stores a time value.
    class PhysicalTime final : public ExpressionX
    {
    public:
        static std::shared_ptr<PhysicalTime> With(const std::shared_ptr<SymTime>& clock);
        static std::shared_ptr<PhysicalTime> With(const std::shared_ptr<SymTime>& clock, double provisionalSecondsPerUnit);
        PhysicalTime(const PhysicalTime&) = delete;
        PhysicalTime& operator=(const PhysicalTime&) = delete;

        // Complete preparation before constructing derivatives with respect to the solver clock.
        void finalizeScale(double secondsPerUnit);
        bool isFinalized() const { return finalized; }
        double secondsPerUnit() const;
        double solverTimeFor(double seconds) const;
        void createMbD() override;
        double getValue() override;
        Symsptr differentiateWRT(Symsptr variable) override;
        void setValue(double) override;
        bool isClock(const SymTime& clock) const override;
        void arguments(Symsptr) override;
        using Symbolic::expandUntil;
        Symsptr expandUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>>) override;
        Symsptr simplifyUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>>) override;

    private:
        PhysicalTime(const std::shared_ptr<SymTime>& clock, double provisionalSecondsPerUnit);
        using ExpressionX::xexpression;
        using ExpressionX::expression;
        using FunctionX::xx;

        // ExpressionX permits replacement through a base pointer.
        bool bindingIntact() const;
        void requireBinding() const;
        const std::shared_ptr<SymTime> solverClock;
        std::shared_ptr<Constant> scale;
        Symsptr boundProduct;
        bool finalized = false;
    };
}
