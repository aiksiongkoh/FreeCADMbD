#pragma once

#include <gtest/gtest.h>
#include <cmath>
#include <source_location>

namespace regression {
// Use with EXPECT_PRED2 so failures show the expression and both operands.
inline bool finiteGreaterThan(double value, double lowerBound)
{
    return std::isfinite(value) && std::isfinite(lowerBound) && value > lowerBound;
}

// A comparison alone silently skips NaN. Report the caller and preserve the
// last valid maximum so diagnostics can continue through the remaining samples.
inline bool recordMaximum(double& maximum, double sample,
                          std::source_location where = std::source_location::current())
{
    if (!std::isfinite(sample) || !std::isfinite(maximum)) {
        ADD_FAILURE_AT(where.file_name(), static_cast<int>(where.line()))
            << "Nonfinite maximum comparison: sample=" << sample << ", previous=" << maximum;
        return false;
    }
    if (sample <= maximum) return false;
    maximum = sample;
    return true;
}
}
