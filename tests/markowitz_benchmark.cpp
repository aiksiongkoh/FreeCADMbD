// Standalone Release benchmark. Keep timing and fill accounting in separate solves.
#include "GESpMatParPvMarkoFast.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace MbD;

namespace {
    struct Problem {
        SpMatDsptr a;
        FColDsptr b, expected;

        explicit Problem(size_t n)
            : a(std::make_shared<SparseMatrix<double>>(n, n)),
              b(std::make_shared<FullColumn<double>>(n, 0.0)),
              expected(std::make_shared<FullColumn<double>>(n, 0.0)) {}
    };

    // One constraint coupled to every diagonal equation. All products and
    // sums for the manufactured right-hand side are exact binary fractions.
    Problem arrowhead(size_t n, double diagonal)
    {
        Problem problem(n);
        auto& [a, b, x] = problem;
        x->at(n - 1) = 1.25;
        b->at(n - 1) = -1.25;
        a->atijput(n - 1, n - 1, -1);
        for (size_t i = 0; i + 1 < n; ++i) {
            a->atijput(i, i, diagonal);
            a->atijput(i, n - 1, 1);
            a->atijput(n - 1, i, 1);
            x->at(i) = (static_cast<int>(i % 13) - 6) / 8.0;
            b->at(i) = diagonal * x->at(i) + 1.25;
            b->at(n - 1) += x->at(i);
        }
        return problem;
    }

    // Exercise both production scaling paths without changing their defaults.
    template<class Solver>
    class Trial : public Solver {
    public:
        explicit Trial(double threshold) : threshold(threshold) { this->initialize(); }

        void doPivoting(size_t p) override
        {
            if constexpr (std::is_same_v<Solver, GESpMatParPvMarkoFast>)
                this->selectPivot(p, threshold, nullptr);
            else
                this->selectPivot(p, threshold, this->rowScalings.get());
        }
    private:
        double threshold;
    };

    size_t entries(const SpMatDsptr& matrix)
    {
        size_t count = 0;
        for (const auto& row : *matrix) count += row->size();
        return count;
    }

    struct Results {
        size_t fill = 0;
        double maxError = 0;
        std::vector<double> times;
    };

    void measure(GESpMatParPvMarko& solver, const Problem& problem, Results& results)
    {
        const auto& [a, b, expected] = problem;
        solver.preSolvewithsaveOriginal(a, b, true);
        const auto initial = entries(solver.matrixA);
        size_t removed = 0;
        for (size_t p = 0; p < a->size(); ++p) {
            solver.doPivoting(p);
            removed += solver.markowitzPivotColCount;
            solver.forwardEliminateWithPivot(p);
        }
        // Each eliminated row erases exactly one pivot entry. Count inserted
        // map keys, including those whose values later cancel to zero.
        results.fill += entries(solver.matrixA) + removed - initial;
        solver.backSubstituteIntoDU();
        for (size_t i = 0; i < expected->size(); ++i) {
            const double error = std::abs(solver.answerX->at(i) - expected->at(i));
            if (!std::isfinite(error)) throw std::runtime_error("Nonfinite solution");
            results.maxError = std::max(results.maxError, error);
        }
    }

    template<class Solver>
    void run(const char* name, const std::vector<Problem>& problems)
    {
        constexpr std::array thresholds{0.01, 0.1, 1.0};
        std::array<Results, thresholds.size()> results;
        for (size_t round = 0; round < 10; ++round) {
            for (size_t j = 0; j < thresholds.size(); ++j) {
                const auto k = (round + j) % thresholds.size();
                Trial<Solver> solver(thresholds[k]);
                if (round == 0) {
                    for (const auto& problem : problems) measure(solver, problem, results[k]);
                    continue;
                }
                constexpr int repetitions = 20;
                const auto start = std::chrono::steady_clock::now();
                for (int repeat = 0; repeat < repetitions; ++repeat)
                    for (const auto& problem : problems)
                        solver.solvewithsaveOriginal(problem.a, problem.b, true);
                const auto elapsed = std::chrono::steady_clock::now() - start;
                results[k].times.push_back(std::chrono::duration<double, std::milli>(elapsed).count() / repetitions);
            }
        }
        for (size_t k = 0; k < thresholds.size(); ++k) {
            auto& [fill, error, times] = results[k];
            std::sort(times.begin(), times.end());
            std::cout << name << ',' << thresholds[k] << ',' << error << ',' << fill << ','
                      << times[times.size() / 2] << '\n';
        }
    }
}

int main()
{
    std::vector<Problem> problems;
    for (size_t n : {64, 160})
        for (double d : {3, 13, 39, 103})
            problems.push_back(arrowhead(n, d / 256));
    std::cout << std::setprecision(9) << "solver,threshold,max_abs_error,fill,median_ms\n";
    run<GESpMatParPvMarko>("Marko", problems);
    run<GESpMatParPvMarkoFast>("MarkoFast", problems);
}
