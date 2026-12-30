#pragma once

#include "FullMatrix.h"
#include "SparseMatrix.h"

namespace MbD {
    // Linearize (1-b) G + (b/a0) (Gq qdot + Gt) at fixed b and a0.
    // The original row already supplies Gq because d(qdot)/dq = a0 I.
    class ConstraintRate
    {
    public:
        ConstraintRate(const SpMatDsptr& matrix, size_t row, const FColDsptr& velocity, double factor)
            : jacobian(matrix), index(row), rates(velocity), scale(factor),
              value(matrix->at(row)->timesFullColumn(velocity)) {}

        double velocity(size_t i) const { return rates->at(i); }

        void add(size_t column, double derivative)
        {
            if (derivative != 0.0)
                jacobian->atijplusNumber(index, column, scale * derivative);
        }

        // Apply a diagonal Hessian block or both halves of a mixed block.
        void block(size_t first, size_t second, const FMatDsptr& hessian, bool mixed = false)
        {
            if (first == SIZE_MAX || second == SIZE_MAX) return;
            for (size_t i = 0; i < hessian->nrow(); ++i) {
                for (size_t j = 0; j < hessian->ncol(); ++j) {
                    const double entry = hessian->atij(i, j);
                    add(first + i, entry * rates->at(second + j));
                    if (mixed) add(second + j, entry * rates->at(first + i));
                }
            }
        }

        void timePartial(size_t first, const FRowDsptr& partial)
        {
            for (size_t i = 0; i < partial->size(); ++i)
                add(first + i, partial->at(i));
        }

        double residual(double position, double blend) const
        {
            return (1.0 - blend) * position + scale * (value + explicitRate);
        }

        double explicitRate = 0.0;

    private:
        SpMatDsptr jacobian;
        size_t index;
        FColDsptr rates;
        double scale, value;
    };
}
