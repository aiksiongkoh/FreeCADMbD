#pragma once

#include "ContactDifferential.h"
#include "EndFrame.h"

namespace MbD {
    // Additional assembly for massless contact coordinates. Body-coordinate
    // contributions remain the responsibility of the owning constraint's parent.
    class ContactParameterConstraint {
    public:
        void frames(EndFrmsptr i, EndFrmsptr j);
        bool useEquationNumbers();
        const std::vector<size_t>& coordinateIndices() const { return columns_; }
        void update(ContactDetail::Scalar differential);
        void addResidual(FColDsptr col, double multiplier) const;
        void addJacobian(SpMatDsptr mat, size_t equation, double multiplier,
                         bool row, bool transpose, bool hessian) const;
        void addAccelerationError(FColDsptr col, size_t equation, double multiplier) const;
    private:
        void requireNumbered() const;
        std::vector<double> coordinateValues(bool accelerations) const;
        std::array<EndFrmsptr,2> frames_;
        std::vector<size_t> columns_;
        std::vector<bool> parameter_;
        ContactDetail::Scalar differential_{0,0};
        bool ready_ = false;
    };
}
