#include "ContactGeometry.h"
#include "SimulationStoppingError.h"
#include "GeneralSpline.h"
#include "Units.h"
#include <algorithm>
#include <cmath>

using namespace MbD;

namespace {
    double scaledLength(double value, double length) {
        const double result = value / length;
        if (!(length > 0.0) || !std::isfinite(length) || !std::isfinite(result) ||
            (value != 0.0 && result == 0.0))
            throw SimulationStoppingError("Contact geometry length cannot be represented in solver units.");
        return result;
    }

    void scaleVector(ContactVector& vector, double length) {
        for (auto& value : vector) value = scaledLength(value, length);
    }
}

std::shared_ptr<const ContactGeometry> ContactGeometry::nondimensionalized(const Units&) const
{
    throw SimulationStoppingError("Contact geometry does not implement nondimensionalization.");
}

std::shared_ptr<const ContactGeometry> CircleContactGeometry::nondimensionalized(const Units& units) const
{
    return std::make_shared<CircleContactGeometry>(scaledLength(radius_, units.length));
}

std::shared_ptr<const ContactGeometry> EllipseContactGeometry::nondimensionalized(const Units& units) const
{
    return std::make_shared<EllipseContactGeometry>(scaledLength(xRadius_, units.length),
                                                     scaledLength(yRadius_, units.length));
}

std::shared_ptr<const ContactGeometry> LineContactGeometry::nondimensionalized(const Units& units) const
{
    // Scale the stored span directly. The legacy unit direction represents a 1.0 m span.
    auto result = std::make_shared<LineContactGeometry>(*this);
    scaleVector(result->origin_, units.length);
    scaleVector(result->displacement_, units.length);
    return result;
}

std::shared_ptr<const ContactGeometry> SplineContactGeometry::nondimensionalized(const Units& units) const
{
    // Every frozen coefficient is linear in the ordinates. Keep knots and closure exact.
    auto result = std::make_shared<SplineContactGeometry>(*this);
    for (auto& point : result->points_) scaleVector(point, units.length);
    for (auto& row : result->derivatives_)
        for (auto& derivative : row) scaleVector(derivative, units.length);
    return result;
}

ContactGeometryEvaluation::ContactGeometryEvaluation(size_t n)
    : first(n), second(n, std::vector<ContactVector>(n)),
      third(n, std::vector<std::vector<ContactVector>>(n, std::vector<ContactVector>(n))) {}

CircleContactGeometry::CircleContactGeometry(double radius) : radius_(radius)
{
    if (!std::isfinite(radius) || radius <= 0)
        throw SimulationStoppingError("Contact circle radius must be finite and positive.");
}

ContactGeometryEvaluation CircleContactGeometry::evaluate(const std::vector<double>& s) const
{
    if (s.size() != 1 || !std::isfinite(s[0]))
        throw SimulationStoppingError("Contact circle requires one finite parameter.");
    ContactGeometryEvaluation result(1);
    const auto x = radius_ * std::cos(s[0]), y = radius_ * std::sin(s[0]);
    result.position = {x, y, 0};
    result.first[0] = {-y, x, 0};
    result.second[0][0] = {-x, -y, 0};
    result.third[0][0][0] = {y, -x, 0};
    return result;
}

LineContactGeometry::LineContactGeometry(Points points)
    : origin_(points.first)
{
    for (size_t i = 0; i < 3; ++i) {
        displacement_[i] = points.second[i] - origin_[i];
        if (!std::isfinite(origin_[i]) || !std::isfinite(displacement_[i]))
            throw SimulationStoppingError("Contact line requires finite points and displacement.");
    }
    if (origin_[2] != 0.0 || points.second[2] != 0.0 || points.first == points.second)
        throw SimulationStoppingError("Contact line requires distinct points in the local XY plane.");
}

LineContactGeometry::LineContactGeometry(ContactVector origin, ContactVector direction)
    : origin_(origin), displacement_(direction)
{
    double norm2 = 0;
    for (size_t i = 0; i < 3; ++i) {
        if (!std::isfinite(origin[i]) || !std::isfinite(direction[i]))
            throw SimulationStoppingError("Contact line requires finite geometry.");
        norm2 += direction[i] * direction[i];
    }
    if (!std::isfinite(norm2) || norm2 <= 0 || origin[2] != 0 || direction[2] != 0)
        throw SimulationStoppingError("Contact line must have a nonzero direction in the local XY plane.");
    for (auto& value : displacement_) value /= std::sqrt(norm2);
}

ContactGeometryEvaluation LineContactGeometry::evaluate(const std::vector<double>& s) const
{
    if (s.size() != 1 || !std::isfinite(s[0]))
        throw SimulationStoppingError("Contact line requires one finite parameter.");
    ContactGeometryEvaluation result(1);
    for (size_t i = 0; i < 3; ++i) result.position[i] = origin_[i] + s[0] * displacement_[i];
    result.first[0] = displacement_;
    return result;
}

EllipseContactGeometry::EllipseContactGeometry(double xRadius, double yRadius)
    : xRadius_(xRadius), yRadius_(yRadius)
{
    if (!std::isfinite(xRadius) || xRadius <= 0 || !std::isfinite(yRadius) || yRadius <= 0)
        throw SimulationStoppingError("Contact ellipse radii must be finite and positive.");
}

ContactGeometryEvaluation EllipseContactGeometry::evaluate(const std::vector<double>& s) const
{
    if (s.size() != 1 || !std::isfinite(s[0]))
        throw SimulationStoppingError("Contact ellipse requires one finite parameter.");
    ContactGeometryEvaluation result(1);
    const auto c = std::cos(s[0]), t = std::sin(s[0]);
    result.position = {xRadius_*c, yRadius_*t, 0};
    result.first[0] = {-xRadius_*t, yRadius_*c, 0};
    result.second[0][0] = {-xRadius_*c, -yRadius_*t, 0};
    result.third[0][0][0] = {xRadius_*t, -yRadius_*c, 0};
    return result;
}

SplineContactGeometry::SplineContactGeometry(size_t degree, std::vector<double> parameters,
    std::vector<ContactVector> points)
    : degree_(degree), cyclic_(points.size()>3 && points.front()==points.back()),
      knots_(std::move(parameters)), points_(std::move(points))
{
    if (knots_.size()!=points_.size() || knots_.size()<2 || degree_==0 || degree_>=knots_.size())
        throw SimulationStoppingError("Contact spline requires matching data arrays and degree between one and point count minus one.");
    for (size_t k=0; k<knots_.size(); ++k) {
        if (!std::isfinite(knots_[k]) || (k>0 && knots_[k]<=knots_[k-1]))
            throw SimulationStoppingError("Contact spline parameters must be finite and strictly increasing.");
        for (double value : points_[k])
            if (!std::isfinite(value)) throw SimulationStoppingError("Contact spline points must be finite.");
        if (points_[k][2]!=0) throw SimulationStoppingError("Contact spline must lie in the local XY plane.");
    }
    derivatives_.resize(knots_.size(),std::vector<ContactVector>(degree_));
    for (size_t axis=0; axis<2; ++axis) {
        auto values=std::make_shared<std::vector<double>>();
        for (const auto& point : points_) values->push_back(point[axis]);
        auto spline=GeneralSpline::With();
        spline->initxdegreexsys(nullptr,degree_,std::make_shared<std::vector<double>>(knots_),values,cyclic_);
        for (size_t k=0; k<knots_.size(); ++k)
            for (size_t order=0; order<degree_; ++order) {
                const double value=spline->derivs->at(k)->at(order);
                if (!std::isfinite(value)) throw SimulationStoppingError("Contact spline coefficients must be finite.");
                derivatives_[k][order][axis]=value;
            }
    }
}

ContactGeometryEvaluation SplineContactGeometry::evaluate(const std::vector<double>& parameters) const
{
    if (parameters.size()!=1 || !std::isfinite(parameters[0]))
        throw SimulationStoppingError("Contact spline requires one finite parameter.");
    double parameter=parameters[0];
    if (cyclic_) {
        const double period=knots_.back()-knots_.front();
        double offset=std::fmod(parameter-knots_.front(),period);
        if (offset<0) offset+=period;
        parameter=knots_.front()+offset;
        if (parameter>=knots_.back()) parameter=knots_.front();
    } else if (parameter<knots_.front() || parameter>knots_.back())
        throw SimulationStoppingError("Contact spline parameter is outside the profile domain.");
    const auto upper=std::upper_bound(knots_.begin(),knots_.end(),parameter);
    const size_t index=upper==knots_.end() ? knots_.size()-1 : size_t(upper-knots_.begin()-1);
    const double delta=parameter-knots_[index];
    ContactGeometryEvaluation result(1);
    for (size_t axis=0; axis<2; ++axis) {
        for (size_t order=0; order<=3; ++order) {
            double value=0;
            if (order<=degree_) {
                for (size_t j=degree_; j>order; --j)
                    value=(value+derivatives_[index][j-1][axis])*delta/double(j-order);
                value+=order==0 ? points_[index][axis] : derivatives_[index][order-1][axis];
            }
            if (order==0) result.position[axis]=value;
            else if (order==1) result.first[0][axis]=value;
            else if (order==2) result.second[0][0][axis]=value;
            else result.third[0][0][0][axis]=value;
        }
    }
    return result;
}
