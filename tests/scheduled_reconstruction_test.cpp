#include "ASMTAssembly.h"
#include "ASMTCVCVContact.h"
#include "ASMTCurveMarker.h"
#include "ASMTForceTorque.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTJoint.h"
#include "ASMTMotion.h"
#include "ASMTPart.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTTime.h"
#include "EulerAngles.h"
#include "ExternalSystem.h"
#include "ForceTorqueIJ.h"
#include "ForceTorqueFunction.h"
#include "Part.h"
#include "PartFrame.h"
#include "PhysicalTime.h"
#include "PositionIterationBudget.h"
#include "PosVelAccData.h"
#include "PrescribedMotion.h"
#include "SimulationStoppingError.h"
#include "SystemSolver.h"
#include "Units.h"

#include <gtest/gtest.h>
#include <functional>
#include <numbers>

namespace {
using namespace MbD;
using Start = ASMTAssembly::StartState;

// Unwind the entire scheduled call before requesting a reconstruction.
// No test asks the production scheduler to choose a retry.
class InputAssembly final : public ASMTAssembly {
public:
    using ASMTAssembly::reconstructScheduledInput;
    bool stop = true;
    bool restrictIterations = false;
    std::function<void(size_t)> onSample;
    size_t publications = 0, comparisons = 0;

    void compareResults2(AnalysisType type) override
    {
        if (type == INPUT) ++comparisons;
        ASMTAssembly::compareResults2(type);
    }

    void outputResults(AnalysisType type) override
    {
        ASMTAssembly::outputResults(type);
        if (type == INPUT) {
            ++publications;
            if (stop) throw SimulationStoppingError("Stopped at INPUT");
            if (restrictIterations) regression::restrictPositionIterations(*mbdSystem);
        } else if (onSample) {
            onSample(times->size() - 1);
        }
    }

    static std::shared_ptr<InputAssembly> read(const std::string& name)
    {
        auto a = std::make_shared<InputAssembly>();
        a->initialize();
        auto lines = linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
        a->readStringNoSpacesOffTopEqualOrThrow(lines, "Assembly");
        a->parseASMT(lines);
        return a;
    }
};

TEST(FrameReuse, LaterUpdatesPreservePublishedPartSnapshots)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto a = InputAssembly::read("pistonKineXY");
        a->stop = false;
        // Copy values at publication without retaining any solver storage.
        auto sample = [&](size_t i) {
            std::vector<double> values{a->times->at(i)};
            for (const auto& part : *a->parts) {
                auto data = std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->at(i));
                if (!data) throw std::runtime_error("Missing part snapshot");
                for (const auto& column : {data->rFfF, data->vFfF, data->omeFfF, data->aFfF, data->alpFfF})
                    values.insert(values.end(), column->begin(), column->end());
                for (const auto& row : *data->aAFf)
                    values.insert(values.end(), row->begin(), row->end());
            }
            return values;
        };
        std::vector<std::vector<double>> published;
        a->onSample = [&](size_t i) { published.push_back(sample(i)); };
        a->runScheduledWithPositionRetry(ScheduledAnalysis::Kinematic, mode);
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        ASSERT_GT(published.size(), 2u);
        ASSERT_EQ(published.size() + 1, a->times->size());
        for (size_t i = 0; i < published.size(); ++i)
            EXPECT_EQ(published[i], sample(i + 1)) << "output " << i;
    }
}

TEST(ScheduledReconstruction, FreePendulumKeepsItsPivotAndOrthonormalFrame)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        for (bool high : {false, true}) {
            SCOPED_TRACE(testing::Message() << "automatic=" << (mode == ScalingMode::Automatic)
                                           << " high=" << high);
            auto a = InputAssembly::read("pointPendulumRevJt_XZ");
            a->stop = false;
            a->simulationParameters->highAccuracy = high;
            a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
            ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
            ASSERT_EQ(a->times->size(), 102u);
            double peakSpin = 0;
            // The part origin is the fixed pivot. Its centre of mass is
            // 0.2 m away, so normalizing the rotation alone breaks closure.
            for (size_t i = 1; i < a->times->size(); ++i) {
                SCOPED_TRACE(i);
                const auto sample = std::dynamic_pointer_cast<PosVelAccData>(
                    a->parts->front()->dataSeries->at(i));
                ASSERT_TRUE(sample);
                peakSpin = std::max(peakSpin, std::abs(sample->omeFfF->at(1)));
                for (size_t j = 0; j < 3; ++j) {
                    EXPECT_NEAR(sample->rFfF->at(j), 0, 1e-12);
                    EXPECT_NEAR(sample->vFfF->at(j), 0, 1e-11);
                    EXPECT_NEAR(sample->aFfF->at(j), 0, 1e-10);
                    for (size_t k = 0; k <= j; ++k) {
                        double product = 0;
                        for (size_t l = 0; l < 3; ++l)
                            product += sample->aAFf->at(j)->at(l) * sample->aAFf->at(k)->at(l);
                        EXPECT_NEAR(product, j == k ? 1.0 : 0.0, 1e-13);
                    }
                }
            }
            // From conservation of energy at the bottom of the swing.
            EXPECT_NEAR(peakSpin, std::sqrt(2 * 9.81 / 0.2), 0.1);
        }
    }
}

TEST(ScheduledReconstruction, RebuildsFromResolvedSIStartAndRebindsMotion)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto a = InputAssembly::read("pistonKineXY");
        a->simulationParameters->tstart = 0.25;
        a->simulationParameters->tend = 0.0;
        a->runScheduled(ScheduledAnalysis::Kinematic, mode);
        ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
        auto old = a->mbdSystem;
        auto clock = a->asmtTime;
        auto part = a->parts->front();
        const auto massMarker = part->principalMassMarker->mbdObject;
        const auto marker = a->joints->front()->markerI->mbdObject;
        const auto original = part->dataSeries->front();
        const auto saved = *part->dataSeriesIn;
        const auto history = *a->itimes;
        const auto law = old->motions->front()->eulerAngleIJJBlks->at(2);
        old->mbdTimeValue(0.75 / old->mbdUnits->time);
        old->parts->front()->getqX()->at(0) += 11.0;
        part->position3D->at(0) += 8.0;
        clock->setValue(-1.0);
        a->reconstructScheduledInput(old);
        const auto fresh = a->mbdSystem;
        ASSERT_TRUE(fresh && fresh != old);
        EXPECT_NE(old->systemSolver, fresh->systemSolver);
        EXPECT_NE(old->time, fresh->time);
        EXPECT_NE(old->physicalTime(), fresh->physicalTime());
        EXPECT_EQ(a->asmtTime, clock);
        EXPECT_EQ(clock->getValue(), 0.25);
        EXPECT_EQ(fresh->physicalTime()->getValue(), 0.25);
        EXPECT_LT(fresh->systemSolver->tend, fresh->systemSolver->tstart);
        EXPECT_EQ(fresh->selectedDimensions().has_value(), mode == ScalingMode::Automatic);
        EXPECT_EQ(fresh->mbdUnits->time, old->mbdUnits->time);
        EXPECT_EQ(fresh->mbdUnits->length, old->mbdUnits->length);
        EXPECT_EQ(fresh->mbdUnits->mass, old->mbdUnits->mass);
        EXPECT_EQ(fresh->mbdUnits->angle, old->mbdUnits->angle);
        EXPECT_EQ(fresh->externalSystem->asmtAssembly, a.get());
        EXPECT_EQ(fresh->externalSystem->inputAssembly.lock(), a);
        EXPECT_FALSE(old->externalSystem->asmtAssembly);
        EXPECT_TRUE(old->externalSystem->inputAssembly.expired());
        EXPECT_THROW(old->externalSystem->outputFor(INPUT), SimulationStoppingError);
        EXPECT_NE(marker, a->joints->front()->markerI->mbdObject);
        EXPECT_NE(massMarker, part->principalMassMarker->mbdObject);
        EXPECT_EQ(part->mbdObject, fresh->parts->front());
        const auto& newLaw = fresh->motions->front()->eulerAngleIJJBlks->at(2);
        EXPECT_NE(law, newLaw);
        EXPECT_NEAR(law->getValue(), 1.5 * std::numbers::pi, 1.0e-13);
        EXPECT_NEAR(newLaw->getValue(), 0.5 * std::numbers::pi, 1.0e-13);
        old->mbdTimeValue(0.0);
        EXPECT_NEAR(newLaw->getValue(), 0.5 * std::numbers::pi, 1.0e-13);
        EXPECT_EQ(a->publications, 1u);
        EXPECT_EQ(a->comparisons, 1u);
        EXPECT_EQ(*a->times, std::vector<double>{0.25});
        EXPECT_EQ(*a->itimes, history);
        EXPECT_EQ(*part->dataSeriesIn, saved);
        ASSERT_EQ(part->dataSeries->size(), 1u);
        EXPECT_EQ(part->dataSeries->front(), original);
        EXPECT_EQ(part->xs->size(), 1u);
        EXPECT_EQ(a->motions->front()->dataSeries->size(), 1u);
        EXPECT_FALSE(a->hasInitiallyAssembledState());
        EXPECT_FALSE(fresh->systemSolver->lastPositionAssemblyReport());
        EXPECT_THROW(a->reconstructScheduledInput(old), SimulationStoppingError);
        EXPECT_EQ(a->mbdSystem, fresh);
        std::weak_ptr<System> retired = old;
        old.reset();
        EXPECT_TRUE(retired.expired());
    }
}

TEST(ScheduledReconstruction, PreservesSelectedStartAndRecreatesLoadFunctions)
{
    for (auto start : {Start::PreviousInput, Start::InitiallyAssembled}) {
        auto a = InputAssembly::read("springdamper");
        a->simulationParameters->tend = a->simulationParameters->tstart;
        a->stop = false;
        a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        EXPECT_THROW(a->reconstructScheduledInput(a->mbdSystem), SimulationStoppingError);
        a->stop = true;
        a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic, start);
        ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
        auto old = a->mbdSystem;
        auto load = a->forcesTorques->front();
        auto row = load->dataSeries->front();
        const auto prior = old->forcesTorques->front()->forceFunctions->front();
        const auto expected = prior->forTor();
        a->parts->front()->velocity3D->at(0) = 9.0;
        a->reconstructScheduledInput(old);
        const auto fresh = a->mbdSystem;
        ASSERT_EQ(load->mbdObject, fresh->forcesTorques->front());
        const auto rebuilt = fresh->forcesTorques->front()->forceFunctions->front();
        EXPECT_NE(prior, rebuilt);
        EXPECT_NE(prior->forTorFunc, rebuilt->forTorFunc);
        EXPECT_EQ(expected, rebuilt->forTor());
        EXPECT_EQ(load->dataSeries->size(), 1u);
        EXPECT_EQ(load->dataSeries->front(), row);
        EXPECT_EQ(a->comparisons, 2u);
        EXPECT_EQ(a->publications, 2u);
        ASSERT_NO_THROW(fresh->systemSolver->runAllIC());
        ASSERT_NO_THROW(fresh->externalSystem->outputFor(INITIALCONDITION));
        EXPECT_EQ(a->times->size(), 2u);
        EXPECT_EQ(load->dataSeries->size(), 2u);
        EXPECT_EQ(a->comparisons, 2u);
    }
}

TEST(ScheduledReconstruction, RestoresContactEngagementAndCurveParameter)
{
    auto a = InputAssembly::read("camfollower_contact");
    const auto joint = std::dynamic_pointer_cast<ASMTCVCVContact>(a->constraintSets->back());
    ASSERT_TRUE(joint);
    auto contact = ASMTIntermittentCurveCurveContact::With();
    contact->name = "IntermittentContact";
    contact->owner = a.get();
    contact->setMarkerI(joint->markerI);
    contact->setMarkerJ(joint->markerJ);
    contact->initiallyInContact(false);
    a->constraintSets->back() = contact;
    auto marker = std::dynamic_pointer_cast<ASMTCurveMarker>(contact->markerI);
    ASSERT_TRUE(marker);
    const auto parameter = marker->parameter;
    a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
    auto old = a->mbdSystem;
    auto end = marker->mbdObject;
    auto previous = contact->mbdObject;
    marker->parameter += 0.125;
    contact->initiallyInContact(true);
    a->reconstructScheduledInput(old);
    EXPECT_FALSE(contact->initiallyInContact());
    EXPECT_EQ(marker->parameter, parameter);
    EXPECT_NE(end, marker->mbdObject);
    EXPECT_NE(previous, contact->mbdObject);
    EXPECT_EQ(contact->dataSeries->size(), 1u);
}

TEST(ScheduledReconstruction, RejectsIncompatibleSnapshotAndDiscardsMismatchedRebuild)
{
    auto a = InputAssembly::read("pistonKineXY");
    a->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
    ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
    auto old = a->mbdSystem;
    auto joint = a->joints->back();
    a->joints->pop_back();
    EXPECT_THROW(a->reconstructScheduledInput(old), SimulationStoppingError);
    EXPECT_EQ(a->mbdSystem, old);
    a->joints->push_back(joint);
    a->simulationParameters->tstart += 0.125;
    EXPECT_THROW(a->reconstructScheduledInput(old), SimulationStoppingError);
    EXPECT_FALSE(a->mbdSystem);
    EXPECT_FALSE(a->mbdObject);
    EXPECT_FALSE(a->parts->front()->principalMassMarker->mbdObject);
    EXPECT_FALSE(joint->markerI->mbdObject);
    EXPECT_TRUE(a->hasInputState());
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_EQ(a->publications, 1u);
}

TEST(ScheduledReconstruction, RebuildAfterActualExhaustionDoesNotSolveOrRetry)
{
    auto a = InputAssembly::read("CylSphJt");
    a->stop = false;
    a->restrictIterations = true;
    a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(a->simulationFailed());
    ASSERT_NE(a->simulationErrorMessage().find("No convergence after 2 iterations"), std::string::npos);
    auto old = a->mbdSystem;
    a->reconstructScheduledInput(old);
    ASSERT_NE(a->mbdSystem, old);
    EXPECT_EQ(a->publications, 1u);
    EXPECT_EQ(a->comparisons, 1u);
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_FALSE(a->mbdSystem->systemSolver->icTypeSolver);
    EXPECT_FALSE(a->mbdSystem->systemSolver->lastPositionAssemblyReport());
    EXPECT_EQ(a->mbdSystem->systemSolver->allConstraints()->size(), 9u);
    EXPECT_TRUE(a->mbdSystem->systemSolver->allRedundantConstraints()->empty());
    EXPECT_TRUE(a->simulationFailed());
}

TEST(ScheduledReconstruction, DiscardsRemovedEquationsAndRetainsThePublishedInput)
{
    auto a = InputAssembly::read("Schmidt_Coupling_Ass_1-2");
    a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
    auto old = a->mbdSystem;
    const auto first = old->parts->front();
    const auto initial = first->getqX()->copy();
    const auto row = a->parts->front()->dataSeries->front();
    auto solver = old->systemSolver;
    solver->initializeLocally();
    solver->initializeGlobally();
    do {
        solver->runPosIC();
    } while (solver->needToRedoPosIC());
    ASSERT_EQ(solver->allRedundantConstraints()->size(), 12u);
    a->reconstructScheduledInput(old);
    const auto fresh = a->mbdSystem;
    EXPECT_EQ(fresh->systemSolver->allConstraints()->size(), 95u);
    EXPECT_TRUE(fresh->systemSolver->allRedundantConstraints()->empty());
    EXPECT_EQ(solver->allRedundantConstraints()->size(), 12u);
    for (size_t k = 0; k < 3; ++k)
        EXPECT_EQ(fresh->parts->front()->getqX()->at(k), initial->at(k));
    EXPECT_EQ(a->parts->front()->dataSeries->front(), row);
    EXPECT_EQ(a->times->size(), 1u);
    EXPECT_EQ(a->publications, 1u);
    EXPECT_EQ(a->comparisons, 1u);
}

TEST(ScheduledReconstruction, RejectsChangedScalesAndMismatchedPublishedData)
{
    for (bool changeScale : {true, false}) {
        auto a = InputAssembly::read("springdamper");
        a->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
        ASSERT_EQ(a->simulationErrorMessage(), "Stopped at INPUT");
        const auto row = std::dynamic_pointer_cast<PosVelAccData>(a->parts->front()->dataSeries->front());
        ASSERT_TRUE(row);
        if (changeScale) {
            for (const auto& body : *a->parts) body->principalMassMarker->mass *= 2.0;
        } else {
            row->rFfF->at(0) += 1.0;
        }
        try {
            a->reconstructScheduledInput(a->mbdSystem);
            FAIL() << "Inconsistent reconstruction accepted";
        } catch (const SimulationStoppingError& error) {
            const auto expected = changeScale ? "characteristic units" : "part differs from INPUT";
            EXPECT_NE(std::string(error.what()).find(expected), std::string::npos) << error.what();
        }
        EXPECT_FALSE(a->mbdSystem);
        EXPECT_TRUE(a->hasInputState());
        EXPECT_FALSE(a->hasInitiallyAssembledState());
        EXPECT_EQ(a->times->size(), 1u);
        EXPECT_EQ(a->comparisons, 1u);
    }
}
}
