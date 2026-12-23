#include "ASMTAssembly.h"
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

TEST(PositionAssemblyReport, ObservesCylSphViolationWithoutRetryOrRejection)
{
    auto assembly = run("CylSphJt", ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_EQ(assembly->times->size(), 12u);
    const auto& report = assembly->mbdSystem->systemSolver->lastPositionAssemblyReport();
    ASSERT_TRUE(report && report->complete && report->worst);
    EXPECT_FALSE(report->withinTolerance());
    EXPECT_EQ(report->equations.size(), 9u);
    EXPECT_EQ(std::ranges::count(report->equations, PositionRole::Removed, &PositionEquation::role), 4);
    const auto& worst = report->equations.at(*report->worst);
    EXPECT_EQ(worst.role, PositionRole::Removed);
    EXPECT_EQ(worst.residual.kind, "DirectionCosine");
    EXPECT_NEAR(std::abs(worst.normalizedError), 0.795744800138124, 1.0e-10);
    auto original = run("CylSphJt", ScalingMode::Identity);
    ASSERT_TRUE(original->simulationFailed());
    ASSERT_TRUE(original->mbdSystem);
    EXPECT_FALSE(original->mbdSystem->systemSolver->lastPositionAssemblyReport());
}

TEST(PositionAssemblyReport, ChecksOriginalSchmidtEquationsInBothModes)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto assembly = run("Schmidt_Coupling_Ass_1-2", mode);
        auto system = assembly->mbdSystem;
        ASSERT_TRUE(system);
        const auto& report = system->systemSolver->lastPositionAssemblyReport();
        ASSERT_TRUE(report && report->withinTolerance());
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
