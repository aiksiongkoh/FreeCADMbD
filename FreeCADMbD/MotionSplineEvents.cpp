#include "MotionSplineEvents.h"
#include "GeneralSpline.h"
#include "ForceTorqueIJ.h"
#include "ForceTorqueFunction.h"
#include "FunctionWithManyArgs.h"
#include "FunctionXY.h"
#include "PiecewiseFunction.h"
#include "SymTime.h"
#include "PhysicalTime.h"
#include "PrescribedMotion.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include <algorithm>
#include <cmath>
#include <unordered_set>

using namespace MbD;

MotionSplineEvents::MotionSplineEvents(const System& system)
{
    if ((!system.motions || system.motions->empty()) &&
        (!system.forcesTorques || system.forcesTorques->empty())) return;
    const auto clock = system.physicalTime();
    const double scale = clock->secondsPerUnit();
    auto collect = [&](const auto& components) {
        if (!components) return;
        for (size_t j = 0; j < components->size(); ++j) {
            auto spline = std::dynamic_pointer_cast<GeneralSpline>(components->at(j));
            if (!spline || spline->degree != 1 || spline->xx != clock) continue;
            Channel channel{spline, {}, scale};
            // The first segment extrapolates left. The last coefficient
            // represents either the cyclic wrap or the constant right tail.
            for (size_t i = 1; i < spline->xs->size(); ++i) {
                if (spline->derivs->at(i - 1)->at(0) != spline->derivs->at(i)->at(0))
                    channel.changes.push_back(i);
            }
            if (!channel.changes.empty()) channels.push_back(std::move(channel));
        }
    };
    if (system.motions) for (const auto& motion : *system.motions) {
        collect(motion->dispIJIBlks);
        collect(motion->eulerAngleIJJBlks);
    }
    if (!system.forcesTorques) return;

    // Inspect the bound formulas, including the product wrapped around SI
    // loads by automatic scaling. Never evaluate a state-dependent branch.
    std::vector<Symsptr> pending;
    for (const auto& load : *system.forcesTorques) {
        for (const auto& components : {load->forceFunctions, load->torqueFunctions})
            if (components) for (const auto& component : *components)
                if (component) pending.push_back(component->getformula());
    }
    std::unordered_set<Symbolic*> visited;
    while (!pending.empty()) {
        auto node = pending.back();
        pending.pop_back();
        if (!node || !visited.insert(node.get()).second) continue;
        if (auto args = std::dynamic_pointer_cast<FunctionWithManyArgs>(node))
            pending.insert(pending.end(), args->terms->begin(), args->terms->end());
        if (auto binary = std::dynamic_pointer_cast<FunctionXY>(node)) {
            pending.push_back(binary->x);
            pending.push_back(binary->y);
        }
        auto unary = std::dynamic_pointer_cast<FunctionX>(node);
        if (!unary) continue;
        pending.push_back(unary->xx);
        auto piece = std::dynamic_pointer_cast<PiecewiseFunction>(node);
        if (piece) pending.insert(pending.end(), piece->functions->begin(), piece->functions->end());
        if (unary->xx != clock && unary->xx != system.time) continue;
        const double units = unary->xx == clock ? scale : 1.0;
        if (piece) {
            std::optional<double> previous;
            for (size_t i = 0; i < piece->transitions->size(); ++i) {
                const auto& transition = piece->transitions->at(i);
                if (!transition->isConstant()) continue;
                const double value = transition->getValue();
                const double time = value / units;
                if (!std::isfinite(time) || (time == 0 && value != 0) ||
                    (previous && !(time > *previous)))
                    throw SimulationStoppingError("Load transitions must be distinct in solver time.");
                switches.push_back({piece, i, time, time * units});
                previous = time;
            }
        } else if (auto spline = std::dynamic_pointer_cast<GeneralSpline>(node)) {
            // Even a continuous load can have a full pulse between steps.
            Channel channel{spline, {}, units};
            for (size_t i = 1; i < spline->xs->size(); ++i)
                channel.changes.push_back(i);
            channels.push_back(std::move(channel));
        }
    }
}

MotionSplineEvents::~MotionSplineEvents()
{
    for (const auto& channel : channels) *channel.spline->segment = {};
    for (const auto& change : switches) *change.load->segment = {};
}

std::optional<double> MotionSplineEvents::select(double start, double end)
{
    forward = start < end;
    const auto before = [this](double a, double b) { return forward ? a < b : a > b; };
    std::optional<double> next;
    for (const auto& change : switches) *change.load->segment = {};
    for (const auto& change : switches) {
        if (change.time == start)
            change.load->segment->start = PiecewiseFunction::Boundary{change.argument, change.index + forward};
        if (before(start, change.time) && !before(end, change.time) &&
            (!next || before(change.time, *next))) next = change.time;
    }
    for (const auto& channel : channels) {
        const double scale = channel.scale;
        const auto& spline = *channel.spline;
        auto& segment = *spline.segment;
        segment = {};
        const auto& x = *spline.xs;
        const double period = spline.isCyclic() ? x.back() - x.front() : 0.0;
        // Inspect only the cycles around the starting clock, even for a
        // long simulation. Generate repeated times from the original knots.
        const double cycle = period ? std::floor((start * scale - x.front()) / period) : 0.0;
        if (!std::isfinite(cycle) || cycle + 1 == cycle || cycle - 1 == cycle)
            throw SimulationStoppingError("Spline period cannot advance the simulation clock.");
        std::optional<double> local;
        // The wrap is stored at the last node of the preceding cycle.
        // On a reverse run we may need its predecessor as well.
        const auto& changes = channel.changes;
        for (int offset = period ? -2 : 0; offset <= (period ? 1 : 0); ++offset) {
            auto timeAt = [&](size_t i) {
                return std::fma(cycle + offset, period, x[i]) / scale;
            };
            // Search in solver coordinates to avoid rounding a converted
            // start back onto the wrong side of a knot.
            auto it = std::lower_bound(changes.begin(), changes.end(), start,
                [&](size_t i, double t) { return timeAt(i) < t; });
            if (it != changes.end() && timeAt(*it) == start) {
                segment.start = GeneralSpline::Boundary{start * scale, *it, !forward};
                if (forward) ++it;
            }
            if (!forward) {
                if (it == changes.begin()) continue;
                --it;
            }
            if (it == changes.end()) continue;
            const double time = timeAt(*it);
            if (time == start)
                throw SimulationStoppingError("Distinct spline knots collapse in solver time.");
            if (before(end, time) || (local && !before(time, *local))) continue;
            local = time;
            segment.end = GeneralSpline::Boundary{time * scale, *it, forward};
        }
        if (local && (!next || before(*local, *next))) next = local;
    }
    // Leave later channels untouched at an earlier event, including when
    // a contact and a motion knot share the same time.
    if (next) {
        for (const auto& channel : channels) {
            auto& bound = channel.spline->segment->end;
            if (bound && bound->argument != *next * channel.scale) bound.reset();
        }
        for (const auto& change : switches)
            if (change.time == *next)
                change.load->segment->end = PiecewiseFunction::Boundary{change.argument, change.index + !forward};
    }
    selected = next;
    return next;
}

void MotionSplineEvents::switchToOutgoing()
{
    for (const auto& change : switches)
        if (selected == change.time)
            change.load->segment->end = PiecewiseFunction::Boundary{change.argument, change.index + forward};
    for (const auto& channel : channels) {
        auto& end = channel.spline->segment->end;
        if (end) end->left = !forward;
    }
}
