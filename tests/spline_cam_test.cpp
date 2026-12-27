#include "ASMTAssembly.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTJoint.h"
#include "ASMTPart.h"
#include "ASMTRefCurve.h"
#include "FullRow.h"

#include <gtest/gtest.h>
#include <cmath>
#include <numbers>

namespace {
using namespace MbD;
constexpr double gravity = 9.81;

template<class T>
std::shared_ptr<T> named(const std::shared_ptr<std::vector<std::shared_ptr<T>>>& items, const std::string& name)
{
    for (const auto& item : *items)
        if (item->name == name) return item;
    return nullptr;
}

class SplineCam : public testing::TestWithParam<ScalingMode> {
protected:
    std::shared_ptr<ASMTAssembly> assembly;
    std::shared_ptr<ASMTIntermittentCurveCurveContact> contact;

    void simulate(const std::string& file, double step, double restitution)
    {
        assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file + ".asmt");
        ASSERT_EQ(assembly->constraintSets->size(), 1u);
        contact = std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(assembly->constraintSets->front());
        ASSERT_TRUE(contact && contact->initiallyInContact());
        ASSERT_EQ(contact->coefficientOfRestitution(), restitution);
        assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, GetParam());
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_EQ(assembly->times->size(), 102u); // Input and 101 scheduled outputs.
        ASSERT_TRUE(contact->cFIO && contact->cTIO);
        ASSERT_EQ(contact->cFIO->size(), assembly->times->size());
        ASSERT_EQ(contact->cTIO->size(), assembly->times->size());
        for (size_t i = 1; i < assembly->times->size(); ++i) {
            SCOPED_TRACE(i);
            EXPECT_NEAR(assembly->times->at(i), step * (i - 1), 1e-12);
            const auto& force = contact->cFIO->at(i);
            const auto& couple = contact->cTIO->at(i);
            ASSERT_TRUE(force && couple);
            ASSERT_TRUE(std::isfinite(force->at(0)) && std::isfinite(force->at(1)));
            EXPECT_LT(force->at(1), 0.0); // Both cams remain loaded throughout the turn.
            EXPECT_NEAR(force->at(2), 0.0, 1e-8);
            for (double value : *couple) EXPECT_TRUE(std::isfinite(value));
        }
    }
};

TEST_P(SplineCam, FollowerBalancesBothPivotReactions)
{
    ASSERT_NO_FATAL_FAILURE(simulate("camfollower_spline", 0.04, 0.5));
    const auto cam = named(assembly->parts, "Part1");
    const auto beam = named(assembly->parts, "Part2");
    const auto pivot = named(assembly->joints, "Joint1");
    const auto hinge = named(assembly->joints, "Joint2");
    ASSERT_TRUE(cam && beam && pivot && hinge);
    // Original camfollower.asmt Joint3 reactions at quarter turns.
    constexpr double fx[] = {-20.26323885965, -15.91346781921};
    constexpr double fy[] = {-74.65919179238, -33.714474021254};
    constexpr double tx[] = {-45.907348316562, -30.182608379849};
    constexpr double ty[] = {12.459705791332, 14.246402505164};
    for (size_t i = 1; i < assembly->times->size(); ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(cam->omezs->at(i), std::numbers::pi / 2, 1e-10);
        const auto& load = contact->cFIO->at(i);
        if ((i - 1) % 25 == 0) {
            const auto phase = ((i - 1) / 25) % 2;
            EXPECT_NEAR(load->at(0), fx[phase], 1e-7);
            EXPECT_NEAR(load->at(1), fy[phase], 1e-7);
            const auto& couple = contact->cTIO->at(i);
            EXPECT_NEAR(couple->at(0), tx[phase], 1e-8);
            EXPECT_NEAR(couple->at(1), ty[phase], 1e-8);
            EXPECT_NEAR(couple->at(2), 0.0, 1e-8);
        }
        // Pivot loads act on ground. The cam is centered and the beam's
        // center of mass is 1.5 m along its negative local X from the hinge.
        const double angle = beam->bryzs->at(i), w = beam->omezs->at(i), alpha = beam->alpzs->at(i);
        const double ax = 1.5 * (alpha * std::sin(angle) + w * w * std::cos(angle));
        const double ay = 1.5 * (-alpha * std::cos(angle) + w * w * std::sin(angle));
        const auto& camPivot = pivot->cFIO->at(i);
        const auto& beamPivot = hinge->cFIO->at(i);
        ASSERT_TRUE(camPivot && beamPivot);
        EXPECT_NEAR(camPivot->at(0), load->at(0), 1e-8);
        EXPECT_NEAR(camPivot->at(1), load->at(1) - 15.307337294604 * gravity, 1e-8);
        EXPECT_NEAR(beamPivot->at(0), -load->at(0) - 8.0 * ax, 1e-8);
        EXPECT_NEAR(beamPivot->at(1), -load->at(1) - 8.0 * (ay + gravity), 1e-8);
    }
}

TEST_P(SplineCam, RockerDrivesPlungerAndTransfersLoad)
{
    ASSERT_NO_FATAL_FAILURE(simulate("converted/00camrocker", 0.01, 0.0));
    const auto cam = named(assembly->parts, "Cam");
    const auto roller = named(assembly->parts, "Follower1");
    const auto rocker = named(assembly->parts, "Rocker");
    const auto plunger = named(assembly->parts, "Plunger");
    const auto left = named(assembly->joints, "InPlane1");
    const auto right = named(assembly->joints, "InPlane2");
    const auto pivot = named(assembly->joints, "Rev2");
    ASSERT_TRUE(cam && roller && rocker && plunger && left && right && pivot);
    for (const auto& body : {cam, roller}) {
        ASSERT_EQ(body->refCurves->size(), 1u);
        const auto& curve = body->refCurves->front();
        EXPECT_EQ(curve->profile, ASMTRefCurve::Profile::Spline);
        EXPECT_EQ(curve->splineDegree, 5);
        EXPECT_EQ(curve->splinePoints.size(), body == cam ? 14u : 17u);
    }
    // The legacy file supplies position checkpoints. Its plunger acceleration
    // is inconsistent with the plane geometry, so differentiate that geometry.
    constexpr double heights[] = {0.85062417879484, 0.8679152428228, 0.97019371412598,
                                  0.97005650284793, 0.85062417879484};
    constexpr double tx[] = {-0.02756980372922, -0.027409404802634, -0.025719860727061,
                             -0.02816603425263, -0.027569803729218};
    constexpr double ty[] = {-0.016424901629595, 0.015139651915308, 0.0015005074895377,
                             -0.0035993249430835, -0.016424901629594};
    constexpr double pivotX = 0.46031640610428, pivotY = 0.87370735333385;
    constexpr double h = 0.020110910946303 - 0.017876365285603; // Plane above pivot in rocker coordinates.
    constexpr double mass = 0.035576509457004;
    constexpr double cx = 0.5501411232313 - 0.13116381184998 - 0.41786003855097;
    constexpr double cy = 0.86679401702738 - 0.84556583325073 - 0.017876365285603;
    constexpr double inertia = 0.0020870677416726 + mass * (cx * cx + cy * cy);
    for (size_t i = 1; i < assembly->times->size(); ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(cam->omezs->at(i), 2 * std::numbers::pi, 1e-10);
        if ((i - 1) % 25 == 0) {
            const auto quarter = (i - 1) / 25;
            EXPECT_NEAR(plunger->ys->at(i), heights[quarter], 1e-8);
            const auto& couple = contact->cTIO->at(i);
            EXPECT_NEAR(couple->at(0), tx[quarter], 1e-8);
            EXPECT_NEAR(couple->at(1), ty[quarter], 1e-8);
            EXPECT_NEAR(couple->at(2), 0.0, 1e-8);
        }
        const double angle = rocker->bryzs->at(i), w = rocker->omezs->at(i), alpha = rocker->alpzs->at(i);
        const double t = std::tan(angle), sec = 1 / std::cos(angle);
        // Each vertical guide intersects the rotating plane at y = pivotY + dx tan(angle) + h sec(angle).
        struct Slider { double y, dyDangle, acceleration; };
        const auto slider = [&](double x) {
            const double dx = x - pivotX;
            const double slope = dx * sec * sec + h * sec * t;
            const double curvature = 2 * dx * sec * sec * t + h * sec * (1 + 2 * t * t);
            return Slider{pivotY + dx * t + h * sec, slope, slope * alpha + curvature * w * w};
        };
        const auto p = slider(0.93627463183346);
        const auto f = slider(0.0);
        EXPECT_NEAR(plunger->ys->at(i), p.y, 1e-10);
        EXPECT_NEAR(plunger->vys->at(i), p.dyDangle * w, 1e-10);
        EXPECT_NEAR(plunger->ays->at(i), p.acceleration, 1e-8);
        EXPECT_NEAR(roller->ays->at(i), f.acceleration, 1e-8);

        // Force on the rocker from the plunger, then moments about the pivot.
        // A normal load with vertical component F produces moment F * dy/dangle.
        const double plungerY = -0.022012562729351 * (gravity + p.acceleration);
        const double arm = cx * std::cos(angle) - cy * std::sin(angle);
        const double followerY = (inertia * alpha + mass * gravity * arm - plungerY * p.dyDangle) / f.dyDangle;
        const auto checkPlane = [&](const auto& joint, double vertical) {
            const auto& force = joint->cFIO->at(i);
            ASSERT_TRUE(force);
            EXPECT_NEAR(force->at(0), -t * vertical, 1e-8);
            EXPECT_NEAR(force->at(1), vertical, 1e-8);
            EXPECT_NEAR(force->at(2), 0.0, 1e-8);
        };
        checkPlane(right, plungerY);
        checkPlane(left, followerY);
        // The spring anchor is at y=1 m, with free length 0.5 m and stiffness 10 N/m.
        const double spring = 10.0 * (f.y - 0.5);
        const double followerMass = 0.014881630826698 + 0.035787367438806;
        const double camY = -spring - followerY - followerMass * (gravity + f.acceleration);
        EXPECT_NEAR(contact->cFIO->at(i)->at(1), camY, 1e-8);

        // The eccentric cam's mass center rotates about the origin at one turn per second.
        const double phase = 2 * std::numbers::pi * assembly->times->at(i);
        const double radiusX = 0.27061064461131 - 0.21481512760136;
        const double radiusY = 0.30919521929731 - 0.23960598744954;
        const double x = radiusX * std::cos(phase) - radiusY * std::sin(phase);
        const double ax = -4 * std::numbers::pi * std::numbers::pi * x;
        const auto& camPivot = pivot->cFIO->at(i);
        ASSERT_TRUE(camPivot);
        EXPECT_NEAR(contact->cFIO->at(i)->at(0) - camPivot->at(0), 0.045901837098519 * ax, 1e-8);
    }
}

INSTANTIATE_TEST_SUITE_P(BothScalingModes, SplineCam,
    testing::Values(ScalingMode::Identity, ScalingMode::Automatic));
}
