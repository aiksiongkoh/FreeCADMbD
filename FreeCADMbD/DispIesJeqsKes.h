#pragma once

#include "DispIeJeqKe.h"
#include "DispIesJeqsO.h"

namespace MbD {
    // r_IJ^K(sI,qJ,sJ,sK). I and K are stationary; K defaults to I.
    // If K=I, SI and SK getters view the same total physical derivative block.
    class DispIesJeqsKes : public DispIeJeqKe {
    public:
        DispIesJeqsKes(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k) : DispIeJeqKe(i,j,k) {}
        static std::shared_ptr<DispIesJeqsKes> With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k = nullptr);
        void initialize() override;
        void initializeGlobally() override;
        void useEquationNumbers() override;
        void simUpdateAll() override;
        void calcVector() override;
        bool usesPhysicalCoordinates() const override { return true; }
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcppVectorpEJpEJ() override;

        EndFrmsptr geteFrmK() override { return eFrmK; }
        std::shared_ptr<DispIesJeqsO> worldDisplacement() const;
        ContactDetail::Vector differential(const std::vector<size_t>& columns) const;
        FColDsptr referenceAxis(size_t axis) const;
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
        FMatDsptr getpVectorpEK() override;
        FMatDsptr getpVectorpSI() const;
        FMatDsptr getpVectorpSJ() const;
        FMatDsptr getpVectorpSK() const;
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
        FMatFColDsptr getppVectorpXIpEK() override;
        FMatFColDsptr getppVectorpEIpEK() override;
        FMatFColDsptr getppVectorpXJpEK() override;
        FMatFColDsptr getppVectorpEJpEK() override;
        FMatFColDsptr getppVectorpEKpEK() override;
        FMatDsptr getppCompipEIpEI(size_t axis) override;
        FMatDsptr getppCompipEJpEJ(size_t axis) override;
        FColDsptr getpVectorpt() override;
        FColDsptr getppVectorptpt() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getppVectorpEJpt() override;
        FMatDsptr getppVectorpEKpt() override;
    private:
        std::shared_ptr<EndFrame> frameK_;
        DisplacementDifferential derivatives_;
    };
}
