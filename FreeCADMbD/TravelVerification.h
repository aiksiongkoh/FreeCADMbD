#pragma once

#include <map>
#include <string>
#include <cstddef>

namespace MbD {
    class DynIntegrator;
    class SystemSolver;

    // One scheduled dynamic analysis, including discontinuity restarts and
    // independent refinements. Never retain references to a discarded graph.
    class TravelVerification {
    public:
        struct Retry {};
        static void checkStep(DynIntegrator&, double previousTime, double through, TravelVerification*);
        void configure(SystemSolver&) const;
        void finish() const;
        void refine(double minimumStep);

    private:
        struct Peak {
            std::string name;
            double seconds, step, margin, roundoff;
            bool angular;
        };
        void observe(size_t index, const Peak&, double screen);
        std::map<size_t, Peak> previous, current;
        size_t level = 0;
        double maxStep = 0;
        bool tightenAngular = false;
    };
}
