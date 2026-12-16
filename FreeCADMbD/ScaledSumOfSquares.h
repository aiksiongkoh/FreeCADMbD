#pragma once

#include <cmath>
#include <cstddef>
#include <limits>
#include "SimulationStoppingError.h"

namespace MbD::detail {
    // Accumulate squares relative to the largest magnitude. The represented sum
    // need not fit in a double for its norm, RMS, or normalized values to fit.
    class ScaledSumOfSquares {
    public:
        void add(double value) {
            if (std::isnan(value))
                throw SimulationStoppingError("NaN component in norm calculation.");
            if (std::isinf(value)) { hasInfinity_ = true; return; }
            const double magnitude = std::abs(value);
            if (magnitude == 0) return;
            // Retain established rounding for ordinary inputs. Scaled arithmetic
            // remains available when squaring or summing loses the finite range.
            const double square = value * value;
            directSum_ += square;
            directSafe_ = directSafe_ && std::isnormal(square) && std::isfinite(directSum_);
            if (magnitude > scale_) {
                const double ratio = scale_ / magnitude;
                sum_ = 1 + sum_ * ratio * ratio;
                scale_ = magnitude;
            } else {
                const double ratio = magnitude / scale_;
                sum_ += ratio * ratio;
            }
        }

        bool finite() const { return !hasInfinity_; }
        bool zero() const { return finite() && scale_ == 0; }
        double sumOfSquares() const {
            if (hasInfinity_) return std::numeric_limits<double>::infinity();
            if (directSafe_) return directSum_;
            // Apply the scale twice. Squaring it first can round away all
            // contributions even when their combined square sum is representable.
            return (sum_ * scale_) * scale_;
        }
        double norm() const {
            if (hasInfinity_) return std::numeric_limits<double>::infinity();
            if (directSafe_) return std::sqrt(directSum_);
            return scale_ * std::sqrt(sum_);
        }
        double rootMeanSquare(std::size_t count) const {
            if (count == 0) return std::numeric_limits<double>::quiet_NaN();
            if (hasInfinity_) return std::numeric_limits<double>::infinity();
            const double mean = directSum_ / static_cast<double>(count);
            if (directSafe_ && (std::isnormal(mean) || zero())) return std::sqrt(mean);
            return scale_ * std::sqrt(sum_ / static_cast<double>(count));
        }
        double normalized(double value) const {
            if (directSafe_) return value * (1.0 / std::sqrt(directSum_));
            return (value / scale_) / std::sqrt(sum_);
        }

    private:
        double scale_ = 0;
        double sum_ = 0;
        double directSum_ = 0;
        bool directSafe_ = true;
        bool hasInfinity_ = false;
    };
}
