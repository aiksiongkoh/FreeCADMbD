#include "MotionSplineEvents.h"
#include "GeneralSpline.h"
#include "PhysicalTime.h"
#include "PrescribedMotion.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include <algorithm>
#include <cmath>

using namespace MbD;

MotionSplineEvents::MotionSplineEvents(const System& system)
{
    if (!system.motions || system.motions->empty()) return;
    const auto clock = system.physicalTime();
    scale = clock->secondsPerUnit();
    auto collect = [&](const auto& components) {
        if (!components) return;
        for (size_t j = 0; j < components->size(); ++j) {
            auto spline = std::dynamic_pointer_cast<GeneralSpline>(components->at(j));
            if (!spline || spline->degree != 1 || spline->xx != clock) continue;
            Channel channel{spline, {}};
            // The first segment extrapolates left. The last coefficient
            // represents either the cyclic wrap or the constant right tail.
            for (size_t i = 1; i < spline->xs->size(); ++i) {
                if (spline->derivs->at(i - 1)->at(0) != spline->derivs->at(i)->at(0))
                    channel.changes.push_back(i);
            }
            if (!channel.changes.empty()) channels.push_back(std::move(channel));
        }
    };
    for (const auto& motion : *system.motions) {
        collect(motion->dispIJIBlks);
        collect(motion->eulerAngleIJJBlks);
    }
}

MotionSplineEvents::~MotionSplineEvents()
{
    for (const auto& channel : channels) *channel.spline->segment = {};
}

std::optional<double> MotionSplineEvents::select(double start, double end)
{
    forward = start < end;
    const auto before = [this](double a, double b) { return forward ? a < b : a > b; };
    std::optional<double> next;
    for (const auto& channel : channels) {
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
            if (bound && bound->argument != *next * scale) bound.reset();
        }
    }
    return next;
}

void MotionSplineEvents::switchToOutgoing()
{
    for (const auto& channel : channels) {
        auto& end = channel.spline->segment->end;
        if (end) end->left = !forward;
    }
}
