// Isolated orientation experiment. No changes to the EulerParameters caches
// or the production corrector. Inputs are finite and near unit length.
#include "EulerParameters.h"
#include "GESpMatParPvPrecise.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {
using namespace MbD;
using Quaternion = std::array<double, 4>;
using Rotation = std::array<std::array<double, 3>, 3>;

// Grow an expansion with TwoSum. The remainder of each rounded product
// comes from fma. This is a reference experiment, not a performance kernel.
struct Expansion {
    std::vector<double> terms;

    void add(double x) {
        size_t used = 0;
        for (double y : terms) {
            const double sum = x + y;
            const double z = sum - x;
            const double low = (x - (sum - z)) + (y - z);
            if (low != 0.0) terms[used++] = low;
            x = sum;
        }
        terms.resize(used);
        if (x != 0.0) terms.push_back(x);
    }

    void product(double x, double y) {
        const double high = x*y;
        add(std::fma(x,y,-high));
        add(high);
    }

    double value() const {
        // Collapse from the largest term. If a halfway remainder has a
        // same-sign tail, resolve the tie before discarding that tail.
        double sum = 0.0;
        for (size_t i = terms.size(); i > 0; --i) {
            const double x = sum, y = terms[i-1];
            sum = x+y;
            const double z = sum-x;
            const double low = (x-(sum-z)) + (y-z);
            if (low == 0.0) continue;
            if (i > 1 && std::signbit(low) == std::signbit(terms[i-2])) {
                const double adjusted = sum + 2.0*low;
                if (adjusted-sum == 2.0*low) sum = adjusted;
            }
            break;
        }
        return sum;
    }
};

double rearranged(const Quaternion& q, size_t i, size_t j) {
    if (i == j) {
        // Pair the larger positive and negative squares first.
        double a = q[i], b = q[3], c = q[(i+1)%3], d = q[(i+2)%3];
        if (std::abs(a) < std::abs(b)) std::swap(a,b);
        if (std::abs(c) < std::abs(d)) std::swap(c,d);
        return (a-c)*(a+c) + (b-d)*(b+d);
    }
    const size_t k = 3-i-j;
    const double sign = (i+1)%3 == j ? -1.0 : 1.0;
    return 2.0*(q[i]*q[j] + sign*q[k]*q[3]);
}

void evaluate(const Quaternion& q, const Rotation& marker, const std::string& method,
              bool step, bool normalizeResidual, bool retainEntries) {
    auto e = EulerParameters<double>::With({q[0],q[1],q[2],q[3]});
    e->calcABC();
    const bool carry = method == "carry";
    Rotation matrix{};
    Expansion products[3][3];
    for (size_t i = 0; i < 3; ++i) for (size_t j = 0; j < 3; ++j) {
        double& a = matrix[i][j];
        if (method == "current" || method == "marker") a = e->aA->atij(i,j);
        else if (method == "rearranged") a = rearranged(q,i,j);
        else {
            for (size_t k = 0; k < 4; ++k) {
                const double x = e->aB->atij(i,k), y = e->aC->atij(j,k);
                if (method == "fma") a = std::fma(x,y,a);
                else products[i][j].product(x,y);
            }
            if (method != "fma") a = products[i][j].value();
        }
        std::cout << a << ' ';
    }

    // Ground axes -Z and +Y select rows 2 and 1 of the moving marker.
    constexpr size_t row[] = {2,1,1}, col[] = {0,0,1};
    constexpr double sign[] = {-1.0,1.0,1.0};
    std::array<double,3> g{};
    for (size_t r = 0; r < 3; ++r) {
        Expansion dot;
        for (size_t k = 0; k < 3; ++k) {
            const double b = marker[k][col[r]];
            if (carry) {
                for (double term : products[row[r]][k].terms) dot.product(term,b);
            } else if (method == "both" || method == "marker") {
                dot.product(matrix[row[r]][k],b);
            } else g[r] += matrix[row[r]][k]*b;
        }
        if (carry || method == "both" || method == "marker") g[r] = dot.value();
        g[r] *= sign[r];
        std::cout << g[r] << ' ';
    }
    if (step) {
        e->calcpApE();
        auto jac = std::make_shared<SparseMatrix<double>>(4,4);
        auto rhs = FullColumn<double>::With(4,0.0);
        rhs->at(0) = 1.0 - e->sumOfSquares();
        if (normalizeResidual) {
            // Separate control to distinguish normalization from rotation.
            Expansion normalization;
            normalization.add(-1.0);
            for (double component : q) normalization.product(component,component);
            rhs->at(0) = -normalization.value();
        }
        for (size_t j = 0; j < 4; ++j) {
            jac->atijput(0,j,2.0*q[j]);
            for (size_t r = 0; r < 3; ++r) {
                double derivative = 0.0;
                for (size_t k = 0; k < 3; ++k)
                    derivative += e->pApE->at(j)->atij(row[r],k)*marker[k][col[r]];
                jac->atijput(r+1,j,sign[r]*derivative);
                rhs->at(r+1) = -g[r];
            }
        }
        auto solver = GESpMatParPvPrecise::With();
        // A diagnostic control on this well-conditioned 4x4 block only.
        if (retainEntries) solver->singularPivotTolerance = std::numeric_limits<double>::min();
        const auto dx = solver->solvewithsaveOriginal(jac,rhs,true);
        for (size_t j = 0; j < 4; ++j) std::cout << q[j]+dx->at(j) << ' ';
    }
    std::cout << '\n';
}
}

int main() {
    Rotation marker;
    for (auto& row : marker) for (double& x : row) if (!(std::cin >> x)) return 1;
    std::cout << std::setprecision(std::numeric_limits<double>::max_digits10);
    Quaternion q;
    std::string method;
    bool step, normalizeResidual, retainEntries;
    while (std::cin >> method) {
        if (method != "current" && method != "rearranged" && method != "fma" &&
            method != "compensated" && method != "marker" && method != "both" && method != "carry")
            return 1;
        if (!(std::cin >> step >> normalizeResidual >> retainEntries)) return 1;
        for (double& x : q) if (!(std::cin >> x)) return 1;
        evaluate(q,marker,method,step,normalizeResidual,retainEntries);
    }
}
