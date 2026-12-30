#include "ASMTAssembly.h"
#include "ASMTMarker.h"
#include "ASMTRevoluteJoint.h"
#include "ASMTRotationalMotion.h"
#include "ASMTSimulationParameters.h"
#include "SimulationStoppingError.h"
#include "ASMTGeneralMotion.h"
#include "ASMTJoint.h"
#include "ASMTPlanarJoint.h"
#include "Constant.h"
#include "SymbolicParser.h"
#include "ASMTPart.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTRefPoint.h"
#include "PosVelAccData.h"
#include "AngleZConstraintIeJe.h"
#include "AngleZIeJe.h"
#include "AtPointConstraintIeJe.h"
#include "DistancexyConstraintIeJe.h"
#include "Part.h"
#include "PartFrame.h"
#include "PlanarJoint.h"
#include "PositionAssemblyObservation.h"
#include "RedundantConstraint.h"
#include "SystemSolver.h"
#include "Units.h"

#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace {
using namespace MbD;

TEST(RemovedConstraints, RechecksLiveRowsAndExcludesReleasesAndInactiveLimits)
{
    auto system = System::With();
    system->mbdTimeValue(2.5);
    auto limit = std::make_shared<LimitIJ>();
    limit->initialize();
    limit->name = "travel";
    system->limits->push_back(limit);
    auto i = EndFrameq::With(), j = EndFrameq::With();
    auto point = std::make_shared<AtPointConstraintIeJe>(i, j, 0);
    point->aConstant = 0.0;
    point->aG = 0.0;
    auto removed = RedundantConstraint::With();
    removed->constraint = point;
    limit->constraints->push_back(removed);
    auto verify = [&] { system->systemSolver->verifyRemovedConstraints(false); };
    j->rOeO->at(0) = 1.0;
    EXPECT_NO_THROW(verify());
    limit->active = true;
    removed->releasedAfterPosition = true;
    EXPECT_NO_THROW(verify());
    removed->releasedAfterPosition = false;
    j->rOeO->at(0) = -1.0e-10;
    EXPECT_NO_THROW(verify());
    j->rOeO->at(0) = std::nextafter(-1.0e-10, -1.0);
    EXPECT_THROW(verify(), SimulationStoppingError);
    EXPECT_EQ(point->aG, 0.0);
    j->rOeO->at(0) = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW(verify(), SimulationStoppingError);
    removed->constraint.reset();
    EXPECT_THROW(verify(), SimulationStoppingError);
    limit->active = false;
    EXPECT_NO_THROW(verify());
}

// Two separate ground markers prescribe rotation of the same shaft.
std::shared_ptr<ASMTAssembly> drivenShaft(const std::string& difference)
{
    auto assembly = ASMTAssembly::With();
    assembly->setName("fixture");
    auto part = ASMTPart::With();
    part->setName("shaft");
    assembly->addPart(part);
    part->principalMassMarker->setMass(1.0);
    part->principalMassMarker->setMomentOfInertias(0.1, 0.1, 0.1);
    auto center = ASMTMarker::With();
    center->setName("center");
    part->addMarker(center);
    for (const std::string id : {"1", "2"}) {
        auto support = ASMTMarker::With();
        support->setName("support" + id);
        assembly->addMarker(support);
        auto hinge = ASMTRevoluteJoint::With();
        hinge->setName("hinge" + id);
        hinge->setMarkerI(support);
        hinge->setMarkerJ(center);
        assembly->addJoint(hinge);
        auto drive = ASMTRotationalMotion::With();
        drive->setName("drive" + id);
        drive->setMotionJoint(hinge->fullName(""));
        drive->setRotationZ("2*pi*time+" + (id == "1" ? "0" : difference));
        assembly->addMotion(drive);
    }
    assembly->simulationParameters->tend = 0.08;
    assembly->simulationParameters->hout = 0.04;
    return assembly;
}

TEST(RemovedConstraints, RejectsCubicDivergenceBeforePublishingInvalidHistory)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        for (auto analysis : {ScheduledAnalysis::Kinematic, ScheduledAnalysis::Dynamic}) {
            for (bool high : {false, true}) {
                auto assembly = drivenShaft("time*time*time");
                assembly->simulationParameters->highAccuracy = high;
                assembly->runScheduledWithPositionRetry(analysis, mode);
                const auto message = assembly->simulationErrorMessage();
                ASSERT_TRUE(assembly->simulationFailed()) << message;
                EXPECT_NE(message.find("Removed constraint /fixture/drive"), std::string::npos) << message;
                EXPECT_NE(message.find("DirectionCosine"), std::string::npos);
                EXPECT_NE(message.find("normalized = "), std::string::npos);
                ASSERT_EQ(assembly->positionAttempts().size(), 1u);
                EXPECT_EQ(assembly->positionAttempts().front().outcome, PositionAssemblyAttempt::Outcome::Accepted);
                ASSERT_EQ(assembly->times->size(), 2u);
                EXPECT_EQ(assembly->times->back(), 0.0);

                auto consistent = drivenShaft("0");
                consistent->simulationParameters->highAccuracy = high;
                consistent->simulationParameters->diagnoseRemovedDerivatives = true;
                consistent->runScheduledWithPositionRetry(analysis, mode);
                ASSERT_TRUE(consistent->simulationSucceeded()) << consistent->simulationErrorMessage();
                ASSERT_EQ(consistent->times->size(), 4u);
                EXPECT_NEAR(consistent->parts->front()->omezs->back(), 2 * std::numbers::pi, 1.0e-10);
            }
        }
    }
}

TEST(RemovedConstraints, DerivativeWarningsAreOptInAndDoNotRejectInitialConditions)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        for (const std::string difference : {"time", "time*time"}) {
            for (bool enabled : {false, true}) {
                auto assembly = drivenShaft(difference);
                auto parameters = assembly->simulationParameters;
                EXPECT_FALSE(parameters->diagnoseRemovedDerivatives);
                parameters->diagnoseRemovedDerivatives = enabled;
                parameters->tend = 0.0;
                testing::internal::CaptureStdout();
                assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
                const auto text = testing::internal::GetCapturedStdout();
                ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                EXPECT_EQ(text.find("derivative warning") != std::string::npos, enabled) << text;
                if (!enabled) continue;
                // Initial-condition-only runs use one second as the reference time.
                const std::string key = difference == "time" ? "normalized velocity = " : "normalized acceleration = ";
                const auto start = text.find(key);
                ASSERT_NE(start, std::string::npos) << text;
                EXPECT_NEAR(std::abs(std::stod(text.substr(start + key.size()))),
                            difference == "time" ? 1.0 : 2.0, 1.0e-12);
            }
        }
    }
}

TEST(PositionAssemblyReport, MeasuresFinalGeometryWithoutUpdatingRemovedEquation)
{
    auto system = System::With();
    system->mbdTimeValue(2.5);
    auto part = Part::With("body");
    system->addPart(part);
    auto i = EndFrameq::With(), j = EndFrameq::With();
    auto radius = std::make_shared<DistancexyConstraintIeJe>(i, j);
    radius->aConstant = -2.0;
    radius->aG = 0.0;
    radius->iG = 9;
    auto& absolute = *part->partFrame->aGabs;
    absolute.push_back(radius);
    const PositionAssemblyObservation observation(*system);
    auto removed = RedundantConstraint::With();
    removed->constraint = radius;
    absolute.front() = removed;
    j->rOeO->at(0) = 3.0;
    j->rOeO->at(1) = 4.0;
    j->rOeO->at(2) = 12.0;
    auto report = observation.measure();
    ASSERT_TRUE(report.complete);
    ASSERT_EQ(report.equations.size(), 2u);
    EXPECT_EQ(report.seconds, 2.5);
    EXPECT_EQ(report.violations, 1u);
    ASSERT_EQ(report.worst, 1u);
    const auto& row = report.equations[1];
    EXPECT_EQ(row.owner, "body");
    EXPECT_EQ(row.slot, 1u);
    EXPECT_EQ(row.role, PositionRole::Removed);
    EXPECT_EQ(row.errorSI, 3.0);
    EXPECT_EQ(removed->positionResidual().value, 3.0);
    EXPECT_EQ(radius->aG, 0.0);
    EXPECT_EQ(radius->iG, 9u);
    EXPECT_EQ(absolute.front(), removed);
    EXPECT_EQ(j->rOeO->at(2), 12.0);
}

TEST(PositionAssemblyReport, PreservesAngularWindingAndDetectsUndefinedProjection)
{
    auto i = EndFrameq::With(), j = EndFrameq::With();
    AngleZConstraintIeJe c(i, j);
    c.thezIeJe = AngleZIeJe::With();
    const double previous = 4.0 * std::numbers::pi + 0.1;
    c.thezIeJe->thez = previous;
    c.aConstant = 4.0 * std::numbers::pi;
    EXPECT_DOUBLE_EQ(c.positionResidual().value, 0.0);
    j->aAOe->atijput(0, 0, 0.0);
    EXPECT_FALSE(std::isfinite(c.positionResidual().value));
    EXPECT_EQ(c.thezIeJe->thez, previous);
}

TEST(PositionAssemblyReport, RequiresUniqueCompleteFiniteCoverage)
{
    auto system = System::With();
    system->mbdTimeValue(0.0);
    EXPECT_FALSE(system->systemSolver->lastPositionAssemblyReport());
    auto empty = PositionAssemblyObservation(*system).measure();
    EXPECT_TRUE(empty.withinTolerance());
    EXPECT_FALSE(empty.worst);
    auto part = Part::With("test");
    system->addPart(part);
    auto frame = part->partFrame;
    auto& absolute = *frame->aGabs;
    absolute.push_back(frame->aGeu);
    EXPECT_FALSE(PositionAssemblyObservation(*system).measure().complete);
    absolute.front().reset();
    EXPECT_FALSE(PositionAssemblyObservation(*system).measure().complete);
    absolute.clear();
    auto i = EndFrameq::With(), j = EndFrameq::With();
    auto c = std::make_shared<AtPointConstraintIeJe>(i, j, 0);
    c->aConstant = 0.0;
    absolute.push_back(c);
    const PositionAssemblyObservation observation(*system);
    j->rOeO->at(0) = -1.0e-10;
    EXPECT_TRUE(observation.measure().withinTolerance());
    j->rOeO->at(0) = std::nextafter(-1.0e-10, -1.0);
    EXPECT_EQ(observation.measure().violations, 1u);
    j->rOeO->at(0) = std::numeric_limits<double>::quiet_NaN();
    EXPECT_FALSE(observation.measure().withinTolerance());
    absolute.clear();
    EXPECT_FALSE(observation.measure().complete);
}

TEST(PositionAssemblyReport, IgnoresInactiveLimitsAndFlagsUnsupportedActiveEquations)
{
    struct Unsupported : Constraint {
        std::string constraintSpec() override { return "Unsupported"; }
    };
    auto system = System::With();
    system->mbdTimeValue(0.0);
    auto limit = std::make_shared<LimitIJ>();
    limit->initialize();
    limit->constraints->push_back(std::make_shared<Unsupported>());
    system->limits->push_back(limit);
    const auto inactive = PositionAssemblyObservation(*system).measure();
    EXPECT_TRUE(inactive.equations.empty());
    EXPECT_TRUE(inactive.withinTolerance());
    limit->active = true;
    const auto active = PositionAssemblyObservation(*system).measure();
    ASSERT_EQ(active.equations.size(), 1u);
    EXPECT_FALSE(active.complete);
    EXPECT_FALSE(active.withinTolerance());
    EXPECT_FALSE(active.worst);
}

std::shared_ptr<ASMTAssembly> run(const std::string& name, ScalingMode mode)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
    assembly->runScheduled(ScheduledAnalysis::Dynamic, mode);
    return assembly;
}

TEST(PositionAssemblyReport, CylSphClosesAllOriginalEquationsWithoutRetry)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        SCOPED_TRACE(static_cast<int>(mode));
        auto assembly = run("CylSphJt", mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        EXPECT_TRUE(assembly->positionAttempts().empty());
        EXPECT_EQ(assembly->times->size(), 12u);
        const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
        ASSERT_TRUE(report && report->withinTolerance() && report->worst);
        EXPECT_EQ(report->equations.size(), 9u);
        EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Active, &PositionEquation::role), 9);
    }
}

TEST(PositionAssemblyReport, ChecksOriginalSchmidtEquationsInBothModes)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto assembly = run("Schmidt_Coupling_Ass_1-2", mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        auto system = assembly->mbdSystem;
        ASSERT_TRUE(system);
        const auto& report = system->systemSolver->lastPositionAssemblyReport();
        ASSERT_TRUE(report && report->withinTolerance());
        EXPECT_EQ(system->preparationState(), System::PreparationState::Prepared);
        EXPECT_EQ(report->equations.size(), 95u);
        EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Removed, &PositionEquation::role), 12);
        EXPECT_NEAR(report->referenceLength, std::sqrt(1.5), 1.0e-14);
        if (mode == ScalingMode::Identity) {
            EXPECT_EQ(system->mbdUnits->length, 1.0);
            EXPECT_FALSE(system->selectedDimensions());
        }
        for (const auto& row : report->equations)
            if (row.residual.unit == PositionUnit::Metre)
                EXPECT_DOUBLE_EQ(row.errorSI, row.normalizedError * report->referenceLength);
    }
}

TEST(PositionAssemblyReport, SchmidtGroundRemainsFixedForAdjacentInitialPositions)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        for (double direction : {-1.0, 1.0}) {
            SCOPED_TRACE(testing::Message() << "mode=" << static_cast<int>(mode)
                                           << " direction=" << direction);
            auto assembly = ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/Schmidt_Coupling_Ass_1-2.asmt");
            auto& x = assembly->parts->back()->position3D->at(0);
            x = std::nextafter(x, x + direction);
            assembly->runScheduled(ScheduledAnalysis::Dynamic, mode);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
            ASSERT_TRUE(report && report->complete);
            EXPECT_EQ(report->equations.size(), 95u);
            EXPECT_EQ(report->violations, 0u);
            EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Removed,
                                         &PositionEquation::role), 12);

            // Both markers of the first fixed joint have identity orientation.
            // Check the exported body pose independently of the residual report.
            const auto& body = assembly->parts->front();
            ASSERT_EQ(body->name, "Schmidt_Coupling_Ass_1#Body");
            ASSERT_EQ(body->dataSeries->size(), 12u);
            for (size_t i = 1; i < body->dataSeries->size(); ++i) {
                SCOPED_TRACE(i);
                auto pose = std::dynamic_pointer_cast<PosVelAccData>(body->dataSeries->at(i));
                ASSERT_TRUE(pose && pose->aAFf);
                for (size_t j = 0; j < 3; ++j)
                    for (size_t k = 0; k < 3; ++k)
                        EXPECT_NEAR(pose->aAFf->atij(j, k), j == k ? 1.0 : 0.0, 1.0e-10);
            }
        }
    }
}

TEST(ASMTFrame, RejectsImproperAndDistortedFramesBeforeAssembly)
{
    const auto load = [] {
        return ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/CompoundPendulumX.asmt");
    };
    const auto rejected = [](const auto& assembly, const std::string& frame, const char* reason) {
        assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
        EXPECT_FALSE(assembly->simulationSucceeded());
        EXPECT_TRUE(assembly->times->empty());
        const auto message = assembly->simulationErrorMessage();
        EXPECT_NE(message.find(frame), std::string::npos) << message;
        EXPECT_NE(message.find(reason), std::string::npos) << message;
    };
    auto assembly = load();
    auto part = assembly->parts->front();
    part->principalMassMarker->setRotationMatrix(0,0,1, 0,1,0, 1,0,0);
    rejected(assembly, part->name + "/MassMarker_2", "right-handed");

    assembly = load();
    part = assembly->parts->front();
    part->setRotationMatrix(1,0,0, 0,-1,0, 0,0,1);
    rejected(assembly, part->name, "right-handed");

    assembly = load();
    auto ref = assembly->refPoints->front();
    ref->setRotationMatrix(1,0.001,0, 0,1,0, 0,0,1); // Unit determinant alone is insufficient.
    rejected(assembly, "RefPoint", "orthonormal");

    for (double scale : {0.0, 2.0, std::numeric_limits<double>::quiet_NaN()}) {
        assembly = load();
        const auto marker = assembly->refPoints->front()->markers->front();
        marker->setRotationMatrix(1,0,0, 0,1,0, 0,0,scale);
        rejected(assembly, marker->name, "orthonormal");
    }
}

TEST(ASMTFrame, LegacyRoundingIsPreserved)
{
    const auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/circular.asmt");
    const auto marker = assembly->parts->at(1)->refPoints->front()->markers->front();
    assembly->simulationParameters->tend = assembly->simulationParameters->tstart;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_DOUBLE_EQ(marker->rotationMatrix->atij(0, 0), 0.99999585379472);
}

TEST(ASMTFrame, IntegratedPartPoseCanStartAnotherRun)
{
    const auto assembly = run("pistonAllowZRotation", ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic, ASMTAssembly::StartState::Current);
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(ASMTFrame, CompoundPendulumPrincipalAxesPreserveBodyInertia)
{
    // In the original files the first and third principal directions are
    // body Z and X. Reversing one axis must leave R diag(J) R^T unchanged.
    constexpr double bodyMoments[] = {3.137702440204827e-05, 0.0007548947620545673, 0.0007802815301969031};
    for (const auto name : {"CompoundPendulumX", "converted/CompoundPendulum", "converted/CompoundPendulumX"}) {
        SCOPED_TRACE(name);
        const auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
        const auto mass = assembly->parts->front()->principalMassMarker;
        auto& axes = *mass->rotationMatrix;
        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                double inertia = 0.0;
                for (size_t k = 0; k < 3; ++k)
                    inertia += axes.atij(i, k) * mass->momentOfInertias->at(k) * axes.atij(j, k);
                EXPECT_NEAR(inertia, i == j ? bodyMoments[i] : 0.0, 1.0e-18);
            }
            const size_t j = (i + 1) % 3, k = (i + 2) % 3;
            EXPECT_NEAR(axes.atij(j, 0) * axes.atij(k, 1) - axes.atij(k, 0) * axes.atij(j, 1),
                        axes.atij(i, 2), 1.0e-15);
        }
    }
}

TEST(PositionAssemblyReport, ConvertedCompoundPendulumKeepsItsHingeFixed)
{
    const auto assembly = run("converted/CompoundPendulum", ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_TRUE(assembly->mbdSystem && assembly->mbdSystem->systemSolver);
    const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
    ASSERT_TRUE(report && report->withinTolerance());
    EXPECT_EQ(report->equations.size(), 6u);
    ASSERT_EQ(assembly->parts->size(), 1u);
    ASSERT_EQ(assembly->joints->size(), 1u);
    const auto& hinge = assembly->joints->front();
    ASSERT_TRUE(hinge->markerI && hinge->markerJ);
    const auto& history = assembly->parts->front()->dataSeries;
    ASSERT_EQ(assembly->times->size(), 2522u); // Input plus 0 to 0.756 s inclusive.
    ASSERT_EQ(history->size(), assembly->times->size());
    ASSERT_TRUE(hinge->cFIO && hinge->cTIO);
    ASSERT_EQ(hinge->cFIO->size(), history->size());
    ASSERT_EQ(hinge->cTIO->size(), history->size());
    for (size_t i = 1; i < history->size(); ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(assembly->times->at(i), 0.0003 * (i - 1), 1.0e-13);
        const auto pose = std::dynamic_pointer_cast<PosVelAccData>(history->at(i));
        ASSERT_TRUE(pose && pose->rFfF && pose->aAFf);
        // The hinge keeps the local Z axis fixed. The XY basis must rotate
        // without mirroring the pendulum about its hinge.
        auto& r = *pose->aAFf;
        EXPECT_NEAR(r.atij(2, 2), 1.0, 1.0e-5);
        EXPECT_NEAR(r.atij(0, 0)*r.atij(1, 1) - r.atij(1, 0)*r.atij(0, 1), 1.0, 1.0e-5);
        for (const auto& vector : {pose->vFfF, pose->omeFfF, pose->aFfF, pose->alpFfF,
                                   hinge->cFIO->at(i), hinge->cTIO->at(i)}) {
            ASSERT_TRUE(vector);
            ASSERT_EQ(vector->size(), 3u);
            for (double value : *vector) ASSERT_TRUE(std::isfinite(value));
        }
        // RefPoint and Marker each contribute half the hinge offset in this file.
        for (size_t j = 0; j < 3; ++j) {
            for (size_t k = 0; k < 3; ++k) ASSERT_TRUE(std::isfinite(pose->aAFf->atij(j, k)));
            const double pivot = pose->rFfF->at(j) + 0.03 * (pose->aAFf->atij(j, 0) + pose->aAFf->atij(j, 1));
            EXPECT_NEAR(pivot, j == 2 ? 0.235 : 0.0, 1.0e-6);
        }
        if (i == 1) {
            // Gravity torque about the fixed axis, using the parallel-axis theorem.
            constexpr double mass = 0.35941537558266995;
            constexpr double inertia = 0.0007802815301969031 + mass * (0.06 * 0.06 + 0.015 * 0.015);
            const double arm = 0.06 * pose->aAFf->atij(0, 0) - 0.015 * pose->aAFf->atij(0, 1);
            EXPECT_NEAR(pose->alpFfF->at(2), -mass * 9.807 * arm / inertia, 1.0e-10);
        }
    }
}

class RobotMotion : public testing::TestWithParam<const char*> {};

// Evaluate Motion6's arctangent-weighted line segments independently of
// SymbolicParser and the integration polynomial, including both derivatives.
struct SpecimenMotion {
    double y = 0, velocity = 0, acceleration = 0;
};

SpecimenMotion specimenMotion(double t)
{
    constexpr double times[] = {-1000, 4, 5, 14, 15, 1000};
    constexpr double levels[] = {-0.3, -0.3, 0.6, 0.6, -0.3, -0.3};
    SpecimenMotion result;
    for (size_t i = 0; i + 1 < std::size(times); ++i) {
        const double slope = (levels[i+1] - levels[i]) / (times[i+1] - times[i]);
        const double line = levels[i] + slope * (t - times[i]);
        const double a = 1000 * (t - times[i]), b = 1000 * (t - times[i+1]);
        const double u = 1 / (1 + a*a), v = 1 / (1 + b*b);
        const double weight = (std::atan(a) - std::atan(b)) / std::numbers::pi;
        const double rate = 1000 * (u - v) / std::numbers::pi;
        const double second = -2e6 * (a*u*u - b*v*v) / std::numbers::pi;
        result.y += line * weight;
        result.velocity += slope * weight + line * rate;
        result.acceleration += 2 * slope * rate + line * second;
    }
    return result;
}

TEST_P(RobotMotion, RunsQuotedMotionExpressionsThroughTwentySeconds)
{
    const auto assembly = run(GetParam(), ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(assembly->times->size(), 202u); // Input plus 201 scheduled outputs.
    ASSERT_EQ(assembly->parts->size(), 12u);
    ASSERT_EQ(assembly->motions->size(), 6u);

    // Check the actual quoted expression at the start of the ramp independently
    // of interpolation between integration steps.
    const auto motion = std::ranges::find_if(*assembly->motions, [](const auto& m) { return m->name == "Motion6"; });
    ASSERT_NE(motion, assembly->motions->end());
    const auto general = std::dynamic_pointer_cast<ASMTGeneralMotion>(*motion);
    ASSERT_TRUE(general);
    const auto& expression = general->rIJI->at(1);
    ASSERT_NE(expression.find('"'), std::string::npos);
    auto parser = SymbolicParser::With();
    parser->variables->emplace("time", Constant::With(4.0));
    parser->parseString(expression);
    EXPECT_NEAR(parser->stack->top()->getValue(), -0.29971333020911, 1.0e-13);

    const auto connectors = assembly->connectorList();
    ASSERT_EQ(connectors->size(), 17u);
    const auto specimen = assembly->partNamed("/Peg/specimen");
    ASSERT_TRUE(specimen && general->cFIO);
    constexpr double mass = 0.0027553207130286; // kg, zero gravity in both files
    const auto finiteTriple = [](const auto& v) {
        return v && v->size() == 3 && std::ranges::all_of(*v, [](double x) { return std::isfinite(x); });
    };
    for (size_t i = 1; i < assembly->times->size(); ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(assembly->times->at(i), 0.1 * (i - 1), 1.0e-13);
        for (const auto& part : *assembly->parts) {
            SCOPED_TRACE(part->name);
            const auto pose = std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->at(i));
            ASSERT_TRUE(pose && pose->aAFf && finiteTriple(pose->rFfF));
            ASSERT_TRUE(finiteTriple(pose->vFfF) && finiteTriple(pose->omeFfF));
            ASSERT_TRUE(finiteTriple(pose->aFfF) && finiteTriple(pose->alpFfF));
            for (size_t j = 0; j < 3; ++j) ASSERT_TRUE(finiteTriple(pose->aAFf->at(j)));
            if (part == specimen) {
                const auto expected = specimenMotion(assembly->times->at(i));
                EXPECT_NEAR(pose->rFfF->at(1), expected.y, 1.0e-10);
                EXPECT_NEAR(pose->vFfF->at(1), expected.velocity, 1.0e-10);
                EXPECT_NEAR(pose->aFfF->at(1), expected.acceleration, 1.0e-10);
                // Force on the assembly marker opposes the specimen force.
                ASSERT_TRUE(finiteTriple(general->cFIO->at(i)));
                EXPECT_NEAR(general->cFIO->at(i)->at(1), -mass * expected.acceleration, 1.0e-10);
                if (i == 1 || i == 201) EXPECT_NEAR(pose->rFfF->at(1), -0.3, 1.0e-6);
                if (i == 101) EXPECT_NEAR(pose->rFfF->at(1), 0.6, 1.0e-6);
            }
        }
        for (const auto& connector : *connectors) {
            SCOPED_TRACE(connector->name);
            ASSERT_TRUE(connector->cFIO && finiteTriple(connector->cFIO->at(i)));
            ASSERT_TRUE(connector->cTIO && finiteTriple(connector->cTIO->at(i)));
        }
    }
}

INSTANTIATE_TEST_SUITE_P(OriginalAndConverted, RobotMotion, testing::Values("robot", "converted/robot"));

TEST(PositionAssemblyReport, PlanarOffsetPreservesSignedPhysicalGapInBothModes)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        SCOPED_TRACE(mode == ScalingMode::Identity ? "identity" : "automatic");
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/planarbug.asmt");
        ASSERT_EQ(assembly->joints->size(), 1u);
        auto joint = std::dynamic_pointer_cast<ASMTPlanarJoint>(assembly->joints->front());
        ASSERT_TRUE(joint);
        constexpr double gap = -0.0508; // Two inches along negative ground Z.
        joint->offset = gap;
        assembly->runScheduled(ScheduledAnalysis::Dynamic, mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        EXPECT_EQ(joint->offset, gap);
        ASSERT_TRUE(assembly->mbdSystem && assembly->mbdSystem->mbdUnits);
        EXPECT_EQ(assembly->mbdSystem->mbdUnits->length == 1.0, mode == ScalingMode::Identity);

        // Both markers are at their frame origins and marker I is aligned with ground.
        ASSERT_EQ(assembly->parts->size(), 1u);
        const auto& history = assembly->parts->front()->dataSeries;
        ASSERT_EQ(history->size(), 12u); // Input plus 11 scheduled outputs.
        for (size_t i = 1; i < history->size(); ++i) {
            SCOPED_TRACE(i);
            const auto pose = std::dynamic_pointer_cast<PosVelAccData>(history->at(i));
            ASSERT_TRUE(pose && pose->rFfF);
            EXPECT_NEAR(pose->rFfF->at(2), gap, PositionAssemblyReport::tolerance);
        }
    }
}

class FixedToFixedPlanar : public testing::TestWithParam<ScalingMode> {};

TEST_P(FixedToFixedPlanar, ExcludesSatisfiedJointAndPreservesTirePosition)
{
    for (bool converted : {false, true}) {
        const auto* file = converted ? "converted/mateproblembobcat" : "mateproblembobcat";
        SCOPED_TRACE(file);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file + ".asmt");
        ASSERT_EQ(assembly->joints->size(), 4u);
        auto tire = std::dynamic_pointer_cast<ASMTPlanarJoint>(assembly->joints->at(1));
        auto fixed = std::dynamic_pointer_cast<ASMTPlanarJoint>(assembly->joints->at(2));
        ASSERT_TRUE(tire && fixed);
        if (converted) {
            // Run the converted file exactly as loaded, including both signed offsets.
            ASSERT_DOUBLE_EQ(tire->offset, -0.0508);
            ASSERT_DOUBLE_EQ(fixed->offset, 0.1905);
        } else {
            // The legacy file omits both offsets.
            tire->offset = -0.0508;
            fixed->offset = 0.1905;
        }
        assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, GetParam());
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        auto joint = std::dynamic_pointer_cast<PlanarJoint>(fixed->mbdObject);
        ASSERT_TRUE(joint && joint->constraints);
        EXPECT_TRUE(joint->constraints->empty());
        const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
        ASSERT_TRUE(report && report->withinTolerance());
        ASSERT_EQ(assembly->parts->size(), 2u);
        const auto& history = assembly->parts->front()->dataSeries;
        ASSERT_EQ(history->size(), 102u);
        ASSERT_EQ(assembly->times->size(), history->size());
        ASSERT_TRUE(fixed->cFIO && fixed->cTIO);
        ASSERT_EQ(fixed->cFIO->size(), history->size());
        ASSERT_EQ(fixed->cTIO->size(), history->size());
        const auto input = std::dynamic_pointer_cast<PosVelAccData>(history->front());
        ASSERT_TRUE(input && input->rFfF);
        for (size_t i = 1; i < history->size(); ++i) {
            SCOPED_TRACE(i);
            EXPECT_NEAR(assembly->times->at(i), 0.01 * (i - 1), 1.0e-13);
            const auto pose = std::dynamic_pointer_cast<PosVelAccData>(history->at(i));
            ASSERT_TRUE(pose && pose->rFfF);
            ASSERT_TRUE(fixed->cFIO->at(i) && fixed->cTIO->at(i));
            for (size_t k = 0; k < 3; ++k) {
                EXPECT_NEAR(pose->rFfF->at(k), input->rFfF->at(k), PositionAssemblyReport::tolerance);
                EXPECT_EQ(fixed->cFIO->at(i)->at(k), 0.0);
                EXPECT_EQ(fixed->cTIO->at(i)->at(k), 0.0);
            }
        }
    }
}

TEST_P(FixedToFixedPlanar, RejectsMissingOffsetAndEachMisalignedAxisBeforeSolving)
{
    enum class Fault { MissingOffset, TangentX, TangentY };
    for (auto fault : {Fault::MissingOffset, Fault::TangentX, Fault::TangentY}) {
        SCOPED_TRACE(static_cast<int>(fault));
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/mateproblembobcat.asmt");
        ASSERT_EQ(assembly->joints->size(), 4u);
        auto fixed = std::dynamic_pointer_cast<ASMTPlanarJoint>(assembly->joints->at(2));
        ASSERT_TRUE(fixed && fixed->markerJ);
        if (fault != Fault::MissingOffset) {
            fixed->offset = 0.1905;
            // I's normal points along -Y. Align one tangent of J with +Y.
            if (fault == Fault::TangentX)
                fixed->markerJ->setRotationMatrix(0, -1, 0, 1, 0, 0, 0, 0, 1);
            else
                fixed->markerJ->setRotationMatrix(1, 0, 0, 0, 1, 0, 0, 0, 1);
        }
        assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, GetParam());
        EXPECT_FALSE(assembly->simulationSucceeded());
        const auto message = assembly->simulationErrorMessage();
        EXPECT_NE(message.find("Inconsistent fixed-to-fixed planar joint"), std::string::npos) << message;
        EXPECT_NE(message.find("Mate:26"), std::string::npos);
        EXPECT_NE(message.find("required offset"), std::string::npos);
        EXPECT_NE(message.find("normal alignment"), std::string::npos);
        EXPECT_NE(message.find("omitted offset defaults to zero"), std::string::npos);
        ASSERT_EQ(assembly->positionAttempts().size(), 1u);
        const auto& attempt = assembly->positionAttempts().front();
        EXPECT_EQ(attempt.outcome, PositionAssemblyAttempt::Outcome::NotStarted);
        EXPECT_EQ(attempt.updates, 0u);
    }
}

TEST_P(FixedToFixedPlanar, UsesPhysicalReferenceLengthForDistanceTolerance)
{
    for (double fraction : {0.5, 2.0}) {
        SCOPED_TRACE(fraction);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/mateproblembobcat.asmt");
        auto fixed = std::dynamic_pointer_cast<ASMTPlanarJoint>(assembly->joints->at(2));
        ASSERT_TRUE(fixed);
        // The Bobcat geometric reference is about 0.312 m in either mode.
        fixed->offset = 0.1905 + fraction * 0.312 * PositionAssemblyReport::tolerance;
        assembly->runScheduled(ScheduledAnalysis::Dynamic, GetParam());
        if (fraction < 1.0)
            EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        else {
            EXPECT_FALSE(assembly->simulationSucceeded());
            EXPECT_NE(assembly->simulationErrorMessage().find("normalized distance error"), std::string::npos);
        }
    }
}

INSTANTIATE_TEST_SUITE_P(BothScalingModes, FixedToFixedPlanar,
    testing::Values(ScalingMode::Identity, ScalingMode::Automatic));

class FixedPlanarAssembly : public testing::TestWithParam<const char*> {};

TEST_P(FixedPlanarAssembly, SatisfiesAllConstraintsAndStaysFixed)
{
    const auto assembly = run(GetParam(), ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_TRUE(assembly->mbdSystem && assembly->mbdSystem->systemSolver);
    const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
    ASSERT_TRUE(report && report->withinTolerance());
    ASSERT_EQ(report->equations.size(), 16u);
    EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Active, &PositionEquation::role), 7);
    EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Removed, &PositionEquation::role), 9);

    // The fixed joint prescribes the input pose for the entire one-second run.
    ASSERT_EQ(assembly->parts->size(), 1u);
    const auto& history = assembly->parts->front()->dataSeries;
    ASSERT_EQ(assembly->times->size(), 102u); // Input plus 101 scheduled outputs.
    ASSERT_EQ(history->size(), assembly->times->size());
    const auto input = std::dynamic_pointer_cast<PosVelAccData>(history->front());
    ASSERT_TRUE(input && input->rFfF && input->aAFf);
    for (size_t i = 1; i < history->size(); ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(assembly->times->at(i), 0.01 * (i - 1), 1.0e-13);
        const auto pose = std::dynamic_pointer_cast<PosVelAccData>(history->at(i));
        ASSERT_TRUE(pose && pose->rFfF && pose->aAFf);
        for (size_t j = 0; j < 3; ++j) {
            EXPECT_NEAR(pose->rFfF->at(j), input->rFfF->at(j), PositionAssemblyReport::tolerance);
            for (size_t k = 0; k < 3; ++k)
                EXPECT_NEAR(pose->aAFf->atij(j, k), input->aAFf->atij(j, k), PositionAssemblyReport::tolerance);
        }
    }
}

INSTANTIATE_TEST_SUITE_P(OriginalAndConverted, FixedPlanarAssembly,
    testing::Values("fixplnplnpln", "fixplnplnplnNoOffset",
                    "converted/fixplnplnpln", "converted/fixplnplnplnNoOffset"));

TEST(PositionAssemblyReport, DistinguishesTemporaryReleaseFromNumericalRemoval)
{
    auto assembly = run("pistonAllowZRotation", ScalingMode::Identity);
    const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
    ASSERT_TRUE(report && report->withinTolerance());
    EXPECT_EQ(report->equations.size(), 23u);
    EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Released, &PositionEquation::role), 1);
    EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Removed, &PositionEquation::role), 2);
}
}
