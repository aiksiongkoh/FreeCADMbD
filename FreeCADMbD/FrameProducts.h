#pragma once

#include "FullColumn.h"
#include "FullMatrix.h"

namespace MbD::detail::frame {

inline bool hasShape(const FMatDsptr& matrix, size_t columns)
{
    if (!matrix || matrix->size() != 3) return false;
    for (const auto& row : *matrix)
        if (!row || row->size() != columns) return false;
    return true;
}

// A retained row is a snapshot even if nobody retained its parent matrix.
inline bool reusable(const FMatDsptr& matrix, size_t columns)
{
    if (matrix.use_count() != 1 || !hasShape(matrix, columns)) return false;
    for (const auto& row : *matrix)
        if (row.use_count() != 1) return false;
    return true;
}

inline void updateRotation(FMatDsptr& result, const FMatDsptr& left, const FMatDsptr& right)
{
    if (result == left || result == right || !reusable(result, 3) ||
        !hasShape(left, 3) || !hasShape(right, 3)) {
        result = left->timesFullMatrix(right);
        return;
    }
    // Match FullRow::productWithRows, including the order of accumulation.
    for (size_t i = 0; i < 3; ++i) {
        const auto& a = *left->at(i);
        auto& row = *result->at(i);
        for (size_t j = 0; j < 3; ++j) {
            double value = right->at(0)->at(j) * a.at(0);
            value += right->at(1)->at(j) * a.at(1);
            value += right->at(2)->at(j) * a.at(2);
            row.at(j) = value;
        }
    }
}

inline void updatePosition(FColDsptr& result, const FColDsptr& origin,
                           const FMatDsptr& rotation, const FColDsptr& offset)
{
    if (!result || result == origin || result == offset || result.use_count() != 1 ||
        result->size() != 3 || origin->size() != 3 || !offset || offset->size() != 3 ||
        !hasShape(rotation, 3)) {
        result = origin->plusFullColumn(rotation->timesFullColumn(offset));
        return;
    }
    for (size_t i = 0; i < 3; ++i)
        result->at(i) = origin->at(i) + rotation->at(i)->timesFullColumn(offset.get());
}

}
