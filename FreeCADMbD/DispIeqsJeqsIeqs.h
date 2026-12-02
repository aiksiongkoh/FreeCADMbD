/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DispIeqJeqIeq.h"
#include "DisplacementDifferential.h"

namespace MbD {
    // Parameterized displacement in I's normalized contact basis. Body and
    // contact-parameter blocks include both endpoint and reference-I contributions.
    // K is not an independent coordinate role.
    class DispIeqsJeqsIeqs : public DispIeqJeqIeq
    {
    public:
        DispIeqsJeqsIeqs(EndFrmsptr i, EndFrmsptr j) : DispIeqJeqIeq(i,j) {}
        static std::shared_ptr<DispIeqsJeqsIeqs> With(EndFrmsptr i, EndFrmsptr j);
        void initialize() override;
        void initializeGlobally() override;
        void useEquationNumbers() override;
        void simUpdateAll() override;
        void calcVector() override;
        void calcpVectorpXI() override;
        void calcpVectorpEI() override;
        void calcppVectorpXIpEI() override;
        void calcppVectorpEIpEI() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcppVectorpEIpXJ() override;
        void calcppVectorpEIpEJ() override;
        void calcppVectorpEJpEJ() override;

        std::shared_ptr<DispIeJeO> worldDisplacement() const { return dispIeJeO; }
        ContactDetail::Vector differential(const std::vector<size_t>& columns) const;
        FColDsptr referenceAxis(size_t axis) const;
        const std::vector<size_t>& coordinateIndices() const { return derivatives_.coordinateIndices(); }
        const ContactDetail::Scalar& component(size_t axis) const { return derivatives_.component(axis); }
        std::vector<double> coordinateRates() const { return derivatives_.coordinateRates(); }
        std::vector<double> coordinateAccelerations() const { return derivatives_.coordinateAccelerations(); }
        FMatDsptr firstDerivative(DisplacementCoordinate coordinate) const { return derivatives_.first(coordinate); }
        FMatFColDsptr secondDerivative(DisplacementCoordinate a, DisplacementCoordinate b) const { return derivatives_.second(a,b); }
        FMatDsptr secondComponent(size_t axis, DisplacementCoordinate a, DisplacementCoordinate b) const { return derivatives_.secondComponent(axis,a,b); }
        FMatDsptr getpVectorpSI() const;
        FMatDsptr getpVectorpSJ() const;
        FMatDsptr getpVectorpXI() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getpVectorpEJ() override;
        FMatDsptr getppVectorpEJpt() override;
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

    private:
        DisplacementDifferential derivatives_;
    };
}
