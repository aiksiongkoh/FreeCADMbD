#pragma once

#include "NumericalChecks.h"
#include "BasicDAEIntegrator.h"
#include "DAECorrector.h"
#include "DynIntegrator.h"
#include "EulerConstraint.h"
#include "GESpMatParPvPrecise.h"
#include "MarkerFrame.h"
#include "Part.h"
#include "PartFrame.h"
#include "DirectionCosineConstraintIeJe.h"
#include "StableStartingBDF.h"
#include "System.h"
#include "SystemSolver.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
    // Offline sensitivity estimates only. The production corrector holds
    // history fixed. Here we also allow independent errors in stored samples.
    struct BdfHistoryScale {
        enum class Mode { Separate, Fused };

        // Probe the compiled derivative routines once, independent of the slider.
        // -1 + (1 + d)*(1 - d) is -2^-54 fused, zero with a rounded product.
        static Mode probe(bool starting)
        {
            using namespace MbD;
            constexpr double d = 0x1p-27;
            auto present = std::make_shared<FullColumn<double>>(ListD{0.0});
            auto past = std::make_shared<std::vector<FColDsptr>>();
            past->push_back(std::make_shared<FullColumn<double>>(ListD{1.0}));
            auto last = std::make_shared<FullColumn<double>>(ListD{1.0-d});
            auto weights = FullMatrix<double>::With({{-1.0, 1.0+d}, {0.0, 0.0}});
            FColDsptr result;
            if (starting) {
                auto method = StableStartingBDF::With();
                method->order = 2;
                method->operatorMatrix = weights;
                auto rates = std::make_shared<std::vector<FColDsptr>>();
                rates->push_back(last);
                result = method->derivativepresentpastpresentDerivativepastDerivative(
                    1, present, past, nullptr, rates);
            } else {
                auto method = StableBackwardDifference::With();
                method->order = 2;
                method->operatorMatrix = weights;
                past->push_back(last);
                result = method->derivativepresentpast(1, present, past);
            }
            if (result->at(0) == 0.0) return Mode::Separate;
            if (result->at(0) == -d*d) return Mode::Fused;
            throw std::runtime_error("Unexpected BDF accumulation probe result");
        }

        static Mode modeFor(bool starting)
        {
            static const Mode startup = probe(true);
            static const Mode regular = probe(false);
            return starting ? startup : regular;
        }

        struct Component {
            explicit Component(Mode mode = Mode::Separate) : mode(mode) {}
            Mode mode;
            double stored = 0.0, floored = 0.0, arithmetic = 0.0, rate = 0.0;

            void addState(double beta, double past, double present, double absoluteTolerance)
            {
                stored += std::abs(beta * past);
                floored += std::abs(beta) * std::max(std::abs(past), absoluteTolerance);
                addTerm(beta, past - present);
            }

            void addRate(double gamma, double pastRate)
            {
                // The startup derivative has different units from a state.
                stored += std::abs(gamma * pastRate);
                floored += std::abs(gamma * pastRate);
                addTerm(gamma, pastRate);
            }

            void addTerm(double weight, double value)
            {
                volatile double product = weight * value;
                arithmetic += std::abs(product);
                rate = mode == Mode::Fused ? std::fma(weight, value, rate) : rate + product;
            }

            void checkRate(double observed) const
            {
                ASSERT_DOUBLE_EQ(observed, rate);
            }
        };

        std::vector<Component> components;

        explicit BdfHistoryScale(MbD::BasicDAEIntegrator& dae)
        {
            const auto method = dae.correctorBDF();
            const auto weights = method->operatorMatrix->at(0);
            const bool starting = dynamic_cast<MbD::StableStartingBDF*>(method.get()) != nullptr;
            components.assign(dae.y->size(), Component(modeFor(starting)));
            const size_t states = method->order - (starting ? 1 : 0);
            for (size_t j = 0; j < components.size(); ++j) {
                for (size_t k = 0; k < states; ++k)
                    components[j].addState(weights->at(k), dae.ypast->at(k)->at(j),
                                           dae.y->at(j), dae.corAbsTol->at(j));
                if (starting)
                    components[j].addRate(weights->at(states), dae.ydotpast->at(states-1)->at(j));
            }
        }
    };

    struct SliderRowLimits {
        static constexpr double factor = 8.0 * std::numeric_limits<double>::epsilon();
        double current, stored, floored, arithmetic, split = 0.0;

        explicit SliderRowLimits(double scale)
            : current(factor * scale), stored(current), floored(current), arithmetic(current) {}

        void addHistory(double rateJacobian, const BdfHistoryScale::Component& history)
        {
            const double sensitivity = factor * std::abs(rateJacobian);
            stored += sensitivity * history.stored;
            floored += sensitivity * history.floored;
            arithmetic += sensitivity * history.arithmetic;
        }

        // Treat the state and rate derivatives as independent contributions
        // to distinguish cancellation in J from sensitivity to past values.
        void addSplitTerm(double coefficient, double state, double tolerance)
        {
            split += factor * std::abs(coefficient) * std::max(std::abs(state), tolerance);
        }
    };

    // Only for the single-body, time-independent slider. Keep perturbations
    // out of the live solver and replay on the disposable graph after the run.
    class SpringDamperTrace final : public MbD::DAECorrector
    {
        using Column = MbD::FColDsptr;
        using Quaternion = std::array<double, 4>;
        struct Sample {
            size_t step, attempt, iteration, component;
            double time, h, alpha, correction, deltaE0, deltaE1;
            bool accepted, stalled, exhausted;
            Column state, rate, residual;
            BdfHistoryScale history;
            Quaternion increment;
        };
        std::vector<Sample> samples;

    public:
        bool isConverged() override
        {
            const bool accepted = DAECorrector::isConverged();
            const bool stalled = iterNo > 0 && std::isfinite(dxNorm)
                && dxNorm >= 0.5 * dxNorms->at(iterNo - 1);
            size_t component = 0;
            double peak = 0.0;
            for (size_t j = 0; j < dx->size(); ++j) {
                const double weight = daeSystem->corAbsTol->at(j)
                    + daeSystem->corRelTol->at(j) * std::abs(xold->at(j));
                const double value = std::abs(dx->at(j)) / weight;
                if (regression::recordMaximum(peak, value)) component = j;
            }
            // Replay evaluates the original position equations. Capture their
            // live values even when Newton uses a blended constraint row.
            auto residual = y->copy();
            const auto constraints = daeSystem->system->system->allConstraints();
            for (const auto& constraint : *constraints)
                residual->at(constraint->iG) = constraint->aG;
            samples.push_back({daeSystem->istep, daeSystem->iTry, iterNo, component,
                daeSystem->tnew, daeSystem->h, daeSystem->alp, peak,
                x->at(10) - xold->at(10), x->at(11) - xold->at(11), accepted, stalled,
                !accepted && iterNo + 1 == iterMax, x->copy(), daeSystem->ydot->copy(), residual,
                BdfHistoryScale(*daeSystem), {dx->at(10), dx->at(11), dx->at(12), dx->at(13)}});
            return accepted;
        }

        void report(MbD::DynIntegrator& dynamics, double tolerance) const
        {
            ASSERT_FALSE(samples.empty());
            ASSERT_EQ(20u, dynamics.neqn);
            // [0..6] momenta, [7..9] center of mass, [10..13] Euler
            // parameters, [14..19] integrated constraint multipliers.
            const auto units = dynamics.system->system->mbdUnits;
            const double stiffness = 100.0 * units->time * units->time / units->mass;
            const double damping = 10.0 * units->time / units->mass;
            size_t exhausted = 0;
            size_t storedCount = 0, flooredCount = 0, arithmeticCount = 0, splitCount = 0;
            double largestAlpha = 0.0;
            for (const auto& s : samples)
                if (s.exhausted) regression::recordMaximum(largestAlpha, std::abs(s.alpha));
            bool checkedExtreme = false;
            for (const auto& s : samples) {
                dynamics.system->time(s.time);
                const auto residual = evaluate(dynamics, s.state, s.rate);
                const auto n = dynamics.neqn;
                auto stateJac = std::make_shared<MbD::SparseMatrix<double>>(n,n);
                auto rateJac = std::make_shared<MbD::SparseMatrix<double>>(n,n);
                dynamics.fillpFpy(stateJac);
                dynamics.fillpFpydot(rateJac);
                // The slider is free along Y. No joint term contributes to
                // the axial force derivatives in this linear spring model.
                EXPECT_NEAR(-stiffness, entry(stateJac,8,8), 1.0e-9);
                EXPECT_NEAR(-damping, entry(rateJac,8,8), 1.0e-9);
                auto jac = std::make_shared<MbD::SparseMatrix<double>>(n,n);
                for (size_t i = 0; i < n; ++i) {
                    for (const auto& [j, value] : *rateJac->at(i)) jac->atijput(i, j, value * s.alpha);
                }
                jac = stateJac->plusSparseMatrix(jac);
                double worst = 0.0;
                size_t row = 0;
                std::ostringstream failed;
                bool currentOK = true, storedOK = true, flooredOK = true, arithmeticOK = true, splitOK = true;
                SliderRowLimits worstLimits(0.0);
                for (size_t i = 0; i < n; ++i) {
                    SCOPED_TRACE(testing::Message() << "step " << s.step << " attempt " << s.attempt
                        << " iter " << s.iteration << " component " << i);
                    ASSERT_NO_FATAL_FAILURE(s.history.components.at(i).checkRate(s.rate->at(i)));
                    ASSERT_DOUBLE_EQ(s.residual->at(i), residual->at(i));
                    ASSERT_TRUE(std::isfinite(residual->at(i)));
                    double scale = 0.0;
                    for (const auto& [j, coefficient] : *jac->at(i))
                        scale += std::abs(coefficient) * std::max(std::abs(s.state->at(j)), tolerance);
                    SliderRowLimits limits(scale);
                    for (const auto& [j, coefficient] : *stateJac->at(i))
                        limits.addSplitTerm(coefficient, s.state->at(j), tolerance);
                    for (const auto& [j, coefficient] : *rateJac->at(i)) {
                        limits.addHistory(coefficient, s.history.components.at(j));
                        limits.addSplitTerm(s.alpha * coefficient, s.state->at(j), tolerance);
                    }
                    ASSERT_TRUE(std::isfinite(limits.floored) && std::isfinite(limits.arithmetic)
                                && std::isfinite(limits.split));
                    const double limit = limits.current;
                    const double error = std::abs(residual->at(i));
                    currentOK &= error <= limit;
                    storedOK &= error <= limits.stored;
                    flooredOK &= error <= limits.floored;
                    arithmeticOK &= error <= limits.arithmetic;
                    splitOK &= error <= limits.split;
                    if (error > limit) failed << i << ',';
                    const double ratio = error == 0.0 ? 0.0 : error / limit;
                    if (regression::recordMaximum(worst, ratio)) {
                        row = i;
                        worstLimits = limits;
                    }
                }
                std::ostringstream line;
                line << std::scientific << std::setprecision(8)
                     << "SliderTrace step=" << s.step << " try=" << s.attempt << " iter=" << s.iteration
                     << " h=" << s.h << " alpha=" << s.alpha << " col=" << s.component
                     << " weighted=" << s.correction << " row=" << row << " ratio=" << worst
                     << " deltaE0=" << s.deltaE0 << " deltaE1=" << s.deltaE1
                     << " residual=" << residual->at(row) << " over=" << failed.str()
                     << " stalled=" << s.stalled << " accepted=" << s.accepted << " exhausted=" << s.exhausted;
                std::cout << line.str() << '\n';
                if (s.stalled && !s.accepted) {
                    EXPECT_FALSE(currentOK);
                    std::ostringstream history;
                    history << std::scientific << std::setprecision(10)
                            << "SliderHistory step=" << s.step << " try=" << s.attempt << " iter=" << s.iteration
                            << " exhausted=" << s.exhausted << " row=" << row << " residual=" << residual->at(row)
                            << " current=" << worstLimits.current << " stored=" << worstLimits.stored
                            << " floored=" << worstLimits.floored << " arithmetic=" << worstLimits.arithmetic
                            << " split=" << worstLimits.split << " storedOK=" << storedOK
                            << " flooredOK=" << flooredOK << " arithmeticOK=" << arithmeticOK
                            << " splitOK=" << splitOK;
                    std::cout << history.str() << '\n';
                }
                if (s.exhausted) {
                    ++exhausted;
                    if (s.stalled) {
                        storedCount += storedOK;
                        flooredCount += flooredOK;
                        arithmeticCount += arithmeticOK;
                        splitCount += splitOK;
                    }
                }
                if (s.exhausted || &s == &samples.front()) {
                    std::cout << "SliderRotation";
                    for (size_t j = 3; j < 7; ++j)
                        std::cout << " pDot=" << s.rate->at(j) << " q=" << s.state->at(j+7)
                                  << " qDot=" << s.rate->at(j+7);
                    std::cout << '\n';
                    // At late retries very large opposing momentum rates and
                    // reactions can swallow the perturbation. Report raw
                    // discrepancies and repeat the worst case at a larger step.
                    checkJacobian(dynamics, s, stateJac, rateJac, jac, 1.0e-5, exhausted <= 1);
                    if (s.exhausted && !checkedExtreme && std::abs(s.alpha) == largestAlpha) {
                        checkJacobian(dynamics, s, stateJac, rateJac, jac, 1.0e-3, false);
                        checkedExtreme = true;
                    }
                }
            }
            std::cout << "SliderTraceSummary iterations=" << samples.size() << " exhausted=" << exhausted << '\n';
            std::cout << "SliderHistorySummary exhausted=" << exhausted << " storedPass=" << storedCount
                      << " flooredPass=" << flooredCount << " arithmeticPass=" << arithmeticCount
                      << " splitPass=" << splitCount << '\n';
            inspectOrientation(dynamics, tolerance);
        }

    private:
        // Hold the other 16 variables fixed. Only normalization and three
        // direction cosines determine the slider orientation.
        void inspectOrientation(MbD::DynIntegrator& dynamics, double tolerance) const
        {
            const auto last = std::find_if(samples.begin(), samples.end(), [](const Sample& s) { return s.exhausted; });
            if (last == samples.end()) return;
            ASSERT_GE(last->iteration, 2u);
            ASSERT_GE(last - samples.begin(), 2);
            const auto constraints = dynamics.system->system->allConstraints();
            ASSERT_EQ(6u, constraints->size());
            ASSERT_TRUE(std::dynamic_pointer_cast<MbD::EulerConstraint>(constraints->at(0)));
            constexpr std::array<size_t,4> rows{14,17,18,19};
            for (size_t i : rows) ASSERT_EQ(i, constraints->at(i-14)->iG);
            const auto joint = std::dynamic_pointer_cast<MbD::DirectionCosineConstraintIeJe>(constraints->at(4));
            ASSERT_TRUE(joint);
            ASSERT_EQ(2u, joint->axisI);
            ASSERT_EQ(0u, joint->axisJ);
            const auto ground = joint->getfrmIe()->aAjOe(2);
            const auto moving = joint->getfrmJe();
            const auto part = dynamics.system->system->parts->at(0)->partFrame;
            for (size_t k = 3; k < 6; ++k) {
                const auto cosine = std::dynamic_pointer_cast<MbD::DirectionCosineConstraintIeJe>(constraints->at(k));
                ASSERT_TRUE(cosine);
                ASSERT_EQ(k == 3 ? 1u : 2u, cosine->axisI);
                ASSERT_EQ(k == 5 ? 1u : 0u, cosine->axisJ);
                ASSERT_EQ(0.0, cosine->aConstant);
                ASSERT_EQ(moving, cosine->getfrmJe());
            }
            for (size_t i = 0; i < 3; ++i) {
                ASSERT_EQ(i == 1 ? 1.0 : 0.0, ground->at(i));
                ASSERT_EQ(i == 2 ? -1.0 : 0.0, joint->getfrmIe()->aAjOe(1)->at(i));
                ASSERT_EQ(i == 0 ? 1.0 : 0.0, moving->aAme->atij(i,0));
                ASSERT_EQ(i == 1 ? 1.0 : 0.0, moving->aAme->atij(i,1));
            }
            const auto marker = moving->markerFrame->aApm->column(0);
            for (size_t i = 0; i < 3; ++i) {
                std::ostringstream m;
                m << "SliderMarker " << i << std::setprecision(17) << std::scientific;
                for (size_t j = 0; j < 3; ++j) m << ' ' << moving->markerFrame->aApm->atij(i,j);
                std::cout << m.str() << '\n';
            }
            dynamics.system->time(last->time);
            const auto inspect = [&](const Column& state, const char* label, Column* next = nullptr,
                                     const Quaternion* recorded = nullptr) {
                const auto residual = evaluate(dynamics, state, last->rate);
                auto jac = std::make_shared<MbD::SparseMatrix<double>>(20,20);
                dynamics.fillpFpy(jac);
                auto matrix = std::make_shared<MbD::SparseMatrix<double>>(4,4);
                auto rhs = MbD::FullColumn<double>::With(4,0.0);
                bool exact = true, within = true;
                for (size_t i = 0; i < 4; ++i) {
                    rhs->at(i) = -residual->at(rows[i]);
                    exact &= rhs->at(i) == 0.0;
                    double scale = 0.0;
                    for (size_t j = 0; j < 4; ++j) {
                        const double coefficient = entry(jac, rows[i], 10+j);
                        matrix->atijput(i,j,coefficient);
                        scale += std::abs(coefficient)*std::max(std::abs(state->at(10+j)),tolerance);
                    }
                    within &= std::abs(rhs->at(i)) <= SliderRowLimits::factor * scale;
                }
                const auto solver = MbD::GESpMatParPvPrecise::With();
                const auto delta = solver->solvewithsaveOriginal(matrix, rhs, true);
                if (recorded) {
                    for (size_t j = 0; j < 2; ++j)
                        EXPECT_NEAR(recorded->at(j), delta->at(j), 1.0e-26);
                }
                // Row 18 selects the Y component of the moving marker's X
                // axis. Change only the evaluation of A(1,1) in this replay.
                const double a = state->at(10), b = state->at(11), c = state->at(12), d = state->at(13);
                const double diagonal = (b-a)*(b+a) + (d-c)*(d+c);
                const auto rotation = part->aAOp();
                const double factored = rotation->atij(1,0)*marker->at(0) + diagonal*marker->at(1)
                    + rotation->atij(1,2)*marker->at(2) - joint->aConstant;
                rhs->at(2) = -factored;
                const auto alternate = solver->solvewithsaveOriginal(matrix, rhs, true);
                if (next) {
                    *next = state->copy();
                    for (size_t j = 0; j < 4; ++j) (*next)->at(10+j) += alternate->at(j);
                }
                const auto unchanged = [&](const Column& update, size_t count) {
                    for (size_t j = 0; j < count; ++j)
                        if (state->at(10+j) + update->at(j) != state->at(10+j)) return false;
                    return true;
                };
                if (label) {
                    std::ostringstream line;
                    line << std::scientific << std::setprecision(17) << "SliderOrientation " << label;
                    for (size_t j = 10; j < 14; ++j) line << " q=" << state->at(j);
                    for (size_t i : rows) line << " g" << i << "=" << residual->at(i);
                    line << " factored=" << factored << " within=" << within;
                    for (size_t j = 0; j < 4; ++j)
                        line << " dx=" << delta->at(j) << " alternate=" << alternate->at(j);
                    std::cout << line.str() << '\n';
                }
                return std::array<bool,6>{exact,within,unchanged(delta,2),unchanged(delta,4),
                                          unchanged(alternate,2),unchanged(alternate,4)};
            };
            inspect((last-2)->state, "B", nullptr, &(last-1)->increment);
            inspect((last-1)->state, "A", nullptr, &last->increment);
            if (tolerance != 1.0e-12 || dynamics.system->system->mbdUnits->time == 1.0) return;
            auto state = last->state->copy();
            auto trial = (last-1)->state;
            for (size_t i = 0; i < 8; ++i) {
                Column next;
                inspect(trial, "factored", &next);
                trial = next;
            }
            std::array<size_t,6> counts{};
            size_t total = 0;
            const auto search = [&](auto&& self, size_t j) -> void {
                if (j == 14) {
                    const auto flags = inspect(state, nullptr);
                    for (size_t k = 0; k < flags.size(); ++k) counts[k] += flags[k];
                    ++total;
                    return;
                }
                const double a = last->state->at(j), b = (last-1)->state->at(j);
                constexpr double infinity = std::numeric_limits<double>::infinity();
                const double low = std::nextafter(std::min(a,b), -infinity);
                const double high = std::nextafter(std::max(a,b), infinity);
                // Bound the diagnostic even if a future solver stops cycling.
                size_t count = 0;
                for (double v = low; v <= high && count < 10; v = std::nextafter(v, infinity), ++count) {
                    state->at(j) = v;
                    self(self,j+1);
                }
            };
            search(search,10);
            std::cout << "SliderSearch total=" << total << " exact=" << counts[0] << " within=" << counts[1]
                      << " fixedPair=" << counts[2] << " fixed=" << counts[3]
                      << " alternatePair=" << counts[4] << " alternate=" << counts[5] << '\n';
        }

        static Column evaluate(MbD::DynIntegrator& dynamics, const Column& state, const Column& rate)
        {
            dynamics.y(state);
            dynamics.ydot(rate);
            dynamics.updateForDAECorrector();
            auto result = MbD::FullColumn<double>::With(dynamics.neqn, 0.0);
            dynamics.fillF(result);
            return result;
        }

        static double entry(const MbD::SpMatDsptr& m, size_t i, size_t j)
        {
            const auto row = m->at(i);
            return row->count(j) ? row->at(j) : 0.0;
        }

        // Difference F(y, ydot) in each argument separately. Perturbing the
        // rate by alpha*delta directly can leave the local regime for tiny h.
        static void checkJacobian(MbD::DynIntegrator& dynamics, const Sample& s,
            const MbD::SpMatDsptr& stateJac, const MbD::SpMatDsptr& rateJac, const MbD::SpMatDsptr& jac,
            double step, bool check)
        {
            const auto difference = [&](size_t j, bool rate) {
                auto q = s.state->copy(), v = s.rate->copy();
                double& value = (rate ? v : q)->at(j);
                const double center = value;
                const double delta = step * std::max(1.0, std::abs(center));
                value = center + delta;
                auto plus = evaluate(dynamics, q, v);
                value = center - delta;
                auto minus = evaluate(dynamics, q, v);
                return plus->minusFullColumn(minus)->times(0.5 / delta);
            };
            double maxState = 0.0, maxRate = 0.0, maxCombined = 0.0;
            size_t worstI = 0, worstJ = 0;
            double observed = 0.0;
            const auto error = [](double exact, double numeric) {
                return std::abs(exact - numeric) / std::max({1.0, std::abs(exact), std::abs(numeric)});
            };
            for (size_t j = 0; j < dynamics.neqn; ++j) {
                const auto q = difference(j, false);
                const auto v = difference(j, true);
                for (size_t i = 0; i < dynamics.neqn; ++i) {
                    ASSERT_TRUE(std::isfinite(q->at(i)) && std::isfinite(v->at(i))
                        && std::isfinite(entry(stateJac,i,j)) && std::isfinite(entry(rateJac,i,j)));
                    regression::recordMaximum(maxState, error(entry(stateJac,i,j), q->at(i)));
                    const double rateError = error(entry(rateJac,i,j), v->at(i));
                    if (regression::recordMaximum(maxRate, rateError)) {
                        worstI = i;
                        worstJ = j;
                        observed = v->at(i);
                    }
                    regression::recordMaximum(maxCombined, error(entry(jac,i,j), q->at(i) + s.alpha*v->at(i)));
                }
            }
            std::cout << "SliderJacobian state=" << maxState << " rate=" << maxRate
                      << " combined=" << maxCombined << " delta=" << step
                      << " rateEntry=" << worstI << ',' << worstJ << " analytic=" << entry(rateJac,worstI,worstJ)
                      << " observed=" << observed << '\n';
            if (check) {
                EXPECT_LT(maxState, 1.0e-5);
                EXPECT_LT(maxRate, 1.0e-5);
                EXPECT_LT(maxCombined, 1.0e-5);
            }
        }
    };
}
