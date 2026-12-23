#pragma once

#include <cstddef>
#include <optional>
#include <vector>

namespace MbD {
    // A candidate in coherent SI units. Selection never installs solver units.
    class CharacteristicDimensions
    {
    public:
        struct Body {
            double mass;
            std::optional<double> radius; // Empty for a point mass.
            double centerSpeed;
            double angularSpeed;
            bool grounded = false;
        };

        struct Endpoint {
            std::optional<double> offset;
            bool grounded;
        };

        struct Samples {
            double start = 0.0;
            double end = 0.0;
            double gravity = 0.0; // Magnitude after summing field vectors.
            std::vector<Body> bodies;
            std::vector<Endpoint> endpoints;
            std::vector<std::optional<double>> driveFrequencies; // rad/s
        };

        enum class Source {
            Identity, MovingMass, Radius, MovingArm, AllOffsets,
            InitialConditions, Drive, Gravity, InitialMotion, Radian
        };

        struct Counts {
            std::size_t bodies = 0, movingMasses = 0, radii = 0;
            std::size_t endpoints = 0, knownOffsets = 0, movingArms = 0;
            std::size_t drives = 0, knownFrequencies = 0;
        };

        static CharacteristicDimensions select(const Samples& samples);

        double mass() const { return massScale; }
        double length() const { return lengthScale; }
        double time() const { return timeScale; }
        double angle() const { return 1.0; }
        Source massSource() const { return massOrigin; }
        Source lengthSource() const { return lengthOrigin; }
        Source timeSource() const { return timeOrigin; }
        Source angleSource() const { return Source::Radian; }
        Counts counts() const { return coverage; }

    private:
        CharacteristicDimensions() = default;
        double massScale = 1.0, lengthScale = 1.0, timeScale = 1.0;
        Source massOrigin = Source::Identity, lengthOrigin = Source::Identity;
        Source timeOrigin = Source::Identity;
        Counts coverage;
    };
}
