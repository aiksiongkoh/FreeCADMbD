#pragma once

#include <array>
#include <cmath>
#include <vector>
#include "SimulationStoppingError.h"

namespace MbD::ContactDetail {
    // Second-order chain rule for the small contact coordinate block. No numerical differencing.
    struct Scalar {
        double value;
        std::vector<double> gradient;
        std::vector<std::vector<double>> hessian;
        Scalar(double value, size_t n) : value(value), gradient(n), hessian(n, std::vector<double>(n)) {}
    };
    inline Scalar operator+(const Scalar& a, const Scalar& b) {
        Scalar r(a.value + b.value, a.gradient.size());
        for (size_t i = 0; i < r.gradient.size(); ++i) {
            r.gradient[i] = a.gradient[i] + b.gradient[i];
            for (size_t j = 0; j < r.gradient.size(); ++j) r.hessian[i][j] = a.hessian[i][j] + b.hessian[i][j];
        }
        return r;
    }
    inline Scalar operator*(const Scalar& a, const Scalar& b) {
        Scalar r(a.value * b.value, a.gradient.size());
        for (size_t i = 0; i < r.gradient.size(); ++i) {
            r.gradient[i] = a.gradient[i] * b.value + a.value * b.gradient[i];
            for (size_t j = 0; j < r.gradient.size(); ++j)
                r.hessian[i][j] = a.hessian[i][j] * b.value + a.value * b.hessian[i][j]
                    + a.gradient[i] * b.gradient[j] + b.gradient[i] * a.gradient[j];
        }
        return r;
    }
    inline Scalar operator*(double a, const Scalar& b) { return Scalar(a, b.gradient.size()) * b; }
    inline Scalar operator-(const Scalar& a, const Scalar& b) { return a + (-1.0 * b); }
    inline Scalar inverseRoot(const Scalar& a) {
        if (!std::isfinite(a.value) || a.value <= 0)
            throw SimulationStoppingError("Singular contact tangent or normal.");
        const double f = 1 / std::sqrt(a.value), df = -0.5 * f / a.value, ddf = -1.5 * df / a.value;
        Scalar r(f, a.gradient.size());
        for (size_t i = 0; i < r.gradient.size(); ++i) {
            r.gradient[i] = df * a.gradient[i];
            for (size_t j = 0; j < r.gradient.size(); ++j)
                r.hessian[i][j] = df * a.hessian[i][j] + ddf * a.gradient[i] * a.gradient[j];
        }
        return r;
    }
    using Vector = std::array<Scalar, 3>;
    inline Scalar dot(const Vector& a, const Vector& b) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; }
    inline Vector cross(const Vector& a, const Vector& b) {
        return {a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]};
    }
    inline Vector unit(const Vector& a) {
        const auto f = inverseRoot(dot(a,a));
        return {a[0]*f, a[1]*f, a[2]*f};
    }
    struct Frame {
        Vector position, tangent, transverse, normal;
    };
}
