#pragma once

#include <memory>
#include <optional>
#include <vector>

namespace MbD {
    class System;
    class GeneralSpline;
    class PiecewiseFunction;

    // One dynamic run. All times at the solver interface are in solver units.
    class MotionSplineEvents {
    public:
        explicit MotionSplineEvents(const System& system);
        ~MotionSplineEvents();
        MotionSplineEvents(const MotionSplineEvents&) = delete;
        MotionSplineEvents& operator=(const MotionSplineEvents&) = delete;

        // Bind the outgoing side at start and the incoming side at the
        // first change in (start, end], in the direction of integration.
        std::optional<double> select(double start, double end);
        void switchToOutgoing();

    private:
        struct Channel {
            std::shared_ptr<GeneralSpline> spline;
            std::vector<std::size_t> changes;
            double scale;
        };
        struct Switch {
            std::shared_ptr<PiecewiseFunction> load;
            std::size_t index;
            double time;
            double argument;
        };
        std::vector<Channel> channels;
        std::vector<Switch> switches;
        std::optional<double> selected;
        bool forward = true;
    };
}
