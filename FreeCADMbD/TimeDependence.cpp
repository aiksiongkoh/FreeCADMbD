#include "SymbolicEvaluation.h"
#include "Constant.h"
#include "Cosine.h"
#include "Negative.h"
#include "Product.h"
#include "Reciprocal.h"
#include "SimulationStoppingError.h"
#include "Sine.h"
#include "Sum.h"

#include <cmath>
#include <optional>
#include <typeinfo>
#include <unordered_map>

namespace MbD::detail {
namespace {
    using Kind = TimeDependence::Kind;
    using Number = CompensatedNumber;

    // A sinusoid only needs its phase slope. A nonzero constant multiplier
    // or an additive offset cannot change that slope.
    struct Form {
        Kind kind = Kind::Unknown;
        Number offset{0.0};
        Number slope{0.0};

        static Form affine(Number offset, Number slope = Number(0.0))
        {
            return {slope.scaledValue().isZero() ? Kind::Constant : Kind::Affine, offset, slope};
        }

        Form scaledBy(Number factor) const
        {
            if (kind == Kind::Unknown) return {};
            if (factor.scaledValue().isZero()) return affine(Number(0.0));
            if (kind == Kind::Sinusoidal) return *this;
            return affine(offset * factor, slope * factor);
        }
    };

    Form add(const Form& a, const Form& b)
    {
        if (a.kind == Kind::Unknown || b.kind == Kind::Unknown) return {};
        if (a.kind == Kind::Sinusoidal) return b.kind == Kind::Constant ? a : Form{};
        if (b.kind == Kind::Sinusoidal) return a.kind == Kind::Constant ? b : Form{};
        return Form::affine(a.offset + b.offset, a.slope + b.slope);
    }

    Form multiply(const Form& a, const Form& b)
    {
        if (a.kind == Kind::Constant) return b.scaledBy(a.offset);
        if (b.kind == Kind::Constant) return a.scaledBy(b.offset);
        return {};
    }

    Form reciprocal(const Form& denominator)
    {
        if (denominator.kind != Kind::Constant) return {};
        if (denominator.offset.scaledValue().isZero())
            throw SimulationStoppingError("Zero constant divisor in time expression.");
        return Form::affine(Number(1.0) / denominator.offset);
    }

    class TimeExpressionAnalyzer
    {
    public:
        explicit TimeExpressionAnalyzer(const SymTime& time) : clock(time) {}

        Form inspect(const Symsptr& node)
        {
            if (!node) throw SimulationStoppingError("Missing time expression operand.");
            // An empty entry is on the active path. Completed nodes may be shared.
            auto [it, inserted] = forms.try_emplace(node.get());
            if (!inserted) {
                if (!it->second) throw SimulationStoppingError("Cycle in time expression.");
                return *it->second;
            }
            auto& entry = it->second;
            entry = classify(node);
            return *entry;
        }

    private:
        Form classify(const Symsptr& node)
        {
            if (node->isClock(clock)) return Form::affine(Number(0.0), Number(1.0));
            const auto& type = typeid(*node);
            if (type == typeid(Constant)) {
                const double value = static_cast<const Constant&>(*node).value;
                if (!std::isfinite(value)) throw SimulationStoppingError("Nonfinite time expression literal.");
                return Form::affine(Number(value));
            }
            if (type == typeid(Sum) || type == typeid(Product) || isQuotient(node)) {
                const auto& terms = static_cast<const FunctionWithManyArgs&>(*node).terms;
                if (!terms) throw SimulationStoppingError("Missing time expression terms.");
                if (isQuotient(node)) {
                    if (terms->size() != 2) throw SimulationStoppingError("Invalid quotient in time expression.");
                    return multiply(inspect(terms->front()), reciprocal(inspect(terms->back())));
                }
                const bool sum = type == typeid(Sum);
                auto result = Form::affine(Number(sum ? 0.0 : 1.0));
                for (const auto& term : *terms) {
                    const auto operand = inspect(term);
                    result = sum ? add(result, operand) : multiply(result, operand);
                }
                return result;
            }
            if (type != typeid(Negative) && type != typeid(Reciprocal) &&
                type != typeid(Sine) && type != typeid(Cosine)) return {};

            const auto argument = inspect(static_cast<const FunctionX&>(*node).xx);
            if (type == typeid(Negative)) return argument.scaledBy(Number(-1.0));
            if (type == typeid(Reciprocal)) return reciprocal(argument);
            if (argument.kind == Kind::Affine)
                return {Kind::Sinusoidal, Number(0.0), argument.slope};
            if (argument.kind != Kind::Constant) return {};
            const double phase = argument.offset.value();
            if (!std::isfinite(phase)) throw SimulationStoppingError("Constant phase outside finite range.");
            return Form::affine(Number(type == typeid(Sine) ? std::sin(phase) : std::cos(phase)));
        }

        const SymTime& clock;
        std::unordered_map<const Symbolic*, std::optional<Form>> forms;
    };
}

TimeDependence timeDependence(const Symsptr& expression, const SymTime& clock)
{
    const auto form = TimeExpressionAnalyzer(clock).inspect(expression);
    return {form.kind, form.slope.scaledValue()};
}
}
