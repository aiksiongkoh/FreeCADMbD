#pragma once

#include <array>
#include <memory>
#include <vector>

namespace MbD {
    class Units;
    using ContactVector = std::array<double, 3>;

    // Derivatives are with respect to the geometry's native parameters.
    struct ContactGeometryEvaluation {
        ContactVector position{};
        std::vector<ContactVector> first;
        std::vector<std::vector<ContactVector>> second;
        std::vector<std::vector<std::vector<ContactVector>>> third;
        explicit ContactGeometryEvaluation(size_t dimension);
    };

    // Immutable geometry; parameter state belongs to each contact end frame.
    class ContactGeometry {
    public:
        virtual ~ContactGeometry() = default;
        virtual size_t dimension() const = 0;
        // Keep native parameter values. Scale local coordinates and all their derivatives.
        virtual std::shared_ptr<const ContactGeometry> nondimensionalized(const Units& units) const;
        virtual ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const = 0;
    };

    // Profiles lie in the marker's XY plane. Circle parameters are unwrapped radians.
    class CircleContactGeometry : public ContactGeometry {
    public:
        explicit CircleContactGeometry(double radius);
        std::shared_ptr<const ContactGeometry> nondimensionalized(const Units& units) const override;
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        double radius_;
    };

    // An infinite line. The two reference points correspond to s = 0.0 and 1.0.
    class LineContactGeometry : public ContactGeometry {
    public:
        struct Points { ContactVector first, second; };
        explicit LineContactGeometry(Points points);
        std::shared_ptr<const ContactGeometry> nondimensionalized(const Units& units) const override;
        // Legacy distance parameter along a normalized direction.
        LineContactGeometry(ContactVector origin, ContactVector direction);
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        ContactVector origin_, displacement_;
    };

    class EllipseContactGeometry : public ContactGeometry {
    public:
        EllipseContactGeometry(double xRadius, double yRadius);
        std::shared_ptr<const ContactGeometry> nondimensionalized(const Units& units) const override;
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        double xRadius_, yRadius_;
    };

    // Interpolating spline with Smalltalk's endpoint conditions. Coefficients
    // are frozen at construction; closed profiles accept unwrapped parameters.
    class SplineContactGeometry : public ContactGeometry {
    public:
        SplineContactGeometry(size_t degree, std::vector<double> parameters,
            std::vector<ContactVector> points);
        std::shared_ptr<const ContactGeometry> nondimensionalized(const Units& units) const override;
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        size_t degree_;
        bool cyclic_;
        std::vector<double> knots_;
        std::vector<ContactVector> points_;
        std::vector<std::vector<ContactVector>> derivatives_;
    };
}
