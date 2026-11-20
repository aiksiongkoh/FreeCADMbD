#include "CurveCurveSeparation.h"
#include <algorithm>
#include <cmath>

using namespace MbD;

namespace {
    FColDsptr column(const ContactVector& v) {
        return std::make_shared<FullColumn<double>>(std::vector<double>{v[0],v[1],v[2]});
    }
    struct CurvePoint {
        FColDsptr position, derivative, tangent, normal, tangentDerivative, normalDerivative;
    };
    CurvePoint point(const EndFrmsptr& frame, double parameter) {
        const auto geometry = frame->contactGeometry()->evaluate({parameter});
        const auto marker = frame->getMarkerFrame();
        auto derivative = marker->aAOm->timesFullColumn(column(geometry.first.at(0)));
        auto second = marker->aAOm->timesFullColumn(column(geometry.second.at(0).at(0)));
        const double speed = derivative->length();
        if (!std::isfinite(speed) || speed <= 0)
            throw SimulationStoppingError("Singular curve parameterization in separation search.");
        auto tangent = derivative->times(1/speed);
        auto tangentDerivative = second->minusFullColumn(tangent->times(tangent->dot(second)))->times(1/speed);
        auto transverse = marker->aAOm->column(2);
        return {marker->rOmO->plusFullColumn(marker->aAOm->timesFullColumn(column(geometry.position))),
            derivative,tangent,tangent->cross(transverse),tangentDerivative,tangentDerivative->cross(transverse)};
    }
}

double CurveCurveSeparation::calculate() {
    const auto result = evaluate();
    i_->setParameters({result.parameterI}); j_->setParameters({result.parameterJ});
    return result.gap;
}

CurveCurveSeparationResult CurveCurveSeparation::evaluate() const {
    if (!i_ || !j_ || i_->sSize() != 1 || j_->sSize() != 1)
        throw SimulationStoppingError("Curve separation requires two curve end frames.");
    if (i_->getMarkerFrame()->aAOm->column(2)->cross(j_->getMarkerFrame()->aAOm->column(2))->length() > 1e-8)
        throw SimulationStoppingError("Local curve separation requires parallel profile planes.");
    double s = i_->parameters()[0], t = j_->parameters()[0];
    for (size_t iteration=0; iteration<50; ++iteration) {
        const auto i = point(i_,s), j = point(j_,t);
        const auto d = j.position->minusFullColumn(i.position);
        const double scale = std::max({1.0,i.derivative->length(),j.derivative->length(),d->length()});
        const double f = i.tangent->dot(d), g = i.normal->dot(j.tangent);
        if (std::abs(f) <= 1e-10*scale && std::abs(g) <= 1e-10) {
            if (i.normal->dot(j.normal) >= 0)
                throw SimulationStoppingError("Separation search reached the wrong normal branch.");
            // Reject straight/parallel or otherwise nonunique parameter pairs.
            const double a = i.tangentDerivative->dot(d)-i.derivative->length();
            const double b = i.tangent->dot(j.derivative);
            const double c = i.normalDerivative->dot(j.tangent);
            const double e = i.normal->dot(j.tangentDerivative);
            if (std::abs(a*e-b*c) <= 1e-12*std::hypot(a,b)*std::hypot(c,e))
                throw SimulationStoppingError("Separation search has nonunique contact parameters.");
            auto velocity = [](const EndFrmsptr& frame, const FColDsptr& position) {
                const auto marker = frame->getMarkerFrame();
                return marker->vOmO()->plusFullColumn(marker->omeOmO()->cross(
                    position->minusFullColumn(marker->rOmO)));
            };
            return {i.normal->dot(d),s,t,
                velocity(j_,j.position)->minusFullColumn(velocity(i_,i.position))->dot(i.normal)};
        }
        const double a = i.tangentDerivative->dot(d)-i.derivative->length();
        const double b = i.tangent->dot(j.derivative);
        const double c = i.normalDerivative->dot(j.tangent);
        const double e = i.normal->dot(j.tangentDerivative);
        const double determinant = a*e-b*c;
        if (!std::isfinite(determinant) || std::abs(determinant) <= 1e-12*std::hypot(a,b)*std::hypot(c,e))
            throw SimulationStoppingError("Separation search has singular contact parameters.");
        const double ds = (-f*e+b*g)/determinant, dt = (c*f-a*g)/determinant;
        const double error = std::hypot(f/scale,g);
        bool accepted = false;
        for (double fraction=1; fraction>=1.0/1024; fraction*=0.5) {
            const auto ni = point(i_,s+fraction*ds), nj = point(j_,t+fraction*dt);
            const double next = std::hypot(ni.tangent->dot(nj.position->minusFullColumn(ni.position))/scale,
                ni.normal->dot(nj.tangent));
            if (std::isfinite(next) && next < error) {
                s += fraction*ds; t += fraction*dt; accepted = true; break;
            }
        }
        if (!accepted) throw SimulationStoppingError("Local separation search did not decrease its residual.");
    }
    throw SimulationStoppingError("Local separation search did not converge.");
}
