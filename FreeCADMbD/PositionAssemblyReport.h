#pragma once

#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <vector>

namespace MbD {
    enum class PositionUnit { Scalar, Radian, Metre };
    enum class PositionRole { Active, Removed, Released };

    // Signed geometric mismatch in solver coordinates, before conversion to SI.
    struct PositionResidual {
        std::string kind = "Unsupported";
        PositionUnit unit = PositionUnit::Scalar;
        double value = std::numeric_limits<double>::quiet_NaN();
        std::optional<size_t> axisI, axisJ;
    };

    struct PositionEquation {
        std::string owner;
        size_t slot;
        PositionRole role;
        PositionResidual residual;
        double errorSI, normalizedError;
    };

    // A diagnostic snapshot. No references to the solver graph survive the position phase.
    struct PositionAssemblyReport {
        static constexpr double tolerance = 1.0e-10;
        double seconds = std::numeric_limits<double>::quiet_NaN();
        double referenceLength = std::numeric_limits<double>::quiet_NaN();
        std::vector<PositionEquation> equations;
        bool complete = false;
        size_t violations = 0;
        std::optional<size_t> worst;
        bool withinTolerance() const { return complete && violations == 0; }
    };

    // One initial position phase, including all redundancy passes. This
    // record survives retirement of its System and never refers to that graph.
    struct PositionAssemblyAttempt {
        enum class Outcome { NotStarted, Stopped, IterationLimit, ExcessResidual, Incomplete, Accepted };
        Outcome outcome = Outcome::NotStarted;
        bool safeguarded = false;
        size_t updates = 0, limitedUpdates = 0, removed = 0;
        std::optional<PositionAssemblyReport> report;
        bool retryable() const {
            return !safeguarded && (outcome == Outcome::IterationLimit || outcome == Outcome::ExcessResidual);
        }
    };
}
