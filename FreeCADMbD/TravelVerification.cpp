#include "TravelVerification.h"
#include "DynIntegrator.h"
#include "SystemSolver.h"
#include "Constraint.h"
#include "SimulationStoppingError.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <limits>
#include "LimitIJ.h"
#include "TranslationLimitIJ.h"
#include "RotationLimitIJ.h"
#include "AssemblyFrame.h"
#include "PartFrame.h"
#include "EndFrameq.h"
#include "MarkerFrame.h"
#include "StartingBasicDAEIntegrator.h"
#include "NormalBasicDAEIntegrator.h"
#include "Units.h"
#include <array>
#include <typeinfo>
#include <vector>

using namespace MbD;

namespace
{
// Polynomials in ascending powers of (time - t) / (t_previous - t).
using Poly = std::vector<double>;
using V = std::array<Poly, 3>;
using States = std::vector<FColDsptr>;
Poly sum(Poly a, const Poly& b, double k = 1)
{
    a.resize(std::max(a.size(), b.size()));
    for (size_t i = 0; i < b.size(); ++i)
        a[i] = std::fma(k, b[i], a[i]);
    return a;
}
Poly mul(const Poly& a, const Poly& b)
{
    Poly r(a.size() + b.size() - 1);
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = 0; j < b.size(); ++j)
            r[i + j] = std::fma(a[i], b[j], r[i + j]);
    return r;
}
Poly dot(const V& a, const V& b)
{
    Poly r{0};
    for (int i = 0; i < 3; i++)
        r = sum(r, mul(a[i], b[i]));
    return r;
}
Poly diff(const Poly& p)
{
    Poly r(std::max<size_t>(1, p.size() - 1));
    for (size_t i = 1; i < p.size(); ++i)
        r[i - 1] = p[i] * i;
    return r;
}
V fixed(const FColDsptr& a)
{
    V r;
    for (int i = 0; i < 3; i++)
        r[i] = {a->at(i)};
    return r;
}
// q v q*, including the interpolant's non-unit quaternion norm
V rotate(const V& q, const Poly& w, const FColDsptr& v)
{
    auto a = fixed(v);
    auto d = dot(q, a), k = sum(mul(w, w), dot(q, q), -1);
    V result;
    for (int i = 0; i < 3; i++)
    {
        int j = (i + 1) % 3, l = (i + 2) % 3;
        auto cross = sum(mul(q[j], a[l]), mul(q[l], a[j]), -1);
        result[i] = sum(mul(k, a[i]), sum(mul(q[i], d), mul(w, cross)), 2);
    }
    return result;
}
struct Pose
{
    EndFrmsptr f;
    bool ground;
    V q, x;
    Poly w;
    Pose(const EndFrmsptr& e, const States& ds, const Poly& factor) : f(e)
    {
        auto m = e->getMarkerFrame();
        ground = dynamic_cast<AssemblyFrame*>(m->partFrame) != nullptr;
        if (ground)
            return;
        size_t ix = m->iqX(), iq = m->iqE();
        for (size_t i = 0; i < ds.size(); ++i)
        {
            for (size_t j = 0; j < 3; j++)
            {
                q[j].push_back(factor[i] * ds[i]->at(iq + j));
                x[j].push_back(factor[i] * ds[i]->at(ix + j));
            }
            w.push_back(factor[i] * ds[i]->at(iq + 3));
        }
    }
    V axis(int j) const
    {
        if (ground)
            return fixed(f->aAOe->column(j));
        return rotate(q, w, f->getMarkerFrame()->aApm->timesFullColumn(f->aAme->column(j)));
    }
    V origin() const
    {
        if (ground)
            return fixed(f->rOeO);
        auto m = f->getMarkerFrame();
        auto r = rotate(q, w, m->rpmp->plusFullColumn(m->aApm->timesFullColumn(f->rmem)));
        for (int j = 0; j < 3; j++)
            r[j] = sum(x[j], r[j]);
        return r;
    }
};

// Bernstein coefficients on [0,1] from ascending powers.
Poly bernstein(const Poly& p)
{
    Poly b(p.size());
    size_t n = p.size() - 1;
    for (size_t i = 0; i <= n; ++i)
    {
        double f = 1;
        for (size_t j = 0; j <= i; j++)
        {
            if (j)
                f *= double(i - j + 1) / (n - j + 1);
            b[i] = std::fma(f, p[j], b[i]);
        }
        if (!std::isfinite(b[i]))
            throw SimulationStoppingError("Nonfinite travel polynomial.");
    }
    return b;
}

// The Bernstein basis is a partition of unity. A one-sign hull excludes
// every strict extremum. Retain zeros right on a subdivision boundary.
void isolate(Poly b, double lo, double hi, Poly& roots, int depth = 0)
{
    auto [mn, mx] = std::minmax_element(b.begin(), b.end());
    if (*mn >= 0 || *mx <= 0)
        return;
    double mid = std::midpoint(lo, hi);
    if (depth >= std::numeric_limits<double>::digits || mid == lo || mid == hi)
    {
        roots.push_back(mid);
        return;
    }
    Poly left(b.size()), right(b.size());
    size_t n = b.size() - 1;
    for (size_t k = 0; k <= n; k++)
    {
        left[k] = b.front();
        right[n - k] = b[n - k];
        for (size_t j = 0; j < n - k; j++)
            b[j] = std::midpoint(b[j], b[j + 1]);
    }
    isolate(left, lo, mid, roots, depth + 1);
    if (left.back() == 0)
        roots.push_back(mid);
    isolate(right, mid, hi, roots, depth + 1);
}
bool separated(const Poly& p)
{
    auto b = bernstein(p);
    constexpr double floor = 64 * std::numeric_limits<double>::epsilon();
    return *std::min_element(b.begin(), b.end()) > floor || *std::max_element(b.begin(), b.end()) < -floor;
}
} // namespace

void TravelVerification::checkStep(DynIntegrator& dyn, double prev, double stop,
                                   TravelVerification* verification)
{
    auto sys = dyn.system->system;
    if (dyn.direction * (stop - prev) <= 0)
        return;
    auto& step = *dyn.integrator;
    // Starting BDF omits its highest derivative in dense output.
    const auto* startup = dynamic_cast<StartingBasicDAEIntegrator*>(&step);
    if (!startup && !dynamic_cast<NormalBasicDAEIntegrator*>(&step))
        throw SimulationStoppingError("Interior travel verification requires BDF dense output.");
    const auto degree = startup ? startup->startingBDF->order - 1 : step.order;
    double dt = prev - step.t;
    if (dt == 0)
        return;
    auto& units = *sys->mbdUnits;
    States ds;
    Poly factors;
    double factor = 1;
    for (size_t i = 0; i <= degree; ++i)
    {
        if (i)
            factor *= dt / i;
        factors.push_back(factor);
        ds.push_back(step.yDerivat(i, step.t));
    }
    for (size_t index = 0; index < sys->limits->size(); ++index)
    {
        const auto& limit = sys->limits->at(index);
        auto rigid = [](const EndFrmsptr& f) {
            const auto& e = *f;
            return (typeid(e) == typeid(EndFrame) || typeid(e) == typeid(EndFrameq)) && !e.has_s();
        };
        if (!rigid(limit->eFrmI) || !rigid(limit->eFrmJ))
            throw SimulationStoppingError("Interior travel requires rigid end frames for " + limit->name);
        Pose i(limit->eFrmI, ds, factors), j(limit->eFrmJ, ds, factors);
        const bool angle = dynamic_cast<RotationLimitIJ*>(limit.get()) != nullptr;
        if (!angle && !dynamic_cast<TranslationLimitIJ*>(limit.get()))
            throw SimulationStoppingError("Unsupported travel coordinate for " + limit->name);
        Poly slope;
        if (angle)
        {
            auto a = j.axis(0);
            auto x = dot(i.axis(0), a), y = dot(i.axis(1), a);
            // A projection confined to an open half-plane cannot pass through
            // the origin or wrap by pi relative to the endpoint.
            if (!separated(x) && !separated(y))
                throw SimulationStoppingError("Unresolved angular travel projection for " + limit->name);
            // The omitted atan2 denominator x^2 + y^2 is strictly positive.
            slope = sum(mul(x, diff(y)), mul(y, diff(x)), -1);
        }
        else
        {
            auto a = j.origin(), o = i.origin();
            for (int k = 0; k < 3; k++)
                a[k] = sum(a[k], o[k], -1);
            slope = diff(dot(i.axis(2), a));
        }
        Poly roots;
        isolate(bernstein(slope), 0, 1, roots);
        for (auto it = roots.rbegin(); it != roots.rend(); ++it)
        {
            double time = std::fma(dt, *it, step.t);
            if (dyn.direction * (time - prev) <= 0 || dyn.direction * (time - stop) >= 0)
                continue;
            dyn.withInterpolatedState(time, [&] {
                const auto r = limit->constraints->at(0)->positionResidual();
                double excess = limit->type == "=<" ? r.value : -r.value;
                double scale = std::max({1., std::abs(limit->limit), std::abs(r.value)});
                const double seconds = time * units.time;
                const double margin = excess - limit->tol;
                const double roundoff = 64 * std::numeric_limits<double>::epsilon() * scale;
                const double local = dyn.system->intAbsTol + dyn.system->intRelTol * scale;
                // Screen both sides using local O(h^(p+1)) vs accumulated
                // O(h^p) error. Cap p at two for mixed-order histories.
                // This is a replay trigger, never a travel allowance.
                const double exponent = degree >= 2 ? 2.0 / 3.0 : 0.5;
                const double screen = std::max(roundoff, 2 * scale * std::pow(local / scale, exponent));
                if (!std::isfinite(margin) || !std::isfinite(screen))
                    throw SimulationStoppingError("Nonfinite interior travel for " + limit->name);
                if (verification)
                    verification->observe(
                        index, {limit->name, seconds, std::abs(dt) * units.time, margin, roundoff, angle},
                        screen);
                else if (std::abs(margin) <= screen)
                    throw SimulationStoppingError("Unresolved interior travel for " + limit->name +
                                                  " requires refinement from the initial state.");
                limit->verifyTravel(units, seconds);
            });
        }
    }
}

void TravelVerification::observe(size_t index, const Peak& peak, double screen)
{
    auto prior = previous.find(index);
    if (prior == previous.end() && std::abs(peak.margin) > screen)
        return;
    auto [it, inserted] = current.try_emplace(index, peak);
    if (!inserted && peak.margin > it->second.margin)
        it->second = peak;
    // Never publish a row beyond a possible violation.
    if (peak.margin > 0)
    {
        if (level >= 2 && prior != previous.end() && prior->second.name == peak.name &&
            std::abs(peak.seconds - prior->second.seconds) <= prior->second.step &&
            peak.margin > peak.roundoff + 2 * std::abs(peak.margin - prior->second.margin))
            return;
        throw Retry{};
    }
}

void TravelVerification::finish() const
{
    // Compare the closest approach of each limit, including safe near misses.
    for (auto& [index, peak] : previous)
        if (!current.contains(index))
            throw SimulationStoppingError("Unresolved interior travel for " + peak.name +
                                          " (extremum lost during refinement).");
    for (auto& [index, peak] : current)
    {
        auto prior = previous.find(index);
        if (level < 2 || prior == previous.end() || prior->second.name != peak.name ||
            -peak.margin <= peak.roundoff + 2 * std::abs(peak.margin - prior->second.margin))
            throw Retry{};
    }
}

void TravelVerification::refine(double minimumStep)
{
    double next = level ? maxStep / 2 : std::numeric_limits<double>::infinity();
    for (auto& [index, peak] : current)
    {
        next = std::min(next, peak.step / 2);
        tightenAngular |= peak.angular;
    }
    if (level >= 5 || !std::isfinite(next) || next <= 0 || next < minimumStep)
        throw SimulationStoppingError("Unresolved interior travel for " + current.begin()->second.name +
                                      " (step or refinement limit).");
    previous = std::move(current);
    current.clear();
    maxStep = next;
    ++level;
}

void TravelVerification::configure(SystemSolver& solver) const
{
    if (!level)
        return;
    solver.hmax = std::min(solver.hmax, maxStep);
    if (tightenAngular)
    {
        // Tighten only dynamic error controls. Never change the user settings,
        // minimum step, output schedule or mechanical tolerance.
        const auto tighten = [&](double& value) {
            const double floor = std::pow(std::numeric_limits<double>::epsilon(), 0.75);
            value = std::min(value, std::max(floor, value * std::pow(0.01, level)));
        };
        tighten(solver.intAbsTol);
        tighten(solver.intRelTol);
        tighten(solver.corAbsTol);
        tighten(solver.corRelTol);
    }
}
