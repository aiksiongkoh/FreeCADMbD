#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <memory>
#include <typeinfo>
#include <unordered_map>
#include <utility>

namespace MbD {
class Symbolic;
class SymTime;

namespace detail {
bool isArcTanDerivative(const Symbolic& expression);
bool isMotionExpression(const Symbolic& expression, const SymTime& clock);

// A frame owns its local values. Remember only when they were computed,
// within one prediction/correction attempt or one output recovery. Motion
// trees and units are prepared before integration. Changing the structure
// of a tree requires reinitializing the frame. Parameter setters invalidate
// all entries because the same literal can occur in several expressions.
class MotionEvaluation {
    struct Key {
        const SymTime* clock;
        std::uint64_t time;
        std::array<const void*, 6> blocks{};
        std::array<std::shared_ptr<Symbolic>, 18> expressions{};
        std::array<std::size_t, 3> axes{};

        bool operator==(const Key&) const = default;

        template<class Block>
        bool capture(std::size_t index, const std::shared_ptr<Block>& block)
        {
            if (!block) return true;
            if (block->size() != 3 || typeid(*block) != typeid(Block)) return false;
            blocks[index] = block.get();
            for (std::size_t i = 0; i < 3; ++i) {
                if (!block->at(i)) return false;
                expressions[3 * index + i] = block->at(i);
            }
            return true;
        }

        template<class Frame>
        bool capture(const Frame& frame)
        {
            const auto& angles = frame.eulerAnglesBlks;
            const auto& rates = frame.eulerAnglesDotBlks;
            const auto& accelerations = frame.eulerAnglesDDotBlks;
            if (angles) {
                if (!angles->axisOrder || angles->axisOrder->size() != 3) return false;
                for (std::size_t i = 0; i < 3; ++i) axes[i] = angles->axisOrder->at(i);
            }
            if (rates && rates->aEulerAngles != angles.get()) return false;
            if (accelerations && accelerations->aEulerAnglesDot != rates.get()) return false;
            return capture(0, frame.rmemBlks) && capture(1, frame.prmemptBlks)
                && capture(2, frame.pprmemptptBlks) && capture(3, angles)
                && capture(4, rates) && capture(5, accelerations);
        }
    };

    // Only the current scope is visible. A nested simulation must also
    // discard its caller's entries in case they share parameters.
    inline static thread_local MotionEvaluation* active = nullptr;
    MotionEvaluation* previous = active;
    std::unordered_map<const void*, Key> completed;

    template<class Block>
    static bool reusableBlock(const std::shared_ptr<Block>& block, const SymTime& clock)
    {
        if (!block || typeid(*block) != typeid(Block) || block->size() != 3) return false;
        for (const auto& term : *block)
            if (!term || !isMotionExpression(*term, clock)) return false;
        return true;
    }

    // Only exact built-in dependencies can bypass virtual calc() and rereads.
    // No samples survive the current derivative call, even within one attempt.
    template<class Frame>
    static bool reusableRotation(Frame& frame, bool acceleration)
    {
        if (typeid(frame) != typeid(Frame) || !frame.markerFrame ||
            !frame.markerFrame->getPartFrame()) return false;
        auto system = frame.root();
        if (!system || !system->time) return false;
        const auto& clock = *system->time;
        const auto& angles = frame.eulerAnglesBlks;
        const auto& rates = frame.eulerAnglesDotBlks;
        const auto& accelerations = frame.eulerAnglesDDotBlks;
        return reusableBlock(angles, clock) && reusableBlock(rates, clock)
            && rates->aEulerAngles == angles.get()
            && (!acceleration || (reusableBlock(accelerations, clock)
                && accelerations->aEulerAnglesDot == rates.get()));
    }

    template<class Frame>
    static void evaluate(Frame& frame)
    {
        frame.evalrmem();
        if (frame.eulerAnglesBlks) frame.evalAme();
        if (frame.prmemptBlks) frame.evalprmempt();
        if (frame.pprmemptptBlks) frame.evalpprmemptpt();
        if (frame.eulerAnglesDotBlks) frame.evalpAmept();
        if (frame.eulerAnglesDDotBlks) frame.evalppAmeptpt();
    }

public:
    MotionEvaluation()
    {
        invalidate();
        active = this;
    }
    ~MotionEvaluation() { active = previous; }
    MotionEvaluation(const MotionEvaluation&) = delete;
    MotionEvaluation& operator=(const MotionEvaluation&) = delete;

    static void invalidate()
    {
        if (active) active->completed.clear();
    }

    template<class Frame>
    static bool tryRotationRate(Frame& frame)
    {
        if (!reusableRotation(frame, false)) return false;
        frame.eulerAnglesDotBlks->calcAndReturnSamples(true);
        return true;
    }

    template<class Frame>
    static bool tryRotationAcceleration(Frame& frame)
    {
        if (!reusableRotation(frame, true)) return false;
        frame.eulerAnglesDDotBlks->calcAcceleration(true);
        return true;
    }

    template<class Frame>
    static void update(Frame& frame)
    {
        if (!active || !frame.markerFrame) return evaluate(frame);
        auto system = frame.root();
        if (!system || !system->time) return evaluate(frame);
        Key key{system->time.get(), std::bit_cast<std::uint64_t>(system->mbdTimeValue())};
        auto& records = active->completed;
        const bool valid = typeid(frame) == typeid(Frame) && key.capture(frame);
        auto found = records.find(&frame);
        if (found != records.end()) {
            if (valid && found->second == key) return;
            records.erase(found);
        }
        // Publish only after every component and derivative succeeded.
        evaluate(frame);
        if (!valid) return;
        for (const auto& expression : key.expressions)
            if (expression && !isMotionExpression(*expression, *key.clock)) return;
        records.emplace(&frame, std::move(key));
    }
};
}
}
