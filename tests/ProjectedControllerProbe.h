#pragma once

#include "BdfTangentProbe.h"
#include "DynIntegrator.h"
#include "NormalBasicDAEIntegrator.h"
#include "SolverStatistics.h"
#include "StableBackwardDifference.h"
#include "SystemSolver.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

namespace ProjectedControllerProbe {
    struct TrialLimit {};
    struct Controller final : MbD::DynIntegrator {
        bool projected = false;
        size_t accepted = 0, trials = 0, normal = 0, failedNewton = 0, changes = 0;
        double lastError = 0.0, lastTime = 0.0;
        bool trace = false;
        std::ostringstream records;
        double pNorm = 0.0, qNorm = 0.0, reactionNorm = 0.0;

        double estimate(MbD::NormalBasicDAEIntegrator& s) {
            const auto high = s.opBDFhigher;
            auto defect = high->derivativepresentpast(1,s.y,s.ypast)->minusFullColumn(s.ydot);
            auto fy = std::make_shared<BdfTangentProbe::Matrix>(neqn,neqn);
            auto fd = std::make_shared<BdfTangentProbe::Matrix>(neqn,neqn);
            fillpFpy(fy);
            fillpFpydot(fd);
            const size_t n = 7*system->parts()->size();
            BdfTangentProbe::Blocks blocks(n,ncon,fy,fd);
            auto rhs = fd->timesFullColumn(defect)->negated();
            fd->magnifySelf(high->pvdotpv());
            auto d = MbD::GESpMatParPvMarkoFast::With()
                ->solvewithsaveOriginal(fy->plusSparseMatrix(fd),rhs,false);
            const auto split = blocks.split(d);
            double H = 0.0;
            for (size_t i=1;i<=s.order+1;++i) H += 1.0/i;
            for (size_t i=0;i<n;++i) {
                d->at(i) += (H-1.0)*split.tangent->at(i);
                d->at(n+i) *= H;
            }
            const double error = s.integErrorNormFromwrt(d,s.y);
            if (trace && error>1.0) {
                auto part = d->copy();
                for (size_t i=0;i<n;++i) part->at(n+i)=0.0;
                pNorm = s.integErrorNormFromwrt(part,s.y);
                for (size_t i=0;i<n;++i) part->at(i)=split.reaction->at(i);
                reactionNorm = s.integErrorNormFromwrt(part,s.y);
                for (size_t i=0;i<n;++i) part->at(i)=0.0;
                for (size_t i=0;i<n;++i) part->at(n+i)=d->at(n+i);
                qNorm = s.integErrorNormFromwrt(part,s.y);
            }
            return error;
        }

        void useTrialStepStats(std::shared_ptr<MbD::SolverStatistics> stats) override {
            // BasicDAEIntegrator calls this after correct(), before isRedoingStep().
            ++trials;
            if (auto s = std::dynamic_pointer_cast<MbD::NormalBasicDAEIntegrator>(integrator)) {
                ++normal;
                const double original = s->truncError;
                pNorm = qNorm = reactionNorm = 0.0;
                if (!s->corOK) ++failedNewton;
                else if (projected) {
                    const double error = estimate(*s);
                    if (!std::isfinite(error)) throw std::runtime_error("Nonfinite projected error");
                    s->truncError = stats->truncError = error;
                }
                lastError = s->truncError;
                if (trace && (lastError>1.0 || s->iTry>1))
                    records << std::scientific << std::setprecision(12) << "RETRY," << s->istep
                        << ',' << s->iTry << ',' << s->order << ',' << s->corOK << ',' << s->h
                        << ',' << original << ',' << lastError << ',' << pNorm << ',' << qNorm
                        << ',' << reactionNorm << '\n';
            }
            DynIntegrator::useTrialStepStats(stats);
        }

        double suggestSmallerOrAcceptStepSize(double proposal) override {
            auto s = std::dynamic_pointer_cast<MbD::NormalBasicDAEIntegrator>(integrator);
            if (projected && s && s->corOK && normal) {
                // Same 0.5 target, dead band, growth and retry bounds as
                // selectStepSizeNormal. Use observed error at the measured order.
                const double f = std::pow(0.5/std::max(lastError,1.0e-15),1.0/(s->order+1));
                double scale = 0.25;
                if (s->iTry==1)
                    scale = f>=1.0 ? (f>2.0 ? 2.0 : 1.0) : std::clamp(f,0.5,0.9);
                else if (s->iTry==2) scale = std::clamp(0.9*f,0.25,0.9);
                proposal = s->h*scale;
                ++changes;
            }
            return DynIntegrator::suggestSmallerOrAcceptStepSize(proposal);
        }

        void checkForOutputThrough(double t) override {
            ++accepted;
            lastTime = t;
            DynIntegrator::checkForOutputThrough(t);
            if (trials>=10000 && t<tend) throw TrialLimit{};
        }
    };
}
