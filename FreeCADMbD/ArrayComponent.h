#pragma once

#include <cmath>
#include <fstream>
#include <locale>
#include <type_traits>
#include <utility>

#include "SimulationStoppingError.h"

namespace MbD::detail {
    // Scalar algebra uses double. Object components retain their own
    // per-operation protocols for symbolic expressions and nested blocks.
    template<typename T>
    concept AlgebraComponent = std::is_same_v<T, double> || !std::is_arithmetic_v<T>;

    template<typename T>
    concept StorageComponent = AlgebraComponent<T> || std::is_integral_v<T>;

    inline void requireConditioningTolerance(double tol) {
        if (std::isnan(tol))
            throw SimulationStoppingError("NaN conditioning tolerance.");
        if (!std::isfinite(tol) || tol < 0)
            throw SimulationStoppingError("Conditioning tolerance must be finite and nonnegative.");
    }

    // Merely storing a component must not require an output operator.
    template<typename T>
    void writeComponent(std::ostream& out, const T& component) {
        if constexpr (requires { out << component; })
            out << component;
        else
            throw SimulationStoppingError("Array component does not support stream output.");
    }

    // Evaluate the complete CSV before opening a possibly existing destination.
    inline void writeArrayCSV(const std::string& filename, const std::string& csv,
                              std::ios_base::openmode mode) {
        std::ofstream out(filename, mode);
        if (!out) throw SimulationStoppingError("Cannot open CSV file " + filename);
        out << csv << '\n';
        out.close();
        if (!out) throw SimulationStoppingError("Cannot write CSV file " + filename);
    }
}
