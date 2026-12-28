#include <gtest/gtest.h>

#include "ASMTAssembly.h"
#include "ASMTForceTorqueGeneral.h"
#include "ASMTGeneralMotion.h"
#include "ASMTPart.h"
#include "ASMTSimulationParameters.h"
#include "ASMTRotationalMotion.h"
#include "ASMTTime.h"
#include "ASMTTranslationalMotion.h"
#include "Constant.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "ForceTorqueFunction.h"
#include "ForceTorqueIJ.h"
#include "FullMotion.h"
#include "GeneralSpline.h"
#include "PhysicalTime.h"
#include "PiecewiseFunction.h"
#include "SimulationStoppingError.h"
#include "Sine.h"
#include "SymTime.h"
#include "System.h"
#include "SystemSolver.h"
#include "ZRotation.h"
#include "ZTranslation.h"

#include <limits>
#include <cmath>
#include <numbers>

namespace {
    using namespace MbD;

    TEST(PrescribedDisplacement, ScalesBeforeDifferentiationOnBothFrameTypes)
    {
        constexpr double length = 0.7;
        constexpr double periodScale = 0.3;
        bool stationary = false, moving = false;
        for (const auto* file : {"coastharbor2.asmt", "00backhoe.asmt"}) {
            SCOPED_TRACE(file);
            auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file);
            auto system = System::With();
            assembly->mbdSystem = system;
            assembly->createMbD();
            const auto time = system->physicalTime();
            ASSERT_FALSE(time->isFinalized());
            const auto wave = Symbolic::times(Constant::With(6.0),
                Sine::With(Symbolic::times(Constant::With(4.0), time)));
            for (const auto& motion : *system->motions) {
                motion->dispIJIBlks->at(0) = Constant::With(-1.4);
                motion->dispIJIBlks->at(1) = time;
                motion->dispIJIBlks->at(2) = wave;
            }
            // Exercise normal graph preparation without enabling scaled integration.
            system->mbdUnits = std::make_shared<Units>(periodScale, 1.0, length, 1.0);
            for (int pass = 0; pass < 8; ++pass) {
                system->initializeLocally();
                ASSERT_TRUE(time->isFinalized());
                EXPECT_EQ(time, system->physicalTime());
                system->initializeGlobally();
                if (!system->hasChanged) break;
            }
            ASSERT_FALSE(system->hasChanged);
            for (const auto& motion : *system->motions) {
                SCOPED_TRACE(motion->name);
                const auto si = motion->dispIJIBlks;
                auto check = [&](const auto& frame) {
                    ASSERT_TRUE(frame->rmemBlks);
                    ASSERT_TRUE(frame->prmemptBlks);
                    ASSERT_TRUE(frame->pprmemptptBlks);
                    EXPECT_NE(si, frame->rmemBlks);
                    EXPECT_EQ(motion->eulerAngleIJJBlks, frame->eulerAnglesBlks);
                    EXPECT_EQ(wave, si->at(2));
                    EXPECT_EQ(time, si->at(1));
                    for (double tau : {-0.5, 0.0, 0.75, 1.25}) {
                        system->mbdTimeValue(tau);
                        const double seconds = periodScale * tau;
                        const double phase = 4.0 * seconds;
                        EXPECT_NEAR(-2.0, frame->rmemBlks->at(0)->getValue(), 1.0e-12);
                        EXPECT_NEAR(seconds / length, frame->rmemBlks->at(1)->getValue(), 1.0e-12);
                        EXPECT_NEAR(periodScale / length, frame->prmemptBlks->at(1)->getValue(), 1.0e-12);
                        EXPECT_NEAR(6.0 * std::sin(phase), si->at(2)->getValue(), 1.0e-12);
                        EXPECT_NEAR(6.0 * std::sin(phase) / length, frame->rmemBlks->at(2)->getValue(), 1.0e-12);
                        EXPECT_NEAR(24.0 * periodScale * std::cos(phase) / length,
                                    frame->prmemptBlks->at(2)->getValue(), 1.0e-12);
                        EXPECT_NEAR(-96.0 * periodScale * periodScale * std::sin(phase) / length,
                                    frame->pprmemptptBlks->at(2)->getValue(), 1.0e-12);
                    }
                };
                auto verify = [&](const auto& frame) {
                    check(frame);
                    motion->initMotions();
                    frame->initprmemptBlks();
                    frame->initpprmemptptBlks();
                    check(frame);
                    EXPECT_EQ(si, motion->dispIJIBlks);
                };
                if (auto frame = std::dynamic_pointer_cast<EndFramet>(motion->geteFrmI())) {
                    stationary = true;
                    verify(frame);
                }
                else {
                    const auto movingFrame = std::dynamic_pointer_cast<EndFrameqt>(motion->geteFrmI());
                    ASSERT_TRUE(movingFrame);
                    moving = true;
                    verify(movingFrame);
                }
            }
        }
        EXPECT_TRUE(stationary);
        EXPECT_TRUE(moving);
    }

    TEST(PrescribedDisplacement, UsesFrameUnitsBeforeRegistrationAndRejectsInvalidScales)
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/coastharbor2.asmt");
        auto system = System::With();
        assembly->mbdSystem = system;
        assembly->createMbD();
        system->initializeLocally();
        auto frame = std::dynamic_pointer_cast<EndFramet>(system->motions->at(0)->geteFrmI());
        ASSERT_TRUE(frame);
        auto motion = FullMotion::With();
        motion->eFrmI = frame;
        motion->dispIJIBlks->at(2) = Constant::With(3.0);
        motion->initMotions();
        EXPECT_EQ(motion->dispIJIBlks, frame->rmemBlks);
        system->mbdUnits->length = 0.5;
        motion->initMotions();
        EXPECT_DOUBLE_EQ(6.0, frame->rmemBlks->at(2)->getValue());
        const auto installed = frame->rmemBlks;
        for (double invalid : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            system->mbdUnits->length = invalid;
            EXPECT_THROW(motion->initMotions(), SimulationStoppingError);
            EXPECT_EQ(installed, frame->rmemBlks);
        }
        system->mbdUnits->length = 0.5;
        motion->dispIJIBlks->at(2).reset();
        EXPECT_THROW(motion->initMotions(), SimulationStoppingError);
        EXPECT_EQ(installed, frame->rmemBlks);
    }

    TEST(SystemPhysicalTime, SingleAxisBuildersUseTheSamePhysicalNode)
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/00backhoe.asmt");
        const auto system = System::With();
        assembly->mbdSystem = system;
        ASSERT_EQ(4u, assembly->motions->size());
        for (const auto& motion : *assembly->motions) {
            if (auto rotation = std::dynamic_pointer_cast<ASMTRotationalMotion>(motion)) {
                rotation->rotationZ = "time";
            }
            else {
                auto translation = std::dynamic_pointer_cast<ASMTTranslationalMotion>(motion);
                ASSERT_TRUE(translation);
                translation->translationZ = "time";
            }
        }
        assembly->createMbD();
        const auto physical = system->physicalTime();
        ASSERT_EQ(4u, system->motions->size());
        for (const auto& drive : *system->motions) {
            if (auto rotation = std::dynamic_pointer_cast<ZRotation>(drive)) {
                EXPECT_EQ(physical, rotation->eulerAngleIJJBlks->at(2));
            }
            else {
                auto translation = std::dynamic_pointer_cast<ZTranslation>(drive);
                ASSERT_TRUE(translation);
                EXPECT_EQ(physical, translation->dispIJIBlks->at(2));
            }
        }
    }

    TEST(DAECorrectorRoundoff, BothCoastharborModelsCompleteWithPrescribedBoatMotion)
    {
        for (const auto* file : {"coastharbor2.asmt", "converted/coastharbor2.asmt"}) {
            SCOPED_TRACE(file);
            auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file);
            const double tolerance = assembly->simulationParameters->errorTol;
            ASSERT_EQ(tolerance, 1e-8);
            assembly->runDYNAMIC();
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            auto boat = assembly->partAt("/Assembly1/Boat");
            ASSERT_TRUE(boat);
            ASSERT_EQ(assembly->times->size(), 102u);
            constexpr double omega = 2 * std::numbers::pi;
            // Entry zero is the unevaluated input. Check every scheduled output.
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                SCOPED_TRACE(i);
                const double t = (i - 1) * 0.01;
                const double displacement = 0.1 * std::sin(omega * t);
                EXPECT_NEAR(assembly->times->at(i), t, tolerance);
                EXPECT_NEAR(boat->zs->at(i), 0.5207 + displacement, tolerance);
                EXPECT_NEAR(boat->vzs->at(i), 0.1 * omega * std::cos(omega * t), tolerance);
                EXPECT_NEAR(boat->azs->at(i), -omega * omega * displacement, tolerance);
            }
        }
    }

    TEST(SystemPhysicalTime, GeneralMotionIntegratesInSecondsAndDifferentiatesOnSolverClock)
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/coastharbor2.asmt");
        const auto system = System::With();
        assembly->mbdSystem = system;
        auto motion = std::dynamic_pointer_cast<ASMTGeneralMotion>(assembly->motions->at(0));
        ASSERT_TRUE(motion);
        motion->rIJI->at(0) = "time";
        motion->rIJI->at(1) = "integral(time,time)";
        const auto original = motion->rIJI->at(2);
        assembly->createMbD();
        auto drive = std::dynamic_pointer_cast<FullMotion>(motion->mbdObject);
        ASSERT_TRUE(drive);
        EXPECT_EQ(system->physicalTime(), drive->dispIJIBlks->at(0));
        const auto primitive = drive->dispIJIBlks->at(1);
        const auto wave = drive->dispIJIBlks->at(2);
        const auto velocity = wave->differentiateWRT(system->time);
        const auto acceleration = velocity->differentiateWRT(system->time);
        const double omega = 2.0 * std::numbers::pi;
        system->setPhysicalTime(0.25);
        EXPECT_DOUBLE_EQ(0.03125, primitive->getValue());
        EXPECT_DOUBLE_EQ(0.25, primitive->differentiateWRT(system->time)->getValue());
        EXPECT_NEAR(0.1, wave->getValue(), 1.0e-12);
        EXPECT_NEAR(0.0, velocity->getValue(), 1.0e-12);
        EXPECT_NEAR(-0.1 * omega * omega, acceleration->getValue(), 1.0e-12);
        EXPECT_EQ(original, motion->rIJI->at(2));
        assembly->geoTime()->setValue(10.0);
        system->mbdTimeValue(0.0);
        EXPECT_NEAR(0.1 * omega, velocity->getValue(), 1.0e-12);
    }

    TEST(SystemPhysicalTime, GeneralForceAndTorqueIgnoreModelTimeEdits)
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/torsion.asmt");
        const auto system = System::With();
        assembly->mbdSystem = system;
        auto source = std::dynamic_pointer_cast<ASMTForceTorqueGeneral>(assembly->forcesTorques->at(0));
        ASSERT_TRUE(source);
        source->aFIeKe->at(0) = "time";
        source->aTIeKe->at(0) = "time";
        source->aTIeKe->at(1) = "3.0*time";
        assembly->createMbD();
        auto load = std::dynamic_pointer_cast<ForceTorqueIJ>(source->mbdObject);
        ASSERT_TRUE(load);
        EXPECT_EQ(system->physicalTime(), load->forceFunctions->at(0)->getformula());
        EXPECT_EQ(system->physicalTime(), load->torqueFunctions->at(0)->getformula());
        const auto torque = load->torqueFunctions->at(1)->getformula();
        system->setPhysicalTime(0.5);
        EXPECT_DOUBLE_EQ(1.5, torque->getValue());
        EXPECT_DOUBLE_EQ(3.0, torque->differentiateWRT(system->time)->getValue());
        assembly->geoTime()->setValue(10.0);
        system->mbdTimeValue(-0.125);
        EXPECT_DOUBLE_EQ(-0.375, torque->getValue());
        EXPECT_EQ("3.0*time", source->aTIeKe->at(1));
    }

    TEST(SystemPhysicalTime, FinalizesIdentityAfterSelectionAndSurvivesClear)
    {
        const auto system = System::With();
        const auto physical = system->physicalTime();
        ASSERT_TRUE(physical);
        EXPECT_TRUE(physical->isClock(*system->time));
        EXPECT_DOUBLE_EQ(0.0, physical->getValue());
        EXPECT_FALSE(physical->isFinalized());
        system->candidateDimensions();
        EXPECT_FALSE(physical->isFinalized());
        system->calcCharacteristicDimensions();
        EXPECT_TRUE(physical->isFinalized());
        EXPECT_EQ(physical, system->physicalTime());
        EXPECT_THROW(physical->finalizeScale(0.5), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(1.0, physical->differentiateWRT(system->time)->getValue());
        system->systemSolver->settime(-0.25);
        EXPECT_DOUBLE_EQ(-0.25, physical->getValue());
        system->systemSolver->time(1.5);
        EXPECT_DOUBLE_EQ(1.5, physical->getValue());
        system->mbdTimeValue(-0.25);
        EXPECT_DOUBLE_EQ(-0.25, physical->getValue());
        system->clear();
        EXPECT_EQ(physical, system->physicalTime());
        system->mbdTimeValue(0.75);
        EXPECT_DOUBLE_EQ(0.75, physical->getValue());
    }

    TEST(SystemPhysicalTime, DirectPreparationUsesConvertedStartAndRejectsLaterScaleChanges)
    {
        const auto system = System::With();
        const auto physical = system->physicalTime();
        const auto law = Symbolic::sum(physical, Constant::With(1.0))->simplified();
        const auto solver = system->systemSolver;
        solver->tstart = 2.0;
        system->mbdUnits = std::make_shared<Units>(0.5, 1.0, 1.0, 1.0);
        EXPECT_THROW(system->calcCharacteristicDimensions(), SimulationStoppingError);
        EXPECT_FALSE(physical->isFinalized());
        solver->nondimensionalizeTimes(system->mbdUnits);
        for (int pass = 0; pass < 2; ++pass) {
            system->initializeLocally();
            ASSERT_TRUE(physical->isFinalized());
            EXPECT_EQ(physical, system->physicalTime());
            EXPECT_DOUBLE_EQ(4.0, system->mbdTimeValue());
            EXPECT_DOUBLE_EQ(2.0, physical->getValue());
            EXPECT_DOUBLE_EQ(3.0, law->getValue());
            EXPECT_DOUBLE_EQ(0.5, law->differentiateWRT(system->time)->getValue());
            EXPECT_DOUBLE_EQ(0.5, solver->secondsPerTimeUnit());
        }
        system->mbdTimeValue(6.0);
        system->mbdUnits = Units::With();
        EXPECT_THROW(system->initializeLocally(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(3.0, physical->getValue());
        EXPECT_DOUBLE_EQ(4.0, law->getValue());
    }

    TEST(SystemPhysicalTime, InvalidPreparationLeavesProvisionalClockAvailableForRetry)
    {
        const auto system = System::With();
        const auto physical = system->physicalTime();
        system->mbdTimeValue(3.0);
        system->mbdUnits->time = 0.0;
        EXPECT_THROW(system->initializeLocally(), SimulationStoppingError);
        EXPECT_FALSE(physical->isFinalized());
        EXPECT_DOUBLE_EQ(3.0, physical->getValue());
        system->mbdUnits = Units::With();
        system->initializeLocally();
        EXPECT_TRUE(physical->isFinalized());
        EXPECT_DOUBLE_EQ(1.0, physical->secondsPerUnit());
    }

    TEST(SystemPhysicalTime, RejectsDetachedClockAndKeepsSystemsIndependent)
    {
        const auto first = System::With();
        const auto second = System::With();
        const auto clock = first->time;
        const auto physical = first->physicalTime();
        EXPECT_NE(physical, second->physicalTime());
        first->mbdTimeValue(1.25);
        second->mbdTimeValue(3.5);
        first->time.reset();
        EXPECT_THROW(first->physicalTime(), SimulationStoppingError);
        first->time = second->time;
        EXPECT_THROW(first->physicalTime(), SimulationStoppingError);
        first->time = clock;
        EXPECT_EQ(physical, first->physicalTime());
        EXPECT_DOUBLE_EQ(1.25, physical->getValue());
        EXPECT_DOUBLE_EQ(3.5, second->physicalTime()->getValue());
    }

    TEST(SystemPhysicalTime, AsmtReceivesOnlyReportedSecondsAndRetainsThemAfterTeardown)
    {
        const auto assembly = ASMTAssembly::With();
        const auto modelTime = assembly->geoTime();
        modelTime->setValue(7.5);
        assembly->mbdSystem = System::With();
        const auto system = assembly->mbdSystem;
        const auto units = system->mbdUnits;
        system->calcCharacteristicDimensions();
        EXPECT_EQ(units, system->mbdUnits);
        system->setPhysicalTime(0.375);
        EXPECT_DOUBLE_EQ(7.5, modelTime->getValue());
        assembly->updateFromMbD();
        EXPECT_DOUBLE_EQ(0.375, modelTime->getValue());
        system->mbdTimeValue(0.625);
        EXPECT_DOUBLE_EQ(0.375, modelTime->getValue());
        system->mbdTimeValue(0.375);
        modelTime->setValue(-1.0);
        EXPECT_DOUBLE_EQ(0.375, system->mbdTimeValue());
        system->mbdTimeValue(0.5);
        assembly->updateFromMbD();
        ASSERT_EQ(2u, assembly->times->size());
        EXPECT_DOUBLE_EQ(0.375, assembly->times->front());
        EXPECT_DOUBLE_EQ(0.5, assembly->times->back());
        assembly->deleteMbD();
        assembly->mbdSystem.reset();
        EXPECT_EQ(modelTime, assembly->geoTime());
        EXPECT_DOUBLE_EQ(0.5, modelTime->getValue());
    }

    TEST(SystemPhysicalTime, SymbolicAndReportedSecondsUseTheSameUnits)
    {
        // Isolate conversion from scheduled integration, which still uses identity.
        const auto assembly = ASMTAssembly::With();
        auto system = std::make_shared<System>();
        system->mbdUnits = std::make_shared<Units>(0.25, 1.0, 1.0, 1.0);
        system->initialize();
        assembly->mbdSystem = system;
        system->mbdTimeValue(-6.0);
        assembly->updateFromMbD();
        EXPECT_DOUBLE_EQ(-1.5, system->physicalTime()->getValue());
        EXPECT_DOUBLE_EQ(-1.5, assembly->geoTime()->getValue());
        EXPECT_DOUBLE_EQ(-1.5, assembly->times->back());
        system->mbdTimeValue(std::numeric_limits<double>::denorm_min());
        EXPECT_THROW(assembly->updateFromMbD(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(-1.5, assembly->geoTime()->getValue());
        EXPECT_EQ(1u, assembly->times->size());
        EXPECT_EQ(1u, assembly->dataSeries->size());
    }

    TEST(SystemPhysicalTime, InvalidSolverAssignmentsLeaveBothTimesUnchanged)
    {
        const auto assembly = ASMTAssembly::With();
        const auto system = System::With();
        assembly->mbdSystem = system;
        system->setPhysicalTime(-0.375);
        assembly->geoTime()->setValue(2.0);
        EXPECT_THROW(system->setPhysicalTime(std::numeric_limits<double>::infinity()), SimulationStoppingError);
        const auto clock = system->time;
        system->time.reset();
        EXPECT_THROW(system->setPhysicalTime(7.0), SimulationStoppingError);
        EXPECT_THROW(assembly->updateFromMbD(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(-0.375, clock->getValue());
        EXPECT_DOUBLE_EQ(2.0, assembly->geoTime()->getValue());
    }

    class PhysicalTimeTest : public testing::Test
    {
    protected:
        std::shared_ptr<SymTime> tau = std::make_shared<SymTime>();
        std::shared_ptr<PhysicalTime> time = PhysicalTime::With(tau);
    };

    TEST_F(PhysicalTimeTest, InverseConversionUsesTheLiveScaleWithoutWritingTheClock)
    {
        tau->setValue(3.0);
        EXPECT_DOUBLE_EQ(-1.5, time->solverTimeFor(-1.5));
        time->finalizeScale(0.5);
        EXPECT_DOUBLE_EQ(-3.0, time->solverTimeFor(-1.5));
        EXPECT_DOUBLE_EQ(0.0, time->solverTimeFor(0.0));
        EXPECT_THROW(time->solverTimeFor(std::numeric_limits<double>::max()), SimulationStoppingError);
        auto large = PhysicalTime::With(tau);
        large->finalizeScale(2.0);
        EXPECT_THROW(large->solverTimeFor(std::numeric_limits<double>::denorm_min()), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(3.0, tau->getValue());
        EXPECT_DOUBLE_EQ(1.5, time->getValue());
    }

    TEST_F(PhysicalTimeTest, ExistingExpressionsFollowFinalScaleAndRollback)
    {
        tau->setValue(4.0);
        auto law = Symbolic::sum(time, Constant::With(1.0));
        auto stop = std::make_shared<std::unordered_set<Symsptr>>();
        auto expanded = law->expandUntil(stop);
        auto simple = law->simplified();
        EXPECT_EQ(time, time->expandUntil(stop));
        EXPECT_EQ(time, time->simplified());
        EXPECT_DOUBLE_EQ(5.0, simple->getValue());
        time->finalizeScale(0.5);
        for (const auto& node : {law, expanded, simple}) {
            EXPECT_DOUBLE_EQ(3.0, node->getValue());
            EXPECT_DOUBLE_EQ(1.0, node->differentiateWRT(time)->getValue());
        }
        tau->setValue(-3.0);
        EXPECT_DOUBLE_EQ(-1.5, time->getValue());
        tau->setValue(2.0);
        EXPECT_DOUBLE_EQ(1.0, time->getValue());
        tau->setValue(-3.0);
        EXPECT_DOUBLE_EQ(-1.5, time->getValue());
    }

    TEST_F(PhysicalTimeTest, DerivativesAndRecognitionUseExactClockIdentity)
    {
        auto other = std::make_shared<SymTime>();
        time->finalizeScale(0.5);
        EXPECT_TRUE(time->isClock(*tau));
        EXPECT_FALSE(time->isClock(*other));
        EXPECT_FALSE(time->isConstant());
        EXPECT_DOUBLE_EQ(1.0, time->differentiateWRT(time)->getValue());
        EXPECT_DOUBLE_EQ(0.0, time->differentiateWRT(other)->getValue());
        auto first = time->differentiateWRT(tau);
        EXPECT_DOUBLE_EQ(0.5, first->getValue());
        EXPECT_DOUBLE_EQ(0.0, first->differentiateWRT(tau)->getValue());
    }

    TEST_F(PhysicalTimeTest, MotionFrequencyInSecondsAndDerivativesInSolverTime)
    {
        auto phase = Symbolic::times(Constant::With(4.0), time);
        auto displacement = Symbolic::times(Constant::With(6.0), Sine::With(phase))->simplified();
        auto drive = ZTranslation::With();
        drive->dispIJIBlks->at(2) = displacement;
        EXPECT_EQ(4.0, drive->characteristicAngularFrequency(*tau));
        EXPECT_FALSE(drive->characteristicAngularFrequency(SymTime{}));
        time->finalizeScale(0.5);
        auto x = Symbolic::times(Constant::With(0.5), displacement);
        auto v = x->differentiateWRT(tau)->simplified();
        auto a = v->differentiateWRT(tau)->simplified();
        // x = 3.0 sin(2.0 tau) for a length scale of 2.0 m.
        EXPECT_NEAR(0.0, x->getValue(), 1.0e-12);
        EXPECT_NEAR(6.0, v->getValue(), 1.0e-12);
        EXPECT_NEAR(0.0, a->getValue(), 1.0e-12);
        tau->setValue(std::numbers::pi / 4.0);
        EXPECT_NEAR(3.0, x->getValue(), 1.0e-12);
        EXPECT_NEAR(0.0, v->getValue(), 1.0e-12);
        EXPECT_NEAR(-12.0, a->getValue(), 1.0e-12);
    }

    TEST_F(PhysicalTimeTest, PrimitiveBuiltInSecondsBeforeScaleSelection)
    {
        auto primitive = time->integrateWRT(time);
        time->finalizeScale(0.5);
        tau->setValue(4.0);
        auto first = primitive->differentiateWRT(tau);
        EXPECT_DOUBLE_EQ(2.0, primitive->getValue());
        EXPECT_DOUBLE_EQ(1.0, first->getValue());
        EXPECT_DOUBLE_EQ(0.25, first->differentiateWRT(tau)->getValue());
    }

    TEST_F(PhysicalTimeTest, PiecewisePrimitiveAndSplineUsePhysicalBoundaries)
    {
        auto rate = PiecewiseFunction::With(time,
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(2.0), Constant::With(4.0)}),
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1.0)}));
        EXPECT_THROW(rate->integrateWRT(tau), SimulationStoppingError);
        auto distance = rate->integrateWRT(time);
        auto spline = GeneralSpline::With(time);
        spline->initxdegreexsys(time, 1,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0.0, 1.0, 2.0}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0.0, 2.0, 6.0}), false);
        time->finalizeScale(0.5);
        for (double value : {1.0, 2.0, 3.0}) {
            tau->setValue(value);
            EXPECT_DOUBLE_EQ(value < 2.0 ? 2.0 : 4.0, rate->getValue());
            const double expected = value == 3.0 ? 4.0 : value;
            EXPECT_DOUBLE_EQ(expected, distance->getValue());
            EXPECT_DOUBLE_EQ(expected, spline->getValue());
        }
    }

    TEST_F(PhysicalTimeTest, InvalidChangesLeaveBindingAndScaleIntact)
    {
        EXPECT_THROW(PhysicalTime::With(nullptr), SimulationStoppingError);
        tau->setValue(2.0);
        for (double scale : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                             std::numeric_limits<double>::quiet_NaN()}) {
            EXPECT_THROW(time->finalizeScale(scale), SimulationStoppingError);
            EXPECT_DOUBLE_EQ(2.0, time->getValue());
        }
        time->finalizeScale(1.0);
        EXPECT_THROW(time->finalizeScale(0.5), SimulationStoppingError);
        EXPECT_THROW(time->setValue(4.0), SimulationStoppingError);
        EXPECT_THROW(time->arguments(std::make_shared<SymTime>()), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(2.0, time->getValue());
        EXPECT_DOUBLE_EQ(2.0, tau->getValue());
    }

    TEST_F(PhysicalTimeTest, DetectsReplacementThroughBaseInterface)
    {
        std::shared_ptr<ExpressionX> base = time;
        auto other = std::make_shared<SymTime>();
        base->xx = other;
        EXPECT_FALSE(time->isClock(*other));
        EXPECT_THROW(time->finalizeScale(0.5), SimulationStoppingError);
        base->xx = tau;
        time->finalizeScale(0.5);
        base->expression.reset();
        EXPECT_FALSE(time->isClock(*tau));
        EXPECT_THROW(time->getValue(), SimulationStoppingError);
        EXPECT_THROW(time->differentiateWRT(tau), SimulationStoppingError);
    }

    TEST_F(PhysicalTimeTest, RejectsUnrepresentableSecondsAndRecovers)
    {
        time->finalizeScale(0.5);
        tau->setValue(std::numeric_limits<double>::denorm_min());
        EXPECT_THROW(time->getValue(), SimulationStoppingError);
        tau->setValue(std::numeric_limits<double>::min());
        EXPECT_DOUBLE_EQ(std::numeric_limits<double>::min() / 2.0, time->getValue());
        auto large = PhysicalTime::With(tau);
        large->finalizeScale(2.0);
        tau->setValue(std::numeric_limits<double>::max());
        EXPECT_THROW(large->getValue(), SimulationStoppingError);
        tau->setValue(0.0);
        EXPECT_DOUBLE_EQ(0.0, large->getValue());
    }
}
