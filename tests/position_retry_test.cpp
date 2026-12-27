#include "ASMTAssembly.h"
#include "ASMTAngleJoint.h"
#include "ASMTCVCVContact.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTPart.h"
#include "ASMTTime.h"
#include "EulerConstraint.h"
#include "ExternalSystem.h"
#include "Part.h"
#include "PartFrame.h"
#include "PositionIterationBudget.h"
#include "PosVelAccData.h"
#include "SimulationStoppingError.h"
#include "SystemSolver.h"
#include <gtest/gtest.h>
#include <array>
#include <cmath>

namespace {
using namespace MbD;
using Outcome = PositionAssemblyAttempt::Outcome;
using Start = ASMTAssembly::StartState;

enum class Fault { None, Missing, Excess, Nonfinite, SecondPhase, Velocity, LaterOutput, ChangedStart, Exhaust };

// Preserve the actual Euler equation and perturb only its observation or velocity callback.
class Probe final : public EulerConstraint {
public:
    Probe(const EulerConstraint& equation, Fault fault) : EulerConstraint(equation), fault(fault) {}
    PositionResidual positionResidual() const override
    {
        ++measurements;
        if (fault == Fault::Missing) return {};
        auto result = EulerConstraint::positionResidual();
        if (fault == Fault::Nonfinite) result.value = std::numeric_limits<double>::infinity();
        if (fault == Fault::Excess || (fault == Fault::SecondPhase && measurements == 2))
            result.value = 1.0;
        return result;
    }
    void preVelIC() override
    {
        if (fault == Fault::Velocity)
            throw SimulationStoppingError("MbD: No convergence after 101 iterations.");
        EulerConstraint::preVelIC();
    }
    Fault fault;
    mutable size_t measurements = 0;
};

class RetryAssembly final : public ASMTAssembly {
public:
    Fault fault = Fault::None;
    size_t inputs = 0, comparisons = 0, solved = 0;
    std::weak_ptr<System> first;
    std::shared_ptr<StateData> inputRow;
    std::shared_ptr<Probe> probe;

    static std::shared_ptr<RetryAssembly> read(const std::string& name)
    {
        auto a = std::make_shared<RetryAssembly>();
        a->initialize();
        auto lines = linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
        a->readStringNoSpacesOffTopEqualOrThrow(lines, "Assembly");
        a->parseASMT(lines);
        return a;
    }

    void compareResults2(AnalysisType type) override
    {
        if (type == INPUT) ++comparisons;
        ASMTAssembly::compareResults2(type);
    }

    void outputResults(AnalysisType type) override
    {
        EXPECT_EQ(simulationState(), SimulationState::Running);
        ASMTAssembly::outputResults(type);
        if (type == INPUT) {
            ++inputs;
            first = mbdSystem;
            inputRow = parts->front()->dataSeries->front();
            if (fault == Fault::Exhaust) regression::restrictPositionIterations(*mbdSystem);
            else if (fault != Fault::None && fault != Fault::LaterOutput) {
                auto& equation = mbdSystem->parts->front()->partFrame->aGeu;
                // Force a rejection before testing the start-time consistency check.
                if (fault == Fault::ChangedStart) simulationParameters->tstart += 0.125;
                probe = std::make_shared<Probe>(*std::dynamic_pointer_cast<EulerConstraint>(equation),
                    fault == Fault::ChangedStart ? Fault::Excess : fault);
                equation = probe;
            }
        }
        if (type == INITIALCONDITION || (type == STATIC && times->size() == 2)) ++solved;
        if (fault == Fault::LaterOutput && times->size() == 3)
            throw SimulationStoppingError("Stopped after first step");
    }
};

TEST(ScheduledInput, EmptyAssemblyStopsBeforeOutputOrPositionRetry)
{
    for (const auto* file : {"Assembly1.asmt", "converted/Assembly1.asmt"}) {
        SCOPED_TRACE(file);
        auto a = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file);
        ASSERT_TRUE(a->parts->empty());
        const auto check = [&] {
            EXPECT_TRUE(a->simulationFailed());
            EXPECT_EQ(a->simulationErrorMessage(), "Scheduled simulation requires at least one part.");
            EXPECT_TRUE(a->times->empty());
            EXPECT_EQ(a->mbdSystem, nullptr);
            ASSERT_EQ(a->positionAttempts().size(), 1u);
            EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::NotStarted);
        };
        a->runDYNAMIC();
        check();
        for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
            for (auto analysis : {ScheduledAnalysis::Kinematic, ScheduledAnalysis::Dynamic,
                                  ScheduledAnalysis::QuasiStatic}) {
                a->runScheduledWithPositionRetry(analysis, mode);
                check();
            }
            a->runScheduled(ScheduledAnalysis::Dynamic, mode);
            EXPECT_TRUE(a->simulationFailed());
            EXPECT_TRUE(a->positionAttempts().empty());
            EXPECT_TRUE(a->times->empty());
            EXPECT_EQ(a->mbdSystem, nullptr);
        }
    }
}

TEST(ScheduledInput, SinglePartStillCompletesInBothScalingModes)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto a = ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
        ASSERT_EQ(a->parts->size(), 1u);
        a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        ASSERT_EQ(a->times->size(), 102u);
        EXPECT_NEAR(a->times->back(), 2.0, 1.0e-13);
    }
}

TEST(PositionRetry, ScheduledDefaultsVerifyAutomaticAssemblyIncludingInitialConditionsOnly)
{
    const auto check = [](const auto& a) {
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        ASSERT_TRUE(a->mbdSystem && a->mbdSystem->selectedDimensions());
        ASSERT_EQ(a->positionAttempts().size(), 1u);
        const auto& attempt = a->positionAttempts().front();
        EXPECT_FALSE(attempt.safeguarded);
        EXPECT_EQ(attempt.outcome, Outcome::Accepted);
        ASSERT_TRUE(attempt.report && attempt.report->withinTolerance());
    };
    auto slider = RetryAssembly::read("springdamper");
    slider->runDYNAMIC();
    ASSERT_NO_FATAL_FAILURE(check(slider));
    EXPECT_EQ(slider->times->size(), 102u);

    auto crank = RetryAssembly::read("pistonKineXY");
    crank->runKINEMATIC();
    ASSERT_NO_FATAL_FAILURE(check(crank));
    EXPECT_EQ(crank->times->size(), 27u);
    crank->solve();
    ASSERT_NO_FATAL_FAILURE(check(crank));
    EXPECT_EQ(crank->times->size(), 2u);
}

TEST(PositionRetry, ExplicitScheduleReportsExcessResidualWithoutRejectingOrRetrying)
{
    auto a = RetryAssembly::read("CylSphJt");
    a->fault = Fault::Excess;
    a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
    EXPECT_TRUE(a->positionAttempts().empty());
    const auto& report = a->mbdSystem->systemSolver->lastPositionAssemblyReport();
    ASSERT_TRUE(report && report->complete);
    EXPECT_EQ(report->violations, 1u);
    EXPECT_FALSE(report->withinTolerance());
    EXPECT_EQ(a->times->size(), 12u);
}

TEST(PositionRetry, DynamicDefaultReconstructsRejectedInputWithoutReplayingOutput)
{
    auto a = RetryAssembly::read("CylSphJt");
    a->fault = Fault::Excess;
    a->runDYNAMIC();
    ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
    ASSERT_TRUE(a->mbdSystem && a->mbdSystem->selectedDimensions());
    ASSERT_EQ(a->positionAttempts().size(), 2u);
    EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::ExcessResidual);
    EXPECT_TRUE(a->first.expired());
    const auto& retry = a->positionAttempts().back();
    EXPECT_TRUE(retry.safeguarded);
    EXPECT_EQ(retry.outcome, Outcome::Accepted);
    ASSERT_TRUE(retry.report && retry.report->withinTolerance());
    EXPECT_EQ(a->inputs, 1u);
    EXPECT_EQ(a->comparisons, 1u);
    EXPECT_EQ(a->solved, 1u);
    EXPECT_EQ(a->times->size(), 12u);
}

TEST(PositionRetry, RebuildsOnceAfterPositionIterationLimit)
{
    auto a = RetryAssembly::read("CylSphJt");
    a->fault = Fault::Exhaust;
    a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
    const auto& attempts = a->positionAttempts();
    ASSERT_EQ(attempts.size(), 2u);
    EXPECT_EQ(attempts.front().outcome, Outcome::IterationLimit);
    EXPECT_EQ(attempts.front().updates, 2u);
    EXPECT_FALSE(attempts.front().report);
    EXPECT_TRUE(a->first.expired());
    EXPECT_EQ(attempts.back().outcome, Outcome::Accepted);
    ASSERT_TRUE(attempts.back().report && attempts.back().report->withinTolerance());
    EXPECT_EQ(a->inputs, 1u);
    EXPECT_EQ(a->comparisons, 1u);
    EXPECT_EQ(a->solved, 1u);
    EXPECT_EQ(a->times->size(), 12u);
}

TEST(PositionRetry, CylSphClosesOnFirstAttemptAndSatisfiesIndependentGeometryAtEveryOutput)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        SCOPED_TRACE(static_cast<int>(mode));
        auto a = RetryAssembly::read("CylSphJt");
        const auto savedTimes = *a->itimes;
        const auto saved = *a->parts->front()->dataSeriesIn;
        a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        const auto& attempts = a->positionAttempts();
        ASSERT_EQ(attempts.size(), 1u);
        const auto& attempt = attempts.front();
        EXPECT_EQ(attempt.outcome, Outcome::Accepted);
        EXPECT_GT(attempt.limitedUpdates, 0u);
        EXPECT_LT(attempt.limitedUpdates, attempt.updates);
        EXPECT_EQ(attempt.removed, 0u);
        ASSERT_TRUE(attempt.report && attempt.report->withinTolerance());
        EXPECT_EQ(attempt.report->equations.size(), 9u);
        EXPECT_EQ(a->first.lock(), a->mbdSystem);
        EXPECT_EQ(a->inputs, 1u);
        EXPECT_EQ(a->comparisons, 1u);
        EXPECT_EQ(a->solved, 1u);
        EXPECT_TRUE(a->hasInitiallyAssembledState());
        EXPECT_EQ(*a->itimes, savedTimes);
        EXPECT_EQ(*a->parts->front()->dataSeriesIn, saved);
        EXPECT_EQ(a->parts->front()->dataSeries->front(), a->inputRow);
        ASSERT_EQ(a->times->size(), 12u);
        const auto& rows = *a->parts->at(1)->dataSeries;
        ASSERT_EQ(rows.size(), a->times->size());
        // SI coordinates of the cylinder axis and the second body's local marker.
        const std::array<double, 2> axis = {-50.97707939147949 + 24.73092618997876,
                                           -6.651639938354492 + 13.40888489553289};
        const std::array<double, 3> marker = {-22.68139865429635, -16.64244751954205, 5.0};
        for (size_t i = 1; i < rows.size(); ++i) {
            EXPECT_NEAR(a->times->at(i), 0.1 * (i - 1), 1.0e-13);
            auto body = std::dynamic_pointer_cast<PosVelAccData>(rows[i]);
            ASSERT_TRUE(body);
            std::array<double, 2> offset{};
            for (size_t k = 0; k < 2; ++k) {
                offset[k] = body->rFfF->at(k) - axis[k];
                for (size_t h = 0; h < 3; ++h) offset[k] += body->aAFf->atij(k,h) * marker[h];
            }
            EXPECT_NEAR(std::hypot(offset[0], offset[1]), 2.0, 1.0e-11);
        }
        a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity, Start::PreviousInput);
        EXPECT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        EXPECT_TRUE(a->positionAttempts().empty());
    }
}

TEST(PositionRetry, SingularAngleStopsBeforePositionAssembly)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        for (double sign : {1.0, -1.0}) {
            auto a = RetryAssembly::read("__cubes");
            ASSERT_EQ(a->parts->back()->name, "__cubes#Box002");
            a->parts->back()->setRotationMatrix(sign, 0.0, 0.0,
                                               0.0, 1.0, 0.0,
                                               0.0, 0.0, sign);
            a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
            ASSERT_TRUE(a->simulationFailed());
            const auto message = a->simulationErrorMessage();
            EXPECT_NE(message.find("__cubes#Angle"), std::string::npos);
            EXPECT_NE(message.find("singular initial orientation"), std::string::npos);
            EXPECT_NE(message.find(sign > 0.0 ? "are parallel" : "are antiparallel"), std::string::npos);
            EXPECT_NE(message.find("Tilt"), std::string::npos);
            ASSERT_EQ(a->positionAttempts().size(), 1u);
            EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::NotStarted);
            EXPECT_EQ(a->inputs, 0u);
            EXPECT_EQ(a->solved, 0u);
            EXPECT_FALSE(a->hasInitiallyAssembledState());
        }
    }
}

TEST(PositionRetry, AngleJointDistinguishesSmallTiltsFromRoundoff)
{
    for (double tilt : {1.0e-15, 1.0e-10, 0.0017453292519943296}) {
        auto a = RetryAssembly::read("__cubes");
        const auto c = std::cos(tilt), s = std::sin(tilt);
        a->parts->back()->setRotationMatrix(c, 0.0, s,
                                           0.0, 1.0, 0.0,
                                           -s, 0.0, c);
        a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
        if (tilt == 1.0e-15) {
            EXPECT_TRUE(a->simulationFailed());
            EXPECT_NE(a->simulationErrorMessage().find("singular initial orientation"), std::string::npos);
            EXPECT_EQ(a->inputs, 0u);
        } else {
            // Even when cosine rounds to 1.0, a resolvable tilt must reach assembly.
            EXPECT_EQ(a->inputs, 1u);
            if (tilt > 1.0e-10)
                EXPECT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        }
    }
}

TEST(PositionRetry, RejectsBothInvalidCandidatesAndRetiresTheGraph)
{
    auto a = RetryAssembly::read("__cubes");
    // Two incompatible angles on the same axes leave a violated redundant row.
    auto angle = std::dynamic_pointer_cast<ASMTAngleJoint>(a->joints->back());
    ASSERT_TRUE(angle);
    auto conflict = ASMTAngleJoint::With();
    conflict->setName("ConflictingAngle");
    conflict->setMarkerI(angle->markerI);
    conflict->setMarkerJ(angle->markerJ);
    conflict->theIzJz = 2.0 * angle->theIzJz;
    a->addJoint(conflict);
    a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(a->simulationFailed());
    ASSERT_EQ(a->positionAttempts().size(), 2u);
    for (const auto& attempt : a->positionAttempts()) {
        EXPECT_EQ(attempt.outcome, Outcome::ExcessResidual);
        ASSERT_TRUE(attempt.report && attempt.report->complete);
        EXPECT_GT(attempt.report->violations, 0u);
    }
    EXPECT_FALSE(a->positionAttempts().back().retryable());
    const auto& report = *a->positionAttempts().back().report;
    ASSERT_TRUE(report.worst);
    const auto& worst = report.equations.at(*report.worst);
    const auto message = a->simulationErrorMessage();
    EXPECT_NE(message.find("safeguarded"), std::string::npos);
    EXPECT_NE(message.find(worst.owner), std::string::npos);
    EXPECT_NE(message.find(worst.residual.kind), std::string::npos);
    EXPECT_NE(message.find("equation " + std::to_string(worst.slot + 1)), std::string::npos);
    EXPECT_NE(message.find("normalized error"), std::string::npos);
    EXPECT_NE(message.find("tolerance"), std::string::npos);
    EXPECT_EQ(a->inputs, 1u);
    EXPECT_EQ(a->comparisons, 1u);
    EXPECT_EQ(a->solved, 0u);
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_FALSE(a->mbdSystem);
    EXPECT_TRUE(a->first.expired());
    EXPECT_TRUE(a->hasInputState());
    EXPECT_FALSE(a->hasInitiallyAssembledState());
}

TEST(PositionRetry, ExcludesIncompleteNonfiniteAndVelocityFailures)
{
    for (auto fault : {Fault::Missing, Fault::Nonfinite, Fault::Velocity}) {
        auto a = RetryAssembly::read("simplePendu");
        a->fault = fault;
        a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
        ASSERT_TRUE(a->simulationFailed());
        ASSERT_EQ(a->positionAttempts().size(), 1u);
        EXPECT_EQ(a->positionAttempts().front().outcome,
                  fault == Fault::Velocity ? Outcome::Accepted : Outcome::Incomplete);
        EXPECT_EQ(a->inputs, 1u);
        EXPECT_EQ(a->solved, 0u);
        EXPECT_FALSE(a->hasInitiallyAssembledState());
    }
}

TEST(PositionRetry, FailedReconstructionCannotFallBackOrPublish)
{
    auto a = RetryAssembly::read("CylSphJt");
    a->fault = Fault::ChangedStart;
    a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(a->simulationFailed());
    ASSERT_EQ(a->positionAttempts().size(), 1u);
    EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::ExcessResidual);
    EXPECT_NE(a->simulationErrorMessage().find("start time"), std::string::npos);
    EXPECT_FALSE(a->mbdSystem);
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_FALSE(a->hasInitiallyAssembledState());
}

TEST(PositionRetry, FirstImpactConsumesEligibilityBeforeAnySolvedOutput)
{
    auto a = RetryAssembly::read("camfollower_contact");
    auto joint = std::dynamic_pointer_cast<ASMTCVCVContact>(a->constraintSets->back());
    ASSERT_TRUE(joint);
    auto contact = ASMTIntermittentCurveCurveContact::With();
    contact->owner = a.get();
    contact->name = "IntermittentContact";
    contact->setMarkerI(joint->markerI);
    contact->setMarkerJ(joint->markerJ);
    contact->initiallyInContact(false);
    contact->coefficientOfRestitution(0.0);
    a->constraintSets->back() = contact;
    auto follower = a->partNamed("/CamFollower/Follower");
    follower->setPosition3D(0.0, 0.5, 0.0);
    follower->setVelocity3D(0.0, -3.0, 0.0);
    a->simulationParameters->tend = 0.02;
    a->simulationParameters->hout = 0.01;
    a->fault = Fault::SecondPhase;
    a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(a->simulationFailed()) << a->simulationErrorMessage();
    ASSERT_TRUE(a->probe);
    EXPECT_EQ(a->probe->measurements, 2u);
    ASSERT_EQ(a->positionAttempts().size(), 1u);
    EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::Accepted);
    EXPECT_EQ(a->inputs, 1u);
    EXPECT_EQ(a->solved, 0u);
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_NE(a->simulationErrorMessage().find("topology change"), std::string::npos);
}

TEST(PositionRetry, PreservesFirstAcceptedSolutionAndLaterHistory)
{
    auto a = RetryAssembly::read("pistonKineXY");
    a->fault = Fault::LaterOutput;
    a->runScheduledWithPositionRetry(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
    ASSERT_TRUE(a->simulationFailed());
    EXPECT_EQ(a->simulationErrorMessage(), "Stopped after first step");
    ASSERT_EQ(a->positionAttempts().size(), 1u);
    EXPECT_EQ(a->positionAttempts().front().outcome, Outcome::Accepted);
    EXPECT_EQ(a->first.lock(), a->mbdSystem);
    EXPECT_EQ(a->times->size(), 3u);
    EXPECT_TRUE(a->hasInitiallyAssembledState());
}

TEST(PositionRetry, ReplaysResolvedStartOnlyOnceForStaticEquilibrium)
{
    auto a = RetryAssembly::read("springsStatic");
    a->simulationParameters->tend = a->simulationParameters->tstart;
    a->runScheduled(ScheduledAnalysis::QuasiStatic, ScalingMode::Identity);
    ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
    a->fault = Fault::Excess;
    a->runScheduledWithPositionRetry(ScheduledAnalysis::QuasiStatic, ScalingMode::Automatic,
                                     Start::InitiallyAssembled);
    ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
    ASSERT_EQ(a->positionAttempts().size(), 2u);
    EXPECT_EQ(a->positionAttempts().back().outcome, Outcome::Accepted);
    EXPECT_EQ(a->inputs, 2u);
    EXPECT_EQ(a->comparisons, 2u);
    EXPECT_EQ(a->solved, 2u);
    EXPECT_TRUE(a->hasInitiallyAssembledState());
    EXPECT_EQ(a->times->size(), 2u);
}
}
