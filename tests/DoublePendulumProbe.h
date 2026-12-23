#pragma once

#include "ASMTAssembly.h"
#include "ASMTMarker.h"
#include "ASMTPart.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTRevoluteJoint.h"
#include "BdfTangentProbe.h"
#include "DynIntegrator.h"
#include "NormalBasicDAEIntegrator.h"
#include "Part.h"
#include "StableBackwardDifference.h"
#include "SystemSolver.h"
#include "Units.h"
#include <array>
#include <cmath>

namespace DoublePendulumProbe {
    using Vec = MbD::FColDsptr;
    using Pair = std::array<double,2>;
    using State = std::array<double,4>; // absolute angles from +x, then angle rates

    inline auto assembly()
    {
        auto a = MbD::ASMTAssembly::pointPendulumRevJt_XY();
        auto first = a->parts->at(0);
        first->principalMassMarker->setMomentOfInertias(0.004,0.004,0.004);
        auto second = MbD::ASMTPart::With();
        second->setName("Part2");
        second->setPosition3D(0.4,0,0);
        second->setRotationMatrix(1,0,0,0,1,0,0,0,1);
        second->setVelocity3D(0,0,0);
        second->setOmega3D(0,0,0);
        a->addPart(second);
        auto mass = MbD::ASMTPrincipalMassMarker::With();
        mass->setMass(0.15);
        mass->setDensity(1000.0);
        mass->setPosition3D(0.15,0,0);
        mass->setMomentOfInertias(0.002,0.002,0.002);
        mass->setRotationMatrix(1,0,0,0,1,0,0,0,1);
        second->setPrincipalMassMarker(mass);
        auto elbow = [](auto part,double x) {
            auto marker = MbD::ASMTMarker::With();
            marker->setName("Elbow");
            marker->setPosition3D(x,0,0);
            marker->setRotationMatrix(1,0,0,0,1,0,0,0,1);
            part->addMarker(marker);
            return marker;
        };
        auto joint = MbD::ASMTRevoluteJoint::With();
        joint->setName("Joint2");
        joint->setMarkerI(elbow(first,0.4));
        joint->setMarkerJ(elbow(second,0.0));
        a->addJoint(joint);
        return a;
    }

    struct Reference {
        std::array<std::shared_ptr<MbD::Part>,2> bodies;
        double r, l, s, m, n, j, k, gravity;
        double A, B, C;

        Reference(const std::vector<std::shared_ptr<MbD::Part>>& parts, const MbD::Units& u)
            : bodies{parts.at(0),parts.at(1)}, r(0.2/u.length), l(0.4/u.length), s(0.15/u.length),
              m(0.2/u.mass), n(0.15/u.mass), j(0.004/u.aJ), k(0.002/u.aJ),
              gravity(9.81*u.time*u.time/u.length), A(m*r*r+n*l*l+j), B(n*s*s+k), C(n*l*s) {}

        Pair solve(double delta, double f, double g) const {
            const double b = C*std::cos(delta), det = A*B-b*b;
            return {(B*f-b*g)/det,(A*g-b*f)/det};
        }

        State rate(const State& z) const {
            const auto [a,b,u,v] = z;
            const double h = C*std::sin(a-b);
            auto acc = solve(a-b,-(m*r+n*l)*gravity*std::cos(a)-h*v*v,
                                 -n*s*gravity*std::cos(b)+h*u*u);
            return {u,v,acc[0],acc[1]};
        }

        double energy(const State& z) const {
            const auto [a,b,u,v] = z;
            return (0.5*(A*u*u+B*v*v)+C*std::cos(a-b)*u*v)/gravity+
                (m*r+n*l)*std::sin(a)+n*s*std::sin(b);
        }

        State advance(State z, double interval, int steps) const {
            const double h = interval/steps;
            for (int t=0; t<steps; ++t) {
                auto offset = [&](State d,double f) {
                    for (size_t i=0;i<4;++i) d[i] = z[i]+f*h*d[i];
                    return d;
                };
                const auto a = rate(z), b = rate(offset(a,0.5));
                const auto c = rate(offset(b,0.5)), d = rate(offset(c,1.0));
                for (size_t i=0;i<4;++i) z[i] += h*(a[i]+2*b[i]+2*c[i]+d[i])/6.0;
            }
            return z;
        }

        // Project a momentum covector into the two angle rates using Z^T M Z.
        Pair rates(const State& z, const Vec& p) const {
            auto tangent = [&](size_t i,double angle) {
                const auto ix = bodies[i]->ipX;
                return -std::sin(angle)*p->at(ix)+std::cos(angle)*p->at(ix+1);
            };
            auto spin = [&](size_t i) {
                const auto ie = bodies[i]->ipE+2;
                return 0.5*(std::cos(z[i]/2)*p->at(ie)-std::sin(z[i]/2)*p->at(ie+1));
            };
            return solve(z[0]-z[1],r*tangent(0,z[0])+l*tangent(1,z[0])+spin(0),
                                   s*tangent(1,z[1])+spin(1));
        }

        State state(const Vec& y) const {
            State z{};
            for (size_t i=0;i<2;++i) {
                const auto e = bodies[i]->iqE()+2;
                z[i] = 2*std::atan2(y->at(e),y->at(e+1));
            }
            const auto w = rates(z,y);
            z[2]=w[0]; z[3]=w[1];
            return z;
        }

        Vec lift(const State& z,const Vec& base) const {
            auto y = base->copy();
            for (size_t i=0;i<2;++i) {
                const auto& part = bodies[i];
                const auto x=part->iqX(), e=part->iqE()+2, p=part->ipX, pe=part->ipE+2;
                const double L=i?s:r, M=i?n:m, J=i?k:j, w=z[i+2];
                y->at(x) = L*std::cos(z[i])+(i?l*std::cos(z[0]):0.0);
                y->at(x+1) = L*std::sin(z[i])+(i?l*std::sin(z[0]):0.0);
                y->at(e) = std::sin(z[i]/2);
                y->at(e+1) = std::cos(z[i]/2);
                y->at(p) = -M*(L*w*std::sin(z[i])+(i?l*z[2]*std::sin(z[0]):0.0));
                y->at(p+1) = M*(L*w*std::cos(z[i])+(i?l*z[2]*std::cos(z[0]):0.0));
                y->at(pe) = 2*J*w*y->at(e+1);
                y->at(pe+1) = -2*J*w*y->at(e);
            }
            return y;
        }

        // Derivative of p=M(q)Z(q)w at fixed angular rates. Includes the
        // moving elbow, both rotating velocity bases and quaternion mass terms.
        Vec transport(const State& z,const Vec& d) const {
            auto out = MbD::FullColumn<double>::With(d->size(),0.0);
            Pair da{};
            for (size_t i=0;i<2;++i) {
                const auto& part=bodies[i];
                const auto e=part->iqE()+2,p=part->ipX,pe=part->ipE+2;
                const double L=i?s:r, M=i?n:m, J=i?k:j;
                da[i]=2*(std::cos(z[i]/2)*d->at(e)-std::sin(z[i]/2)*d->at(e+1));
                const double f=L*z[i+2]*da[i], elbow=i?l*z[2]*da[0]:0.0;
                out->at(p)=-M*(f*std::cos(z[i])+elbow*std::cos(z[0]));
                out->at(p+1)=-M*(f*std::sin(z[i])+elbow*std::sin(z[0]));
                out->at(pe)=-J*z[i+2]*da[i]*std::sin(z[i]/2);
                out->at(pe+1)=-J*z[i+2]*da[i]*std::cos(z[i]/2);
            }
            return out;
        }
    };
}
