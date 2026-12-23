#include "CharacteristicDimensions.h"
#include "SimulationStoppingError.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>

namespace {
    using MbD::SimulationStoppingError;

    void checkSample(double value, const char* quantity, std::size_t index)
    {
        if (!std::isfinite(value) || value < 0.0)
            throw SimulationStoppingError(std::string(quantity) + " at index " +
                std::to_string(index) + " must be finite and nonnegative.");
    }

    class GeometricMean
    {
    public:
        void add(double value)
        {
            minimum = std::min(minimum, value);
            maximum = std::max(maximum, value);
            logSum += std::log(value);
            ++count;
        }

        double value() const
        {
            if (minimum == maximum) return minimum;
            return std::clamp(std::exp(logSum / static_cast<double>(count)), minimum, maximum);
        }

    private:
        double minimum = std::numeric_limits<double>::max(), maximum = 0.0, logSum = 0.0;
        std::size_t count = 0;
    };

    class RootMeanSquare
    {
    public:
        void add(double value)
        {
            ++count;
            if (value == 0.0) return;
            if (value > largest) {
                const double ratio = largest / value;
                squares = squares * ratio * ratio + 1.0;
                largest = value;
            }
            else {
                const double ratio = value / largest;
                squares += ratio * ratio;
            }
        }

        double value() const
        {
            if (largest == 0.0) return 0.0;
            const double rms = largest * std::sqrt(squares / static_cast<double>(count));
            if (rms == 0.0)
                throw SimulationStoppingError("Characteristic sample RMS underflowed to zero.");
            return rms;
        }

    private:
        double largest = 0.0, squares = 0.0;
        std::size_t count = 0;
    };

    // Use ordinary rates unless the linear rate or the norm would overflow.
    double motionTime(double length, double speed, double spin)
    {
        const double infinity = std::numeric_limits<double>::infinity();
        const double safeRate = std::numeric_limits<double>::max() / 2.0;
        if (spin <= safeRate && (length >= 2.0 || speed <= safeRate * length)) {
            const double rate = std::hypot(speed / length, spin);
            return rate > 0.0 ? 1.0 / rate : infinity;
        }
        if (speed <= length) return 1.0 / spin;
        const double linearTime = length / speed;
        return linearTime / std::hypot(1.0, spin * linearTime);
    }
}

MbD::CharacteristicDimensions MbD::CharacteristicDimensions::select(const Samples& samples)
{
    if (!std::isfinite(samples.start) || !std::isfinite(samples.end))
        throw SimulationStoppingError("Characteristic time requires finite start and end times.");
    if (!std::isfinite(samples.gravity) || samples.gravity < 0.0)
        throw SimulationStoppingError("Net gravity magnitude must be finite and nonnegative.");

    CharacteristicDimensions result;
    auto& counts = result.coverage;
    GeometricMean masses, radii, frequencies;
    RootMeanSquare speeds, spins, arms, offsets;
    for (const auto& body : samples.bodies) {
        const auto index = counts.bodies++;
        checkSample(body.mass, "Body mass", index);
        if (body.grounded || body.mass == 0.0) continue;
        checkSample(body.centerSpeed, "Body center speed", index);
        checkSample(body.angularSpeed, "Body angular speed", index);
        masses.add(body.mass);
        speeds.add(body.centerSpeed);
        spins.add(body.angularSpeed);
        ++counts.movingMasses;
        if (body.radius) {
            checkSample(*body.radius, "Body radius", index);
            if (*body.radius > 0.0) {
                radii.add(*body.radius);
                ++counts.radii;
            }
        }
    }
    for (const auto& endpoint : samples.endpoints) {
        const auto index = counts.endpoints++;
        if (!endpoint.offset) continue;
        checkSample(*endpoint.offset, "Endpoint offset", index);
        offsets.add(*endpoint.offset);
        ++counts.knownOffsets;
        if (!endpoint.grounded && *endpoint.offset > 0.0) {
            arms.add(*endpoint.offset);
            ++counts.movingArms;
        }
    }
    for (const auto& frequency : samples.driveFrequencies) {
        const auto index = counts.drives++;
        if (!frequency) continue;
        checkSample(*frequency, "Drive frequency", index);
        if (*frequency > 0.0) {
            frequencies.add(*frequency);
            ++counts.knownFrequencies;
        }
    }

    if (counts.movingMasses) {
        result.massScale = masses.value();
        result.massOrigin = Source::MovingMass;
    }
    if (counts.radii) {
        result.lengthScale = radii.value();
        result.lengthOrigin = Source::Radius;
    }
    else if (counts.movingArms) {
        result.lengthScale = arms.value();
        result.lengthOrigin = Source::MovingArm;
    }
    else if (const double offset = offsets.value(); offset > 0.0) {
        result.lengthScale = offset;
        result.lengthOrigin = Source::AllOffsets;
    }

    if (samples.start == samples.end) {
        result.timeOrigin = Source::InitialConditions;
    }
    else if (counts.knownFrequencies) {
        result.timeScale = 1.0 / frequencies.value();
        result.timeOrigin = Source::Drive;
    }
    else {
        const double motion = motionTime(result.lengthScale, speeds.value(), spins.value());
        if (samples.gravity > 0.0) {
            const double ratio = result.lengthScale / samples.gravity;
            const double gravity = std::isnormal(ratio) ? std::sqrt(ratio)
                : std::sqrt(result.lengthScale) / std::sqrt(samples.gravity);
            if (gravity <= motion) {
                result.timeScale = gravity;
                result.timeOrigin = Source::Gravity;
            }
            else {
                result.timeScale = motion;
                result.timeOrigin = Source::InitialMotion;
            }
        }
        else if (std::isfinite(motion) && motion <= std::abs(samples.end - samples.start)) {
            result.timeScale = motion;
            result.timeOrigin = Source::InitialMotion;
        }
    }
    if (!std::isfinite(result.timeScale) || result.timeScale <= 0.0)
        throw SimulationStoppingError("Selected characteristic time is outside the positive finite range.");
    return result;
}
