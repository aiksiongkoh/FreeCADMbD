#pragma once

#include "PositionAssemblyReport.h"
#include <memory>

namespace MbD {
    class System;
    class Constraint;
    class Item;

    // Lives only across the position passes of a single IC cycle.
    class PositionAssemblyObservation {
    public:
        explicit PositionAssemblyObservation(const System& system);
        PositionAssemblyReport measure() const;

    private:
        struct Slot {
            const Item* owner;
            size_t index;
            std::shared_ptr<Constraint> equation;
            PositionRole role;
        };
        std::vector<Slot> inventory() const;
        const System& system;
        std::vector<Slot> original;
        double referenceLength = std::numeric_limits<double>::quiet_NaN();
    };
}
