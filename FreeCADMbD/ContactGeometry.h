#pragma once

#include <array>
#include <memory>
#include <vector>

namespace MbD {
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
        virtual ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const = 0;
    };

    // Profiles lie in the marker's XY plane. Circle parameters are unwrapped radians.
    class CircleContactGeometry : public ContactGeometry {
    public:
        explicit CircleContactGeometry(double radius);
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        double radius_;
    };

    // An infinite line, parameterized by distance along a unit direction.
    class LineContactGeometry : public ContactGeometry {
    public:
        LineContactGeometry(ContactVector origin, ContactVector direction);
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override;
    private:
        ContactVector origin_, direction_;
    };

    class EllipseContactGeometry : public ContactGeometry {
    public:
        EllipseContactGeometry(double xRadius, double yRadius);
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
