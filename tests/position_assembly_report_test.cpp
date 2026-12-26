#include "ASMTAssembly.h"
#include "ASMTJoint.h"
#include "ASMTPart.h"
#include "PosVelAccData.h"
#include "AngleZConstraintIeJe.h"
#include "AngleZIeJe.h"
#include "AtPointConstraintIeJe.h"
#include "DistancexyConstraintIeJe.h"
#include "Part.h"
#include "PartFrame.h"
#include "PositionAssemblyObservation.h"
#include "RedundantConstraint.h"
#include "SystemSolver.h"
#include "Units.h"

#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <numbers>

namespace {
using namespace MbD;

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
