#pragma once

#include "DispIeqJeqO.h"
#include "DisplacementDifferential.h"

namespace MbD {
    // r_IJ^O(qI,sI,qJ,sJ). Stationary supports have s but no body-q block.
    class DispIeqsJeqsO : public DispIeqJeqO {
    public:
        DispIeqsJeqsO(EndFrmsptr i, EndFrmsptr j) : DispIeqJeqO(i,j) {}
        static std::shared_ptr<DispIeqsJeqsO> With(EndFrmsptr i, EndFrmsptr j);
        void initialize() override;
        void initializeGlobally() override;
        void useEquationNumbers() override;
        void simUpdateAll() override;
        void calcVector() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcppVectorpEJpEJ() override;
        void calcpVectorpXI() override;
        void calcpVectorpEI() override;
        void calcppVectorpEIpEI() override;

        ContactDetail::Vector differential(const std::vector<size_t>& columns) const;
        const std::vector<size_t>& coordinateIndices() const { return derivatives_.coordinateIndices(); }
        const ContactDetail::Scalar& component(size_t axis) const { return derivatives_.component(axis); }
        std::vector<double> coordinateRates() const { return derivatives_.coordinateRates(); }
        std::vector<double> coordinateAccelerations() const { return derivatives_.coordinateAccelerations(); }
        FMatDsptr firstDerivative(DisplacementCoordinate coordinate) const { return derivatives_.first(coordinate); }
        FMatFColDsptr secondDerivative(DisplacementCoordinate a, DisplacementCoordinate b) const { return derivatives_.second(a,b); }
        FMatDsptr secondComponent(size_t axis, DisplacementCoordinate a, DisplacementCoordinate b) const { return derivatives_.secondComponent(axis,a,b); }

        FMatDsptr getpVectorpXI() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getpVectorpEJ() override;
        FMatDsptr getpVectorpSI() const;
        FMatDsptr getpVectorpSJ() const;
        FMatFColDsptr getppVectorpXIpXI() override;
        FMatFColDsptr getppVectorpXIpEI() override;
        FMatFColDsptr getppVectorpEIpEI() override;
        FMatFColDsptr getppVectorpXIpXJ() override;
        FMatFColDsptr getppVectorpXIpEJ() override;
        FMatFColDsptr getppVectorpEIpXJ() override;
        FMatFColDsptr getppVectorpEIpEJ() override;
        FMatFColDsptr getppVectorpXJpXJ() override;
        FMatFColDsptr getppVectorpXJpEJ() override;
        FMatFColDsptr getppVectorpEJpEJ() override;
        FMatDsptr getppCompipEIpEI(size_t axis) override;
        FMatDsptr getppCompipEJpEJ(size_t axis) override;
        FColDsptr getpVectorpt() override;
        FColDsptr getppVectorptpt() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getppVectorpEJpt() override;
    private:
        std::shared_ptr<EndFrame> frameI_, frameJ_;
        DisplacementDifferential derivatives_;
    };
}
