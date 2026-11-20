#pragma once

#include "DirectionCosineIeqJeq.h"
#include "DirectionCosineDifferential.h"

namespace MbD {
    // Contact-axis cosine with moving I and moving J.
    class DirectionCosineIeqsJeqs : public DirectionCosineIeqJeq {
    public:
        DirectionCosineIeqsJeqs(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
            : DirectionCosineIeqJeq(i,j,axisI,axisJ) {}
        static std::shared_ptr<DirectionCosineIeqsJeqs> With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ);
        void initialize() override;
        void initializeGlobally() override { simUpdateAll(); }
        void useEquationNumbers() override { simUpdateAll(); }
        void simUpdateAll() override;

        ContactDetail::Scalar differential(const std::vector<size_t>& columns) const override {
            return derivatives_.differential(columns,axisI,axisJ);
        }
        const std::vector<size_t>& coordinateIndices() const { return derivatives_.coordinateIndices(); }
        const ContactDetail::Scalar& component() const { return derivatives_.component(); }
        FRowDsptr firstDerivative(DirectionCosineCoordinate coordinate) const { return derivatives_.first(coordinate); }
        FMatDsptr secondDerivative(DirectionCosineCoordinate a, DirectionCosineCoordinate b) const { return derivatives_.second(a,b); }
        FRowDsptr pvaluepSI() const { return firstDerivative(DirectionCosineCoordinate::SI); }
        FRowDsptr pvaluepSJ() const { return firstDerivative(DirectionCosineCoordinate::SJ); }
        FRowDsptr pvaluepEI() override { return firstDerivative(DirectionCosineCoordinate::EI); }
        FRowDsptr pvaluepEJ() override { return firstDerivative(DirectionCosineCoordinate::EJ); }
        FMatDsptr ppvaluepEIpEI() override { return secondDerivative(DirectionCosineCoordinate::EI,DirectionCosineCoordinate::EI); }
        FMatDsptr ppvaluepEIpEJ() override { return secondDerivative(DirectionCosineCoordinate::EI,DirectionCosineCoordinate::EJ); }
        FMatDsptr ppvaluepEJpEJ() override { return secondDerivative(DirectionCosineCoordinate::EJ,DirectionCosineCoordinate::EJ); }
    private:
        DirectionCosineDifferential derivatives_;
    };
}
