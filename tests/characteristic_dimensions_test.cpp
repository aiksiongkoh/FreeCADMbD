#include "NumericalChecks.h"
#include "CharacteristicDimensions.h"
#include "AccuracySurvey.h"
#include "ASMTAssembly.h"
#include "ASMTJoint.h"
#include "ASMTRevoluteJoint.h"
#include "ASMTRotationalMotion.h"
#include "ASMTTime.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "PositionAssemblyObservation.h"
#include "ExactPendulum.h"
#include "SparseMatrix.h"
#include "DAECorrector.h"
#include "ConstraintRate.h"
#include "ASMTPart.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTMarker.h"
#include "ASMTGeneralMotion.h"
#include "ASMTRefCurve.h"
#include "ASMTCurveMarker.h"
#include "ASMTCVCVContact.h"
#include "ASMTRotationLimit.h"
#include "ASMTTranslationLimit.h"
#include "RotationLimitIJ.h"
#include "TranslationLimitIJ.h"
#include "ASMTGearJoint.h"
#include "ASMTRackPinionJoint.h"
#include "ASMTScrewJoint.h"
#include "GearJoint.h"
#include "RackPinJoint.h"
#include "ScrewJoint.h"
#include "PlanarJoint.h"
#include "LineInPlaneJoint.h"
#include "PointInPlaneJoint.h"
#include "GearConstraintIeJe.h"
#include "RackPinConstraintIeJe.h"
#include "ScrewConstraintIeJe.h"
#include "ASMTSphSphJoint.h"
#include "ASMTCylSphJoint.h"
#include "ASMTRevCylJoint.h"
#include "ASMTRevRevJoint.h"
#include "CompoundJoint.h"
#include "SphSphJoint.h"
#include "DistanceConstraintIeJe.h"
#include "DistancexyConstraintIeJe.h"
#include "Part.h"
#include "PartFrame.h"
#include "AssemblyFrame.h"
#include "MarkerFrameq.h"
#include "System.h"
#include "SystemSolver.h"
#include "StaticICNewtonRaphson.h"
#include "ExternalSystem.h"
#include "ContactIJ.h"
#include "EndFrames.h"
#include "IntermittentCVCVContact.h"
#include "ASMTForceTorqueGeneral.h"
#include "ForceTorqueIJ.h"
#include "ForceTorqueData.h"
#include "PosVelAccData.h"
#include "ForceTorqueFunction.h"
#include "PhysicalTime.h"
#include "DynIntegrator.h"
#include "BasicDAEIntegrator.h"
#include "BasicQuasiIntegrator.h"
#include "StartingBasicDAEIntegrator.h"
#include "NormalBasicDAEIntegrator.h"
#include "StableBackwardDifference.h"
#include "GESpMatParPvMarkoFast.h"
#include "BdfTangentProbe.h"
#include "DoublePendulumProbe.h"
#include "ProjectedControllerProbe.h"
#include "CollisionIntegrator.h"
#include "QuasiIntegrator.h"
#include "TooSmallStepSizeError.h"
#include "FixedJoint.h"
#include "RevoluteJoint.h"
#include "PrescribedMotion.h"
#include "SimulationStoppingError.h"
#include "SpringDamperTrace.h"
#include <gtest/gtest.h>
#include <gtest/gtest-spi.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <numbers>
#include <sstream>

namespace {
    using Dimensions = MbD::CharacteristicDimensions;
    using Source = Dimensions::Source;
    using MbD::SimulationStoppingError;
    using MbD::Part;
    using Inertia = MbD::DiagonalMatrix<double>;

    TEST(UnitScales, AnalyticalFactorsAndIndependentBaseChanges)
    {
        auto units = MbD::Units::With();
        EXPECT_NO_THROW(units->validate());
        const auto check = [&](double inertia, double speed, double omega, double acceleration,
                               double alpha, double force, double torque) {
            units->calc();
            EXPECT_NO_THROW(units->validate());
            EXPECT_EQ(inertia, units->aJ);
            EXPECT_EQ(speed, units->velocity);
            EXPECT_EQ(omega, units->omega);
            EXPECT_EQ(acceleration, units->acceleration);
            EXPECT_EQ(alpha, units->alpha);
            EXPECT_EQ(force, units->force);
            EXPECT_EQ(torque, units->torque);
        };
        units->time = 0.5;
        check(1.0, 2.0, 2.0, 4.0, 4.0, 4.0, 4.0);
        units->mass = 5.0;
        check(5.0, 2.0, 2.0, 4.0, 4.0, 20.0, 20.0);
        units->length = 10.0;
        check(500.0, 20.0, 2.0, 40.0, 4.0, 200.0, 2000.0);
    }

    TEST(UnitScales, ImpulseFactorsMatchMomentumAndIntegratedLoadScales)
    {
        MbD::Units units;
        EXPECT_EQ(1.0, units.impulse);
        EXPECT_EQ(1.0, units.angularImpulse);
        units.time = 0.5;
        units.mass = 4.0;
        units.length = 2.0;
        units.calc();
        EXPECT_EQ(16.0, units.impulse);
        EXPECT_EQ(32.0, units.angularImpulse);
        EXPECT_EQ(units.force * units.time, units.impulse);
        EXPECT_EQ(units.torque * units.time, units.angularImpulse);
        EXPECT_NO_THROW(units.validate());
    }

    TEST(UnitScales, RejectsInvalidBasesAndStaleDerivedValues)
    {
        using MbD::Units;
        for (double invalid : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            EXPECT_THROW(Units(invalid, 1.0, 1.0, 1.0), SimulationStoppingError);
            EXPECT_THROW(Units(1.0, invalid, 1.0, 1.0), SimulationStoppingError);
            EXPECT_THROW(Units(1.0, 1.0, invalid, 1.0), SimulationStoppingError);
            EXPECT_THROW(Units(1.0, 1.0, 1.0, invalid), SimulationStoppingError);
        }
        EXPECT_THROW(Units(1.0, 1.0, 1.0, 2.0), SimulationStoppingError);
        Units units(0.5, 5.0, 10.0, 1.0);
        for (auto field : {&Units::aJ, &Units::velocity, &Units::omega, &Units::acceleration,
                           &Units::alpha, &Units::force, &Units::torque,
                           &Units::impulse, &Units::angularImpulse}) {
            units.*field *= 2.0;
            EXPECT_THROW(units.validate(), SimulationStoppingError);
            units.calc();
            EXPECT_NO_THROW(units.validate());
        }
    }

    TEST(UnitScales, LateTorqueOverflowAndUnderflowPreserveEveryDerivedFactor)
    {
        MbD::Units units(0.5, 5.0, 10.0, 1.0);
        for (bool overflow : {false, true}) {
            units.mass = 1.0;
            units.length = std::ldexp(1.0, overflow ? 500 : -500);
            units.time = std::ldexp(1.0, overflow ? -20 : 50);
            try {
                units.calc();
                FAIL() << "Expected an unrepresentable torque scale";
            } catch (const SimulationStoppingError& error) {
                EXPECT_NE(std::string::npos, std::string(error.what()).find("torque"));
            }
            EXPECT_EQ(500.0, units.aJ);
            EXPECT_EQ(20.0, units.velocity);
            EXPECT_EQ(2.0, units.omega);
            EXPECT_EQ(40.0, units.acceleration);
            EXPECT_EQ(4.0, units.alpha);
            EXPECT_EQ(200.0, units.force);
            EXPECT_EQ(2000.0, units.torque);
            EXPECT_EQ(100.0, units.impulse);
            EXPECT_EQ(1000.0, units.angularImpulse);
            EXPECT_THROW(units.validate(), SimulationStoppingError);
        }
        units.time = units.length = 1.0;
        units.calc();
        EXPECT_EQ(1.0, units.torque);
        EXPECT_NO_THROW(units.validate());
    }

    TEST(UnitScales, AvoidsOverflowOfIntermediateSquares)
    {
        const MbD::Units longArm(1.0, std::ldexp(1.0, -800), std::ldexp(1.0, 600), 1.0);
        EXPECT_EQ(std::ldexp(1.0, 400), longArm.aJ);
        EXPECT_EQ(std::ldexp(1.0, 400), longArm.torque);
        const MbD::Units longTime(std::ldexp(1.0, 520), 1.0, std::ldexp(1.0, 100), 1.0);
        EXPECT_EQ(std::ldexp(1.0, -940), longTime.acceleration);
        EXPECT_EQ(std::ldexp(1.0, -1040), longTime.alpha);
        EXPECT_GT(longTime.alpha, 0.0);
    }

    TEST(UnitScales, StaleScaleBlocksClockFinalizationUntilRecalculated)
    {
        auto model = MbD::System::With();
        model->mbdUnits->torque = 2.0;
        EXPECT_THROW(model->calcCharacteristicDimensions(), SimulationStoppingError);
        EXPECT_THROW(model->initializeLocally(), SimulationStoppingError);
        EXPECT_FALSE(model->physicalTime()->isFinalized());
        model->mbdUnits->calc();
        EXPECT_NO_THROW(model->calcCharacteristicDimensions());
        EXPECT_TRUE(model->physicalTime()->isFinalized());
    }

    void expectComponents(const auto& values, std::initializer_list<double> expected)
    {
        ASSERT_TRUE(values);
        ASSERT_EQ(expected.size(), values->size());
        size_t i = 0;
        for (double value : expected) {
            EXPECT_NEAR(value, values->at(i), 1.0e-12) << "component " << i;
            ++i;
        }
    }

    TEST(PartScaling, OffsetRotatingBodyPreservesEnergyAndRecoversSIReferencePoint)
    {
        auto assembly = MbD::ASMTAssembly::With();
        auto source = MbD::ASMTPart::With();
        source->setName("offset");
        assembly->addPart(source);
        source->setPosition3D(1.0, 2.0, 3.0);
        source->setRotationMatrix(0.0, -1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0);
        source->setVelocity3D(2.0, 3.0, 4.0);
        source->setOmega3D(0.0, 0.0, 2.0);
        auto marker = MbD::ASMTPrincipalMassMarker::With();
        marker->setMass(4.0);
        marker->setMomentOfInertias(1.0, 2.0, 3.0);
        marker->setPosition3D(0.5, 0.0, 0.0);
        source->setPrincipalMassMarker(marker);
        auto system = std::make_shared<MbD::System>();
        system->mbdUnits = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        system->initialize();
        assembly->mbdSystem = system;
        assembly->createMbD();
        auto part = system->parts->at(0);
        auto orientation = part->qE();
        auto siRate = part->qEdot();
        part->nondimensionalize(system->mbdUnits);
        EXPECT_DOUBLE_EQ(2.0, part->m);
        expectComponents(part->aJ, {2.0, 4.0, 6.0});
        expectComponents(part->qX(), {2.0, 5.0, 6.0});
        expectComponents(part->qXdot(), {0.5, 1.5, 2.0});
        expectComponents(part->omeOpO(), {0.0, 0.0, 0.5});
        EXPECT_EQ(orientation, part->qE());
        EXPECT_EQ(orientation, part->qEdot()->qE);
        for (size_t i = 0; i < 4; ++i)
            EXPECT_DOUBLE_EQ(0.25 * siRate->at(i), part->qEdot()->at(i));
        EXPECT_DOUBLE_EQ(4.0, marker->mass);
        expectComponents(marker->momentOfInertias, {1.0, 2.0, 3.0});
        expectComponents(source->position3D, {1.0, 2.0, 3.0});
        expectComponents(source->velocity3D, {2.0, 3.0, 4.0});
        expectComponents(source->omega3D, {0.0, 0.0, 2.0});
        for (int pass = 0; pass < 2; ++pass) {
            part->initializeLocally();
            part->calcmE();
            expectComponents(part->mX, {2.0, 2.0, 2.0});
            const auto rate = part->qEdot();
            const double kinetic = 0.5 * (part->m * part->qXdot()->dot(part->qXdot())
                + rate->dot(part->mE->timesFullColumn(rate)));
            // SI translational energy 52.0 J, rotational energy 6.0 J, scale 8.0 J.
            EXPECT_NEAR(58.0, kinetic * 8.0, 1.0e-12);
        }
        source->updateFromMbD();
        expectComponents(source->position3D, {1.0, 2.0, 3.0});
        expectComponents(source->velocity3D, {2.0, 3.0, 4.0});
        expectComponents(source->omega3D, {0.0, 0.0, 2.0});
    }

    class SystemDimensions : public testing::Test
    {
    protected:
        std::shared_ptr<MbD::System> model = MbD::System::With();

        static auto column(std::initializer_list<double> values)
        {
            return std::make_shared<MbD::FullColumn<double>>(values);
        }

        std::shared_ptr<Part> body(double mass, double moment)
        {
            auto part = Part::With();
            part->m = mass;
            part->aJ = Inertia::With({moment, moment, 0.0});
            part->setqE(column({0.0, 0.0, 0.0, 1.0}));
            part->setomeOpO(column({0.0, 0.0, 0.0}));
            model->addPart(part);
            return part;
        }

        MbD::EndFrmsptr endpoint(const std::shared_ptr<MbD::SpatialContainerFrame>& frame, double arm)
        {
            auto marker = frame->createMarkerFrame("marker");
            frame->addMarkerFrame(marker);
            marker->rpmp->at(0) = arm;
            return marker->endFrames->at(0);
        }

        void fix(MbD::EndFrmsptr first, MbD::EndFrmsptr second)
        {
            auto joint = MbD::FixedJoint::With();
            joint->connectsItoJ(first, second);
            model->addJoint(joint);
        }

        void gravity(double x, double y)
        {
            auto field = MbD::ConstantGravity::With();
            field->gXYZ = column({x, y, 0.0});
            model->addGravity(field);
        }
    };

    class SystemPreparation : public SystemDimensions
    {
    protected:
        using State = MbD::System::PreparationState;

        void SetUp() override
        {
            auto solver = model->systemSolver;
            solver->translationLimit = 5.0;
            solver->rotationLimit = 0.25;
            solver->tstart = 2.0;
            solver->tend = 2.5;
            solver->hout = 0.125;
        }

        void bind(const std::shared_ptr<MbD::ASMTAssembly>& assembly)
        {
            assembly->mbdSystem = model;
            model->externalSystem->asmtAssembly = assembly.get();
            model->externalSystem->preMbDrun(model);
        }

        void checkGeometricError(double scale)
        {
            // The radius from trace(J) / (2m) = 4 square metres is 2 m, independent of solver units.
            auto part = body(1.0, 4.0);
            part->setqX(column({0.0, 0.0, 0.0}));
            part->setqXdot(column({0.0, 0.0, 0.0}));
            model->nondimensionalize(MbD::Units(1.0, 1.0, scale, 1.0));

            auto i = MbD::EndFrameq::With(), j = MbD::EndFrameq::With();
            auto distance = std::make_shared<MbD::DistancexyConstraintIeJe>(i, j);
            distance->aConstant = 0.0;
            part->partFrame->aGabs->push_back(distance);
            const MbD::PositionAssemblyObservation observation(*model);
            for (double physical : {1.5e-10, 3.0e-10}) {
                j->rOeO->at(0) = physical / scale;
                const auto report = observation.measure();
                ASSERT_TRUE(report.complete);
                ASSERT_EQ(2u, report.equations.size());
                EXPECT_DOUBLE_EQ(2.0, report.referenceLength);
                EXPECT_DOUBLE_EQ(physical, report.equations.back().errorSI);
                EXPECT_DOUBLE_EQ(physical / 2.0, report.equations.back().normalizedError);
                EXPECT_EQ(physical < 2.0e-10, report.withinTolerance());
            }
        }
    };

    TEST_F(SystemPreparation, GeometricErrorAtUnityScale)
    {
        checkGeometricError(1.0);
    }

    TEST_F(SystemPreparation, GeometricErrorAtPrescribedScale)
    {
        checkGeometricError(4.0);
    }

    TEST_F(SystemPreparation, MomentumAllowanceRequiresFinalizedTimeInIdentityMode)
    {
        body(1.0, 1.0);
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        EXPECT_FALSE(dyn->activateIntegrationRoundoffAllowance());
        model->calcCharacteristicDimensions();
        ASSERT_TRUE(dyn->activateIntegrationRoundoffAllowance());
        EXPECT_FALSE(dyn->activateIntegrationRoundoffAllowance());
    }

    TEST_F(SystemPreparation, MomentumAllowanceSupportsPrescribedUnitsButExcludesCollision)
    {
        body(1.0, 1.0);
        model->nondimensionalize(MbD::Units(2.0, 3.0, 4.0, 1.0));
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        ASSERT_TRUE(dyn->activateIntegrationRoundoffAllowance());
        EXPECT_FALSE(dyn->activateIntegrationRoundoffAllowance());
        MbD::CollisionIntegrator collision;
        EXPECT_FALSE(collision.activateIntegrationRoundoffAllowance());
    }

    TEST_F(SystemPreparation, MomentumAllowancePreservesOtherWeightsAndOriginalTolerances)
    {
        using Column = MbD::FullColumn<double>;
        auto light = body(1.0, 1.0);
        auto heavy = body(4.0, 1.0);
        auto massless = body(0.0, 0.0);
        model->nondimensionalize();
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        dyn->assignEquationNumbers();
        auto absTol = Column::With(dyn->neqn, 1.0);
        auto relTol = Column::With(dyn->neqn, 0.25);
        auto state = Column::With(dyn->neqn, 0.0);
        const auto j = heavy->ipX;
        state->at(j) = -2.0;
        state->at(heavy->iqX()) = -3.0;
        state->at(heavy->iqX()+1) = 0.25;
        relTol->at(j+2) = std::numeric_limits<double>::min();
        const auto weights = [&](double coefficient) {
            return dyn->effectiveIntegrationAbsoluteTolerance(absTol, relTol, state, coefficient);
        };
        // Set m_light * |a0| * 2^-53 = 2.0. The second body has four times the mass.
        const double a0 = std::ldexp(1.0, 54) / light->m;
        EXPECT_EQ(absTol, weights(a0));
        ASSERT_TRUE(dyn->activateIntegrationRoundoffAllowance());
        EXPECT_FALSE(dyn->activateIntegrationRoundoffAllowance());
        EXPECT_EQ(absTol, weights(0.0));
        EXPECT_EQ(absTol, weights(1.0));
        auto adjusted = weights(-a0);
        ASSERT_NE(absTol, adjusted);
        EXPECT_DOUBLE_EQ(2.0, adjusted->at(light->ipX));
        EXPECT_DOUBLE_EQ(23.5, adjusted->at(j));
        EXPECT_DOUBLE_EQ(8.0, adjusted->at(j+1));
        EXPECT_DOUBLE_EQ(16.0, weights(2.0*a0)->at(j+1));
        EXPECT_EQ(1.0, adjusted->at(massless->ipX));
        for (size_t i = 0; i < dyn->neqn; ++i) {
            EXPECT_EQ(1.0, absTol->at(i));
            if (i >= light->ipX+3 && i != j && i != j+1)
                EXPECT_EQ(1.0, adjusted->at(i));
        }
        EXPECT_EQ(0.25, relTol->at(j));
        EXPECT_EQ(std::numeric_limits<double>::min(), relTol->at(j+2));
    }

    TEST_F(SystemPreparation, HighAccuracyLimitsOnlyTheExtraReduction)
    {
        using Column = MbD::FullColumn<double>;
        using Matrix = MbD::FullMatrix<double>;
        struct Trial final : MbD::NormalBasicDAEIntegrator {
            MbD::FColDsptr dyOrderPlusOnedt() override { return Column::With(14, 12.0); }
        };
        auto part = body(1.0, 1.0);
        model->nondimensionalize();
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        dyn->assignEquationNumbers();
        part->mX = Inertia::With(3, 1.0);
        part->mE = Matrix::With(4, 4);
        Trial step;
        step.initialize();
        step.setSystem(dyn.get());
        step.order = step.orderNew = 3;
        step.istep = step.orderMax = 5;
        step.h = 1.0;
        step.integAbsTol = Column::With(14, 1.0);
        step.integRelTol = Column::With(14, 0.0);
        step.y = Column::With(14, 0.0);
        step.ypast = std::make_shared<std::vector<MbD::FColDsptr>>(4, Column::With(14, 0.0));
        step.opBDF = MbD::StableBackwardDifference::With();
        step.opBDF->operatorMatrix = Matrix::With({{1.0}});
        step.opBDFhigher->operatorMatrix = Matrix::With({{0.0}, {0.0}, {0.0}, {12.0}});
        ASSERT_FALSE(model->systemSolver->highAccuracy);
        EXPECT_DOUBLE_EQ(1.0, step.selectBasicStepSize());
        model->systemSolver->highAccuracy = true;
        EXPECT_DOUBLE_EQ(1.0, step.selectBasicStepSize());
        ++step.istep;
        EXPECT_NEAR(std::sqrt(0.1), step.selectBasicStepSize(), 1.0e-14);

        // Including the implicit coefficients gives D = 24/4! and L = 2.
        // A = 0.001 and B = 0.002 require H >= 0.002/(0.005 - 0.001).
        auto& x = step.ypast->back()->at(part->iqX());
        x = std::ldexp(0.001 * std::sqrt(14.0), 53);
        EXPECT_NEAR(0.5, step.selectBasicStepSize(), 1.0e-14);
        x *= 2.0;
        EXPECT_DOUBLE_EQ(1.0, step.selectBasicStepSize());
        x *= 3.0;
        EXPECT_DOUBLE_EQ(1.0, step.selectBasicStepSize());
        model->systemSolver->highAccuracy = false;
        x = 0.0;
        EXPECT_DOUBLE_EQ(1.0, step.selectBasicStepSize());

        // A 1.58x proposal would normally be held indefinitely. Allow it
        // after two full windows, but respect a retry and reset on a new h.
        model->systemSolver->highAccuracy = true;
        step.h = 0.2;
        step.iTry = 1;
        for (size_t i = 0; i < 12; ++i, ++step.istep) {
            step.selectStepSizeNormal();
            EXPECT_EQ(step.h, step.hnew);
        }
        step.selectStepSizeNormal();
        EXPECT_NEAR(std::sqrt(0.1), step.hnew, 1.0e-14);
        ++step.istep;
        step.h = 0.25;
        step.selectStepSizeNormal();
        EXPECT_EQ(step.h, step.hnew);
        step.iTry = 2;
        step.selectStepSizeNormal();
        EXPECT_LT(step.hnew, step.h);
    }

    TEST_F(SystemPreparation, MomentumAllowanceFollowsCorrectedTrialsAcrossStartup)
    {
        using Column = MbD::FullColumn<double>;
        struct Trial final : MbD::StartingBasicDAEIntegrator {
            std::shared_ptr<Column> derivative;
            size_t evaluations = 0;
            std::shared_ptr<Column> dyOrderPlusOnedt() override {
                ++evaluations;
                return derivative;
            }
        };
        auto part = body(1.0, 1.0);
        model->nondimensionalize();
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        dyn->assignEquationNumbers();
        auto step = std::make_shared<Trial>();
        step->initialize();
        step->setSystem(dyn.get());
        step->h = 1.0;
        step->order = 1;
        step->alp = std::ldexp(1.0, 55);
        step->integAbsTol = Column::With(14, 1.0);
        step->integRelTol = Column::With(14, 0.0);
        step->y = Column::With(14, 0.0);
        step->derivative = Column::With(14, 2.0);
        step->postDAECorrector();
        EXPECT_EQ(1.0, step->truncError);
        step->derivative = Column::With(14, 0.0);
        auto& p = step->derivative->at(part->ipX);
        p = std::numeric_limits<double>::infinity();
        step->postDAECorrector();
        EXPECT_TRUE(std::isinf(step->truncError));
        p = 4.0 * std::sqrt(14.0);
        step->preDAECorrector();
        step->calcTruncError();
        EXPECT_DOUBLE_EQ(2.0, step->truncError);
        EXPECT_DOUBLE_EQ(4.0, step->integErrorNormFromwrt(step->derivative, step->y));
        step->postDAECorrector();
        EXPECT_DOUBLE_EQ(0.5, step->truncError);
        EXPECT_EQ(4u, step->evaluations);
        MbD::NormalBasicDAEIntegrator normal(step);
        EXPECT_DOUBLE_EQ(1.0, normal.integErrorNormFromwrt(step->derivative, step->y));
        p *= 4.0;
        step->postDAECorrector();
        EXPECT_DOUBLE_EQ(2.0, step->truncError);
        auto fresh = MbD::DynIntegrator::With();
        fresh->setSystem(model->systemSolver.get());
        EXPECT_EQ(step->integAbsTol, fresh->effectiveIntegrationAbsoluteTolerance(
            step->integAbsTol, step->integRelTol, step->y, step->alp));
        dyn->preRun();
        EXPECT_DOUBLE_EQ(16.0, normal.integErrorNormFromwrt(step->derivative, step->y));
    }

    TEST_F(SystemPreparation, PrescribedScalesConvertOwnedStateOnceBeforeInitialization)
    {
        auto part = body(5.0, 500.0);
        part->setqX(column({10.0, 0.0, 0.0}));
        part->setqXdot(column({20.0, 0.0, 0.0}));
        auto first = endpoint(model->asmFrame, 5.0);
        auto second = endpoint(part->partFrame, 2.5);
        gravity(0.0, -40.0);
        auto solver = model->systemSolver;
        const auto physical = model->physicalTime();
        MbD::Units supplied(0.5, 5.0, 10.0, 1.0);
        EXPECT_EQ(State::Unprepared, model->preparationState());
        model->nondimensionalize(supplied);
        supplied.length = 1.0;
        ASSERT_EQ(State::Prepared, model->preparationState());
        EXPECT_FALSE(model->selectedDimensions());
        EXPECT_EQ(10.0, model->mbdUnits->length);
        EXPECT_EQ(physical, model->physicalTime());
        EXPECT_EQ(2.0, physical->getValue());
        EXPECT_EQ(4.0, model->mbdTimeValue());
        EXPECT_EQ(5.0, solver->tend);
        EXPECT_EQ(0.25, solver->hout);
        EXPECT_EQ(0.5, solver->translationLimit);
        EXPECT_EQ(0.25, solver->rotationLimit);
        EXPECT_EQ(1.0e-15, solver->translationSpeedThreshold());
        EXPECT_EQ(0.5, first->getMarkerFrame()->rpmp->at(0));
        EXPECT_EQ(0.25, second->getMarkerFrame()->rpmp->at(0));
        EXPECT_EQ(1.0, part->m);
        EXPECT_EQ(1.0, part->aJ->at(0));
        EXPECT_EQ(1.0, part->qX()->at(0));
        EXPECT_EQ(1.0, part->qXdot()->at(0));
        EXPECT_EQ(-1.0, model->fields->front()->gXYZ->at(1));
        EXPECT_THROW(model->nondimensionalize(), SimulationStoppingError);
        EXPECT_THROW(model->candidateDimensions(), SimulationStoppingError);
        EXPECT_THROW(model->addPart(Part::With()), SimulationStoppingError);
        EXPECT_THROW(model->runDYNAMIC(model), SimulationStoppingError);
        for (int i = 0; i < 2; ++i) {
            model->initializeLocally();
            model->initializeGlobally();
            EXPECT_EQ(1.0, part->m);
            EXPECT_EQ(0.25, second->getMarkerFrame()->rpmp->at(0));
            EXPECT_EQ(2.0, physical->getValue());
        }
        model->mbdUnits->mass = 10.0;
        model->mbdUnits->calc();
        EXPECT_THROW(model->initializeLocally(), SimulationStoppingError);
    }

    TEST_F(SystemPreparation, DispatchesJointAndLimitBeforeConstraintCreation)
    {
        auto screw = MbD::ScrewJoint::With();
        screw->pitch = -0.125;
        model->addJoint(screw);
        auto limit = MbD::TranslationLimitIJ::With();
        limit->type = "=<";
        limit->limit = 0.75;
        limit->tol = 0.03125;
        model->addLimit(limit);
        model->nondimensionalize(MbD::Units(0.25, 2.0, 0.5, 1.0));
        EXPECT_EQ(-0.25, screw->pitch);
        EXPECT_EQ(1.5, limit->limit);
        EXPECT_EQ(0.0625, limit->tol);
        EXPECT_TRUE(limit->constraints->empty());
        EXPECT_TRUE(screw->constraints->empty());
    }

    TEST_F(SystemPreparation, UnsupportedContactAndInvalidScheduleFailBeforeStateConversion)
    {
        auto part = body(5.0, 1.0);
        model->addContact(MbD::ContactIJ::With());
        EXPECT_THROW(model->nondimensionalize(MbD::Units(0.5, 5.0, 10.0, 1.0)), SimulationStoppingError);
        EXPECT_EQ(State::Failed, model->preparationState());
        EXPECT_EQ(5.0, part->m);
        EXPECT_EQ(2.0, model->systemSolver->tstart);
        EXPECT_FALSE(model->physicalTime()->isFinalized());
        auto other = MbD::System::With();
        other->systemSolver->hout = 0.0;
        EXPECT_THROW(other->nondimensionalize(), SimulationStoppingError);
        EXPECT_EQ(State::Failed, other->preparationState());
        EXPECT_FALSE(other->physicalTime()->isFinalized());
    }

    TEST_F(SystemPreparation, FailedGraphIsDetachedAndFreshSIAssemblyCanSelectAgain)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
        bind(assembly);
        const auto siPart = assembly->parts->at(0);
        const auto siMarker = siPart->markerList()->at(0);
        const auto broken = MbD::ScrewJoint::With();
        broken->pitch = std::numeric_limits<double>::infinity();
        model->addJoint(broken);
        EXPECT_THROW(model->nondimensionalize(MbD::Units(0.5, 5.0, 10.0, 1.0)), SimulationStoppingError);
        ASSERT_EQ(State::Failed, model->preparationState());
        EXPECT_TRUE(model->physicalTime()->isFinalized());
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        EXPECT_THROW(dyn->activateIntegrationRoundoffAllowance(), SimulationStoppingError);
        EXPECT_FALSE(assembly->mbdSystem);
        EXPECT_FALSE(siPart->mbdObject);
        EXPECT_FALSE(siMarker->mbdObject);
        EXPECT_THROW(model->initializeLocally(), SimulationStoppingError);
        EXPECT_THROW(model->initializeGlobally(), SimulationStoppingError);
        EXPECT_THROW(model->systemSolver->runAllIC(), SimulationStoppingError);
        EXPECT_THROW(model->systemSolver->runAccIC(), SimulationStoppingError);
        EXPECT_THROW(model->systemSolver->runBasicDynamic(), SimulationStoppingError);
        EXPECT_THROW(model->systemSolver->output(), SimulationStoppingError);
        EXPECT_THROW(model->nondimensionalize(), SimulationStoppingError);

        model = MbD::System::With();
        bind(assembly);
        ASSERT_TRUE(siMarker->mbdObject);
        EXPECT_DOUBLE_EQ(0.2, model->parts->front()->m);
        model->nondimensionalize();
        ASSERT_EQ(State::Prepared, model->preparationState());
        ASSERT_TRUE(model->selectedDimensions());
        EXPECT_EQ(Source::MovingArm, model->selectedDimensions()->lengthSource());
        EXPECT_EQ(Source::Gravity, model->selectedDimensions()->timeSource());
        EXPECT_DOUBLE_EQ(0.2, model->mbdUnits->mass);
        EXPECT_DOUBLE_EQ(0.2, model->mbdUnits->length);
        EXPECT_NEAR(std::sqrt(0.2 / 9.81), model->mbdUnits->time, 1.0e-14);
        EXPECT_NEAR(1.0, model->parts->front()->m, 1.0e-14);
        EXPECT_NEAR(-1.0, model->fields->front()->gXYZ->at(1), 1.0e-14);
    }

    TEST_F(SystemPreparation, BoundLoadUsesSIClockAndConvertsForceAndTorque)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/ASMT/torsion.asmt");
        auto source = std::dynamic_pointer_cast<MbD::ASMTForceTorqueGeneral>(assembly->forcesTorques->at(0));
        ASSERT_TRUE(source);
        for (size_t i = 0; i < 3; ++i) {
            source->aFIeKe->at(i) = "time";
            source->aTIeKe->at(i) = "3.0*time";
        }
        assembly->mbdSystem = model;
        assembly->createMbD();
        auto load = model->forcesTorques->at(0);
        model->nondimensionalize(MbD::Units(0.25, 2.0, 0.5, 1.0));
        EXPECT_THROW(source->nondimensionalizeInputs(model->mbdUnits), SimulationStoppingError);
        model->mbdTimeValue(2.0);
        EXPECT_EQ(0.5 / 16.0, load->forceFunctions->front()->getformula()->getValue());
        EXPECT_EQ(1.5 / 8.0, load->torqueFunctions->front()->getformula()->getValue());
        EXPECT_EQ("time", source->aFIeKe->at(0));
    }

    class PreparedModel : public SystemPreparation
    {
    protected:
        void initializeGraph()
        {
            for (int pass = 0; pass < 8; ++pass) {
                model->initializeLocally();
                model->initializeGlobally();
                if (!model->hasChanged) break;
            }
            ASSERT_FALSE(model->hasChanged);
            model->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        }
    };

    TEST_F(PreparedModel, FailedOutputRestoresAcceptedStateBeforeRetry)
    {
        // A zero field provides a failure point after an acceleration update,
        // when both the contact parameters and multipliers have been written.
        struct Fault final : MbD::ConstantGravity {
            bool armed = false;
            void postAccICIteration() override {
                if (armed) throw SimulationStoppingError("injected acceleration failure");
            }
        };
        struct Probe final : MbD::DynIntegrator {
            std::shared_ptr<Fault> fault;
            bool singular = false, tested = false, invalidQuaternion = false;

            void interpolateAt(double time) override {
                DynIntegrator::interpolateAt(time);
                if (tested && invalidQuaternion) {
                    auto part = system->parts()->front();
                    part->setqE(MbD::FullColumn<double>::With(4, 0));
                }
                if (singular) {
                    // A unit quaternion turning the crank axis perpendicular
                    // to the revolute joint axis makes the Jacobian singular.
                    auto part = system->parts()->front();
                    auto q = part->getqE()->copy();
                    for (auto& value : *q) value = 0.5;
                    part->setqE(q);
                    preDAEOutput();
                }
            }

            std::vector<double> state() {
                auto step = std::static_pointer_cast<MbD::BasicDAEIntegrator>(integrator);
                std::vector<double> values{tout, step->t, step->h, system->system->mbdTimeValue()};
                auto append = [&](const auto& v) { values.insert(values.end(), v.begin(), v.end()); };
                append(*step->y);
                append(*step->ydot);
                append(*step->tpast);
                for (const auto& prior : *step->ypast) if (prior) append(*prior);
                for (const auto& prior : *step->ydotpast) if (prior) append(*prior);
                for (auto fill : {&DynIntegrator::fillY, &DynIntegrator::fillYdot, &DynIntegrator::fillF}) {
                    auto col = MbD::FullColumn<double>::With(neqn, 0);
                    (this->*fill)(col);
                    append(*col);
                }
                for (const auto& part : *system->parts()) {
                    append(*part->getqXddot());
                    append(*part->getqEddot());
                }
                for (const auto& frame : system->system->contactEndFrames()) {
                    append(frame->parameterAccelerations());
                }
                auto constraints = system->allConstraints();
                for (const auto& con : *constraints) {
                    values.push_back(static_cast<double>(con->iG));
                    values.push_back(con->aG);
                }
                return values;
            }

            void checkForOutputThrough(double t) override {
                if (!tested && t >= tout && tout > tstart + hout) {
                    tested = true;
                    const auto accepted = state();
                    singular = !fault && !invalidQuaternion;
                    if (fault) fault->armed = true;
                    try {
                        DynIntegrator::checkForOutputThrough(t);
                        FAIL() << "Expected output recovery failure";
                    } catch (const SimulationStoppingError& ex) {
                        const auto expected = invalidQuaternion ? "quaternion" :
                            (singular ? "Singular" : "injected");
                        EXPECT_NE(std::string(ex.what()).find(expected),
                                  std::string::npos);
                    }
                    singular = false;
                    invalidQuaternion = false;
                    if (fault) fault->armed = false;
                    EXPECT_EQ(state(), accepted);
                }
                DynIntegrator::checkForOutputThrough(t);
            }
        };

        for (const std::string name : {"rotatingCrank", "camfollower_contact", "pointPendulumRevJt_XZ"}) {
            SCOPED_TRACE(name);
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
            assembly->simulationParameters->tend = 0.16;
            assembly->simulationParameters->hout = 0.04;
            bind(assembly);
            auto dyn = std::make_shared<Probe>();
            dyn->initialize();
            dyn->invalidQuaternion = name == "pointPendulumRevJt_XZ";
            if (name == "camfollower_contact") {
                dyn->fault = std::make_shared<Fault>();
                dyn->fault->initialize();
                dyn->fault->gXYZ = column({0, 0, 0});
                model->addGravity(dyn->fault);
            }
            model->nondimensionalize();
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            auto solver = model->systemSolver;
            solver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            solver->basicIntegrator = dyn;
            dyn->setSystem(solver.get());
            dyn->run();
            model->externalSystem->postMbDrun();
            ASSERT_TRUE(dyn->tested);
            ASSERT_EQ(assembly->times->size(), 6u);
            for (size_t i = 1; i <= 5; ++i)
                EXPECT_NEAR(assembly->times->at(i), 0.04*(i-1), 1.0e-13);
        }
    }

    TEST(ContactScaling, NativeParametersAndSpatialDerivativesThroughThirdOrder)
    {
        const MbD::Units units(0.5, 3.0, 4.0, 1.0);
        const auto circle = MbD::CircleContactGeometry(8.0).nondimensionalized(units);
        const auto ellipse = MbD::EllipseContactGeometry(8.0, 12.0).nondimensionalized(units);
        for (const auto& profile : {circle, ellipse}) {
            const double b = profile == circle ? 2.0 : 3.0;
            const double s = 7.25, c = std::cos(s), t = std::sin(s);
            const auto e = profile->evaluate({s});
            EXPECT_EQ(e.position, (MbD::ContactVector{2.0*c, b*t, 0.0}));
            EXPECT_EQ(e.first[0], (MbD::ContactVector{-2.0*t, b*c, 0.0}));
            EXPECT_EQ(e.second[0][0], (MbD::ContactVector{-2.0*c, -b*t, 0.0}));
            EXPECT_EQ(e.third[0][0][0], (MbD::ContactVector{2.0*t, -b*c, 0.0}));
        }
        using Line = MbD::LineContactGeometry;
        const Line line(Line::Points{{4.0,8.0,0.0},{16.0,24.0,0.0}});
        const auto e = line.nondimensionalized(units)->evaluate({2.0});
        EXPECT_EQ(e.position, (MbD::ContactVector{7.0,10.0,0.0}));
        EXPECT_EQ(e.first[0], (MbD::ContactVector{3.0,4.0,0.0}));
        EXPECT_EQ(line.evaluate({2.0}).position, (MbD::ContactVector{28.0,40.0,0.0}));
        const Line legacy({1.0,2.0,0.0},{3.0,4.0,0.0});
        EXPECT_EQ(legacy.nondimensionalized(units)->evaluate({5.0}).position,
                  (MbD::ContactVector{1.0,1.5,0.0}));
    }

    TEST(ContactScaling, SplineKnotsAndPeriodicExtensionStayInNativeCoordinates)
    {
        const MbD::Units units(1.0, 1.0, 4.0, 1.0);
        const std::vector<double> knots{0.0,0.2,0.4,0.6,0.8,1.0};
        std::vector<MbD::ContactVector> points;
        for (double s : knots) points.push_back({4.0*s,4.0*(1.0 + s*s),0.0});
        const MbD::SplineContactGeometry open(5, knots, points);
        const auto scaled = open.nondimensionalized(units);
        for (double s : {0.0,0.37,1.0}) {
            const auto e = scaled->evaluate({s});
            EXPECT_NEAR(e.position[1], 1.0 + s*s, 2.0e-12);
            EXPECT_NEAR(e.first[0][1], 2.0*s, 2.0e-11);
            EXPECT_NEAR(e.second[0][0][1], 2.0, 2.0e-10);
            EXPECT_NEAR(e.third[0][0][0][1], 0.0, 2.0e-9);
        }
        EXPECT_THROW(scaled->evaluate({1.1}), SimulationStoppingError);
        const MbD::SplineContactGeometry closed(3, {0.0,1.0,2.0,3.0},
            {{0.0,0.0,0.0},{4.0,0.0,0.0},{4.0,4.0,0.0},{0.0,0.0,0.0}});
        const auto cyclic = closed.nondimensionalized(units);
        EXPECT_EQ(cyclic->evaluate({-2.0}).position, (MbD::ContactVector{1.0,0.0,0.0}));
        EXPECT_EQ(closed.evaluate({1.0}).position, (MbD::ContactVector{4.0,0.0,0.0}));
        EXPECT_NEAR(cyclic->evaluate({3.25}).third[0][0][0][0],
                    closed.evaluate({0.25}).third[0][0][0][0]/4.0, 1.0e-12);
    }

    TEST_F(PreparedModel, SeparatedContactConvertsBothSnapshotsAndUnattachedFramesOnlyOnce)
    {
        auto part = body(5.0, 1.0);
        auto ground = model->asmFrame->createMarkerFrame("ground");
        model->asmFrame->addMarkerFrame(ground);
        ground->rpmp->at(0) = 8.0;
        auto moving = part->partFrame->createMarkerFrame("moving");
        part->partFrame->addMarkerFrame(moving);
        const auto source = std::make_shared<MbD::CircleContactGeometry>(8.0);
        auto i = MbD::EndFrames::With(ground, source, {0.0});
        auto j = MbD::EndFrames::With(moving, source, {std::numbers::pi});
        auto spare = MbD::EndFrames::With(ground, source, {0.0});
        auto contact = MbD::IntermittentCVCVContact::WithSeparated(i, j);
        model->addContact(contact);
        ASSERT_TRUE(model->contactEndFrames().empty());
        i->setParameterRates({6.0});
        i->setParameterAccelerations({-8.0});
        i->postPosIC();
        i->setParameters({std::numbers::pi/2.0});
        i->setParameterRates({-4.0});
        i->setParameterAccelerations({12.0});
        model->nondimensionalize(MbD::Units(0.5, 5.0, 4.0, 1.0));
        EXPECT_EQ(8.0, source->evaluate({0.0}).position[0]);
        EXPECT_EQ(2.0, spare->parameterScales().at(0));
        EXPECT_EQ(2.0, j->parameterScales().at(0));
        EXPECT_EQ(SIZE_MAX, i->parameterIndex());
        EXPECT_EQ(-2.0, i->parameterRates().at(0));
        EXPECT_EQ(3.0, i->parameterAccelerations().at(0));
        expectComponents(i->rmem, {0.0,2.0,0.0});
        ASSERT_NO_FATAL_FAILURE(initializeGraph());
        expectComponents(i->rOeO, {2.0,2.0,0.0});
        i->restoreAcceptedState();
        EXPECT_EQ(0.0, i->parameters().at(0));
        EXPECT_EQ(3.0, i->parameterRates().at(0));
        EXPECT_EQ(-2.0, i->parameterAccelerations().at(0));
        expectComponents(i->rOeO, {4.0,0.0,0.0});
        EXPECT_THROW(model->nondimensionalize(), SimulationStoppingError);
    }

    TEST_F(PreparedModel, CamContactUsesOriginalSIForSelectionAndPreservesASMTGeometry)
    {
        for (bool automatic : {false,true}) {
            SCOPED_TRACE(automatic);
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/camfollower_contact.asmt");
            const auto source = assembly->partNamed("/CamFollower/Follower")->refCurves->at(0);
            const auto marker = std::dynamic_pointer_cast<MbD::ASMTCurveMarker>(source->markers->at(0));
            ASSERT_TRUE(marker);
            bind(assembly);
            const auto contact = model->contacts->at(0);
            const auto cam = contact->geteFrmI(), line = contact->geteFrmJ();
            const auto original = line->contactGeometry();
            if (automatic) model->nondimensionalize();
            else model->nondimensionalize(MbD::Units());
            const double length = model->mbdUnits->length;
            if (automatic) {
                EXPECT_NEAR(0.699182647940765, length, 1.0e-12);
                EXPECT_NEAR(2.0/std::numbers::pi, model->mbdUnits->time, 1.0e-12);
            } else EXPECT_DOUBLE_EQ(1.0, length);
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            EXPECT_EQ(line, contact->geteFrmJ());
            EXPECT_EQ(0.5, line->parameters().at(0));
            EXPECT_NEAR(2.0, line->parameterScales().at(0)*length, 1.0e-12);
            EXPECT_NEAR(0.5, cam->rmem->at(1)*length, 1.0e-12);
            EXPECT_NEAR(1.0, cam->parameterScales().at(0)*length, 1.0e-12);
            EXPECT_EQ(2.0, original->evaluate({0.5}).first[0][0]);
            EXPECT_EQ(-1.0, source->linePoints.first[0]);
            EXPECT_EQ(1.0, source->linePoints.second[0]);
            EXPECT_EQ(0.5, marker->parameter);
        }
    }

    TEST_F(PreparedModel, MaintainedCamContactMatchesFollowerMotionAndNormalReaction)
    {
        constexpr double omega = std::numbers::pi/2.0, mass = 1.0, gravity = 9.81;
        constexpr double a = 1.0, b = 0.5, difference = a*a - b*b;
        for (double maxStep : {0.01, 0.005}) for (bool automatic : {false, true}) {
            SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " hmax=" << maxStep);
            model = MbD::System::With();
            const auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/camfollower_contact.asmt");
            const auto follower = assembly->partNamed("/CamFollower/Follower");
            const auto cam = assembly->partNamed("/CamFollower/Cam");
            const auto contact = std::dynamic_pointer_cast<MbD::ASMTCVCVContact>(
                assembly->constraintSets->at(0));
            ASSERT_TRUE(follower && cam && contact);
            const auto schedule = assembly->simulationParameters;
            schedule->hmax = maxStep;
            bind(assembly);
            if (automatic) {
                model->nondimensionalize();
                ASSERT_TRUE(model->selectedDimensions());
                EXPECT_EQ(Source::Drive, model->selectedDimensions()->timeSource());
                EXPECT_NEAR(1.0/omega, model->mbdUnits->time, 1.0e-12);
                EXPECT_NE(1.0, model->mbdUnits->force);
            } else model->nondimensionalize(MbD::Units());
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            model->systemSolver->runBasicDynamic();
            model->externalSystem->postMbDrun();

            EXPECT_DOUBLE_EQ(maxStep, schedule->hmax);
            ASSERT_EQ(102u, assembly->times->size());
            ASSERT_EQ(assembly->times->size(), contact->cFIO->size());
            ASSERT_EQ(assembly->times->size(), follower->ys->size());
            double peakY = 0.0, peakV = 0.0, peakA = 0.0, peakForce = 0.0;
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                const double t = 0.04*(i - 1);
                SCOPED_TRACE(t);
                EXPECT_NEAR(t, assembly->times->at(i), 1.0e-12);
                // The flat follower touches the highest point of the rotating ellipse.
                const double s = std::sin(omega*t), c = std::cos(omega*t);
                const double y = std::hypot(a*s, b*c);
                const double v = difference*omega*s*c/y;
                const double acc = (difference*omega*omega*(c*c - s*s) - v*v)/y;
                const double normal = mass*(gravity + acc);
                // ASMT records the force on marker I (cam), opposite the follower reaction.
                const auto force = contact->cFIO->at(i);
                ASSERT_TRUE(force);
                EXPECT_GT(-force->at(1), 0.0);
                EXPECT_NEAR(-normal, force->at(1), 2.0e-3);
                EXPECT_NEAR(0.0, force->at(0), 1.0e-6);
                EXPECT_NEAR(0.0, force->at(2), 1.0e-6);
                EXPECT_NEAR(omega, cam->omezs->at(i), 2.0e-5);
                EXPECT_NEAR(0.0, follower->xs->at(i), 1.0e-8);
                EXPECT_NEAR(y, follower->ys->at(i), 2.0e-6);
                EXPECT_NEAR(v, follower->vys->at(i), 2.0e-5);
                EXPECT_NEAR(acc, follower->ays->at(i), 2.0e-3);
                regression::recordMaximum(peakY, std::abs(follower->ys->at(i) - y));
                regression::recordMaximum(peakV, std::abs(follower->vys->at(i) - v));
                regression::recordMaximum(peakA, std::abs(follower->ays->at(i) - acc));
                regression::recordMaximum(peakForce, std::abs(force->at(1) + normal));
            }
            std::ostringstream report;
            report << "Cam contact automatic=" << automatic << " hmax=" << maxStep
                   << " peak SI errors y=" << peakY << " v=" << peakV
                   << " a=" << peakA << " force=" << peakForce;
            std::cout << report.str() << '\n';
        }
    }

    TEST_F(SystemPreparation, ContactRateOverflowFailsBeforeChangingTheGraph)
    {
        auto ground = model->asmFrame->createMarkerFrame("ground");
        model->asmFrame->addMarkerFrame(ground);
        const auto source = std::make_shared<MbD::CircleContactGeometry>(8.0);
        auto first = MbD::EndFrames::With(ground, source, {0.0});
        auto second = MbD::EndFrames::With(ground, source, {0.0});
        second->setParameterRates({std::numeric_limits<double>::max()});
        second->postPosIC();
        second->setParameterRates({1.0});
        EXPECT_THROW(model->nondimensionalize(MbD::Units(2.0, 5.0, 4.0, 1.0)), SimulationStoppingError);
        EXPECT_EQ(State::Failed, model->preparationState());
        EXPECT_EQ(source, first->contactGeometry());
        EXPECT_EQ(source, second->contactGeometry());
        EXPECT_EQ(1.0, second->parameterRates().at(0));
        EXPECT_EQ(2.0, model->systemSolver->tstart);
        EXPECT_FALSE(model->physicalTime()->isFinalized());
    }

    TEST_F(PreparedModel, RotatingBodyPreservesMomentumEnergyWeightAndSIOutput)
    {
        // Change one base scale at a time, then combine all three.
        for (const auto& units : {MbD::Units(), MbD::Units(0.5, 1.0, 1.0, 1.0),
                 MbD::Units(1.0, 5.0, 1.0, 1.0), MbD::Units(1.0, 1.0, 10.0, 1.0),
                 MbD::Units(0.5, 5.0, 10.0, 1.0)}) {
            const double T = units.time, M = units.mass, L = units.length;
            SCOPED_TRACE(testing::Message() << "T=" << T << " M=" << M << " L=" << L);
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::With();
            auto source = MbD::ASMTPart::With();
            source->setName("rotor");
            assembly->addPart(source);
            source->setPosition3D(10.0, 0.0, 0.0);
            source->setVelocity3D(20.0, 0.0, 0.0);
            source->setOmega3D(0.0, 0.0, 2.0);
            source->principalMassMarker->setMass(5.0);
            source->principalMassMarker->setMomentOfInertias(500.0, 500.0, 500.0);
            assembly->constantGravity->setg(40.0, 0.0, 0.0);
            auto schedule = assembly->simulationParameters;
            schedule->tstart = 2.0;
            schedule->tend = 2.5;
            schedule->hout = 0.125;
            schedule->hmin = 0.001;
            schedule->hmax = 0.25;
            schedule->seterrorTol(1.0e-10);
            assembly->geoTime()->setValue(7.5);
            bind(assembly);
            model->nondimensionalize(units);
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            const auto solver = model->systemSolver;
            EXPECT_EQ(2.0 / T, model->mbdTimeValue());
            EXPECT_EQ(2.0, model->physicalTime()->getValue());
            EXPECT_EQ(7.5, assembly->geoTime()->getValue());
            EXPECT_EQ(2.5 / T, solver->tend);
            EXPECT_EQ(0.125 / T, solver->hout);
            EXPECT_EQ(0.001 / T, solver->hmin);
            EXPECT_EQ(0.25 / T, solver->hmax);
            for (double tol : {solver->errorTolPosKine, solver->errorTolAccKine,
                               solver->corAbsTol, solver->corRelTol, solver->intAbsTol, solver->intRelTol})
                EXPECT_EQ(1.0e-10, tol);
            auto part = model->parts->at(0);
            expectComponents(part->qX(), {10.0/L, 0.0, 0.0});
            expectComponents(part->qXdot(), {20.0*T/L, 0.0, 0.0});
            expectComponents(part->omeOpO(), {0.0, 0.0, 2.0*T});
            auto momentum = part->mX->timesFullColumn(part->qXdot());
            expectComponents(momentum->times(M*L/T), {100.0, 0.0, 0.0});
            EXPECT_NEAR(1000.0, part->aJ->at(2) * part->omeOpO()->at(2) * M*L*L/T, 1.0e-10);
            const auto ed = part->qEdot();
            const double kinetic = 0.5 * (part->qXdot()->dot(momentum) +
                ed->dot(part->mE->timesFullColumn(ed)));
            // 1000.0 J of translation and 1000.0 J of rotation.
            EXPECT_NEAR(2000.0, kinetic * M*L*L/(T*T), 1.0e-10);
            part->iqX(0);
            auto weight = column({0.0, 0.0, 0.0});
            model->fields->front()->fillAccICIterError(weight);
            expectComponents(weight->times(M*L/(T*T)), {200.0, 0.0, 0.0});

            // Supply the analytical acceleration after postInput resets the initial guess.
            part->setqXddot(column({40.0*T*T/L, 0.0, 0.0}));
            part->setqEddot(column({0.0, 0.0, 0.0, -T*T}));
            assembly->updateFromMbD();
            ASSERT_EQ(1u, assembly->times->size());
            EXPECT_EQ(2.0, assembly->times->front());
            EXPECT_EQ(2.0, assembly->geoTime()->getValue());
            EXPECT_EQ(10.0, source->xs->at(0));
            EXPECT_EQ(20.0, source->vxs->at(0));
            EXPECT_EQ(40.0, source->axs->at(0));
            EXPECT_EQ(2.0, source->omezs->at(0));
            EXPECT_EQ(5.0, source->principalMassMarker->mass);
            EXPECT_EQ(500.0, source->principalMassMarker->momentOfInertias->at(2));
            expectComponents(assembly->constantGravity->getg(), {40.0, 0.0, 0.0});
            EXPECT_EQ(2.0, schedule->tstart);
            EXPECT_EQ(0.125, schedule->hout);
        }
    }

    TEST_F(PreparedModel, PendulumAccelerationEquationsAndJointReactions)
    {
        struct Case { const char* name; double M, L, T; bool automatic; };
        for (const auto& [name, M, L, T, automatic] : {
                 Case{"identity", 1.0, 1.0, 1.0, false},
                 Case{"prescribed", 2.0, 0.5, 0.25, false},
                 Case{"automatic", 0.2, 0.2, std::sqrt(0.2/9.81), true}}) {
            SCOPED_TRACE(name);
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
            auto source = assembly->parts->at(0);
            source->setOmega3D(0.0, 0.0, 2.0);
            bind(assembly);
            if (automatic) model->nondimensionalize();
            else model->nondimensionalize(MbD::Units(T, M, L, 1.0));
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            const auto part = model->parts->at(0);
            const auto joint = model->joints->at(0);
            ASSERT_EQ(5u, joint->constraints->size());
            const auto constraints = model->allConstraints();
            ASSERT_EQ(6u, constraints->size());
            for (const auto& row : *constraints) EXPECT_NEAR(0.0, row->aG, 1.0e-12);
            expectComponents(part->qX(), {0.2/L, 0.0, 0.0});
            expectComponents(part->qXdot(), {0.0, 0.4*T/L, 0.0});
            expectComponents(part->qEdot(), {0.0, 0.0, T, 0.0});
            model->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->preAccIC(); });
            part->iqX(0);
            part->iqE(3);
            size_t n = 7;
            for (auto& row : *constraints) row->iG = n++;
            model->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->useEquationNumbers(); });
            auto matrix = std::make_shared<MbD::SparseMatrix<double>>(n, n);
            model->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { item->fillAccICIterJacob(matrix); });
            // For the horizontal arm, rotating the body about z moves the pivot
            // along -y. The quaternion vector increment is half the rotation.
            const auto yRow = joint->constraints->at(1)->iG;
            EXPECT_NEAR(1.0, matrix->at(yRow)->at(1), 1.0e-12);
            EXPECT_NEAR(-0.4/L, matrix->at(yRow)->at(5), 1.0e-12);
            EXPECT_NEAR(-0.4/L, matrix->at(5)->at(yRow), 1.0e-12);
            EXPECT_NEAR(-0.2/M, matrix->at(1)->at(1), 1.0e-12);

            // At the horizontal pose a = (-r omega^2, -g, 0), alpha = -g/r.
            // The pivot supplies the centripetal force on the mass.
            const double force = M*L/(T*T), torque = force*L;
            part->setqXddot(column({-0.8*T*T/L, -9.81*T*T/L, 0.0}));
            part->setqEddot(column({0.0, 0.0, -24.525*T*T, -T*T}));
            joint->constraints->at(0)->lam = -0.16/force;
            // Balance the radial quaternion gradient of the pivot force.
            part->partFrame->aGeu->lam = -0.032/torque;
            const auto residual = [&] {
                auto result = MbD::FullColumn<double>::With(n, 0.0);
                model->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { item->fillAccICIterError(result); });
                return result;
            };
            auto balanced = residual();
            for (size_t i = 0; i < n; ++i)
                EXPECT_NEAR(0.0, balanced->at(i), 1.0e-12) << "equation " << i;
            // A known acceleration perturbation must violate both balance and the joint.
            part->qXddot()->at(1) += 0.5*T*T/L;
            auto shifted = residual();
            EXPECT_NEAR(-0.1, shifted->at(1)*force, 1.0e-12);
            EXPECT_NEAR(0.5, shifted->at(yRow)*L/(T*T), 1.0e-12);
            part->qXddot()->at(1) = -9.81*T*T/L;
            assembly->updateFromMbD();
            expectComponents(source->acceleration3D, {0.0, 0.0, 0.0});
            expectComponents(source->alpha3D, {0.0, 0.0, -49.05});
            auto reported = assembly->joints->at(0);
            expectComponents(reported->cFIO->back(), {0.16, 0.0, 0.0});
            expectComponents(reported->cTIO->back(), {0.0, 0.0, 0.0});
            // A separate unit probe for the dimensionless zI dot xJ constraint.
            joint->constraints->at(3)->lam = 0.75/torque;
            reported->updateFromMbD();
            expectComponents(reported->cTIO->back(), {0.0, 0.75, 0.0});
        }
    }

    TEST_F(PreparedModel, AutomaticDriveScalePreservesSIWaveAndSolverDerivatives)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/ASMT/coastharbor2.asmt");
        bind(assembly);
        const auto drive = model->motions->at(0);
        const auto siWave = drive->dispIJIBlks->at(2);
        model->nondimensionalize();
        ASSERT_TRUE(model->selectedDimensions());
        ASSERT_EQ(Source::Drive, model->selectedDimensions()->timeSource());
        const double omega = 2.0 * std::numbers::pi;
        const double T = 1.0 / omega;
        const double L = model->mbdUnits->length;
        EXPECT_NEAR(T, model->mbdUnits->time, 1.0e-12);
        ASSERT_NO_FATAL_FAILURE(initializeGraph());
        const auto frame = std::dynamic_pointer_cast<MbD::EndFramet>(drive->geteFrmI());
        ASSERT_TRUE(frame);
        ASSERT_TRUE(frame->rmemBlks && frame->prmemptBlks && frame->pprmemptptBlks);
        EXPECT_EQ(siWave, drive->dispIJIBlks->at(2));
        // Evaluate the installed expressions directly, without advancing an integrator.
        for (double seconds : {0.0, 0.125, 0.25, 0.5}) {
            SCOPED_TRACE(seconds);
            model->mbdTimeValue(seconds / T);
            const double z = 0.1 * std::sin(omega * seconds);
            const double speed = 0.1 * omega * std::cos(omega * seconds);
            EXPECT_NEAR(z, siWave->getValue(), 1.0e-12);
            EXPECT_NEAR(z, L * frame->rmemBlks->at(2)->getValue(), 1.0e-12);
            EXPECT_NEAR(speed, L/T * frame->prmemptBlks->at(2)->getValue(), 1.0e-11);
            EXPECT_NEAR(-omega*omega*z, L/(T*T) * frame->pprmemptptBlks->at(2)->getValue(), 1.0e-10);
        }
    }

    TEST(CenterOfMassVelocity, RotatedOffsetIsIndependentOfWorldPosition)
    {
        auto body = MbD::ASMTPart::With();
        body->setRotationMatrix(0,-1,0, 1,0,0, 0,0,1);
        body->principalMassMarker->setPosition3D(0.375, -0.25, 0.125);
        body->setVelocity3D(1.0, -0.5, 0.25);
        body->setOmega3D(2.0, -3.0, 4.0);
        // A quarter turn about Z gives the world offset (1/4, 3/8, 1/8).
        // The rotational contribution is (-15/8, 3/4, 3/2) m/s.
        for (double shift : {0.0, 2.0, 1.0e6, -1.0e16, 1.0e16}) {
            SCOPED_TRACE(shift);
            body->setPosition3D(shift, -shift, shift);
            const auto velocity = body->vOcmO();
            EXPECT_EQ(velocity->at(0), -0.875);
            EXPECT_EQ(velocity->at(1), 0.25);
            EXPECT_EQ(velocity->at(2), 1.75);
        }
    }

    TEST(CenterOfMassVelocity, TranslationPreservesSmallAndCancellingComponents)
    {
        auto body = MbD::ASMTPart::With();
        body->setRotationMatrix(1,0,0, 0,1,0, 0,0,1);
        body->setOmega3D(0.0, 0.0, 1.0);
        constexpr double small = 0x1p-50;
        for (double shift : {0.0, 16.0, -16.0, 1.0e16}) {
            SCOPED_TRACE(shift);
            body->setPosition3D(shift, 0.0, 0.0);
            // Spin is (-1, small, 0). The X component cannot set the Y tolerance.
            body->principalMassMarker->setPosition3D(small, 1.0, 0.0);
            body->setVelocity3D(0.0, 0.0, 0.0);
            EXPECT_EQ(body->vOcmO()->at(1), small);
            body->setVelocity3D(0.0, 1.0, 0.0);
            EXPECT_EQ(body->vOcmO()->at(1), 1.0 + small);

            // A small residual after addition needs its own error bound.
            body->principalMassMarker->setPosition3D(0.1, 1.0, 0.0);
            body->setVelocity3D(0.0, -0.1 - small, 0.0);
            EXPECT_EQ(body->vOcmO()->at(1), -small);
            body->setVelocity3D(0.0, -0.1, 0.0);
            EXPECT_EQ(body->vOcmO()->at(1), 0.0);
        }
    }

    TEST(CenterOfMassVelocity, TranslatedFreeSpinPreservesTransverseTrajectory)
    {
        constexpr double offset = 0.001, omega = 100.0;
        for (auto mode : {MbD::ScalingMode::Identity, MbD::ScalingMode::Automatic}) {
            for (double x : {0.0, 1.0e6, 1.0e9, 1.0e13, 1.0e14}) {
                SCOPED_TRACE(testing::Message() << "mode=" << static_cast<int>(mode) << " x=" << x);
                auto assembly = MbD::ASMTAssembly::With();
                assembly->setName("spin");
                auto body = MbD::ASMTPart::With();
                body->setName("rotor");
                assembly->addPart(body);
                body->setPosition3D(x, 0.0, 0.0);
                body->setVelocity3D(0.0, 0.0, 0.0);
                body->setOmega3D(0.0, 0.0, omega);
                auto center = body->principalMassMarker;
                center->setMass(1.0);
                center->setMomentOfInertias(0.001, 0.001, 0.001);
                center->setPosition3D(offset, 0.0, 0.0);
                EXPECT_DOUBLE_EQ(body->vOcmO()->at(1), 0.1);
                assembly->constantGravity->setg(0.0, 0.0, 0.0);
                auto schedule = assembly->simulationParameters;
                schedule->tstart = 0.0;
                schedule->tend = 0.001;
                schedule->hout = 0.00025;
                schedule->seterrorTol(1.0e-10);
                assembly->runScheduled(MbD::ScheduledAnalysis::Dynamic, mode);
                ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                ASSERT_EQ(assembly->times->size(), 6u);
                EXPECT_NEAR(body->vys->at(1), 0.0, 1.0e-14);
                // The center moves uniformly in Y while the origin rotates
                // around it. Y remains resolvable even when X loses the offset.
                for (size_t i = 1; i < assembly->times->size(); ++i) {
                    const double angle = omega * assembly->times->at(i);
                    EXPECT_NEAR(body->ys->at(i), offset * (angle - std::sin(angle)), 1.0e-11);
                }
            }
        }
    }

    TEST(StartupConstraints, VelocityJacobianIncludesMixedAndExplicitTimeTerms)
    {
        // G = x*y + t*x at x=2, y=3, t=1 and rates (5,7).
        // V = (y+t)*xdot + x*ydot + x = 36. At fixed rates Vq = (8,5).
        for (double coefficient : {-4.0, 4.0}) {
            auto matrix = std::make_shared<MbD::SparseMatrix<double>>(2, 2);
            matrix->atijput(0, 0, 4.0);
            matrix->atijput(0, 1, 2.0);
            const auto rates = std::make_shared<MbD::FullColumn<double>>(
                std::initializer_list<double>{5.0, 7.0});
            const double scale = 0.5 / coefficient;
            MbD::ConstraintRate row(matrix, 0, rates, scale);
            const auto one = MbD::FullMatrix<double>::With({{1.0}});
            row.block(0, 1, one, true);
            row.timePartial(0, one->at(0));
            row.explicitRate = 2.0;
            EXPECT_DOUBLE_EQ(row.residual(8.0, 0.5), 4.0 + scale * 36.0);
            EXPECT_DOUBLE_EQ(matrix->at(0)->at(0), 4.0 + scale * 8.0);
            EXPECT_DOUBLE_EQ(matrix->at(0)->at(1), 2.0 + scale * 5.0);
        }
    }

    TEST_F(SystemPreparation, StartupGuardRejectsDriftEvenWithZeroBlendedResidual)
    {
        using Column = MbD::FullColumn<double>;
        struct TrialDynamics final : MbD::DynIntegrator {
            double gap = 0.0;
            void fillF(MbD::FColDsptr residual) override { residual->at(neqn - 1) = gap; }
            void fillpFpy(MbD::SpMatDsptr) override {}
            void fillpFpydot(MbD::SpMatDsptr) override {}
        } dynamics;
        auto part = body(1.0, 1.0);
        auto drive = MbD::PrescribedMotion::With("drive");
        drive->connectsItoJ(endpoint(model->asmFrame, 0.0), endpoint(part->partFrame, 0.0));
        model->addMotion(drive);
        model->nondimensionalize(MbD::Units());
        dynamics.initialize();
        dynamics.setSystem(model->systemSolver.get());
        dynamics.assignEquationNumbers();
        part->useEquationNumbers();
        part->mX = Inertia::With(3, 1.0);
        part->mE = MbD::FullMatrix<double>::With(4, 4);
        const size_t n = dynamics.neqn;
        ASSERT_EQ(n, 15u);
        dynamics.preFirstStep();
        auto step = MbD::NormalBasicDAEIntegrator::With();
        step->setSystem(&dynamics);
        step->istep = step->iTry = 1;
        step->y = Column::With(n, 0.0);
        step->ydot = Column::With(n, 0.0);
        step->ypast->push_back(step->y);
        step->integAbsTol = step->corAbsTol = Column::With(n, 1.0e-8);
        step->integRelTol = Column::With(n, 0.0);
        step->aF = Column::With(n, 0.0);
        step->pFpy = std::make_shared<MbD::SparseMatrix<double>>(n, n);
        step->pFpydot = std::make_shared<MbD::SparseMatrix<double>>(n, n);
        step->opBDF = MbD::StableBackwardDifference::With();
        step->opBDF->order = 1;
        step->opBDF->operatorMatrix = MbD::FullMatrix<double>::With({{-1.0e20}});
        EXPECT_EQ(dynamics.startupConstraintBlend(*step, 1.0e20), 0.0);
        step->iTry = 2;
        EXPECT_EQ(dynamics.startupConstraintBlend(*step, 1.0), 0.0);
        step->corOK = true;
        step->truncError = 0.5;
        EXPECT_EQ(dynamics.startupConstraintBlend(*step, 1.0e20), 0.0);
        step->truncError = 1.5;
        auto corrector = step->newtonRaphson;
        corrector->preRun();
        corrector->initializeGlobally();
        corrector->iterNo = 0;
        corrector->dxNorms = std::make_shared<std::vector<double>>(1, 0.0);
        dynamics.gap = 2 * model->systemSolver->errorTolPosKine;
        corrector->fillY();
        EXPECT_EQ(corrector->y->at(n - 1), 0.0);
        EXPECT_FALSE(corrector->isConverged());
        dynamics.gap = 0.0;
        corrector->fillY();
        EXPECT_TRUE(corrector->isConverged());
        step->istep = 2;
        EXPECT_GT(dynamics.startupConstraintBlend(*step, 1.0e8), 0.0);
        dynamics.preFirstStep();
        EXPECT_EQ(dynamics.startupConstraintBlend(*step, 1.0e8), 0.0);
    }

    TEST_F(SystemPreparation, UndrivenRetryRequiresMeasuredAndPredictedMomentumRoundoff)
    {
        using Column = MbD::FullColumn<double>;
        auto part = body(1.0, 1.0);
        model->nondimensionalize(MbD::Units());
        auto dynamics = MbD::DynIntegrator::With();
        dynamics->setSystem(model->systemSolver.get());
        dynamics->assignEquationNumbers();
        part->useEquationNumbers();
        part->mX = Inertia::With(3, 1.0);
        part->mE = MbD::FullMatrix<double>::With(4, 4);
        auto step = std::dynamic_pointer_cast<MbD::BasicDAEIntegrator>(dynamics->integrator);
        ASSERT_TRUE(step);
        const auto n = dynamics->neqn;
        ASSERT_EQ(15u, n);
        step->istep = 1;
        step->corOK = true;
        step->truncError = 2.0;
        step->y = Column::With(n, 0.0);
        step->ypast->push_back(step->y);
        step->aF = Column::With(n, 0.0);
        step->integAbsTol = Column::With(n, 1.0);
        step->integRelTol = Column::With(n, std::numeric_limits<double>::min());
        // Four active components. The rotational row has weight 1 + 0.5*2.
        part->mE->atijput(0, 0, 1.0);
        step->integRelTol->at(part->ipX) = 0.0;
        step->integRelTol->at(part->iqX()) = 0.0;
        step->integRelTol->at(part->iqE()) = 0.0;
        step->integRelTol->at(part->ipE) = 0.5;
        step->y->at(part->ipE) = 2.0;
        step->aF->at(part->ipE+1) = 1.0e6;
        auto retry = [&](double residual, double coefficient) {
            dynamics->preFirstStep();
            step->iTry = 1;
            step->aF->at(part->ipE) = residual;
            dynamics->activateIntegrationRoundoffAllowance();
            step->iTry = 2;
            return dynamics->startupConstraintBlend(*step, coefficient);
        };
        EXPECT_EQ(0.0, retry(3.99, 1.0e20));
        EXPECT_EQ(0.0, retry(4.0, 1.0));
        EXPECT_GT(retry(-4.0, -1.0e20), 0.0);
        EXPECT_EQ(0.0, retry(0.0, 1.0e20));
    }

    TEST(StartupConstraints, LegacyTreePullerTracksAnalyticSliderWithoutRelaxingTolerance)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/legacy/TreePuller2.asmt");
        const auto settings = assembly->simulationParameters;
        ASSERT_EQ(settings->errorTol, 1.0e-8);
        assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, MbD::ScalingMode::Automatic);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_TRUE(assembly->mbdSystem->selectedDimensions());
        EXPECT_EQ(settings->intAbsTol, 1.0e-8);
        EXPECT_EQ(settings->intRelTol, 1.0e-8);
        EXPECT_EQ(settings->corAbsTol, 1.0e-8);
        EXPECT_EQ(settings->corRelTol, 1.0e-8);
        ASSERT_EQ(assembly->times->size(), 202u);
        ASSERT_EQ(assembly->parts->size(), 6u);
        // Slider 1110 measures part 7 relative to the marker 72 mm along
        // part 8's moving Z axis. Differentiate that projection independently.
        for (size_t i = 1; i < assembly->times->size(); ++i) {
            const double t = 0.01 * (i - 1);
            SCOPED_TRACE(t);
            EXPECT_NEAR(assembly->times->at(i), t, 1.0e-14);
            const auto a = std::dynamic_pointer_cast<MbD::PosVelAccData>(
                assembly->parts->at(5)->dataSeries->at(i));
            const auto b = std::dynamic_pointer_cast<MbD::PosVelAccData>(
                assembly->parts->at(4)->dataSeries->at(i));
            ASSERT_TRUE(a && b);
            const auto axis = a->aAFf->column(2);
            const auto offset = b->rFfF->minusFullColumn(a->rFfF);
            const auto velocity = b->vFfF->minusFullColumn(a->vFfF);
            const double frequency = std::numbers::pi / 2;
            EXPECT_NEAR(axis->dot(offset) - 0.072, 0.557 - 0.1 * std::sin(frequency * t), 1.0e-8);
            EXPECT_NEAR(axis->dot(velocity) + a->omeFfF->cross(axis)->dot(offset),
                        -0.1 * frequency * std::cos(frequency * t), 1.0e-8);
        }
    }

    TEST_F(SystemPreparation, MovingMarkerRejectsReuseBeforeAndAfterFrameResolution)
    {
        auto part = body(1.0, 1.0);
        auto ground = endpoint(model->asmFrame, 0.0);
        auto moving = endpoint(part->partFrame, 0.0);
        for (const auto& i : {ground, moving}) {
            const auto j = i == ground ? moving : ground;
            auto first = MbD::PrescribedMotion::With("first");
            auto second = MbD::PrescribedMotion::With("second");
            first->connectsItoJ(i, j);
            EXPECT_THROW(second->connectsItoJ(i, j), SimulationStoppingError);
            EXPECT_FALSE(second->geteFrmI());
            EXPECT_FALSE(second->geteFrmJ());
            auto sibling = i == ground ? MbD::EndFrame::With() : MbD::EndFrameq::With();
            i->getMarkerFrame()->addEndFrame(sibling);
            EXPECT_THROW(second->connectsItoJ(sibling, j), SimulationStoppingError);
            first->initializeLocally();
            ASSERT_NE(first->geteFrmI(), i);
            EXPECT_THROW(second->connectsItoJ(first->geteFrmI(), j), SimulationStoppingError);
            EXPECT_EQ(first->geteFrmJ(), j);
        }
    }

    TEST(PrescribedOutput, MovingMarkerRequiresOneJointAndOneDriveRegardlessOfName)
    {
        for (auto analysis : {MbD::ScheduledAnalysis::Kinematic, MbD::ScheduledAnalysis::Dynamic}) {
            auto assembly = MbD::ASMTAssembly::With();
            assembly->setName("shafts");
            auto shared = MbD::ASMTMarker::With();
            shared->setName("support");
            assembly->addMarker(shared);
            for (int k = 1; k <= 2; ++k) {
                auto part = MbD::ASMTPart::With();
                part->setName("shaft" + std::to_string(k));
                assembly->addPart(part);
                part->principalMassMarker->setMass(1.0);
                part->principalMassMarker->setMomentOfInertias(0.1, 0.1, 0.1);
                auto center = MbD::ASMTMarker::With();
                center->setName("center");
                part->addMarker(center);
                auto joint = MbD::ASMTRevoluteJoint::With();
                joint->setName("hinge" + std::to_string(k));
                joint->setMarkerI(shared);
                joint->setMarkerJ(center);
                assembly->addJoint(joint);
                auto drive = MbD::ASMTRotationalMotion::With();
                drive->setName("drive" + std::to_string(k));
                drive->setMotionJoint(joint->fullName(""));
                drive->setRotationZ(k == 1 ? "2*pi*time" : "4*pi*time");
                assembly->addMotion(drive);
            }
            assembly->simulationParameters->tend = 0.02;
            assembly->simulationParameters->hout = 0.01;
            const auto second = assembly->motions->back();
            auto reject = [&] {
                assembly->runScheduledWithPositionRetry(analysis, MbD::ScalingMode::Automatic);
                EXPECT_TRUE(assembly->simulationFailed());
                EXPECT_NE(assembly->simulationErrorMessage().find("support"), std::string::npos)
                    << assembly->simulationErrorMessage();
                EXPECT_TRUE(assembly->times->empty());
            };
            reject();
            second->setName("drive0");
            reject();
            assembly->motions->pop_back();
            reject(); // The other joint would silently follow the first drive.

            auto independent = MbD::ASMTMarker::With();
            independent->setName("independent");
            assembly->addMarker(independent);
            assembly->joints->back()->setMarkerI(independent);
            assembly->addMotion(second);
            assembly->runScheduledWithPositionRetry(analysis, MbD::ScalingMode::Automatic);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(assembly->times->size(), 4u);
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                EXPECT_NEAR(assembly->parts->at(0)->omezs->at(i), 2 * std::numbers::pi, 1.0e-10);
                EXPECT_NEAR(assembly->parts->at(1)->omezs->at(i), 4 * std::numbers::pi, 1.0e-10);
            }
        }
    }

    TEST(PrescribedOutput, RecoversDriveRateAndReactionWithoutChangingFreeFlight)
    {
        for (auto mode : {MbD::ScalingMode::Identity, MbD::ScalingMode::Automatic}) {
            SCOPED_TRACE(static_cast<int>(mode));
            auto assembly = MbD::ASMTAssembly::With();
            assembly->setName("mixed");
            auto driven = MbD::ASMTPart::With();
            auto freeBody = MbD::ASMTPart::With();
            driven->setName("driven");
            freeBody->setName("free");
            for (const auto& part : {driven, freeBody}) {
                assembly->addPart(part);
                part->principalMassMarker->setMass(2.0);
                part->principalMassMarker->setMomentOfInertias(0.1, 0.1, 0.1);
            }
            freeBody->setVelocity3D(1.25, 0.0, 0.0);
            assembly->constantGravity->setg(0.0, 0.0, 0.0);
            auto ground = MbD::ASMTMarker::With();
            auto center = MbD::ASMTMarker::With();
            ground->setName("ground");
            center->setName("center");
            assembly->addMarker(ground);
            driven->addMarker(center);
            auto drive = MbD::ASMTGeneralMotion::With();
            drive->setName("drive");
            drive->setMarkerI(ground);
            drive->setMarkerJ(center);
            assembly->addMotion(drive);
            for (size_t i = 0; i < 3; ++i) {
                drive->rIJI->at(i) = i == 0 ? "0.1*sin(4*time)" : "0";
                drive->angIJJ->at(i) = "0";
            }
            auto schedule = assembly->simulationParameters;
            schedule->tstart = 0.0;
            schedule->tend = 0.25;
            schedule->hout = 0.01;
            schedule->seterrorTol(1.0e-6);
            assembly->runScheduled(MbD::ScheduledAnalysis::Dynamic, mode);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(assembly->times->size(), 27u);
            ASSERT_EQ(drive->cFIO->size(), assembly->times->size());
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                const double t = (i - 1) * 0.01;
                const double acceleration = -1.6 * std::sin(4 * t);
                EXPECT_NEAR(driven->vxs->at(i), 0.4 * std::cos(4 * t), 1.0e-12);
                EXPECT_NEAR(driven->axs->at(i), acceleration, 1.0e-10);
                EXPECT_NEAR(drive->cFIO->at(i)->at(0), -2 * acceleration, 1.0e-9);
                EXPECT_NEAR(freeBody->vxs->at(i), 1.25, 1.0e-8);
                EXPECT_NEAR(freeBody->xs->at(i), 1.25 * t, 1.0e-8);
            }
        }
    }

    class FreeBodyDynamics : public PreparedModel
    {
    protected:
        void checkTrajectory(bool falling, const MbD::Units& units, double interval, double tolerance)
        {
            const double start = falling ? 0.0 : 2.0;
            const double duration = falling ? 1.0 : 0.5;
            const double initialSpeed = falling ? 0.0 : 20.0;
            const double acceleration = falling ? -9.81 : 40.0;
            SCOPED_TRACE(testing::Message() << "gravity=" << falling << " T=" << units.time
                << " M=" << units.mass << " L=" << units.length << " hout=" << interval
                << " errorTol=" << tolerance);
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::With();
            auto source = MbD::ASMTPart::With();
            source->setName("freeBody");
            assembly->addPart(source);
            source->principalMassMarker->setMass(5.0);
            source->principalMassMarker->setMomentOfInertias(500.0, 500.0, 500.0);
            source->setPosition3D(10.0, 0.0, 0.0);
            source->setVelocity3D(initialSpeed, 0.0, 0.0);
            // The positive x axis points upward for the free-fall case.
            assembly->constantGravity->setg(falling ? -9.81 : 0.0, 0.0, 0.0);
            if (!falling) {
                auto ground = MbD::ASMTMarker::With();
                auto moving = MbD::ASMTMarker::With();
                ground->setName("ground");
                moving->setName("center");
                assembly->addMarker(ground);
                source->addMarker(moving);
                auto load = MbD::ASMTForceTorqueGeneral::With();
                load->setName("axial");
                assembly->addForceTorque(load);
                load->setMarkerI(ground);
                load->setMarkerJ(moving);
                load->markerKSign = "O";
                // The input force acts on I. The free body J receives +200.0 N.
                for (size_t i = 0; i < 3; ++i) {
                    load->aFIeKe->at(i) = i == 0 ? "-200.0" : "0.0";
                    load->aTIeKe->at(i) = "0.0";
                }
            }
            auto schedule = assembly->simulationParameters;
            schedule->tstart = start;
            schedule->tend = start + duration;
            schedule->hout = interval;
            schedule->hmin = 1.0e-12;
            schedule->hmax = 0.125;
            schedule->seterrorTol(tolerance);
            bind(assembly);
            model->nondimensionalize(units);
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            // Follow the scheduled dynamic lifecycle after graph preparation.
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            model->systemSolver->runBasicDynamic();
            model->externalSystem->postMbDrun();

            const size_t count = 2 + static_cast<size_t>(duration / interval);
            ASSERT_EQ(count, assembly->times->size());
            ASSERT_EQ(count, source->xs->size());
            ASSERT_EQ(count, source->vxs->size());
            ASSERT_EQ(count, source->axs->size());
            EXPECT_EQ(start, assembly->times->at(0));
            EXPECT_EQ(10.0, source->xs->at(0));
            EXPECT_EQ(initialSpeed, source->vxs->at(0));
            EXPECT_EQ(0.0, source->axs->at(0));
            double maxPosition = 0.0, maxVelocity = 0.0, maxAcceleration = 0.0, maxEnergy = 0.0;
            constexpr double relative = 1.0e-6;
            for (size_t i = 1; i < count; ++i) {
                const double dt = (i - 1) * interval;
                SCOPED_TRACE(testing::Message() << "SI elapsed time " << dt);
                const double position = 10.0 + initialSpeed*dt + 0.5*acceleration*dt*dt;
                const double velocity = initialSpeed + acceleration*dt;
                const double x = source->xs->at(i), v = source->vxs->at(i), a = source->axs->at(i);
                EXPECT_NEAR(start + dt, assembly->times->at(i), 1.0e-12);
                EXPECT_NEAR(position, x, 1.0e-6 + relative*std::abs(position));
                EXPECT_NEAR(velocity, v, 1.0e-6 + relative*std::abs(velocity));
                EXPECT_NEAR(acceleration, a, 1.0e-5 + relative*std::abs(acceleration));
                const double gain = 2.5*(v*v - initialSpeed*initialSpeed);
                const double work = (falling ? -49.05 : 200.0)*(x - 10.0);
                EXPECT_NEAR(work, gain, 1.0e-3 + relative*std::abs(work));
                EXPECT_NEAR(0.0, source->ys->at(i), 1.0e-9);
                EXPECT_NEAR(0.0, source->zs->at(i), 1.0e-9);
                EXPECT_NEAR(0.0, source->omexs->at(i), 1.0e-9);
                EXPECT_NEAR(0.0, source->omeys->at(i), 1.0e-9);
                EXPECT_NEAR(0.0, source->omezs->at(i), 1.0e-9);
                regression::recordMaximum(maxPosition, std::abs(position-x));
                regression::recordMaximum(maxVelocity, std::abs(velocity-v));
                regression::recordMaximum(maxAcceleration, std::abs(acceleration-a));
                regression::recordMaximum(maxEnergy, std::abs(gain-work));
            }
            EXPECT_EQ(start + duration, assembly->geoTime()->getValue());
            EXPECT_EQ(start, schedule->tstart);
            EXPECT_EQ(interval, schedule->hout);
            EXPECT_EQ(5.0, source->principalMassMarker->mass);
            std::ostringstream report;
            report << std::scientific << (falling ? "Gravity" : "Axial") << " SI maxima T=" << units.time
                   << " M=" << units.mass << " L=" << units.length << " hout=" << interval
                   << " tol=" << tolerance << " x=" << maxPosition << " v=" << maxVelocity
                   << " a=" << maxAcceleration << " energy=" << maxEnergy
                   << " final x=" << source->xs->back() << " v=" << source->vxs->back()
                   << " a=" << source->axs->back();
            std::cout << report.str() << '\n';
        }

        void checkScales(bool falling)
        {
            const MbD::Units combined(0.5, 5.0, 10.0, 1.0);
            for (const auto& units : {MbD::Units(), MbD::Units(0.5, 1.0, 1.0, 1.0),
                     MbD::Units(1.0, 5.0, 1.0, 1.0), MbD::Units(1.0, 1.0, 10.0, 1.0), combined})
                ASSERT_NO_FATAL_FAILURE(checkTrajectory(falling, units, 0.125, 1.0e-10));
            ASSERT_NO_FATAL_FAILURE(checkTrajectory(falling, combined, 0.0625, 1.0e-10));
            ASSERT_NO_FATAL_FAILURE(checkTrajectory(falling, combined, 0.125, 1.0e-12));
        }
    };

    TEST_F(FreeBodyDynamics, UniformGravity)
    {
        checkScales(true);
    }

    TEST_F(FreeBodyDynamics, ConstantAxialForce)
    {
        checkScales(false);
    }

    class PendulumDynamics : public PreparedModel
    {
    protected:
        struct Errors {
            double angle = 0.0, rate = 0.0, acceleration = 0.0;
            double pivot = 0.0, bob = 0.0, force = 0.0, energy = 0.0;
        };

        void observeHistory(bool harmonic, bool finiteInertia);
        void adaptiveProjection(bool trace);

        void checkSwing(bool automatic, double tolerance, size_t intervals, Errors& peak,
                        bool fromFile = false, bool highAccuracy = false)
        {
            constexpr double mass = 0.2, length = 0.2, gravity = 9.81;
            constexpr double halfPi = std::numbers::pi / 2.0;
            const double natural = std::sqrt(gravity / length);
            const MbD::ExactPendulum exact(halfPi, 0.0, natural);
            const double interval = 2.0 / intervals;
            SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " errorTol=" << tolerance
                                          << " hout=" << interval);
            model = MbD::System::With();
            auto assembly = fromFile ? MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt")
                : MbD::ASMTAssembly::pointPendulumRevJt_XY();
            const auto savedTimes = *assembly->itimes;
            if (fromFile) ASSERT_EQ(102u, savedTimes.size());
            ASSERT_FALSE(assembly->simulationParameters->highAccuracy);
            assembly->simulationParameters->highAccuracy = highAccuracy;
            const auto schedule = assembly->simulationParameters;
            schedule->seterrorTol(tolerance);
            schedule->hmin = 1.0e-12;
            schedule->hout = interval;
            bind(assembly);
            if (automatic) {
                model->nondimensionalize();
                ASSERT_TRUE(model->selectedDimensions());
                EXPECT_EQ(Source::MovingArm, model->selectedDimensions()->lengthSource());
                EXPECT_EQ(Source::Gravity, model->selectedDimensions()->timeSource());
                EXPECT_NEAR(mass, model->mbdUnits->mass, 1.0e-14);
                EXPECT_NEAR(length, model->mbdUnits->length, 1.0e-14);
                EXPECT_NEAR(1.0/natural, model->mbdUnits->time, 1.0e-14);
            } else {
                model->nondimensionalize(MbD::Units());
            }
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            model->systemSolver->runBasicDynamic();
            model->externalSystem->postMbDrun();

            const auto part = assembly->parts->at(0);
            const auto joint = assembly->joints->at(0);
            const size_t count = intervals + 2; // Input, solved initial conditions, scheduled outputs.
            EXPECT_EQ(savedTimes, *assembly->itimes);
            ASSERT_EQ(count, assembly->times->size());
            ASSERT_EQ(count, joint->cFIO->size());
            ASSERT_EQ(count, joint->cTIO->size());
            for (const auto& series : {part->xs, part->ys, part->zs, part->vxs, part->vys,
                                      part->bryxs, part->bryys, part->bryzs, part->omezs, part->alpzs})
                ASSERT_EQ(count, series->size());

            for (size_t i = 1; i < count; ++i) {
                const double seconds = (i - 1) * interval;
                SCOPED_TRACE(testing::Message() << "SI time " << seconds);
                EXPECT_NEAR(seconds, assembly->times->at(i), 1.0e-12);
                const auto ref = exact.result(seconds);
                const double x = part->xs->at(i), y = part->ys->at(i);
                const double phi = part->bryzs->at(i), omega = part->omezs->at(i);
                const double rx = length*std::cos(phi), ry = length*std::sin(phi);
                const double vx = part->vxs->at(i) - omega*ry, vy = part->vys->at(i) + omega*rx;
                // The part origin is the pivot. The point mass starts at zero potential and at rest.
                const double energy = mass*(0.5*(vx*vx + vy*vy) + gravity*(y + ry));
                const double ux = std::sin(ref.theta), uy = -std::cos(ref.theta);
                // The force reported on ground I points from the pivot toward the bob.
                const double tension = mass*(length*ref.omega*ref.omega - gravity*uy);
                const auto force = joint->cFIO->at(i);
                const auto update = [](double& maximum, double value) {
                    ASSERT_TRUE(std::isfinite(value));
                    regression::recordMaximum(maximum, std::abs(value));
                };
                update(peak.angle, std::remainder(phi - (ref.theta - halfPi), 2.0*std::numbers::pi));
                update(peak.rate, omega - ref.omega);
                update(peak.acceleration, part->alpzs->at(i) - ref.alpha);
                update(peak.pivot, std::hypot(x, y, part->zs->at(i)));
                update(peak.bob, std::hypot(x + rx - length*ux, y + ry - length*uy, part->zs->at(i)));
                update(peak.force, std::hypot(force->at(0) - tension*ux, force->at(1) - tension*uy, force->at(2)));
                update(peak.energy, energy);
                EXPECT_NEAR(0.0, part->bryxs->at(i), 1.0e-10);
                EXPECT_NEAR(0.0, part->bryys->at(i), 1.0e-10);
                // Ground torque includes the moment of the force at the displaced moving pivot.
                // Check the free couple separately from the measured constraint drift.
                const auto torque = joint->cTIO->at(i);
                EXPECT_NEAR(0.0, torque->at(0), 1.0e-10);
                EXPECT_NEAR(0.0, torque->at(1), 1.0e-10);
                EXPECT_NEAR(x*force->at(1) - y*force->at(0), torque->at(2), 1.0e-10);
                if (tolerance == 1.0e-12)
                    EXPECT_NEAR(0.0, torque->length(), 1.0e-10);
            }
            std::ostringstream report;
            report << std::scientific << "Pendulum SI maxima " << (automatic ? "automatic" : "identity")
                   << " errorTol=" << tolerance << " hout=" << interval << " angle=" << peak.angle
                   << " rate=" << peak.rate << " acceleration=" << peak.acceleration << " pivot=" << peak.pivot
                   << " bob=" << peak.bob << " force=" << peak.force << " energy=" << peak.energy;
            std::cout << report.str() << '\n';
            if (tolerance == 1.0e-12) {
                EXPECT_LT(peak.angle, 1.0e-5);
                EXPECT_LT(peak.rate, 1.0e-4);
                EXPECT_LT(peak.acceleration, 1.0e-3);
                EXPECT_LT(peak.pivot, 2.0e-6);
                EXPECT_LT(peak.bob, 4.0e-6);
                EXPECT_LT(peak.force, 1.0e-4);
                EXPECT_LT(peak.energy, 1.0e-5);
                if (automatic) {
                    constexpr double target = 1.0e-6;
                    EXPECT_LT(peak.angle, target);
                    EXPECT_LT(peak.rate / natural, target);
                    EXPECT_LT(peak.acceleration / (gravity / length), target);
                    EXPECT_LT(peak.pivot / length, target);
                    EXPECT_LT(peak.bob / length, target);
                    EXPECT_LT(peak.force / (mass * gravity), target);
                    EXPECT_LT(peak.energy / (mass * gravity * length), target);
                }
            }
        }
    };

    TEST_F(PendulumDynamics, DISABLED_NumericalHistoryBdfCost)
    {
        observeHistory(false,false);
    }

    TEST(BdfEstimator, DISABLED_CoupledTangentSplit)
    {
        using namespace BdfTangentProbe;
        // q3=q1+q2, q4=0. Independent velocity basis (1,0,1,0), (0,1,1,0).
        // Reduced mass [[6,4],[4,7]], projected load [5,2].
        auto fy = std::make_shared<Matrix>(10,10);
        auto fd = std::make_shared<Matrix>(10,10);
        for (size_t i=0; i<3; ++i) fd->atijput(i,4+i,-(2.0+i));
        fy->atijput(8,4,-1.0);
        fy->atijput(8,5,-1.0);
        fy->atijput(8,6,1.0);
        fy->atijput(9,7,2.0);
        auto d = Column::With(10,0.0);
        d->at(0)=2.0; d->at(1)=-1.0; d->at(2)=3.0; d->at(3)=7.0;
        const Blocks blocks(4,2,fy,fd);
        const auto split = blocks.split(d);
        const double expected[] = {54.0/26.0,-24.0/26.0,76.0/26.0,0.0};
        for (size_t i=0; i<4; ++i) {
            EXPECT_NEAR(split.tangent->at(i),expected[i],1.0e-13);
            d->at(i) = split.reaction->at(i);
        }
        EXPECT_LT(blocks.split(d).tangent->length(),1.0e-13);
        for (size_t i=0; i<4; ++i) d->at(i) = split.tangent->at(i);
        EXPECT_LT(blocks.split(d).reaction->length(),1.0e-13);
    }

    TEST_F(PendulumDynamics, DISABLED_AdaptiveProjection)
    {
        ASSERT_NO_FATAL_FAILURE(adaptiveProjection(false));
    }

    TEST_F(PendulumDynamics, DISABLED_AdaptiveSixTrace)
    {
        ASSERT_NO_FATAL_FAILURE(adaptiveProjection(true));
    }

    void PendulumDynamics::adaptiveProjection(bool trace)
    {
        using namespace ProjectedControllerProbe;
        using Clock = std::chrono::steady_clock;
        struct Quiet : std::streambuf {
            std::streambuf* previous = std::cout.rdbuf(this);
            int_type overflow(int_type c) override { return traits_type::not_eof(c); }
            std::streamsize xsputn(const char*,std::streamsize n) override { return n; }
            ~Quiet() override { std::cout.rdbuf(previous); }
        };
        constexpr double L=0.2, g=9.81, halfPi=std::numbers::pi/2.0;
        const MbD::ExactPendulum exact(halfPi,0.0,std::sqrt(g/L));
        for (bool two : {false,true}) for (int digits=trace ? 6 : 3; digits<=6; ++digits)
        for (bool automatic : {false,true}) for (bool other : {false,true}) {
            const bool projected = trace ? !other : other;
            SCOPED_TRACE(testing::Message() << two << " " << digits << " " << automatic << " " << projected);
            std::ostringstream log;
            {
                Quiet quiet;
                model = MbD::System::With();
                auto a = two ? DoublePendulumProbe::assembly() : MbD::ASMTAssembly::assemblyFromFile(
                    std::string(TEST_DATA_PATH)+"/ASMT/pointPendulumRevJt_XY.asmt");
                auto schedule = a->simulationParameters;
                schedule->setAllTolForNDigit(digits);
                schedule->tend = two ? 1.2 : 2.0;
                schedule->hout = 0.02;
                bind(a);
                if (automatic) model->nondimensionalize();
                else model->nondimensionalize(MbD::Units());
                ASSERT_NO_FATAL_FAILURE(initializeGraph());
                model->outputFor(MbD::INPUT);
                auto solver = model->systemSolver;
                solver->runAllIC();
                model->outputFor(MbD::INITIALCONDITION);
                auto dyn = std::make_shared<Controller>();
                dyn->initialize();
                dyn->projected = projected;
                dyn->trace = trace;
                solver->basicIntegrator = dyn;
                dyn->setSystem(solver.get());
                std::string status = "ok";
                const auto start = Clock::now();
                try { dyn->run(); }
                catch (const TrialLimit&) { status="trial_limit"; }
                catch (const MbD::SimulationStoppingError& error) {
                    const std::string message = error.what();
                    if (message.find("minimum")!=std::string::npos) status="minimum";
                    else if (message.find("tries")!=std::string::npos) status="tries";
                    else if (message.find("singular")!=std::string::npos) status="singular";
                    else throw;
                }
                const double seconds = std::chrono::duration<double>(Clock::now()-start).count();
                if (trace) log << dyn->records.str();
                log << std::scientific << std::setprecision(12) << (trace ? "SIX," : "ADAPT,") << two << ',' << digits
                    << ',' << automatic << ',' << projected << ',' << status << ',' << dyn->accepted
                    << ',' << dyn->trials-dyn->accepted << ',' << dyn->failedNewton << ',' << dyn->changes
                    << ',' << dyn->lastTime*model->mbdUnits->time << ',' << seconds << ',' << dyn->lastError;
                if (status=="ok") {
                    model->externalSystem->postMbDrun();
                    ASSERT_EQ(a->times->size(),two ? 62u : 102u);
                    ASSERT_GT(dyn->normal,0u);
                    ASSERT_EQ(dyn->changes>0,projected);
                    double pos=0.0, vel=0.0, acc=0.0, refinement=0.0;
                    DoublePendulumProbe::State z{},coarse{};
                    std::unique_ptr<DoublePendulumProbe::Reference> ref;
                    if (two) ref=std::make_unique<DoublePendulumProbe::Reference>(*model->parts,MbD::Units());
                    for (size_t i=1;i<a->times->size();++i) {
                        const double t=(i-1)*0.02;
                        ASSERT_NEAR(a->times->at(i),t,1.0e-12);
                        if (two && i>1) {
                            z=ref->advance(z,0.02,128);
                            coarse=ref->advance(coarse,0.02,64);
                            for (size_t j=0;j<4;++j)
                                regression::recordMaximum(refinement, std::abs(z[j]-coarse[j]));
                        }
                        const auto one=exact.result(t);
                        const auto dz=two ? ref->rate(z) : DoublePendulumProbe::State{};
                        // Position, velocity and acceleration of an offset point.
                        auto arm=[](double radius,double phi,double w,double alpha) {
                            const double x=radius*std::cos(phi),y=radius*std::sin(phi);
                            return std::array<double,6>{x,y,-w*y,w*x,-alpha*y-w*w*x,alpha*x-w*w*y};
                        };
                        for (size_t b=0;b<a->parts->size();++b) {
                            const auto part=a->parts->at(b);
                            const double radius=b ? 0.15 : L;
                            auto target=two ? arm(radius,z[b],z[b+2],dz[b+2])
                                            : arm(radius,one.theta-halfPi,one.omega,one.alpha);
                            if (b) {
                                const auto elbow=arm(0.4,z[0],z[2],dz[2]);
                                for (size_t j=0;j<6;++j) target[j]+=elbow[j];
                            }
                            const auto offset=arm(radius,part->bryzs->at(i),part->omezs->at(i),part->alpzs->at(i));
                            auto error=[&](size_t j,double x,double y) {
                                return std::hypot(x+offset[j]-target[j],y+offset[j+1]-target[j+1]);
                            };
                            const double dx=error(0,part->xs->at(i),part->ys->at(i));
                            const double dv=error(2,part->vxs->at(i),part->vys->at(i));
                            const double da=error(4,part->axs->at(i),part->ays->at(i));
                            ASSERT_TRUE(std::isfinite(dx+dv+da));
                            regression::recordMaximum(pos, dx/L);
                            regression::recordMaximum(vel, dv/std::sqrt(g*L));
                            regression::recordMaximum(acc, da/g);
                        }
                    }
                    log << ',' << pos << ',' << vel << ',' << acc << ',' << refinement;
                }
            }
            std::cout << log.str() << std::endl;
        }
    }

    TEST_F(PendulumDynamics, DISABLED_DoublePendulumProjection)
    {
        using namespace DoublePendulumProbe;
        using State = DoublePendulumProbe::State;
        using Step = MbD::NormalBasicDAEIntegrator;
        struct Monitor final : MbD::DynIntegrator {
            std::function<void(Step&)> inspect;
            void useTrialStepStats(std::shared_ptr<MbD::SolverStatistics> stats) override {
                if (auto step = std::dynamic_pointer_cast<Step>(integrator)) inspect(*step);
                DynIntegrator::useTrialStepStats(stats);
            }
        };
        for (bool automatic : {false,true}) {
            for (int scenario : {5,6,7,4,3,2}) {
                SCOPED_TRACE(testing::Message() << automatic << " scenario " << scenario);
                model = MbD::System::With();
                auto a = DoublePendulumProbe::assembly();
                auto schedule = a->simulationParameters;
                schedule->setAllTolForNDigit(3);
                schedule->orderMax = std::min(scenario,5);
                schedule->tend = 1.2;
                schedule->hout = 0.02;
                schedule->hmax = scenario==6 ? 0.01 : scenario==7 ? 0.005 : 1.0;
                bind(a);
                if (automatic) model->nondimensionalize();
                else model->nondimensionalize(MbD::Units());
                ASSERT_NO_FATAL_FAILURE(initializeGraph());
                model->outputFor(MbD::INPUT);
                auto solver = model->systemSolver;
                solver->runAllIC();
                model->outputFor(MbD::INITIALCONDITION);
                const Reference ref(*model->parts,*model->mbdUnits);
                const double T = model->mbdUnits->time;
                const auto initial = ref.rate(State{});
                EXPECT_NEAR(model->parts->at(0)->getqXddot()->at(1),ref.r*initial[2],1.0e-9);
                EXPECT_NEAR(model->parts->at(1)->getqXddot()->at(1),ref.l*initial[2]+ref.s*initial[3],1.0e-9);
                auto dyn = std::make_shared<Monitor>();
                dyn->initialize();
                solver->basicIntegrator = dyn;
                dyn->setSystem(solver.get());
                size_t count=0;
                std::ostringstream log;
                log << std::scientific << std::setprecision(12);
                dyn->inspect = [&](Step& step) {
                    if (!step.corOK) {
                        log << "DNC," << automatic << ',' << scenario << ',' << step.istep << '\n';
                        return;
                    }
                    ++count;
                    const size_t n = 7*model->parts->size(), size = dyn->neqn;
                    const auto& y = step.y;
                    auto norm = [&](const Vec& v){return step.integErrorNormFromwrt(v,y);};
                    auto fy = std::make_shared<MbD::SparseMatrix<double>>(size,size);
                    auto fd = std::make_shared<MbD::SparseMatrix<double>>(size,size);
                    dyn->fillpFpy(fy);
                    dyn->fillpFpydot(fd);
                    BdfTangentProbe::Blocks blocks(n,dyn->ncon,fy,fd);
                    const auto op = step.opBDFhigher;
                    const auto defect = op->derivativepresentpast(1,y,step.ypast)->minusFullColumn(step.ydot);
                    auto rhs = fd->timesFullColumn(defect)->negated();
                    fd->magnifySelf(op->pvdotpv());
                    auto d = MbD::GESpMatParPvMarkoFast::With()
                        ->solvewithsaveOriginal(fy->plusSparseMatrix(fd),rhs,false);
                    const auto start = step.ypast->front();
                    const auto z0 = ref.state(start), z = ref.state(y);
                    const auto fine = ref.advance(z0,step.h,64);
                    const auto target = ref.lift(fine,start);
                    const double refinement = norm(target->minusFullColumn(
                        ref.lift(ref.advance(z0,step.h,32),start)));
                    const double drift = std::abs(ref.energy(fine)-ref.energy(z0))/(ref.m*ref.r+ref.n*(ref.l+ref.s));
                    const auto actual = y->minusFullColumn(target);
                    const auto frozen = blocks.split(d);
                    const auto shift = ref.transport(z,d);
                    const auto adjusted = d->minusFullColumn(shift);
                    const auto moving = blocks.split(adjusted);
                    double H=0.0;
                    for(size_t j=1;j<=step.order+1;++j) H+=1.0/j;
                    auto fixed = d->copy(), full = d->copy();
                    for (size_t i=0; i<n; ++i) {
                        fixed->at(n+i) *= H;
                        full->at(n+i) *= H;
                        fixed->at(i) += (H-1.0)*frozen.tangent->at(i);
                        full->at(i) += (H-1.0)*(moving.tangent->at(i)+shift->at(i));
                    }
                    // Independent check by differentiating the two-angle lift
                    // along the angle and rate correction using central differences.
                    const auto dw = ref.rates(z,adjusted);
                    State direction{0,0,dw[0],dw[1]};
                    double largest = 0.0;
                    for (size_t i=0;i<2;++i) {
                        const auto e=ref.bodies[i]->iqE()+2;
                        direction[i]=2*(y->at(e+1)*d->at(e)-y->at(e)*d->at(e+1));
                        regression::recordMaximum(largest, std::abs(direction[i]));
                        regression::recordMaximum(largest, std::abs(direction[i+2]));
                    }
                    const double eps=1.0e-5/std::max(largest,1.0e-10);
                    State plus=z, minus=z;
                    for(size_t i=0;i<4;++i) {
                        plus[i]+=eps*direction[i]; minus[i]-=eps*direction[i];
                    }
                    const auto tangent = ref.lift(plus,y)->minusFullColumn(ref.lift(minus,y))->times(0.5/eps);
                    double mismatch=0.0;
                    for(size_t i=0;i<2*n;++i)
                        regression::recordMaximum(mismatch, std::abs(full->at(i)-d->at(i)-(H-1.0)*tangent->at(i)));
                    EXPECT_LT(mismatch,1.0e-9);
                    EXPECT_LT(moving.balance,1.0e-10);
                    EXPECT_LT(moving.velocityResidual,1.0e-10);
                    EXPECT_LT(moving.positionResidual,1.0e-10);
                    auto momentumNorm = [&](Vec v) {
                        auto mv=v->copy();
                        for(size_t i=n;i<size;++i) mv->at(i)=0.0;
                        return norm(mv);
                    };
                    log << "DP," << automatic << ',' << scenario << ',' << step.istep << ','
                        << step.iTry << ',' << step.order << ',' << step.tnew*T << ',' << step.h*T
                        << ',' << step.truncError << ',' << norm(actual) << ',' << norm(d)
                        << ',' << norm(fixed) << ',' << norm(full) << ',' << momentumNorm(actual)
                        << ',' << momentumNorm(fixed) << ',' << momentumNorm(full) << ',' << drift
                        << ',' << refinement << ',' << mismatch << ',' << norm(full->minusFullColumn(fixed)) << '\n';
                };
                dyn->run();
                dyn->inspect = {};
                std::cout << log.str();
                ASSERT_GT(count,0u);
                ASSERT_EQ(a->times->size(),62u);
                model->externalSystem->postMbDrun();
            }
        }
    }

    TEST_F(PendulumDynamics, DISABLED_HarmonicHistory)
    {
        ASSERT_NO_FATAL_FAILURE(observeHistory(true,false));
        ASSERT_NO_FATAL_FAILURE(observeHistory(true,true));
    }

    void PendulumDynamics::observeHistory(bool harmonic, bool finiteInertia)
    {
        using Step = MbD::NormalBasicDAEIntegrator;
        using Clock = std::chrono::steady_clock;
        using Seconds = std::chrono::duration<double>;
        struct Trial {
            size_t index, order, attempt;
            double t, h, estimate, projected;
            bool converged;
            MbD::FColDsptr start, end, correction;
            double nodeSum = 0.0, spacing = 0.0;
            MbD::FColDsptr tangent;
            double balance = 0.0, gu = 0.0, gq = 0.0;
        };
        struct Monitor final : MbD::DynIntegrator {
            bool enabled = false;
            bool measureNodes = false;
            double assembly = 0.0, solve = 0.0, total = 0.0;
            std::vector<Trial> trials;
            void useTrialStepStats(std::shared_ptr<MbD::SolverStatistics> stats) override {
                auto s = std::dynamic_pointer_cast<Step>(integrator);
                if (s) {
                    Trial trial{s->istep,s->order,s->iTry,s->t,s->h,s->truncError,0.0,
                                s->corOK,s->ypast->front(),s->y,nullptr};
                    if (enabled && s->corOK) {
                        const auto begin = Clock::now();
                        const auto high = s->opBDFhigher;
                        auto b = high->derivativepresentpast(1,s->y,s->ypast)->minusFullColumn(s->ydot);
                        auto fy = std::make_shared<MbD::SparseMatrix<double>>(neqn,neqn);
                        auto fd = std::make_shared<MbD::SparseMatrix<double>>(neqn,neqn);
                        fillpFpy(fy);
                        fillpFpydot(fd);
                        std::unique_ptr<BdfTangentProbe::Blocks> blocks;
                        if (measureNodes)
                            blocks = std::make_unique<BdfTangentProbe::Blocks>(
                                7*system->parts()->size(),ncon,fy,fd);
                        auto rhs = fd->timesFullColumn(b)->negated();
                        fd->magnifySelf(high->pvdotpv());
                        auto matrix = fy->plusSparseMatrix(fd);
                        const auto ready = Clock::now();
                        trial.correction = MbD::GESpMatParPvMarkoFast::With()
                            ->solvewithsaveOriginal(matrix,rhs,false);
                        const auto solved = Clock::now();
                        trial.projected = s->integErrorNormFromwrt(trial.correction,s->y);
                        assembly += Seconds(ready-begin).count();
                        solve += Seconds(solved-ready).count();
                        total += Seconds(Clock::now()-begin).count();
                        if (measureNodes) {
                            const auto split = blocks->split(trial.correction);
                            trial.tangent = split.tangent;
                            trial.balance = split.balance;
                            trial.gu = split.velocityResidual;
                            trial.gq = split.positionResidual;
                            trial.nodeSum = high->pvdotpv()*s->h;
                            double check = 0.0;
                            for (size_t j = 0; j <= s->order; ++j) {
                                const double d = (s->tnew-s->tpast->at(j))/s->h;
                                check += 1.0/d;
                                regression::recordMaximum(trial.spacing, std::abs(d-(j+1.0)));
                            }
                            EXPECT_NEAR(trial.nodeSum,check,1.0e-9);
                        }
                    }
                    trials.push_back(trial);
                }
                DynIntegrator::useTrialStepStats(stats);
            }
        };
        // Suppress console I/O equally for both timings. Restore even on failure.
        struct Quiet : std::streambuf {
            std::streambuf* previous = std::cout.rdbuf(this);
            int_type overflow(int_type c) override { return traits_type::not_eof(c); }
            std::streamsize xsputn(const char*, std::streamsize n) override { return n; }
            ~Quiet() override { std::cout.rdbuf(previous); }
        };
        std::ostringstream log;
        log << std::scientific << std::setprecision(12);
        for (bool automatic : {false,true}) {
            for (size_t scenario : {5,4,3,2,1,6,7}) {
                const size_t cap = std::min<size_t>(scenario,5);
                const int repeats = scenario == 5 && !harmonic ? 14 : 1;
                std::vector<Trial> control;
                bool controlStopped = false;
                for (int repeat = 0; repeat < repeats; ++repeat) {
                    for (int run = 0; run < 2; ++run) {
                        Quiet quiet;
                        const bool enabled = (repeat+run)%2 != 0;
                        SCOPED_TRACE(testing::Message() << automatic << " cap " << cap << " pair " << repeat);
                        model = MbD::System::With();
                        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                            std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
                        assembly->simulationParameters->setAllTolForNDigit(3);
                        if (finiteInertia)
                            assembly->parts->at(0)->principalMassMarker->setMomentOfInertias(
                                0.004,0.004,0.004);
                        assembly->simulationParameters->orderMax = cap;
                        if (scenario > 5)
                            assembly->simulationParameters->hmax = scenario == 6 ? 0.01 : 0.005;
                        bind(assembly);
                        if (automatic) model->nondimensionalize();
                        else model->nondimensionalize(MbD::Units());
                        ASSERT_NO_FATAL_FAILURE(initializeGraph());
                        model->outputFor(MbD::INPUT);
                        auto solver = model->systemSolver;
                        solver->runAllIC();
                        model->outputFor(MbD::INITIALCONDITION);
                        auto dyn = std::make_shared<Monitor>();
                        dyn->initialize();
                        dyn->enabled = enabled;
                        dyn->measureNodes = harmonic;
                        solver->basicIntegrator = dyn;
                        dyn->setSystem(solver.get());
                        const auto begin = Clock::now();
                        bool stopped = false;
                        try {
                            dyn->run();
                        } catch (const SimulationStoppingError& ex) {
                            if (cap == 5 || !std::string(ex.what()).starts_with(
                                "MbD: Step size is prevented from going below")) throw;
                            stopped = true;
                        }
                        const double seconds = Seconds(Clock::now()-begin).count();
                        if (run == 0) controlStopped = stopped;
                        ASSERT_EQ(stopped,controlStopped);
                        if (stopped) {
                            log << "STOPMIN," << automatic << ',' << cap << ',' << enabled << ','
                                << dyn->trials.size() << ',' << dyn->integrator->t*model->mbdUnits->time << '\n';
                        } else {
                            ASSERT_EQ(assembly->times->size(),102u);
                        }
                        if (stopped && dyn->trials.empty()) continue;
                        ASSERT_FALSE(dyn->trials.empty());
                        log << "COST," << automatic << ',' << scenario << ',' << repeat << ',' << enabled
                            << ',' << dyn->trials.size() << ',' << seconds << ',' << dyn->assembly
                            << ',' << dyn->solve << ',' << dyn->total << '\n';
                        if (control.empty()) control = dyn->trials;
                        ASSERT_EQ(control.size(),dyn->trials.size());
                        auto step = std::dynamic_pointer_cast<Step>(dyn->integrator);
                        ASSERT_TRUE(step);
                        auto part = model->parts->at(0);
                        const auto x = part->iqX(), p = part->ipX, e = part->iqE();
                        const double T = model->mbdUnits->time, R = 0.2/model->mbdUnits->length;
                        const double mR = part->m*R, J = part->aJ->at(2);
                        const double inertia = mR*R+J;
                        ASSERT_NEAR(J/(mR*R),finiteInertia ? 0.5 : 0.0,1.0e-12);
                        const auto pe = part->ipE+2;
                        const double gravity = (9.81*T*T/0.2)*(mR*R/inertia);
                        for (size_t i = 0; i < control.size(); ++i) {
                            const auto& a = dyn->trials[i];
                            const auto& c = control[i];
                            ASSERT_EQ(a.index,c.index);
                            ASSERT_EQ(a.attempt,c.attempt);
                            ASSERT_EQ(a.order,c.order);
                            ASSERT_EQ(a.t,c.t);
                            ASSERT_EQ(a.h,c.h);
                            ASSERT_EQ(a.converged,c.converged);
                            ASSERT_EQ(a.estimate,c.estimate);
                            ASSERT_EQ(a.end->minusFullColumn(c.end)->length(),0.0);
                            if (!enabled || repeat != 0) continue;
                            if (!a.converged) {
                                log << "NCOR," << automatic << ',' << scenario << ',' << a.index
                                    << ',' << a.attempt << '\n';
                                continue;
                            }
                            // Restart the physical ODE at the numerical angle and
                            // tangential momentum. The radial component is inconsistent
                            // with the fixed-length pendulum and is measured separately.
                            const double phi = std::atan2(a.start->at(x+1),a.start->at(x));
                            // atan2 wraps at the left turning point. Keep the same
                            // quaternion branch as the numerical starting state.
                            const double alignment = std::sin(phi/2.0)*a.start->at(e+2)
                                                   + std::cos(phi/2.0)*a.start->at(e+3);
                            ASSERT_NEAR(std::abs(alignment),1.0,1.0e-7);
                            const double sign = std::copysign(1.0,alignment);
                            const double tangential = std::cos(phi)*a.start->at(p+1)
                                                    -std::sin(phi)*a.start->at(p);
                            const double spin = 0.5*sign*(std::cos(phi/2.0)*a.start->at(pe)
                                                        -std::sin(phi/2.0)*a.start->at(pe+1));
                            const double w = finiteInertia ? (R*tangential+spin)/inertia : tangential/mR;
                            const double radial = (std::cos(phi)*a.start->at(p)
                                                 +std::sin(phi)*a.start->at(p+1))/mR;
                            auto reference = [&](int substeps) {
                                double q = phi, v = w;
                                const double dt = a.h/substeps;
                                auto acc = [&](double angle) { return -gravity*std::cos(angle); };
                                for (int j = 0; j < substeps; ++j) {
                                    const double k1 = acc(q), v2 = v+dt*k1/2.0;
                                    const double k2 = acc(q+dt*v/2.0), v3 = v+dt*k2/2.0;
                                    const double k3 = acc(q+dt*v2/2.0), v4 = v+dt*k3;
                                    const double k4 = acc(q+dt*v3);
                                    q += dt*(v+2.0*v2+2.0*v3+v4)/6.0;
                                    v += dt*(k1+2.0*k2+2.0*k3+k4)/6.0;
                                }
                                auto y = a.start->copy();
                                y->at(x) = R*std::cos(q);
                                y->at(x+1) = R*std::sin(q);
                                y->at(p) = -mR*std::sin(q)*v;
                                y->at(p+1) = mR*std::cos(q)*v;
                                y->at(e+2) = sign*std::sin(q/2.0);
                                y->at(e+3) = sign*std::cos(q/2.0);
                                y->at(pe) = 2.0*J*v*y->at(e+3);
                                y->at(pe+1) = -2.0*J*v*y->at(e+2);
                                return y;
                            };
                            const auto ref = reference(64);
                            const auto error = a.end->minusFullColumn(ref);
                            const double actual = step->integErrorNormFromwrt(error,a.end);
                            const double refinement = step->integErrorNormFromwrt(
                                ref->minusFullColumn(reference(32)),a.end);
                            ASSERT_TRUE(std::isfinite(actual) && std::isfinite(a.projected));
                            auto mag = [](auto y, size_t j) { return std::hypot(y->at(j),y->at(j+1)); };
                            const double ux = ref->at(x)/R, uy = ref->at(x+1)/R;
                            auto radialPart = [&](auto y) { return (ux*y->at(p)+uy*y->at(p+1))/mR; };
                            auto tangentPart = [&](auto y) { return (ux*y->at(p+1)-uy*y->at(p))/mR; };
                            if (harmonic) {
                                double H = 0.0;
                                for (size_t j = 1; j <= a.order+1; ++j) H += 1.0/j;
                                const auto& d = a.correction;
                                auto scaled = d->copy();
                                for (auto j : {x,x+1,e+2,e+3}) scaled->at(j) *= H;
                                const double qOnly = step->integErrorNormFromwrt(scaled,a.end);
                                // Scale the component tangent to the one physical
                                // degree of freedom, preserving constraint reactions.
                                const double c = a.end->at(e+3), s = a.end->at(e+2);
                                const double tx = -a.end->at(x+1)/R, ty = a.end->at(x)/R;
                                auto angular = [&](auto z) {
                                    return (R*(tx*z->at(p)+ty*z->at(p+1))+
                                            0.5*(c*z->at(pe)-s*z->at(pe+1)))/inertia;
                                };
                                const double dw = (H-1.0)*angular(d);
                                scaled->at(p) += mR*tx*dw;
                                scaled->at(p+1) += mR*ty*dw;
                                scaled->at(pe) += 2.0*J*c*dw;
                                scaled->at(pe+1) -= 2.0*J*s*dw;
                                // The geometry-specific prediction above is the oracle.
                                // Construct the independent estimate from the DAE blocks.
                                auto general = d->copy();
                                const size_t n = a.tangent->size();
                                for (size_t j=0; j<n; ++j) {
                                    general->at(j) += (H-1.0)*a.tangent->at(j);
                                    general->at(n+j) *= H;
                                }
                                const double tangent = step->integErrorNormFromwrt(general,a.end);
                                const double oracle = step->integErrorNormFromwrt(scaled,a.end);
                                const double diff = general->minusFullColumn(scaled)->length();
                                ASSERT_LT(diff,1.0e-10);
                                ASSERT_LT(a.balance,1.0e-10);
                                ASSERT_LT(a.gu,1.0e-10);
                                ASSERT_LT(a.gq,1.0e-10);
                                ASSERT_NEAR(tangent,oracle,1.0e-6);
                                log << "SPLIT," << finiteInertia << ',' << automatic << ',' << scenario
                                    << ',' << a.index << ',' << a.attempt << ',' << a.balance
                                    << ',' << a.gu << ',' << a.gq << ',' << diff << ','
                                    << std::abs(tangent-oracle) << ',' << (tangent>1.0) << ','
                                    << (oracle>1.0) << '\n';
                                const double qError = mag(error,e+2), qEstimate = mag(d,e+2);
                                ASSERT_TRUE(std::isfinite(tangent) && std::isfinite(qOnly));
                                log << "HARM," << finiteInertia << ',' << automatic << ',' << scenario
                                    << ',' << a.index << ',' << a.attempt << ',' << a.order
                                    << ',' << H << ',' << a.nodeSum << ',' << a.spacing
                                    << ',' << actual << ',' << a.projected << ',' << qOnly << ',' << tangent
                                    << ',' << mag(error,x)/R << ',' << mag(d,x)/R
                                    << ',' << qError << ',' << qEstimate
                                    << ',' << mag(error,p)/mR << ',' << mag(d,p)/mR
                                    << ',' << radialPart(error) << ',' << radialPart(d)
                                    << ',' << tangentPart(error) << ',' << tangentPart(d)
                                    << ',' << mag(error,pe) << ',' << mag(d,pe)
                                    << ',' << angular(error) << ',' << angular(d)
                                    << ',' << refinement << ',' << a.estimate << '\n';
                                continue;
                            }
                            log << "HIST," << automatic << ',' << scenario << ',' << a.index << ','
                                << a.attempt << ',' << a.order << ',' << a.t*T << ',' << a.h*T << ','
                                << a.estimate << ',' << a.projected << ',' << actual << ',' << refinement
                                << ',' << mag(error,x)/R << ',' << mag(a.correction,x)/R << ','
                                << mag(error,p)/mR << ',' << mag(a.correction,p)/mR << ','
                                << radial << ',' << radialPart(error) << ',' << tangentPart(error)
                                << ',' << radialPart(a.correction) << ',' << tangentPart(a.correction) << '\n';
                        }
                        if (!stopped) model->externalSystem->postMbDrun();
                    }
                }
            }
        }
        std::cout << log.str();
    }

    TEST_F(PendulumDynamics, DISABLED_ExactHistoryBdfReplay)
    {
        using Step = MbD::NormalBasicDAEIntegrator;
        struct Trial {
            size_t index, order;
            double endpoint, h, original;
            std::vector<double> nodes;
            std::vector<MbD::FColDsptr> history;
        };
        struct Recorder final : MbD::DynIntegrator {
            std::vector<Trial> trials;
            MbD::FColDsptr initial;
            void useTrialStepStats(std::shared_ptr<MbD::SolverStatistics> stats) override {
                if (auto step = std::dynamic_pointer_cast<Step>(integrator)) {
                    trials.push_back({step->istep,step->order,step->tnew,step->h,step->truncError,
                                      *step->tpast,*step->ypast});
                }
                DynIntegrator::useTrialStepStats(stats);
            }
            void checkForOutputThrough(double t) override {
                if (!initial)
                    initial = std::dynamic_pointer_cast<MbD::BasicDAEIntegrator>(integrator)->ypast->at(0)->copy();
                DynIntegrator::checkForOutputThrough(t);
            }
        };
        constexpr double L = 0.2, g = 9.81, halfPi = std::numbers::pi/2.0;
        const MbD::ExactPendulum exact(halfPi,0.0,std::sqrt(g/L));
        for (bool automatic : {false,true}) {
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
            assembly->simulationParameters->setAllTolForNDigit(3);
            bind(assembly);
            if (automatic) model->nondimensionalize();
            else model->nondimensionalize(MbD::Units());
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            auto solver = model->systemSolver;
            solver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            auto dyn = std::make_shared<Recorder>();
            dyn->initialize();
            solver->basicIntegrator = dyn;
            dyn->setSystem(solver.get());
            dyn->run();
            ASSERT_FALSE(dyn->trials.empty());
            ASSERT_EQ(102u,assembly->times->size());
            const auto part = model->parts->at(0);
            const size_t x = part->iqX(), e = part->iqE(), p = part->ipX;
            const size_t n = dyn->neqn-dyn->ncon;
            const double T = model->mbdUnits->time, R = L/model->mbdUnits->length;
            ASSERT_NEAR(dyn->initial->at(x),R,1.0e-13);
            ASSERT_NEAR(dyn->initial->at(e+3),1.0,1.0e-13);
            // The ground stays fixed. The moving mass has zero principal inertias.
            auto analytical = [&](double tau) {
                auto y = dyn->initial->copy();
                const auto ref = exact.result(tau*T);
                const double phi = ref.theta-halfPi;
                y->at(x) = R*std::cos(phi);
                y->at(x+1) = R*std::sin(phi);
                y->at(e+2) = std::sin(phi/2.0);
                y->at(e+3) = std::cos(phi/2.0);
                y->at(p) = -part->m*T*ref.omega*y->at(x+1);
                y->at(p+1) = part->m*T*ref.omega*y->at(x);
                return y;
            };
            std::ostringstream log;
            log << std::scientific << std::setprecision(12);
            for (const auto& trial : dyn->trials) {
                SCOPED_TRACE(testing::Message() << automatic << " step " << trial.index);
                ASSERT_GT(trial.nodes.size(),trial.order);
                double product = 1.0, sum = 0.0;
                for (size_t j = 0; j <= trial.order; ++j) {
                    const double d = (trial.endpoint-trial.nodes[j])/trial.h;
                    ASSERT_GT(d,0.0);
                    if (j < trial.order) product *= d;
                    sum += 1.0/d;
                }
                const double factor = product/sum;
                const auto ref = analytical(trial.endpoint);
                for (int pass = 0; pass < 4; ++pass) {
                    auto step = Step::With();
                    dyn->integrator = step;
                    step->setSystem(dyn.get());
                    step->initializeGlobally();
                    *step->tpast = trial.nodes;
                    step->t = trial.nodes.front();
                    step->h = trial.h;
                    step->iStep(trial.index);
                    step->setorder(trial.order);
                    step->settnew(trial.endpoint);
                    for (size_t j = 0; j < trial.nodes.size(); ++j) {
                        auto past = pass == 3 ? trial.history.at(j)->copy() : analytical(trial.nodes[j]);
                        // mu is excluded from the norm. Only its BDF derivative
                        // enters this model. Repeat with a different primitive.
                        for (size_t i = n; i < dyn->neqn; ++i)
                            past->at(i) = pass == 2 ? 0.0 : trial.history.at(j)->at(i);
                        step->ypast->push_back(past);
                    }
                    if (pass == 1 || pass == 2) {
                        for (size_t i = 0; i < dyn->neqn; ++i)
                            step->corAbsTol->at(i) = step->corRelTol->at(i) = 1.0e-10;
                    }
                    step->calcOperatorMatrix();
                    dyn->preStep();
                    dyn->incrementTime(trial.endpoint);
                    step->predict();
                    step->correct();
                    ASSERT_TRUE(step->corOK);
                    if (pass == 3) {
                        EXPECT_NEAR(step->truncError,trial.original,1.0e-7);
                        continue;
                    }
                    const auto err = step->y->minusFullColumn(ref);
                    const double actual = step->integErrorNormFromwrt(err,step->y);
                    const auto higher = step->dyOrderPlusOnedt();
                    const double scale = std::pow(trial.h,trial.order+1)/std::tgamma(trial.order+2.0);
                    auto magnitude = [](auto v, size_t i) { return std::hypot(v->at(i),v->at(i+1)); };
                    const double vx = step->ydot->at(x)-ref->at(p)/part->m;
                    const double vy = step->ydot->at(x+1)-ref->at(p+1)/part->m;
                    const double radial = (vx*ref->at(x)+vy*ref->at(x+1))/R;
                    const double speed = std::hypot(vx,vy);
                    const double radius = std::abs(magnitude(step->y,x)/R-1.0);
                    const double residual = step->fillF()->length();
                    ASSERT_TRUE(std::isfinite(actual) && std::isfinite(step->truncError)
                                && std::isfinite(residual));
                    // One linearized correction to the order k+1 equations,
                    // evaluated at the converged order k endpoint. Keep the
                    // replay state and acceptance decisions untouched.
                    const auto defect = higher->times(scale*product/trial.h);
                    const auto difference = step->opBDFhigher->derivativepresentpast(
                        1,step->y,step->ypast)->minusFullColumn(step->ydot);
                    EXPECT_NEAR(defect->minusFullColumn(difference)->length(),0.0,1.0e-9);
                    step->pFpy->zeroSelf();
                    dyn->fillpFpy(step->pFpy);
                    step->pFpydot->zeroSelf();
                    dyn->fillpFpydot(step->pFpydot);
                    const auto rhs = step->pFpydot->timesFullColumn(defect)->negated();
                    step->pFpydot->magnifySelf(sum/trial.h);
                    const auto matrix = step->pFpy->plusSparseMatrix(step->pFpydot);
                    const auto correction = MbD::GESpMatParPvMarkoFast::With()
                        ->solvewithsaveOriginal(matrix,rhs,false);
                    const double projected = step->integErrorNormFromwrt(correction,step->y);
                    ASSERT_TRUE(std::isfinite(projected));
                    log << "MBDF," << automatic << ',' << pass << ',' << trial.index << ','
                        << trial.order << ',' << trial.endpoint*T << ',' << trial.h*T << ','
                        << trial.h/(trial.nodes[0]-trial.nodes[1]) << ',' << trial.original << ','
                        << actual << ',' << step->truncError << ',' << factor << ','
                        << magnitude(err,x)/R << ',' << scale*magnitude(higher,x)/R << ','
                        << magnitude(err,p)/(part->m*R) << ',' << scale*magnitude(higher,p)/(part->m*R)
                        << ',' << speed/R << ',' << radial/R << ',' << radius << ',' << residual
                        << ',' << magnitude(err,e+2) << ',' << scale*magnitude(higher,e+2)
                        << ',' << projected << ',' << magnitude(correction,x)/R
                        << ',' << magnitude(correction,p)/(part->m*R)
                        << ',' << magnitude(correction,e+2) << '\n';
                }
            }
            std::cout << log.str();
            model->externalSystem->postMbDrun();
        }
    }

    TEST_F(PendulumDynamics, DISABLED_ThreeDigitPositionSurvey)
    {
        // Observe the accepted mass centre before any scheduled output interpolation.
        struct Observer final : MbD::DynIntegrator {
            std::function<void(double)> observe;
            void checkForOutputThrough(double t) override {
                observe(t);
                DynIntegrator::checkForOutputThrough(t);
            }
        };
        constexpr double L = 0.2, g = 9.81, halfPi = std::numbers::pi / 2.0;
        const MbD::ExactPendulum exact(halfPi, 0.0, std::sqrt(g/L));
        for (bool automatic : {false, true}) {
            for (std::string setting : {"base", "hmin", "ic", "corrector", "int7", "int8", "int9",
                                        "cap20", "cap10", "cap5", "cap2.5"}) {
                model = MbD::System::With();
                auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                    std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
                auto s = assembly->simulationParameters;
                s->setAllTolForNDigit(3);
                if (setting == "hmin") s->hmin = 1.0e-12;
                if (setting == "ic") s->errorTolPosKine = s->errorTolAccKine = 1.0e-10;
                if (setting == "corrector") s->corAbsTol = s->corRelTol = 1.0e-9;
                if (setting.starts_with("int"))
                    s->intAbsTol = s->intRelTol = std::pow(10.0, -std::stoi(setting.substr(3)));
                if (setting.starts_with("cap")) s->hmax = std::stod(setting.substr(3))*0.001;
                bind(assembly);
                if (automatic) model->nondimensionalize();
                else model->nondimensionalize(MbD::Units());
                ASSERT_NO_FATAL_FAILURE(initializeGraph());
                model->outputFor(MbD::INPUT);
                auto solver = model->systemSolver;
                solver->runAllIC();
                model->outputFor(MbD::INITIALCONDITION);
                auto dynamics = std::make_shared<Observer>();
                dynamics->initialize();
                solver->basicIntegrator = dynamics;
                dynamics->setSystem(solver.get());
                size_t steps = 0;
                double previous = 0.0, largest = 0.0, accepted = 0.0, radius = 0.0;
                dynamics->observe = [&](double tau) {
                    const double t = tau*model->mbdUnits->time;
                    ++steps;
                    regression::recordMaximum(largest, t-previous);
                    previous = t;
                    if (t > 2.0) return;
                    const auto q = model->parts->at(0)->getqX();
                    const double x = q->at(0)*model->mbdUnits->length/L;
                    const double y = q->at(1)*model->mbdUnits->length/L;
                    const auto ref = exact.result(t);
                    const double e = std::hypot(x-std::sin(ref.theta), y+std::cos(ref.theta));
                    EXPECT_TRUE(std::isfinite(e));
                    regression::recordMaximum(accepted, e);
                    regression::recordMaximum(radius, std::abs(std::hypot(x,y)-1.0));
                };
                dynamics->run();
                dynamics->observe = {};
                model->externalSystem->postMbDrun();
                ASSERT_GT(steps, 0u);
                ASSERT_EQ(102u, assembly->times->size());
                const auto p = assembly->parts->at(0);
                double first = -1.0, peak = 0.0, when = 0.0, pivot = 0.0, energy = 0.0;
                std::ostringstream out;
                out << std::scientific << std::setprecision(12);
                for (size_t i = 1; i <= 101; ++i) {
                    const double t = assembly->times->at(i);
                    ASSERT_NEAR(t, (i-1)*0.02, 1.0e-12);
                    const auto ref = exact.result(t);
                    const double phi = p->bryzs->at(i), w = p->omezs->at(i);
                    const double x = L*std::cos(phi), y = L*std::sin(phi);
                    const double vx = p->vxs->at(i)-w*y, vy = p->vys->at(i)+w*x;
                    const double e = std::hypot(p->xs->at(i)+x-L*std::sin(ref.theta),
                                                p->ys->at(i)+y+L*std::cos(ref.theta))/L;
                    const double dE = (vx*vx+vy*vy)/(2.0*g*L)+(p->ys->at(i)+y)/L;
                    ASSERT_TRUE(std::isfinite(e) && std::isfinite(dE));
                    if (first < 0.0 && e > 1.0e-3) first = t;
                    if (regression::recordMaximum(peak, e)) when = t;
                    regression::recordMaximum(pivot, std::hypot(p->xs->at(i),p->ys->at(i))/L);
                    regression::recordMaximum(energy, std::abs(dE));
                    if (setting == "base")
                        out << "PTR," << automatic << ',' << t << ',' << e << ','
                            << std::remainder(phi+halfPi-ref.theta, 4.0*halfPi) << ','
                            << ref.omega << ',' << dE << '\n';
                }
                out << "PCASE," << automatic << ',' << setting << ',' << steps << ',' << largest
                    << ',' << first << ',' << when << ',' << peak << ',' << accepted << ','
                    << radius << ',' << pivot << ',' << energy << '\n';
                std::cout << out.str();
            }
        }
    }

    TEST_F(PendulumDynamics, HorizontalReleaseMatchesExactMotionAndRadialBalance)
    {
        for (bool automatic : {false, true}) {
            Errors coarse, fine, dense;
            ASSERT_NO_FATAL_FAILURE(checkSwing(automatic, 1.0e-10, 100, coarse));
            ASSERT_NO_FATAL_FAILURE(checkSwing(automatic, 1.0e-12, 100, fine));
            ASSERT_NO_FATAL_FAILURE(checkSwing(automatic, 1.0e-12, 200, dense));
            EXPECT_LT(fine.angle, coarse.angle);
            EXPECT_LT(fine.rate, coarse.rate);
            EXPECT_LT(fine.acceleration, coarse.acceleration);
            EXPECT_LT(fine.force, coarse.force);
            EXPECT_LT(fine.energy, coarse.energy);
        }
    }

    TEST_F(PendulumDynamics, HighAccuracyImprovesSwingAgainstExactSolution)
    {
        Errors standard, high;
        ASSERT_NO_FATAL_FAILURE(checkSwing(true, 1.0e-7, 100, standard, true));
        ASSERT_NO_FATAL_FAILURE(checkSwing(true, 1.0e-7, 100, high, true, true));
        EXPECT_TRUE(model->systemSolver->highAccuracy);
        EXPECT_LT(high.angle, standard.angle);
        EXPECT_LT(high.acceleration, standard.acceleration);
        EXPECT_LT(high.force, standard.force);
        EXPECT_LT(high.energy, standard.energy);
    }

    TEST_F(PendulumDynamics, FileBackedSwingOnDenserGrid)
    {
        for (bool automatic : {false, true}) {
            Errors peak;
            ASSERT_NO_FATAL_FAILURE(checkSwing(automatic, 1.0e-12, 200, peak, true));
        }
    }

    class FileMechanism : public PreparedModel
    {
    protected:
        std::shared_ptr<MbD::ASMTAssembly> assembly;

        void simulate(const std::string& file, bool automatic, bool kinematic,
                      double duration, size_t intervals, double tolerance, bool highAccuracy = false)
        {
            model = MbD::System::With();
            assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file);
            const auto saved = *assembly->itimes;
            ASSERT_GT(saved.size(), 2u);
            const auto schedule = assembly->simulationParameters;
            const double interval = duration / intervals;
            schedule->highAccuracy = highAccuracy;
            schedule->seterrorTol(tolerance);
            schedule->hmin = 1.0e-12;
            schedule->hout = interval;
            bind(assembly);
            if (automatic) {
                model->nondimensionalize();
                ASSERT_TRUE(model->selectedDimensions());
                EXPECT_EQ(kinematic ? Source::Drive : Source::InitialMotion,
                          model->selectedDimensions()->timeSource());
                EXPECT_NE(1.0, model->mbdUnits->mass);
                EXPECT_NE(1.0, model->mbdUnits->length);
                EXPECT_NE(1.0, model->mbdUnits->time);
            } else {
                model->nondimensionalize(MbD::Units());
            }
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            if (kinematic) model->systemSolver->runBasicKinematic();
            else model->systemSolver->runBasicDynamic();
            model->externalSystem->postMbDrun();
            EXPECT_EQ(saved, *assembly->itimes);
            EXPECT_DOUBLE_EQ(interval, schedule->hout);
            ASSERT_EQ(intervals + 2, assembly->times->size());
            for (size_t i = 0; i <= intervals; ++i)
                EXPECT_NEAR(i * interval, assembly->times->at(i + 1), 1.0e-12);
        }
    };

    class StaticMechanism : public PreparedModel
    {
    protected:
        std::shared_ptr<MbD::ASMTAssembly> assembly;

        void loadSprings(const std::string& verticalForceOnGround)
        {
            assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springsStatic.asmt");
            auto ground = MbD::ASMTMarker::With();
            auto moving = MbD::ASMTMarker::With();
            ground->setName("ground");
            moving->setName("moving");
            assembly->addMarker(ground);
            assembly->parts->at(0)->addMarker(moving);
            auto load = MbD::ASMTForceTorqueGeneral::With();
            load->setName("load");
            assembly->addForceTorque(load);
            load->setMarkerI(ground);
            load->setMarkerJ(moving);
            load->markerKSign = "O";
            for (size_t i = 0; i < 3; ++i) {
                load->aFIeKe->at(i) = "0.0";
                load->aTIeKe->at(i) = "0.0";
            }
            load->aFIeKe->at(0) = "-4.0-2.0*time";
            load->aFIeKe->at(1) = verticalForceOnGround;
        }

        void solve(bool automatic, double interval, size_t steps)
        {
            model = MbD::System::With();
            const auto saved = *assembly->itimes;
            const auto schedule = assembly->simulationParameters;
            schedule->seterrorTol(1.0e-12);
            schedule->hout = interval;
            schedule->tend = steps * interval;
            bind(assembly);
            if (automatic) {
                model->nondimensionalize();
                EXPECT_NE(1.0, model->mbdUnits->mass);
                EXPECT_NE(1.0, model->mbdUnits->length);
                if (steps == 0) EXPECT_DOUBLE_EQ(1.0, model->mbdUnits->time);
                else EXPECT_NE(1.0, model->mbdUnits->time);
            } else {
                model->nondimensionalize(MbD::Units());
            }
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->systemSolver->runStaticIC();
            const auto solver = std::dynamic_pointer_cast<MbD::StaticICNewtonRaphson>(
                model->systemSolver->icTypeSolver);
            ASSERT_TRUE(solver && solver->qsuWeights);
            ASSERT_EQ(solver->nqsu, solver->qsuWeights->size());
            for (double weight : *solver->qsuWeights)
                EXPECT_DOUBLE_EQ(1.0e-9, weight);
            model->outputFor(MbD::STATIC);
            model->systemSolver->runQuasiStatic();
            model->externalSystem->postMbDrun();
            EXPECT_EQ(saved, *assembly->itimes);
            ASSERT_EQ(steps + 2, assembly->times->size());
            for (size_t i = 0; i <= steps; ++i)
                EXPECT_NEAR(i * interval, assembly->times->at(i + 1), 1.0e-12);
        }
        void measureDigits(const std::string& name, int first = 3, int last = 6);
    };

    void StaticMechanism::measureDigits(const std::string& name, int first, int last)
    {
        using Q = AccuracySurvey;
        constexpr double g = 9.81, pi = std::numbers::pi;
        const MbD::ExactPendulum exact(pi/2.0, 0.0, std::sqrt(g/0.2));
        for (int digits = first; digits <= last; ++digits) for (bool automatic : {false,true}) {
            SCOPED_TRACE(testing::Message() << name << " digits=" << digits << " automatic=" << automatic);
            model = MbD::System::With();
            const bool falling = name == "freeFall", freeBody = falling || name == "axialForce";
            const bool statics = name == "springsStatic", piston = name == "pistonKineXY";
            if (statics) loadSprings("5.0");
            else if (freeBody) {
                assembly = MbD::ASMTAssembly::With();
                auto body = MbD::ASMTPart::With();
                body->setName("freeBody");
                assembly->addPart(body);
                body->principalMassMarker->setMass(5.0);
                body->principalMassMarker->setMomentOfInertias(500.0,500.0,500.0);
                body->setPosition3D(10.0,0.0,0.0);
                body->setVelocity3D(falling ? 0.0 : 20.0,0.0,0.0);
                assembly->constantGravity->setg(falling ? -g : 0.0,0.0,0.0);
                if (!falling) {
                    auto ground = MbD::ASMTMarker::With(), center = MbD::ASMTMarker::With();
                    ground->setName("ground");
                    center->setName("center");
                    assembly->addMarker(ground);
                    body->addMarker(center);
                    auto load = MbD::ASMTForceTorqueGeneral::With();
                    load->setName("axial");
                    assembly->addForceTorque(load);
                    load->setMarkerI(ground);
                    load->setMarkerJ(center);
                    load->markerKSign = "O";
                    for (size_t j=0; j<3; ++j) {
                        load->aFIeKe->at(j) = j == 0 ? "-200.0" : "0.0";
                        load->aTIeKe->at(j) = "0.0";
                    }
                }
            } else assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
            auto schedule = assembly->simulationParameters;
            if (freeBody) {
                schedule->tstart = falling ? 0.0 : 2.0;
                schedule->tend = falling ? 1.0 : 2.5;
                schedule->hmax = 0.125;
                schedule->hout = 0.025;
            }
            if (statics) { schedule->tend = 0.1; schedule->hout = 0.025; }
            schedule->setAllTolForNDigit(digits);
            const auto count = size_t(std::llround((schedule->tend-schedule->tstart)/schedule->hout)) + 1;
            bind(assembly);
            const auto reference = model->candidateDimensions();
            Q q{name,digits,automatic,reference.length(),reference.time(),reference.mass()};
            q.run([&] {
                if (automatic) model->nondimensionalize();
                else model->nondimensionalize(MbD::Units());
                ASSERT_NO_FATAL_FAILURE(initializeGraph());
                model->outputFor(MbD::INPUT);
                auto solver = model->systemSolver;
                solver->runAllIC();
                if (statics) {
                    solver->runStaticIC();
                    model->outputFor(MbD::STATIC);
                    solver->runQuasiStatic();
                } else {
                    model->outputFor(MbD::INITIALCONDITION);
                    if (piston) solver->runBasicKinematic();
                    else solver->runBasicDynamic();
                }
                model->externalSystem->postMbDrun();
                ASSERT_EQ(count+1,assembly->times->size());
                const auto p = piston ? assembly->partNamed("/Assembly1/Part3") :
                    name == "camfollower_contact" ? assembly->partNamed("/CamFollower/Follower") :
                    assembly->parts->at(0);
                for (size_t i=1; i<=count; ++i) {
                    const double t = (i-1)*schedule->hout;
                    ASSERT_NEAR(t+schedule->tstart,assembly->times->at(i),1.0e-12);
                    const auto vertical = [&](double y, double v, double acc) {
                        q.observe(Q::Position,p->ys->at(i)-y);
                        q.observe(Q::Velocity,p->vys->at(i)-v);
                        q.observe(Q::Acceleration,p->ays->at(i)-acc);
                    };
                    if (freeBody) {
                        const double v = falling ? 0.0 : 20.0, acc = falling ? -g : 40.0;
                        q.observe(Q::Position,p->xs->at(i)-(10.0+v*t+0.5*acc*t*t));
                        q.observe(Q::Velocity,p->vxs->at(i)-(v+acc*t));
                        q.observe(Q::Acceleration,p->axs->at(i)-acc);
                    } else if (piston) {
                        const double w=2.0*pi, x=0.8*std::cos(w*t), y=0.8*std::sin(w*t);
                        const double h=std::sqrt(1.3*1.3-x*x), dh=w*x*y/h;
                        vertical(y+h,w*x+dh,-w*w*y+(w*w*(x*x-y*y)-dh*dh)/h);
                    } else if (name == "camfollower_contact") {
                        const double w=pi/2.0, s=std::sin(w*t), c=std::cos(w*t);
                        const double y=std::hypot(s,0.5*c), v=0.75*w*s*c/y;
                        const double acc=(0.75*w*w*(c*c-s*s)-v*v)/y;
                        vertical(y,v,acc);
                        auto contact=std::dynamic_pointer_cast<MbD::ASMTCVCVContact>(assembly->constraintSets->at(0));
                        q.observe(Q::Force,contact->cFIO->at(i)->at(1)+g+acc);
                    } else if (name == "pointPendulumRevJt_XY") {
                        const auto ref=exact.result(t);
                        const double x=0.2*std::cos(p->bryzs->at(i)), y=0.2*std::sin(p->bryzs->at(i));
                        const double X=0.2*std::sin(ref.theta), Y=-0.2*std::cos(ref.theta);
                        const double w=p->omezs->at(i), alpha=p->alpzs->at(i);
                        const double W=ref.omega, A=ref.alpha;
                        q.observe(Q::Position,std::hypot(p->xs->at(i)+x-X,p->ys->at(i)+y-Y));
                        q.observe(Q::Velocity,std::hypot(p->vxs->at(i)-w*y+W*Y,p->vys->at(i)+w*x-W*X));
                        q.observe(Q::Acceleration,std::hypot(p->axs->at(i)-alpha*y-w*w*x+A*Y+W*W*X,
                            p->ays->at(i)+alpha*x-w*w*y-A*X+W*W*Y));
                        q.observe(Q::Spin,w-W);
                        const auto f=assembly->joints->at(0)->cFIO->at(i);
                        const double tension=0.2*(0.2*W*W+g*std::cos(ref.theta));
                        q.observe(Q::Force,std::hypot(f->at(0)-tension*X/0.2,f->at(1)-tension*Y/0.2));
                    } else {
                        constexpr double m=2.7553207130286, k=100.0, c=10.0;
                        const auto f=std::dynamic_pointer_cast<MbD::ForceTorqueData>(
                            assembly->forcesTorques->at(0)->dataSeries->at(i));
                        if (statics) {
                            q.observe(Q::Position,p->ys->at(i)-(1.0-(m*g+5.0)/k));
                            q.observe(Q::Force,f->aFIO->at(1)+m*g+5.0);
                        } else {
                            const double d=c/(2.0*m), w=std::sqrt(k/m-d*d), y0=1.0-m*g/k;
                            const double a=0.72970303805189-y0, b=(-3.0+d*a)/w;
                            const double u=std::exp(-d*t)*(a*std::cos(w*t)+b*std::sin(w*t));
                            const double v=w*std::exp(-d*t)*(b*std::cos(w*t)-a*std::sin(w*t))-d*u;
                            const double acc=-(k*u+c*v)/m;
                            vertical(y0+u,v,acc);
                            q.observe(Q::Force,f->aFIO->at(1)+m*(g+acc));
                        }
                    }
                    ++q.samples;
                }
            });
        }
    }

    // Opt-in measurements. The CSV report classifies accuracy independently of GoogleTest.
    TEST_F(StaticMechanism, DISABLED_DigitSurveyMechanisms)
    {
        for (const auto& name : {"freeFall","axialForce","springsStatic","pistonKineXY"})
            measureDigits(name);
    }

    TEST_F(StaticMechanism, DISABLED_DigitSurveyOscillators)
    {
        measureDigits("pointPendulumRevJt_XY");
        measureDigits("springdamper");
    }

    TEST_F(StaticMechanism, DISABLED_DigitSurveyCam) { measureDigits("camfollower_contact",3,5); }
    TEST_F(StaticMechanism, DISABLED_DigitSurveyCamSix) { measureDigits("camfollower_contact",6,6); }

    TEST_F(StaticMechanism, SpringsSupportIndependentAndCombinedWeights)
    {
        constexpr double weight = 2.7553207130286 * 9.81, lower = 0.61229349178414 * 9.81;
        for (bool automatic : {false, true}) {
            SCOPED_TRACE(automatic);
            assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springsStatic.asmt");
            ASSERT_NO_FATAL_FAILURE(solve(automatic, 0.03, 0));
            if (automatic) EXPECT_EQ(Source::InitialConditions, model->selectedDimensions()->timeSource());
            const double upperY = 1.0 - (weight + lower)/150.0;
            const double heights[] = {1.0 - weight/100.0, upperY, upperY - 1.5 - lower/50.0};
            const double tensions[] = {weight, weight + lower, lower};
            for (size_t j = 0; j < 3; ++j) {
                SCOPED_TRACE(j);
                EXPECT_NEAR(heights[j], assembly->parts->at(j)->ys->at(1), 1.0e-9);
                const auto force = std::dynamic_pointer_cast<MbD::ForceTorqueData>(
                    assembly->forcesTorques->at(j)->dataSeries->at(1));
                ASSERT_TRUE(force && force->aFIO);
                EXPECT_NEAR(-tensions[j], force->aFIO->at(1), 1.0e-8);
            }
        }
    }

    TEST_F(StaticMechanism, GuideReactionBalancesTimeVaryingTransverseForce)
    {
        for (bool automatic : {false, true}) {
            SCOPED_TRACE(automatic);
            loadSprings("0.0");
            ASSERT_NO_FATAL_FAILURE(solve(automatic, 0.05, 2));
            if (automatic) EXPECT_EQ(Source::Gravity, model->selectedDimensions()->timeSource());
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                const double t = assembly->times->at(i);
                EXPECT_NEAR(4.0 + 2.0*t, assembly->joints->at(0)->cFIO->at(i)->at(0), 1.0e-8);
                EXPECT_NEAR(1.0 - 2.7553207130286*9.81/100.0, assembly->parts->at(0)->ys->at(i), 1.0e-9);
            }
        }
    }

    TEST_F(StaticMechanism, SpringBalancesWeightAndAdditionalVerticalLoad)
    {
        constexpr double k = 100.0, load = 5.0, weight = 2.7553207130286*9.81;
        constexpr double tension = weight + load;
        constexpr double equilibrium = 1.0 - tension/k;
        for (bool automatic : {false, true}) for (size_t steps : {0u, 2u, 4u}) {
            SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " steps=" << steps);
            loadSprings("5.0");
            ASSERT_NO_FATAL_FAILURE(solve(automatic, steps == 4 ? 0.025 : 0.05, steps));
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                SCOPED_TRACE(i);
                EXPECT_NEAR(equilibrium, assembly->parts->at(0)->ys->at(i), 1.0e-9);
                const auto force = std::dynamic_pointer_cast<MbD::ForceTorqueData>(
                    assembly->forcesTorques->at(0)->dataSeries->at(i));
                ASSERT_TRUE(force && force->aFIO);
                EXPECT_NEAR(-tension, force->aFIO->at(1), 1.0e-8);
            }
        }
    }

    using MbD::ScheduledAnalysis;
    using MbD::ScalingMode;

    void checkScheduledRun(const std::shared_ptr<MbD::ASMTAssembly>& assembly,
                           ScheduledAnalysis analysis, ScalingMode mode, Source timeSource,
                           size_t intervals)
    {
        const auto schedule = assembly->simulationParameters;
        const double start = schedule->tstart, end = schedule->tend, interval = schedule->hout;
        const auto saved = *assembly->itimes;
        assembly->runScheduled(analysis, mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        EXPECT_TRUE(assembly->positionAttempts().empty());
        const auto model = assembly->mbdSystem;
        ASSERT_TRUE(model && model->mbdUnits);
        const auto units = model->mbdUnits;
        if (mode == ScalingMode::Automatic) {
            ASSERT_EQ(MbD::System::PreparationState::Prepared, model->preparationState());
            ASSERT_TRUE(model->selectedDimensions());
            EXPECT_EQ(timeSource, model->selectedDimensions()->timeSource());
            EXPECT_NE(1.0, units->length);
            EXPECT_NE(1.0, units->mass);
            if (timeSource != Source::InitialConditions) EXPECT_NE(1.0, units->time);
        } else {
            EXPECT_FALSE(model->selectedDimensions());
            EXPECT_EQ(1.0, units->length);
            EXPECT_EQ(1.0, units->mass);
            EXPECT_EQ(1.0, units->time);
        }
        EXPECT_EQ(saved, *assembly->itimes);
        EXPECT_EQ(start, schedule->tstart);
        EXPECT_EQ(end, schedule->tend);
        EXPECT_EQ(interval, schedule->hout);
        EXPECT_EQ(units->time, model->physicalTime()->secondsPerUnit());
        ASSERT_EQ(intervals + 2, assembly->times->size());
        EXPECT_NEAR(start, assembly->times->front(), 1.0e-12);
        for (size_t i = 0; i <= intervals; ++i)
            EXPECT_NEAR(start + i*interval, assembly->times->at(i+1), 1.0e-12);
        EXPECT_NEAR(end, assembly->asmtTime->getValue(), 1.0e-12);
    }

    // Exercise the real step selection and time history without a mechanism.
    struct QuasiClock : MbD::IntegratorInterface
    {
        MbD::SystemSolver solver;
        std::shared_ptr<MbD::BasicQuasiIntegrator> step = MbD::BasicQuasiIntegrator::With();
        double movementLimit = std::numeric_limits<double>::max();

        QuasiClock(double start, double sign, double interval, double minimum, double maximum, double scale)
        {
            solver.tstart = start;
            solver.tend = start + sign * 10 * interval;
            solver.hout = interval;
            solver.hmin = minimum;
            solver.hmax = maximum;
            solver.nondimensionalizeTimes(std::make_shared<MbD::Units>(scale, 1.0, 1.0, 1.0));
            system = &solver;
            hmin = solver.hmin;
            hmax = solver.hmax;
            hout = solver.hout;
            tend = solver.tend;
            outputIndex = 1;
            tout = solver.scheduledOutputTime(outputIndex);
            step->setSystem(this);
            step->direction = direction = sign;
            step->sett(solver.tstart);
            step->iTry = step->orderNew = 1;
            step->orderMax = 5;
        }

        double suggestSmallerOrAcceptStepSize(double proposal) override
        {
            const double limit = std::min({proposal, hmax, movementLimit});
            if (limit < hmin) throw MbD::TooSmallStepSizeError("");
            return limit;
        }
        double suggestSmallerOrAcceptFirstStepSize(double proposal) override
        {
            return suggestSmallerOrAcceptStepSize(proposal);
        }
        void incrementTime(double) override {}
        void postFirstStep() override {}
        void postStep() override {}

        void advance()
        {
            const bool first = step->istep == 0;
            if (first) step->selectFirstStepSize();
            else step->selectStepSize();
            step->incrementTime();
            if (first) step->postFirstStep();
            else step->postStep();
        }
    };

    TEST(QuasiStep, FixedDecimalStepsTrackOriginalScheduleInBothDirections)
    {
        for (double sign : {-1.0, 1.0}) for (double start : {0.0, 1e6}) {
            for (double scale : {1.0, 1.0 / (2.0 * std::numbers::pi), 0.173647089928}) {
                QuasiClock clock(start, sign, 0.1, 0.01, 0.01, scale);
                for (size_t i = 1; i <= 10; ++i) {
                    for (size_t j = 1; j <= 10; ++j) {
                        clock.advance();
                        EXPECT_EQ(clock.step->h, 0.01 / scale);
                        if (j < 10) EXPECT_GT(sign * (clock.tout - clock.step->t), 0.0);
                    }
                    EXPECT_EQ(clock.step->t, clock.solver.scheduledOutputTime(i));
                    if (i < 10) clock.advanceOutputTime();
                }
            }
        }
    }

    TEST(QuasiStep, BalancesRemainderAndRechecksMovementLimit)
    {
        QuasiClock balanced(0, 1, 1, 0.2, 0.3, 1);
        for (int i = 1; i <= 4; ++i) {
            balanced.advance();
            EXPECT_EQ(balanced.step->t, 0.25 * i);
        }
        QuasiClock moving(0, 1, 1, 0.01, 0.25, 1);
        moving.advance();
        moving.movementLimit = 0.125;
        for (int i = 1; i <= 6; ++i) {
            moving.advance();
            EXPECT_EQ(moving.step->t, 0.25 + 0.125 * i);
        }
    }

    TEST(QuasiStep, ReplansAfterBoundaryAndRetry)
    {
        QuasiClock clock(0, 1, 1, 0.01, 0.25, 1);
        clock.advance();
        clock.motionBoundary = 0.375;
        clock.advance();
        EXPECT_EQ(clock.step->t, 0.375);
        clock.motionBoundary.reset();
        clock.advance();
        EXPECT_EQ(clock.step->h, 0.625 / 3);
        const double previous = clock.step->h;
        clock.step->iTry = 2;
        clock.advance();
        EXPECT_EQ(clock.step->h, previous / 4);
    }

    TEST(QuasiStep, RejectsInfeasibleOrUnrepresentablePartitions)
    {
        for (double limit : {0.28, std::nextafter(0.1, 0.0), 1e-20}) {
            QuasiClock clock(0, 1, 1, limit, limit, 1);
            EXPECT_THROW(clock.advance(), SimulationStoppingError);
            EXPECT_EQ(clock.step->istep, 0u);
        }
        QuasiClock stalled(1e16, 1, 4, 0.01, 0.25, 1);
        EXPECT_THROW(stalled.advance(), SimulationStoppingError);
        EXPECT_EQ(stalled.step->istep, 0u);
    }

    TEST(ScheduledScaling, SixDigitIdentityCamReachesFirstOutput)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(
            std::string(TEST_DATA_PATH) + "/ASMT/camfollower_contact.asmt");
        auto schedule = assembly->simulationParameters;
        schedule->setAllTolForNDigit(6);
        schedule->tend = schedule->hout;
        assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_EQ(3u, assembly->times->size());
        EXPECT_DOUBLE_EQ(schedule->hout, assembly->times->back());
        const auto follower = assembly->partNamed("/CamFollower/Follower");
        ASSERT_TRUE(follower);
        const double theta = std::numbers::pi / 2.0 * schedule->hout;
        const double height = std::hypot(std::sin(theta), 0.5 * std::cos(theta));
        EXPECT_NEAR(height, follower->ys->at(2), 1.0e-6);
    }

    TEST(ScheduledScaling, DynamicSliderUsesOriginalFileSchedule)
    {
        constexpr double m = 2.7553207130286, decay = 10.0/(2.0*m);
        constexpr double equilibrium = 1.0 - m*9.81/100.0;
        const double w = std::sqrt(100.0/m - decay*decay);
        const double a = 0.72970303805189 - equilibrium, b = (-3.0 + decay*a)/w;
        for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
            SCOPED_TRACE(static_cast<int>(mode));
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springdamper.asmt");
            ASSERT_NO_FATAL_FAILURE(checkScheduledRun(assembly, ScheduledAnalysis::Dynamic, mode,
                                                      Source::InitialMotion, 100));
            const auto slider = assembly->parts->front();
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                const double t = assembly->times->at(i);
                const double y = equilibrium + std::exp(-decay*t)*(a*std::cos(w*t) + b*std::sin(w*t));
                EXPECT_NEAR(y, slider->ys->at(i), 5.0e-4);
                // At each output, the acceleration must balance the spring,
                // damper and gravity at the reported position and velocity.
                const double force = 100.0*(1.0-slider->ys->at(i)) - 10.0*slider->vys->at(i);
                EXPECT_NEAR(force/m - 9.81, slider->ays->at(i), 1.0e-12);
            }
            // The live graph must still represent the accepted DAE step,
            // including momentum rates and reaction multipliers.
            const auto model = assembly->mbdSystem;
            const auto dynamics = std::dynamic_pointer_cast<MbD::DynIntegrator>(
                model->systemSolver->basicIntegrator);
            ASSERT_TRUE(dynamics);
            const auto step = std::dynamic_pointer_cast<MbD::BasicDAEIntegrator>(dynamics->integrator);
            ASSERT_TRUE(step);
            EXPECT_EQ(step->t, model->mbdTimeValue());
            auto state = MbD::FullColumn<double>::With(dynamics->neqn, 0.0);
            auto rate = MbD::FullColumn<double>::With(dynamics->neqn, 0.0);
            dynamics->fillY(state);
            dynamics->fillYdot(rate);
            EXPECT_EQ(*step->y, *state);
            EXPECT_EQ(*step->ydot, *rate);
        }
    }

    TEST(ScheduledScaling, LargeEpochKeepsEveryDistinctGridPoint)
    {
        // 8.5 binary64 spacings at 1e9. All 101 targets are distinct,
        // but repeatedly adding the interval rounds in the same direction.
        constexpr double interval = 8.5 * 0x1p-23;
        for (double sign : {1.0, -1.0})
            for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
                auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKine.asmt");
                auto schedule = assembly->simulationParameters;
                schedule->tstart = sign * 1.0e9;
                schedule->tend = sign * (1.0e9 + 100 * interval);
                schedule->hout = interval;
                assembly->runScheduled(ScheduledAnalysis::Kinematic, mode);
                ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                ASSERT_EQ(102u, assembly->times->size()); // Includes Input.
                for (size_t i = 0; i <= 100; ++i) {
                    const double seconds = sign * assembly->times->at(i + 1);
                    EXPECT_NEAR(seconds, 1.0e9 + i * interval, 0x1p-23);
                    if (i) EXPECT_GT(seconds, sign * assembly->times->at(i));
                }
            }
    }

    TEST(ScheduledScaling, ZeroIsAnOrdinaryInteriorSampleInEitherDirection)
    {
        for (double sign : {1.0, -1.0}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
            auto schedule = assembly->simulationParameters;
            schedule->tstart = -sign * 0.125;
            schedule->tend = sign * 0.125;
            schedule->hout = 0.0625;
            assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(6u, assembly->times->size());
            for (int i = -2; i <= 2; ++i)
                EXPECT_DOUBLE_EQ(sign * i / 16.0, assembly->times->at(i + 3));
        }
    }

    TEST(ScheduledScaling, StopsAtLastGridPointWithoutLosingRoundedEndpoints)
    {
        for (auto analysis : {ScheduledAnalysis::Kinematic, ScheduledAnalysis::QuasiStatic, ScheduledAnalysis::Dynamic})
            for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic})
                for (double sign : {1.0, -1.0})
                    for (double end : {0.095, 0.195, 0.3}) {
                        SCOPED_TRACE(testing::Message() << static_cast<int>(analysis) << " "
                                     << static_cast<int>(mode) << " " << sign * end);
                        const auto file = analysis == ScheduledAnalysis::Dynamic ? "springdamper2" : "pistonKineXY";
                        auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file + ".asmt");
                        auto schedule = assembly->simulationParameters;
                        schedule->tstart = 0;
                        schedule->tend = sign * end;
                        schedule->hout = 0.1;
                        assembly->runScheduled(analysis, mode);
                        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                        const size_t intervals = end == 0.3 ? 3 : end < 0.1 ? 0 : 1;
                        ASSERT_EQ(intervals + 2, assembly->times->size());
                        for (size_t i = 0; i <= intervals; ++i)
                            EXPECT_DOUBLE_EQ(sign * (i / 10.0), assembly->times->at(i + 1));
                    }
    }

    TEST(ScheduledScaling, KinematicAndQuasiStaticCrankUsePhysicalDriveTime)
    {
        for (auto analysis : {ScheduledAnalysis::Kinematic, ScheduledAnalysis::QuasiStatic})
            for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
                SCOPED_TRACE(testing::Message() << "analysis " << static_cast<int>(analysis)
                                                << " mode " << static_cast<int>(mode));
                auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
                assembly->simulationParameters->seterrorTol(1.0e-12);
                ASSERT_NO_FATAL_FAILURE(checkScheduledRun(assembly, analysis, mode, Source::Drive, 25));
                const auto slider = assembly->partNamed("/Assembly1/Part3");
                ASSERT_TRUE(slider);
                for (size_t i = 1; i < assembly->times->size(); ++i) {
                    const double angle = 2.0*std::numbers::pi*assembly->times->at(i);
                    const double x = 0.8*std::cos(angle);
                    EXPECT_NEAR(0.8*std::sin(angle) + std::sqrt(1.3*1.3-x*x), slider->ys->at(i), 1.0e-7);
                }
            }
    }

    TEST(ScheduledScaling, EndSecondsSurviveSolverUnitRoundTrip)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springsStatic.asmt");
        const double end = assembly->simulationParameters->tend;
        assembly->runScheduled(ScheduledAnalysis::QuasiStatic, ScalingMode::Automatic);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_FALSE(assembly->times->empty());
        EXPECT_EQ(end, assembly->times->back());
        EXPECT_EQ(end, assembly->asmtTime->getValue());
    }

    TEST(ScheduledScaling, StaticEquilibriumAndSubsequentDefaultRunUseSeparateSystems)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springsStatic.asmt");
        assembly->simulationParameters->tend = 0.0;
        assembly->simulationParameters->seterrorTol(1.0e-12);
        ASSERT_NO_FATAL_FAILURE(checkScheduledRun(assembly, ScheduledAnalysis::QuasiStatic,
                                                  ScalingMode::Automatic, Source::InitialConditions, 0));
        const auto model = assembly->mbdSystem;
        EXPECT_NEAR(1.0 - 2.7553207130286*9.81/100.0, assembly->parts->front()->ys->back(), 1.0e-9);
        assembly->runQUASISTATIC();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_NE(model, assembly->mbdSystem);
        ASSERT_TRUE(assembly->mbdSystem->selectedDimensions());
        ASSERT_EQ(1u, assembly->positionAttempts().size());
        EXPECT_EQ(assembly->positionAttempts().front().outcome, MbD::PositionAssemblyAttempt::Outcome::Accepted);
        EXPECT_NEAR(1.0 - 2.7553207130286*9.81/100.0, assembly->parts->front()->ys->back(), 1.0e-9);
        EXPECT_EQ(2u, assembly->times->size());
        ASSERT_NO_FATAL_FAILURE(checkScheduledRun(assembly, ScheduledAnalysis::QuasiStatic,
                                                  ScalingMode::Identity, Source::InitialConditions, 0));
    }

    TEST(ScheduledScaling, FailedPreparationDoesNotFallBackAndAllowsFreshRun)
    {
        auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
        auto schedule = assembly->simulationParameters;
        const double limit = schedule->translationLimit;
        schedule->translationLimit = 0.0;
        assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
        EXPECT_TRUE(assembly->simulationFailed());
        EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("Movement limits"));
        EXPECT_FALSE(assembly->mbdSystem);
        EXPECT_TRUE(assembly->times->empty());
        schedule->translationLimit = limit;
        ASSERT_NO_FATAL_FAILURE(checkScheduledRun(assembly, ScheduledAnalysis::Kinematic,
                                                  ScalingMode::Automatic, Source::Drive, 25));
        EXPECT_TRUE(assembly->simulationErrorMessage().empty());
    }

    TEST_F(StaticMechanism, PrescribedCrank)
    {
        for (bool automatic : {false, true}) {
            SCOPED_TRACE(automatic);
            assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
            ASSERT_NO_FATAL_FAILURE(solve(automatic, 0.02, 50));
            if (automatic) EXPECT_EQ(Source::Drive, model->selectedDimensions()->timeSource());
            const auto slider = assembly->partNamed("/Assembly1/Part3");
            ASSERT_TRUE(slider);
            for (size_t i = 1; i < assembly->times->size(); ++i) {
                const double angle = 2.0 * std::numbers::pi * assembly->times->at(i);
                const double x = 0.8 * std::cos(angle);
                EXPECT_NEAR(0.8 * std::sin(angle) + std::sqrt(1.3*1.3 - x*x), slider->ys->at(i), 1.0e-7);
            }
        }
    }

    TEST_F(FileMechanism, DrivenSliderFollowsCrankGeometry)
    {
        constexpr double r = 0.8, rod = 1.3, omega = 2.0 * std::numbers::pi;
        for (bool automatic : {false, true}) for (size_t intervals : {25u, 50u}) {
            SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " intervals=" << intervals);
            ASSERT_NO_FATAL_FAILURE(simulate("pistonKineXY.asmt", automatic, true, 1.0, intervals, 1.0e-12));
            if (automatic) EXPECT_NEAR(1.0 / omega, model->mbdUnits->time, 1.0e-12);
            const auto slider = assembly->partNamed("/Assembly1/Part3");
            ASSERT_TRUE(slider);
            ASSERT_EQ(27u, slider->dataSeriesIn->size());
            const size_t stride = intervals / 25;
            for (size_t i = 1; i <= intervals + 1; ++i) {
                const double t = assembly->times->at(i);
                SCOPED_TRACE(t);
                // Crank pin (x,y), with the slider constrained to the positive Y branch.
                const double x = r * std::cos(omega*t), y = r * std::sin(omega*t);
                const double h = std::sqrt(rod*rod - x*x);
                const double dh = omega*x*y/h;
                const double ddh = (omega*omega*(x*x - y*y) - dh*dh)/h;
                EXPECT_NEAR(0.0, slider->xs->at(i), 1.0e-8);
                EXPECT_NEAR(y + h, slider->ys->at(i), 1.0e-7);
                EXPECT_NEAR(omega*x + dh, slider->vys->at(i), 1.0e-6);
                EXPECT_NEAR(-omega*omega*y + ddh, slider->ays->at(i), 1.0e-4);
                if ((i - 1) % stride == 0) {
                    const size_t row = 1 + (i - 1) / stride;
                    const auto saved = std::dynamic_pointer_cast<MbD::PosVelAccData>(slider->dataSeriesIn->at(row));
                    ASSERT_TRUE(saved && saved->rFfF && saved->vFfF && saved->aFfF);
                    EXPECT_NEAR(t, assembly->itimes->at(row), 1.0e-12);
                    EXPECT_NEAR(saved->rFfF->at(1), slider->ys->at(i), 1.0e-7);
                    EXPECT_NEAR(saved->vFfF->at(1), slider->vys->at(i), 1.0e-6);
                    EXPECT_NEAR(saved->aFfF->at(1), slider->ays->at(i), 1.0e-4);
                }
            }
        }
    }

    TEST_F(FileMechanism, DampedSliderMatchesTransientAndGroundForce)
    {
        constexpr double m = 2.7553207130286, k = 100.0, c = 10.0, g = 9.81;
        constexpr double equilibrium = 1.0 - m*g/k, decay = c/(2.0*m);
        const double w = std::sqrt(k/m - decay*decay);
        const double a = 0.72970303805189 - equilibrium, b = (-3.0 + decay*a)/w;
        for (bool highAccuracy : {false, true}) for (bool automatic : {false, true}) {
            SCOPED_TRACE(testing::Message() << "highAccuracy=" << highAccuracy);
            struct Errors { double position, velocity, acceleration, force; };
            Errors previous{};
            for (double tolerance : {1.0e-6, 1.0e-9, 1.0e-10, 1.0e-12}) {
                SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " errorTol=" << tolerance);
                ASSERT_NO_FATAL_FAILURE(simulate("springdamper.asmt", automatic, false, 3.0, 100, tolerance, highAccuracy));
                if (automatic) EXPECT_NEAR(model->mbdUnits->length / 3.0, model->mbdUnits->time, 1.0e-12);
                const auto slider = assembly->parts->at(0);
                const auto forces = assembly->forcesTorques->at(0)->dataSeries;
                ASSERT_EQ(assembly->times->size(), forces->size());
                Errors peak{};
                const Errors budget = tolerance == 1.0e-6 ? Errors{5.0e-4, 3.0e-3, 1.0e-1, 5.0e-2}
                                    : tolerance == 1.0e-9 ? Errors{3.0e-6, 3.0e-5, 2.0e-3, 5.0e-4}
                                    : tolerance == 1.0e-12 ? Errors{3.0e-8, 3.0e-7, 3.0e-6, 1.0e-5}
                                                         : Errors{1.0e-6, 1.0e-5, 5.0e-4, 1.0e-4};
                for (size_t i = 1; i < assembly->times->size(); ++i) {
                    const double t = assembly->times->at(i);
                    SCOPED_TRACE(t);
                    const double envelope = std::exp(-decay*t);
                    const double displacement = envelope * (a*std::cos(w*t) + b*std::sin(w*t));
                    const double v = w*envelope*(b*std::cos(w*t) - a*std::sin(w*t)) - decay*displacement;
                    const double acc = -(k*displacement + c*v)/m;
                    const auto load = std::dynamic_pointer_cast<MbD::ForceTorqueData>(forces->at(i));
                    ASSERT_TRUE(load && load->aFIO);
                    const auto check = [](double actual, double exact, double limit, double& maximum) {
                        EXPECT_NEAR(exact, actual, limit);
                        regression::recordMaximum(maximum, std::abs(actual - exact));
                    };
                    check(slider->ys->at(i), equilibrium + displacement, budget.position, peak.position);
                    check(slider->vys->at(i), v, budget.velocity, peak.velocity);
                    check(slider->ays->at(i), acc, budget.acceleration, peak.acceleration);
                    check(load->aFIO->at(1), -m*(g + acc), budget.force, peak.force);
                }
                if (tolerance != 1.0e-6) {
                    EXPECT_LT(peak.position, previous.position);
                    EXPECT_LT(peak.velocity, previous.velocity);
                    EXPECT_LT(peak.acceleration, previous.acceleration);
                    EXPECT_LT(peak.force, previous.force);
                }
                previous = peak;
            }
        }
    }

    TEST(HistorySensitivity, CancellationRespectsAccumulationMode)
    {
        constexpr double d = 0x1p-27;
        for (bool starting : {false, true}) {
            for (auto mode : {BdfHistoryScale::Mode::Separate, BdfHistoryScale::Mode::Fused}) {
                BdfHistoryScale::Component history(mode);
                history.addState(-1.0, 1.0, 0.0, 1.0e-12);
                if (starting) history.addRate(1.0+d, 1.0-d);
                else history.addState(1.0+d, 1.0-d, 0.0, 1.0e-12);
                EXPECT_EQ(mode == BdfHistoryScale::Mode::Fused ? -0x1p-54 : 0.0, history.rate);
                EXPECT_EQ(2.0, history.arithmetic);
            }
        }
    }

    TEST(HistorySensitivity, RejectsCorruptedHistory)
    {
        // With h=0.25, y=2.5, y0=2 and v0=1.5 the startup rate is 2.5.
        BdfHistoryScale::Component valid(BdfHistoryScale::modeFor(true));
        valid.addState(-8.0, 2.0, 2.5, 1.0e-12);
        valid.addRate(-1.0, 1.5);
        ASSERT_NO_FATAL_FAILURE(valid.checkRate(2.5));
        EXPECT_FATAL_FAILURE({
            BdfHistoryScale::Component corrupted(BdfHistoryScale::modeFor(true));
            corrupted.addState(-8.0, 2.0, 2.5, 1.0e-12);
            corrupted.addRate(-1.0, 1.500001);
            corrupted.checkRate(2.5);
        }, "observed");
    }

    TEST(HistorySensitivity, StartupAndSecondOrderDifferenceWeights)
    {
        // h = 0.25. Startup uses 2.0*(y-y0)/h - v0.
        BdfHistoryScale::Component startup;
        startup.addState(-8.0, 2.0, 2.5, 1.0e-12);
        startup.addRate(-1.0, 1.5);
        EXPECT_DOUBLE_EQ(2.5, startup.rate);
        EXPECT_DOUBLE_EQ(17.5, startup.stored);
        EXPECT_DOUBLE_EQ(17.5, startup.floored);
        EXPECT_DOUBLE_EQ(5.5, startup.arithmetic);

        // BDF2 at constant spacing has weights (6.0, -8.0, 2.0).
        BdfHistoryScale::Component regular;
        regular.addState(-8.0, 2.0, 2.5, 1.0e-12);
        regular.addState(2.0, 1.5, 2.5, 1.0e-12);
        EXPECT_DOUBLE_EQ(2.0, regular.rate);
        EXPECT_DOUBLE_EQ(19.0, regular.stored);
        EXPECT_DOUBLE_EQ(6.0, regular.arithmetic);
        SliderRowLimits limits(1.0);
        limits.addHistory(-2.0, regular);
        EXPECT_DOUBLE_EQ(39.0 * SliderRowLimits::factor, limits.stored);
        EXPECT_DOUBLE_EQ(13.0 * SliderRowLimits::factor, limits.arithmetic);
        EXPECT_GT(1.0e-10, limits.stored);
    }

    TEST(HistorySensitivity, ZeroHistoryAndAlgebraicRows)
    {
        BdfHistoryScale::Component zero;
        zero.addState(-2.0e6, 0.0, 0.0, 1.0e-12);
        SliderRowLimits limits(2.0e-6);
        limits.addHistory(-1.0, zero);
        // A deliberately injected residual with no history rounding error.
        const double injected = 1.5 * limits.current;
        EXPECT_GT(injected, limits.stored);
        EXPECT_GT(injected, limits.arithmetic);
        EXPECT_LE(injected, limits.floored);

        BdfHistoryScale::Component large;
        large.addState(-2.0e6, 1.0e6, 1.0, 1.0e-12);
        SliderRowLimits algebraic(1.0);
        algebraic.addHistory(0.0, large);
        EXPECT_DOUBLE_EQ(algebraic.current, algebraic.stored);
        EXPECT_DOUBLE_EQ(algebraic.current, algebraic.floored);
        EXPECT_DOUBLE_EQ(algebraic.current, algebraic.arithmetic);
    }

    TEST(HistorySensitivity, SplitBoundDetectsCancellationInCurrentJacobian)
    {
        // F_y = 3.0, alpha*F_ydot = -3.0, y = 2.0.
        SliderRowLimits limits(0.0);
        limits.addSplitTerm(3.0, 2.0, 1.0e-12);
        limits.addSplitTerm(-3.0, 2.0, 1.0e-12);
        EXPECT_DOUBLE_EQ(12.0 * SliderRowLimits::factor, limits.split);
        EXPECT_DOUBLE_EQ(0.0, limits.current);
        EXPECT_GT(1.0e-10, limits.split);
    }

    TEST_F(PreparedModel, SpringDamperCorrectorDiagnostics)
    {
        // A fatal assertion still fails the test but only ends its own case.
        auto runCase = [&](bool automatic, double tolerance) {
            SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " tolerance=" << tolerance);
            std::cout << "SliderCase automatic=" << automatic << " tolerance=" << tolerance << '\n';
            model = MbD::System::With();
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/springdamper.asmt");
            assembly->simulationParameters->seterrorTol(tolerance);
            assembly->simulationParameters->hmin = 1.0e-12;
            bind(assembly);
            if (automatic) model->nondimensionalize();
            else model->nondimensionalize(MbD::Units());
            ASSERT_NO_FATAL_FAILURE(initializeGraph());
            model->outputFor(MbD::INPUT);
            model->systemSolver->runAllIC();
            model->outputFor(MbD::INITIALCONDITION);
            auto dynamics = MbD::DynIntegrator::With();
            model->systemSolver->basicIntegrator = dynamics;
            dynamics->setSystem(model->systemSolver.get());
            auto start = std::dynamic_pointer_cast<MbD::BasicDAEIntegrator>(dynamics->integrator);
            ASSERT_TRUE(start);
            auto trace = std::make_shared<SpringDamperTrace>();
            trace->initialize();
            trace->setSystem(start.get());
            start->newtonRaphson = trace;
            dynamics->run();
            EXPECT_EQ(102u, assembly->times->size());
            ASSERT_NO_FATAL_FAILURE(trace->report(*dynamics, tolerance));
        };
        for (bool automatic : {false, true}) for (double tolerance : {1.0e-10, 1.0e-12})
            runCase(automatic,tolerance);
    }

    TEST(TimeScaling, IntegratorRecoversScheduledSecondsInBothDirections)
    {
        for (double scale : {1.0, 0.25, 3.0}) for (double sign : {1.0, -1.0}) {
            SCOPED_TRACE(testing::Message() << scale << " " << sign);
            auto model = std::make_shared<MbD::System>();
            model->mbdUnits = std::make_shared<MbD::Units>(scale, 1.0, 1.0, 1.0);
            model->initialize();
            auto solver = model->systemSolver;
            solver->tstart = sign * 1.0;
            solver->tend = sign * 2.0;
            solver->hout = 0.125;
            solver->hmin = sign > 0.0 ? 0.0 : 0.03125;
            solver->hmax = 0.5;
            solver->nondimensionalizeTimes(model->mbdUnits);
            EXPECT_THROW(solver->nondimensionalizeTimes(model->mbdUnits), SimulationStoppingError);
            model->initializeLocally();
            EXPECT_DOUBLE_EQ(sign, model->physicalTime()->getValue());
            auto output = MbD::DynIntegrator::With();
            output->setSystem(solver.get());
            output->IntegratorInterface::initializeGlobally();
            EXPECT_DOUBLE_EQ(sign, output->direction);
            EXPECT_DOUBLE_EQ(sign * 2.0 / scale, output->tend);
            EXPECT_DOUBLE_EQ(0.125 / scale, output->hout);
            EXPECT_DOUBLE_EQ(sign > 0.0 ? 0.0 : 0.03125 / scale, output->hmin);
            EXPECT_DOUBLE_EQ(0.5 / scale, output->hmax);
            for (int i = 1; i <= 8; ++i) {
                ASSERT_TRUE(output->hasScheduledOutput());
                model->mbdTimeValue(output->tout);
                EXPECT_NEAR(sign * (1.0 + i * 0.125), model->physicalTime()->getValue(), 1.0e-13);
                output->advanceOutputTime();
            }
            EXPECT_FALSE(output->hasScheduledOutput());
        }
    }

    TEST(TimeScaling, RejectsCollapsedEndpointsAndStalledFirstOutputInEitherClock)
    {
        const double eps = std::numeric_limits<double>::epsilon();
        auto units = std::make_shared<MbD::Units>(3.0, 1.0, 1.0, 1.0);
        for (double sign : {1.0, -1.0}) {
            const auto reject = [&](double start, double end, double interval) {
                SCOPED_TRACE(testing::Message() << sign << " " << start << " " << interval);
                auto solver = MbD::SystemSolver::With();
                solver->tstart = sign * start;
                solver->tend = sign * end;
                solver->hout = interval;
                solver->hmin = 0.0;
                solver->hmax = 0.5;
                ASSERT_NO_THROW(solver->validateSimulationTimes());
                EXPECT_THROW(solver->nondimensionalizeTimes(units), SimulationStoppingError);
                EXPECT_EQ(sign * start, solver->tstart);
                EXPECT_EQ(sign * end, solver->tend);
                EXPECT_EQ(interval, solver->hout);
                EXPECT_EQ(0.0, solver->hmin);
                EXPECT_EQ(0.5, solver->hmax);
                EXPECT_NO_THROW(solver->nondimensionalizeTimes(MbD::Units::With()));
            };
            const double adjacent = std::nextafter(100.0, 101.0);
            reject(100.0, adjacent, adjacent - 100.0); // Endpoints coincide after division.
            reject(1.5, 2.0, 0.75 * eps);             // Solver addition stalls.
            reject(1.0, 2.0, eps);                    // Solver advances, recovered seconds repeat.
        }
    }

    TEST(TimeScaling, ValidatesSIAndAllConvertedBoundsBeforeCommitting)
    {
        auto solver = MbD::SystemSolver::With();
        solver->tstart = 1.0;
        solver->tend = 2.0;
        solver->hout = 0.5 * std::numeric_limits<double>::epsilon();
        solver->hmin = 0.0;
        solver->hmax = 1.0;
        auto units = std::make_shared<MbD::Units>(3.0, 1.0, 1.0, 1.0);
        // Division would allow progress in solver coordinates despite an invalid SI schedule.
        EXPECT_THROW(solver->nondimensionalizeTimes(units), SimulationStoppingError);
        solver->hout = 0.125;
        EXPECT_THROW(solver->nondimensionalizeTimes(nullptr), SimulationStoppingError);
        for (double invalid : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            units->time = invalid;
            EXPECT_THROW(solver->nondimensionalizeTimes(units), SimulationStoppingError);
        }
        units->time = 2.0;
        solver->hmin = std::numeric_limits<double>::denorm_min();
        EXPECT_THROW(solver->nondimensionalizeTimes(units), SimulationStoppingError);
        EXPECT_EQ(std::numeric_limits<double>::denorm_min(), solver->hmin);
        units->time = 0.5;
        solver->hmin = 0.125;
        solver->hmax = std::numeric_limits<double>::max();
        EXPECT_THROW(solver->nondimensionalizeTimes(units), SimulationStoppingError);
        EXPECT_EQ(1.0, solver->tstart);
        EXPECT_EQ(2.0, solver->tend);
        EXPECT_EQ(0.125, solver->hout);
        EXPECT_EQ(0.125, solver->hmin);
        EXPECT_EQ(std::numeric_limits<double>::max(), solver->hmax);
        solver->hmax = 0.125;
        solver->nondimensionalizeTimes(units);
        EXPECT_EQ(0.25, solver->hmin);
        EXPECT_EQ(0.25, solver->hmax);
    }

    TEST(TimeScaling, InitialConditionsIgnoreUnusedIntervalsAndInitializationClosesConversion)
    {
        auto solver = MbD::SystemSolver::With();
        solver->tstart = solver->tend = -2.0;
        solver->hout = solver->hmax = 0.0;
        solver->hmin = 0.25;
        auto units = std::make_shared<MbD::Units>(0.5, 1.0, 1.0, 1.0);
        solver->nondimensionalizeTimes(units);
        solver->initializeLocally();
        EXPECT_EQ(-4.0, solver->tstart);
        EXPECT_EQ(-4.0, solver->tend);
        EXPECT_EQ(-4.0, solver->toutFirst);
        EXPECT_EQ(0.25, solver->hmin);
        auto late = MbD::SystemSolver::With();
        late->initializeLocally();
        EXPECT_THROW(late->nondimensionalizeTimes(units), SimulationStoppingError);
    }

    TEST(RuntimeTimeScaling, IndexedSecondsAvoidRepeatedAdditionAtOneSecond)
    {
        const double eps = std::numeric_limits<double>::epsilon();
        for (double sign : {1.0, -1.0}) {
            auto solver = MbD::SystemSolver::With();
            solver->tstart = sign * (1.0 - eps);
            solver->tend = sign * 2.0;
            solver->hout = eps;
            solver->nondimensionalizeTimes(std::make_shared<MbD::Units>(3.0, 1.0, 1.0, 1.0));
            solver->initializeLocally();
            auto output = MbD::DynIntegrator::With();
            output->setSystem(solver.get());
            output->IntegratorInterface::initializeGlobally();
            const double previous = output->tout;
            ASSERT_EQ(sign * 1.0, previous * 3.0);
            // The next representable solver time also maps to exactly one second in magnitude.
            ASSERT_EQ(sign, (previous + sign * output->hout) * 3.0);
            output->advanceOutputTime();
            EXPECT_EQ(sign * (1.0 + eps), output->tout * 3.0);
        }
    }

    TEST(RuntimeTimeScaling, RejectsCollapsedIndexedTimesAndRecovers)
    {
        const double eps = std::numeric_limits<double>::epsilon();
        for (double sign : {1.0, -1.0}) {
            auto solver = MbD::SystemSolver::With();
            solver->tstart = sign * 1.5;
            solver->tend = sign * 2.0;
            solver->hout = eps;
            solver->nondimensionalizeTimes(std::make_shared<MbD::Units>(3.0, 1.0, 1.0, 1.0));
            solver->initializeLocally();
            auto output = MbD::DynIntegrator::With();
            output->setSystem(solver.get());
            output->IntegratorInterface::initializeGlobally();
            const double previous = output->tout;
            ASSERT_EQ(previous, sign * (1.5 + 2 * eps) / 3.0);
            EXPECT_THROW(output->advanceOutputTime(), SimulationStoppingError);
            EXPECT_EQ(previous, output->tout);
            output->hout = 2.0 * eps / 3.0;
            output->advanceOutputTime();
            EXPECT_GT(sign * output->tout, sign * previous);
        }
    }

    TEST(RuntimeTimeScaling, StepsAndRetriesRejectRepeatedSecondsBeforeChangingHistory)
    {
        for (double sign : {1.0, -1.0}) {
            auto model = std::make_shared<MbD::System>();
            model->mbdUnits = std::make_shared<MbD::Units>(3.0, 1.0, 1.0, 1.0);
            model->initialize();
            auto dynamics = MbD::DynIntegrator::With();
            dynamics->setSystem(model->systemSolver.get());
            auto step = MbD::BasicDAEIntegrator::With();
            step->setSystem(dynamics.get());
            step->direction = sign;
            step->t = sign / 3.0;
            step->tnew = sign * 0.5;
            step->h = 0.125;
            step->hnew = std::numeric_limits<double>::epsilon() / 3.0;
            step->order = 1;
            step->orderNew = 2;
            step->tpast->push_back(step->t);
            const auto history = *step->tpast;
            model->mbdTimeValue(step->tnew);
            const double next = step->t + sign * step->hnew;
            ASSERT_NE(next, step->t);
            ASSERT_EQ(step->t * 3.0, next * 3.0);
            EXPECT_THROW(step->incrementTime(), SimulationStoppingError);
            EXPECT_THROW(step->changeTime(), SimulationStoppingError);
            EXPECT_EQ(history, *step->tpast);
            EXPECT_TRUE(step->ypast->empty());
            EXPECT_TRUE(step->ydotpast->empty());
            EXPECT_EQ(0u, step->istep);
            EXPECT_EQ(1u, step->order);
            EXPECT_EQ(0.125, step->h);
            EXPECT_EQ(sign * 0.5, step->tnew);
            EXPECT_EQ(sign * 0.5, model->mbdTimeValue());

            // The same numerical increment is valid in impulse coordinates.
            auto collision = MbD::CollisionIntegrator::With(nullptr);
            collision->setSystem(model->systemSolver.get());
            EXPECT_NO_THROW(collision->validatePhysicalTimeAdvance(step->t, next));
            EXPECT_EQ(sign * 0.5, model->mbdTimeValue());

            // A representable retry is relative to the accepted history, not the rejected trial.
            step->orderNew = 1;
            step->hnew = 0.03125;
            ASSERT_NO_THROW(step->changeTime());
            EXPECT_EQ(step->t + sign * 0.03125, model->mbdTimeValue());
            EXPECT_EQ(history, *step->tpast);
        }
    }

    TEST(RuntimeTimeScaling, RejectsUnrepresentableSecondsAndAllowsAnExactZeroCrossing)
    {
        for (double scale : {0.25, 4.0}) {
            auto model = std::make_shared<MbD::System>();
            model->mbdUnits = std::make_shared<MbD::Units>(scale, 1.0, 1.0, 1.0);
            model->initialize();
            auto output = MbD::QuasiIntegrator::With();
            output->setSystem(model->systemSolver.get());
            output->direction = 1.0;
            output->tout = 0.0;
            output->hout = scale < 1.0 ? std::numeric_limits<double>::denorm_min()
                                       : std::numeric_limits<double>::max();
            EXPECT_THROW(output->advanceOutputTime(), SimulationStoppingError);
            EXPECT_EQ(0.0, output->tout);
            output->tout = -0.25;
            output->hout = 0.25;
            output->advanceOutputTime();
            EXPECT_EQ(0.0, output->tout);
            output->advanceOutputTime();
            EXPECT_EQ(0.25, output->tout);
        }
    }

    class MovementLimitScaling : public SystemDimensions
    {
    protected:
        std::shared_ptr<Part> movingPart;

        void prepare(const std::shared_ptr<MbD::Units>& units, double speed, double omega,
                     double translation, double rotation)
        {
            model = std::make_shared<MbD::System>();
            model->mbdUnits = units;
            model->initialize();
            movingPart = body(2.0, 1.0);
            movingPart->setqXdot(column({speed, 0.0, 0.0}));
            movingPart->setomeOpO(column({0.0, 0.0, omega}));
            movingPart->nondimensionalize(units);
            auto solver = model->systemSolver;
            solver->translationLimit = translation;
            solver->rotationLimit = rotation;
            solver->nondimensionalizeMovementLimits(units);
            model->initializeLocally();
            model->initializeGlobally();
            model->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
        }
    };

    TEST_F(MovementLimitScaling, DimensionlessCutoffsApplyOnBothSidesAndAtEquality)
    {
        for (auto units : {MbD::Units::With(), std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0),
                           std::make_shared<MbD::Units>(2.0, 2.0, 0.5, 1.0)}) {
            const double time = units->time;
            for (bool rotation : {false, true}) {
                for (double rate : {0.5e-15, 1.0e-15, 1.5e-15, 2.0e-15}) {
                    SCOPED_TRACE(testing::Message() << time << " " << rotation << " " << rate);
                    // Hold the solver rate fixed and allow half a second of physical motion.
                    const double speed = rate * units->velocity;
                    const double omega = rate * units->omega;
                    prepare(units, rotation ? 0.0 : speed, rotation ? omega : 0.0,
                            0.5 * speed, 0.5 * omega);
                    const double step = movingPart->suggestSmallerOrAcceptDynStepSize(1.0 / time);
                    EXPECT_NEAR(rate < 1.0e-15 ? 1.0 : 0.5, time * step, 1.0e-12);
                }
            }
        }
    }

    TEST_F(MovementLimitScaling, StartupAndOrdinaryStepsRespectBothLimits)
    {
        for (auto units : {MbD::Units::With(), std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0)}) {
            const double time = units->time;
            for (bool rotation : {false, true}) {
                prepare(units, 2.0, 4.0, 0.5, rotation ? 0.5 : 2.0);
                const auto check = [&](auto integrator) {
                    integrator->setSystem(model->systemSolver.get());
                    integrator->hmin = 0.0;
                    integrator->hmax = 0.75 / time;
                    const double proposed = 1.0 / time;
                    EXPECT_DOUBLE_EQ(rotation ? 0.125 : 0.25,
                                     time * integrator->suggestSmallerOrAcceptFirstStepSize(proposed));
                    EXPECT_DOUBLE_EQ(rotation ? 0.125 : 0.25, time * integrator->suggestSmallerOrAcceptStepSize(proposed));
                    EXPECT_DOUBLE_EQ(0.0625, time * integrator->suggestSmallerOrAcceptStepSize(0.0625 / time));
                    integrator->hmin = 0.375 / time;
                    EXPECT_THROW(integrator->suggestSmallerOrAcceptFirstStepSize(proposed), MbD::TooSmallStepSizeError);
                    EXPECT_THROW(integrator->suggestSmallerOrAcceptStepSize(proposed), MbD::TooSmallStepSizeError);
                };
                check(MbD::DynIntegrator::With());
                check(MbD::QuasiIntegrator::With());
            }
        }
    }

    TEST_F(MovementLimitScaling, DynamicRetryKeepsTheAcceptedStartingRate)
    {
        prepare(MbD::Units::With(), 0.0, 4.0, 1.0, 0.5);
        auto dyn = MbD::DynIntegrator::With();
        dyn->setSystem(model->systemSolver.get());
        dyn->preFirstStep();
        EXPECT_DOUBLE_EQ(0.01, dyn->suggestSmallerOrAcceptFirstStepSize(0.01));
        movingPart->setomeOpO(column({0.0, 0.0, 0.0}));
        EXPECT_DOUBLE_EQ(0.125, dyn->suggestSmallerOrAcceptFirstStepSize(1.0));
    }

    TEST(MovementContinuity, FollowsGearThroughFullTurnsEvenWhenStartingAtRest)
    {
        for (auto analysis : {MbD::ScheduledAnalysis::Kinematic, MbD::ScheduledAnalysis::QuasiStatic})
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (double sign : {-1.0, 1.0})
        for (bool accelerating : {false, true}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/Gears.asmt");
            auto params = assembly->simulationParameters;
            EXPECT_DOUBLE_EQ(std::numbers::pi / 6, params->rotationLimit);
            params->tend = sign * 2;
            params->hout = params->hmax = 1;
            if (accelerating) {
                auto drive = std::dynamic_pointer_cast<MbD::ASMTRotationalMotion>(assembly->motions->at(0));
                ASSERT_TRUE(drive);
                drive->setRotationZ("2*pi*time*time");
            }
            assembly->runScheduledWithPositionRetry(analysis, scaling);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(assembly->times->size(), 4u);
            for (size_t i = 0; i <= 2; ++i) {
                EXPECT_NEAR(assembly->times->at(i + 1), sign * i, 1e-14);
                const auto follower = std::dynamic_pointer_cast<MbD::PosVelAccData>(
                    assembly->parts->at(1)->dataSeries->at(i + 1));
                ASSERT_TRUE(follower && follower->aAFf);
                // The driven shaft starts at pi and turns by half the driver's angle.
                EXPECT_NEAR(follower->aAFf->atij(0, 0), i == 1 ? 1.0 : -1.0, 1e-9);
                EXPECT_NEAR(follower->aAFf->atij(1, 0), 0.0, 1e-9);
            }
        }
    }

    TEST(MovementContinuity, ChecksRelativeDriveAndFasterFollowerBeforePublishing)
    {
        for (bool fasterFollower : {false, true}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/Gears.asmt");
            auto params = assembly->simulationParameters;
            params->tend = params->hout = params->hmax = 1.0;
            if (fasterFollower) {
                auto gear = std::dynamic_pointer_cast<MbD::ASMTGearJoint>(assembly->joints->at(2));
                ASSERT_TRUE(gear);
                gear->radiusI = 2.625;
                gear->radiusJ = 0.375;
                // Driver alone permits 1/12 s. The follower permits only 1/84 s.
                params->hmin = 0.02;
            } else {
                // The explicit per-body limit permits 0.5 s, but the relative
                // direction-cosine constraint permits at most 1/6 s.
                params->rotationLimit = std::numbers::pi;
                params->hmin = 0.2;
            }
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::QuasiStatic, MbD::ScalingMode::Automatic);
            EXPECT_FALSE(assembly->simulationSucceeded());
            EXPECT_NE(assembly->simulationErrorMessage().find("minimum"), std::string::npos);
            ASSERT_EQ(assembly->times->size(), 2u);
            EXPECT_EQ(assembly->times->back(), 0.0);
        }
    }

    TEST_F(MovementLimitScaling, StationaryFrameDoesNotCapTheProposedStep)
    {
        prepare(MbD::Units::With(), 0.0, 0.0, 1.0, 1.0);
        EXPECT_DOUBLE_EQ(1.0e100, movingPart->suggestSmallerOrAcceptDynStepSize(1.0e100));
    }

    TEST_F(MovementLimitScaling, FailedConversionAllowsRetryAndLeavesTimeBoundsAlone)
    {
        auto solver = model->systemSolver;
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        solver->translationLimit = 0.5;
        solver->rotationLimit = -1.0;
        solver->hmin = 0.01;
        solver->hmax = 0.2;
        EXPECT_THROW(solver->nondimensionalizeMovementLimits(units), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(0.5, solver->translationLimit);
        solver->rotationLimit = 0.25;
        units->velocity = 1.0;
        EXPECT_THROW(solver->nondimensionalizeMovementLimits(units), SimulationStoppingError);
        units->calc();
        solver->nondimensionalizeMovementLimits(units);
        EXPECT_DOUBLE_EQ(1.0, solver->translationLimit);
        EXPECT_DOUBLE_EQ(0.25, solver->rotationLimit);
        EXPECT_DOUBLE_EQ(1.0e-15, solver->translationSpeedThreshold());
        EXPECT_DOUBLE_EQ(1.0e-15, solver->rotationSpeedThreshold());
        EXPECT_DOUBLE_EQ(0.01, solver->hmin);
        EXPECT_DOUBLE_EQ(0.2, solver->hmax);
        EXPECT_THROW(solver->nondimensionalizeMovementLimits(units), SimulationStoppingError);
        auto late = MbD::System::With();
        late->systemSolver->translationLimit = late->systemSolver->rotationLimit = 1.0;
        late->initializeLocally();
        EXPECT_THROW(late->systemSolver->nondimensionalizeMovementLimits(units), SimulationStoppingError);
    }

    TEST(AppliedLoadBoundary, PreservesAngularImpulseAcrossUnsampledAndCoincidentKnots)
    {
        // With gravity removed the hinge inertia is constant. Both pulses
        // transfer 0.01 N m s to ground and the opposite impulse to the block.
        constexpr double inertia = 0.00267333 + 0.2 * 0.2 * 0.2;
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (bool high : {false, true})
        for (bool reverse : {false, true})
        for (bool triangle : {false, true})
        for (bool dense : {false, true}) {
            SCOPED_TRACE(testing::Message() << static_cast<int>(scaling) << " " << high
                << " " << reverse << " " << triangle << " " << dense);
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/blockPendulumRevJt_XY.asmt");
            assembly->constantGravity->setg(0,0,0);
            auto load = MbD::ASMTForceTorqueGeneral::With();
            load->setName("Pulse");
            assembly->addForceTorque(load);
            load->setMarkerI(assembly->joints->front()->markerI);
            load->setMarkerJ(assembly->joints->front()->markerJ);
            for (size_t axis = 0; axis < 3; ++axis) {
                load->aFIeKe->at(axis) = "0";
                load->aTIeKe->at(axis) = "0";
            }
            load->aTIeKe->at(2) = triangle
                ? "2*spline(time,1,0,0,0.195,0,0.2,1,0.205,0,0.4,0)"
                : "piecewise(time,functions(0,1,0),transitions(0.195,0.205))";
            auto params = assembly->simulationParameters;
            params->highAccuracy = high;
            params->tstart = reverse ? 0.4 : 0;
            params->tend = reverse ? 0 : 0.4;
            params->hmax = 0.1;
            params->hout = dense ? 0.005 : 0.08;
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, scaling);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(assembly->times->size(), dense ? 82u : 7u);
            auto part = assembly->parts->front();
            const double omega = (reverse ? 0.01 : -0.01) / inertia;
            EXPECT_NEAR(omega, part->omezs->back(), 1e-6);
            if (dense) {
                // Row zero holds input. The first encountered edge reports
                // the outgoing load, also when running backwards.
                EXPECT_NEAR(0, part->omezs->at(40), 1e-7);
                EXPECT_NEAR(omega/2, part->omezs->at(41), 1e-6);
                EXPECT_NEAR(omega, part->omezs->at(42), 1e-6);
                EXPECT_NEAR(triangle ? 0 : -1/inertia, part->alpzs->at(40), 1e-6);
                EXPECT_NEAR(0, part->alpzs->at(42), 1e-6);
            }
        }
    }

    TEST(AppliedLoadBoundary, CoincidentForceSwitchesAtFinalTime)
    {
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/blockPendulumRevJt_XY.asmt");
            assembly->constantGravity->setg(0,0,0);
            auto load = MbD::ASMTForceTorqueGeneral::With();
            load->setName("Axial");
            assembly->addForceTorque(load);
            load->setMarkerI(assembly->joints->front()->markerI);
            load->setMarkerJ(assembly->joints->front()->markerJ);
            assembly->joints->clear();
            for (size_t axis = 0; axis < 3; ++axis) {
                load->aFIeKe->at(axis) = "0";
                load->aTIeKe->at(axis) = "0";
            }
            // Force along the center line. Both terms change at the same
            // instant. The outgoing force must not contribute to the impulse.
            load->aFIeKe->at(0) =
                "piecewise(time,functions(0,1,3),transitions(0.195,0.205))"
                "+piecewise(time,functions(0,1,0),transitions(0.195,0.205))";
            auto params = assembly->simulationParameters;
            params->tend = 0.205;
            params->hout = 0.005;
            params->hmax = 0.1;
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, scaling);
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            ASSERT_EQ(43u, assembly->times->size());
            EXPECT_DOUBLE_EQ(0.205, assembly->times->back());
            EXPECT_NEAR(-0.1, assembly->parts->front()->vxs->back(), 1e-6);
            EXPECT_NEAR(-15, assembly->parts->front()->axs->back(), 1e-6);
        }
    }

    TEST(MechanicalTravel, VerifiesOffGridEndWithoutPublishingAnExtraSample)
    {
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (bool high : {false, true})
        for (bool allowed : {false, true}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/blockPendulumRevJt_XY.asmt");
            assembly->constantGravity->setg(0,0,0);
            assembly->parts->front()->setOmega3D(0,0,1);
            auto stop = MbD::ASMTRotationLimit::With();
            stop->owner = assembly.get();
            stop->setName("Shaft");
            stop->setmotionJoint("/Assembly1/Joint1");
            stop->initMarkers();
            stop->settype("=<");
            stop->setlimit(allowed ? "0.102" : "0.1001");
            stop->settol("1.0e-9");
            assembly->limits->push_back(stop);
            auto params = assembly->simulationParameters;
            params->highAccuracy = high;
            params->tend = 0.101;
            params->hout = 0.02;
            params->hmax = 1.0;
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, scaling);
            ASSERT_EQ(allowed, assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            if (!allowed)
                EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("Mechanical travel limit"));
            ASSERT_EQ(7u, assembly->times->size());
            EXPECT_DOUBLE_EQ(0.1, assembly->times->back());
        }
    }

    TEST(MechanicalTravel, DetectsInteriorSliderPeakAndClipsSearchAtEnd)
    {
        // Signed displacement is 5*(0.213^2 - (|t|-0.213)^2) metres.
        // The entire 1.095 ms violation falls between two output times.
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (bool high : {false, true})
        for (double sign : {1.0, -1.0})
        for (double end : {0.212, 0.4}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/springdamper.asmt");
            assembly->forcesTorques->clear();
            assembly->constantGravity->setg(0, -10 * sign, 0);
            auto part = assembly->parts->front();
            part->setPosition3D(0, 2, 0);
            part->setVelocity3D(0, 2.13, 0);
            auto stop = MbD::ASMTTranslationLimit::With();
            stop->owner = assembly.get();
            stop->setName("Stroke");
            stop->setmotionJoint("/Assembly1/Joint1");
            stop->initMarkers();
            stop->settype(sign > 0 ? "=<" : "=>");
            stop->setlimit(sign > 0 ? "0.226843" : "-0.226843");
            stop->settol("5e-7");
            assembly->limits->push_back(stop);
            auto params = assembly->simulationParameters;
            params->highAccuracy = high;
            params->tend = sign * end;
            params->hmax = 0.04;
            params->hout = 0.05;
            params->hmin = 1e-12;
            params->seterrorTol(1e-10);
            assembly->runScheduled(MbD::ScheduledAnalysis::Dynamic, scaling);
            const auto& message = assembly->simulationErrorMessage();
            ASSERT_EQ(end < 0.213, assembly->simulationSucceeded()) << message;
            if (end > 0.213) {
                ASSERT_NE(std::string::npos, message.find("Mechanical travel limit '/Assembly1/Stroke'")) << message;
                const auto at = message.find("failed at ");
                ASSERT_NE(std::string::npos, at);
                EXPECT_NEAR(sign * 0.213, std::stod(message.substr(at + 10)), 1e-8);
            } else {
                EXPECT_DOUBLE_EQ(sign * 0.2, assembly->times->back());
            }
        }
    }

    TEST(MechanicalTravel, RefinesMarginalHingePeakFromInputWithoutDuplicatingHistory)
    {
        // Pivot inertia 0.01067333 kg m^2. The constant opposing torque
        // gives theta = 2.13*t - 5*t^2 with a maximum of 0.226845 rad.
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (bool high : {false, true})
        for (bool violates : {false, true}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(
                std::string(TEST_DATA_PATH) + "/ASMT/blockPendulumRevJt_XY.asmt");
            assembly->constantGravity->setg(0, 0, 0);
            auto part = assembly->parts->front();
            part->setOmega3D(0, 0, 2.13);
            auto load = MbD::ASMTForceTorqueGeneral::With();
            load->setName("Brake");
            assembly->addForceTorque(load);
            load->setMarkerI(assembly->joints->front()->markerI);
            load->setMarkerJ(assembly->joints->front()->markerJ);
            for (size_t axis = 0; axis < 3; ++axis) {
                load->aFIeKe->at(axis) = "0";
                load->aTIeKe->at(axis) = "0";
            }
            load->aTIeKe->at(2) = "0.1067333";
            auto stop = MbD::ASMTRotationLimit::With();
            stop->owner = assembly.get();
            stop->setName("Shaft");
            stop->setmotionJoint("/Assembly1/Joint1");
            stop->initMarkers();
            stop->settype("=<");
            stop->setlimit(violates ? "0.22684499" : "0.226845");
            stop->settol("1e-9");
            assembly->limits->push_back(stop);
            auto params = assembly->simulationParameters;
            params->highAccuracy = high;
            params->tend = 0.4;
            params->hmax = 0.04;
            params->hout = 0.05;
            params->hmin = 1e-12;
            params->seterrorTol(1e-10);
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, scaling);
            ASSERT_EQ(!violates, assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            EXPECT_DOUBLE_EQ(0.04, params->hmax);
            EXPECT_DOUBLE_EQ(1e-10, params->intAbsTol);
            EXPECT_EQ(1u, assembly->positionAttempts().size());
            if (violates) {
                EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("Mechanical travel limit"));
                EXPECT_LE(assembly->times->back(), 0.2);
            } else {
                ASSERT_EQ(10u, assembly->times->size());
                ASSERT_EQ(10u, part->omezs->size());
                for (size_t i = 1; i < assembly->times->size(); ++i) {
                    const double t = (i - 1) * 0.05;
                    EXPECT_DOUBLE_EQ(t, assembly->times->at(i));
                    EXPECT_NEAR(2.13 - 10 * t, part->omezs->at(i), 1e-7);
                }
            }
        }
    }

    TEST(MechanicalTravel, ChecksGravitySliderBeforePublishingViolations)
    {
        for (auto scaling : {MbD::ScalingMode::Automatic, MbD::ScalingMode::Identity})
        for (bool high : {false, true})
        for (double end : {0.1, 0.2}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/springdamper.asmt");
            assembly->forcesTorques->clear();
            assembly->constantGravity->setg(0, 10, 0);
            // The slider marker is 1 m above the part origin. Ground marker
            // I is at Y=3 with its local Z along world Y, so travel is 5*t^2.
            auto part = assembly->parts->front();
            part->setPosition3D(0, 2, 0);
            part->setVelocity3D(0, 0, 0);
            auto stop = MbD::ASMTTranslationLimit::With();
            stop->owner = assembly.get();
            stop->setName("Stroke");
            stop->setmotionJoint("/Assembly1/Joint1");
            stop->initMarkers();
            stop->settype("=<");
            stop->setlimit("0.05");
            stop->settol("1.0e-9");
            assembly->limits->push_back(stop);
            auto params = assembly->simulationParameters;
            params->highAccuracy = high;
            params->tend = end;
            params->hmax = 0.01;
            params->hout = 0.05;
            params->seterrorTol(1.0e-9);
            assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, scaling);
            if (end == 0.1) {
                ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                EXPECT_NEAR(2.05, part->ys->back(), 1.0e-9);
            } else {
                ASSERT_FALSE(assembly->simulationSucceeded());
                const auto message = assembly->simulationErrorMessage();
                EXPECT_NE(std::string::npos, message.find("Mechanical travel limit '/Assembly1/Stroke'")) << message;
                EXPECT_NE(std::string::npos, message.find(" m, tolerance"));
                EXPECT_LE(assembly->times->back(), 0.1);
            }
        }
    }

    TEST(MechanicalTravel, ChecksRotationBetweenOutputs)
    {
        for (auto analysis : {MbD::ScheduledAnalysis::Kinematic, MbD::ScheduledAnalysis::QuasiStatic}) {
            auto assembly = MbD::ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/Gears.asmt");
            auto stop = MbD::ASMTRotationLimit::With();
            stop->owner = assembly.get();
            stop->setName("Shaft");
            // The follower starts at pi and turns at -pi rad/s. It crosses
            // the lower limit at 0.25 s, before the first requested output.
            stop->setmotionJoint("/Gears/Joint2");
            stop->initMarkers();
            stop->settype("=>");
            stop->setlimit("3*pi/4");
            stop->settol("1.0e-9");
            assembly->limits->push_back(stop);
            auto params = assembly->simulationParameters;
            params->tend = params->hout = 1.0;
            params->hmax = 0.05;
            assembly->runScheduledWithPositionRetry(analysis, MbD::ScalingMode::Automatic);
            ASSERT_FALSE(assembly->simulationSucceeded());
            const auto message = assembly->simulationErrorMessage();
            EXPECT_NE(std::string::npos, message.find("Mechanical travel limit '/Gears/Shaft'")) << message;
            EXPECT_NE(std::string::npos, message.find(" rad, tolerance"));
            EXPECT_EQ(2u, assembly->times->size());
        }
    }

    class LimitScaling : public SystemDimensions
    {
    protected:
        void checkLimit(bool rotation, bool upper)
        {
            auto assembly = MbD::ASMTAssembly::With();
            assembly->mbdSystem = model;
            auto first = body(2.0, 1.0);
            auto second = body(2.0, 1.0);
            std::shared_ptr<MbD::ASMTLimit> source;
            if (rotation) source = MbD::ASMTRotationLimit::With();
            else source = MbD::ASMTTranslationLimit::With();
            source->owner = assembly.get();
            assembly->limits->push_back(source);
            source->markerI = MbD::ASMTMarker::With();
            source->markerJ = MbD::ASMTMarker::With();
            source->markerI->mbdObject = endpoint(first->partFrame, 0.0);
            source->markerJ->mbdObject = endpoint(second->partFrame, 0.0);
            source->settype(upper ? "=<" : "=>");
            source->setlimit("0.5/2.0");
            source->settol("0.03125");
            source->createMbD();
            auto limit = std::dynamic_pointer_cast<MbD::LimitIJ>(source->mbdObject);
            ASSERT_TRUE(limit);
            auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
            if (upper) limit->activate();
            limit->nondimensionalize(units);
            EXPECT_EQ(upper, limit->active);
            EXPECT_EQ(upper ? "=<" : "=>", limit->type);
            EXPECT_EQ("0.5/2.0", source->limit);
            EXPECT_EQ("0.03125", source->tol);
            EXPECT_DOUBLE_EQ(rotation ? 0.25 : 0.5, limit->limit);
            EXPECT_DOUBLE_EQ(rotation ? 0.03125 : 0.0625, limit->tol);
            EXPECT_THROW(limit->nondimensionalize(units), SimulationStoppingError);
            limit->deactivate();
            for (int pass = 0; pass < 2; ++pass) {
                model->initializeLocally();
                model->initializeGlobally();
            }
            model->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
            ASSERT_EQ(1u, limit->constraints->size());
            auto constraint = limit->constraints->front();
            EXPECT_DOUBLE_EQ(limit->limit, constraint->aConstant);
            const auto inactiveCount = model->allConstraints()->size();
            const double scale = rotation ? 1.0 : 0.5;
            for (double excess : {-0.0625, 0.0, 0.015625, 0.0625, -0.015625}) {
                const double q = 0.25 + (upper ? excess : -excess);
                if (rotation)
                    second->setqE(column({0.0, 0.0, std::sin(q / 2.0), std::cos(q / 2.0)}));
                else
                    second->setqX(column({0.0, 0.0, q / scale}));
                model->partsJointsMotionsLimitsDo([](auto item) { item->prePosIC(); });
                EXPECT_NEAR(q - 0.25, scale * constraint->aG, 1.0e-12);
                EXPECT_EQ(excess < 0.03125, model->limitsSatisfied());
                constraint->aG = 0.0; // A stale drag residual must not certify this pose.
                if (excess > 0.03125) {
                    EXPECT_THROW(limit->verifyTravel(*units, 0.0), SimulationStoppingError);
                } else {
                    EXPECT_NO_THROW(limit->verifyTravel(*units, 0.0));
                }
            }
            // Set the exact threshold directly to avoid trigonometric roundoff.
            constraint->aG = upper ? limit->tol : -limit->tol;
            EXPECT_FALSE(limit->satisfied());
            limit->activate();
            EXPECT_EQ(inactiveCount + 1, model->allConstraints()->size());
            model->deactivateLimits();
            EXPECT_FALSE(limit->active);
            EXPECT_EQ(inactiveCount, model->allConstraints()->size());
        }
    };

    TEST_F(LimitScaling, TranslationUpper) { checkLimit(false, true); }
    TEST_F(LimitScaling, TranslationLower) { checkLimit(false, false); }
    TEST_F(LimitScaling, RotationUpper) { checkLimit(true, true); }
    TEST_F(LimitScaling, RotationLower) { checkLimit(true, false); }

    TEST_F(LimitScaling, ScheduledBoundaryAndNonfiniteGeometry)
    {
        auto limit = MbD::TranslationLimitIJ::With();
        auto units = MbD::Units::With();
        limit->type = "=<";
        limit->limit = 0.25;
        limit->tol = 0.0;
        limit->nondimensionalize(units);
        auto first = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        auto second = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        limit->connectsItoJ(first, second);
        model->addLimit(limit);
        limit->initializeGlobally();
        first->aAOe->at(2)->at(2) = 1.0;
        second->rOeO->at(2) = 0.25;
        EXPECT_NO_THROW(limit->verifyTravel(*units, 0.0));
        second->rOeO->at(2) = std::nextafter(0.25, 1.0);
        EXPECT_THROW(limit->verifyTravel(*units, 0.0), SimulationStoppingError);
        second->rOeO->at(2) = -std::numeric_limits<double>::infinity();
        EXPECT_THROW(limit->verifyTravel(*units, 0.0), SimulationStoppingError);
    }

    TEST_F(LimitScaling, InvalidTolerancePreservesBoundAndAllowsRetry)
    {
        auto limit = MbD::TranslationLimitIJ::With();
        auto units = std::make_shared<MbD::Units>(1.0, 1.0, 2.0, 1.0);
        limit->type = "=>";
        limit->limit = -0.5;
        limit->activate();
        for (double tol : {-0.5, std::numeric_limits<double>::quiet_NaN(),
                           std::numeric_limits<double>::denorm_min()}) {
            limit->tol = tol;
            EXPECT_THROW(limit->nondimensionalize(units), SimulationStoppingError);
            EXPECT_DOUBLE_EQ(-0.5, limit->limit);
            EXPECT_TRUE(limit->active);
        }
        limit->tol = 0.0;
        limit->nondimensionalize(units);
        EXPECT_DOUBLE_EQ(-0.25, limit->limit);
        EXPECT_DOUBLE_EQ(0.0, limit->tol);
        limit->connectsItoJ(endpoint(body(2.0, 1.0)->partFrame, 0.0),
                            endpoint(body(2.0, 1.0)->partFrame, 0.0));
        model->addLimit(limit);
        limit->initializeGlobally();
        limit->constraints->front()->aG = 0.0;
        EXPECT_FALSE(limit->satisfied());
    }

    TEST_F(LimitScaling, TranslationRejectsInvalidScaleAndUnrepresentableBound)
    {
        auto limit = MbD::TranslationLimitIJ::With();
        auto units = MbD::Units::With();
        limit->type = "=<";
        limit->limit = 0.5;
        limit->tol = 0.01;
        for (double length : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                              std::numeric_limits<double>::denorm_min()}) {
            units->length = length;
            EXPECT_THROW(limit->nondimensionalize(units), SimulationStoppingError);
            EXPECT_DOUBLE_EQ(0.5, limit->limit);
            EXPECT_DOUBLE_EQ(0.01, limit->tol);
        }
        limit->nondimensionalize(model->mbdUnits);
        EXPECT_DOUBLE_EQ(0.5, limit->limit);
        EXPECT_DOUBLE_EQ(0.01, limit->tol);
    }

    TEST_F(LimitScaling, InvalidUnitsAndLateConversionAreRejected)
    {
        auto limit = MbD::RotationLimitIJ::With();
        limit->type = "=<";
        limit->limit = 0.25;
        limit->tol = 0.01;
        EXPECT_THROW(limit->nondimensionalize(nullptr), SimulationStoppingError);
        auto units = MbD::Units::With();
        units->angle = 2.0;
        EXPECT_THROW(limit->nondimensionalize(units), SimulationStoppingError);
        limit->connectsItoJ(endpoint(body(2.0, 1.0)->partFrame, 0.0),
                            endpoint(body(2.0, 1.0)->partFrame, 0.0));
        model->addLimit(limit);
        limit->initializeGlobally();
        EXPECT_THROW(limit->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(0.25, limit->limit);
        EXPECT_DOUBLE_EQ(0.01, limit->tol);
    }

    TEST_F(SystemDimensions, JointDispatchConvertsOnlyJointOwnedLengths)
    {
        const auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        auto first = endpoint(model->asmFrame, 0.25);
        auto second = endpoint(body(2.0, 1.0)->partFrame, 0.75);
        auto revolute = MbD::RevoluteJoint::With();
        revolute->connectsItoJ(first, second);
        auto link = MbD::SphSphJoint::With();
        link->distanceIJ = 1.5;
        auto gear = MbD::GearJoint::With();
        gear->radiusI = 0.25;
        gear->radiusJ = 0.5;
        auto rack = MbD::RackPinJoint::With();
        rack->pitchRadius = -0.25;
        auto screw = MbD::ScrewJoint::With();
        screw->pitch = -0.125;
        model->addJoint(revolute);
        model->addJoint(link);
        model->addJoint(gear);
        model->addJoint(rack);
        model->addJoint(screw);

        for (const auto& joint : *model->joints)
            joint->nondimensionalize(units);

        EXPECT_EQ(first, revolute->geteFrmI());
        EXPECT_EQ(second, revolute->geteFrmJ());
        EXPECT_EQ(0.25, first->getMarkerFrame()->rpmp->at(0));
        EXPECT_EQ(0.75, second->getMarkerFrame()->rpmp->at(0));
        EXPECT_TRUE(revolute->constraints->empty());
        EXPECT_EQ(3.0, link->distanceIJ);
        EXPECT_EQ(0.5, gear->radiusI);
        EXPECT_EQ(1.0, gear->radiusJ);
        EXPECT_EQ(-0.5, rack->pitchRadius);
        EXPECT_EQ(-0.25, screw->pitch);
        for (const auto& joint : *model->joints) {
            if (joint != revolute)
                EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        }
    }

    TEST(InPlaneJointScaling, ConvertsSignedOffsetOnceBeforeConstraintCreation)
    {
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        auto check = [&](const std::shared_ptr<MbD::InPlaneJoint>& joint, double offset) {
            joint->offset = offset;
            EXPECT_THROW(joint->nondimensionalize(nullptr), SimulationStoppingError);
            EXPECT_EQ(joint->offset, offset);
            joint->nondimensionalize(units);
            EXPECT_EQ(joint->offset, 2.0 * offset);
            EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
            EXPECT_EQ(joint->offset, 2.0 * offset);
        };
        check(MbD::PlanarJoint::With(), -0.125);
        check(MbD::LineInPlaneJoint::With(), 0.25);
        check(MbD::PointInPlaneJoint::With(), 0.125);
    }

    class TransmissionScaling : public SystemDimensions
    {
    protected:
        std::shared_ptr<MbD::ASMTAssembly> assembly = MbD::ASMTAssembly::With();
        std::shared_ptr<MbD::Units> units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        std::shared_ptr<Part> second;

        void bind(const std::shared_ptr<MbD::ASMTJoint>& source)
        {
            assembly->mbdSystem = model;
            auto first = body(2.0, 1.0);
            second = body(2.0, 1.0);
            first->setqX(column({0.0, 0.0, 0.0}));
            second->setqX(column({0.5, 0.0, 0.25}));
            assembly->addJoint(source);
            source->markerI = MbD::ASMTMarker::With();
            source->markerJ = MbD::ASMTMarker::With();
            source->markerI->mbdObject = endpoint(first->partFrame, 0.0);
            source->markerJ->mbdObject = endpoint(second->partFrame, 0.0);
            source->createMbD();
            first->nondimensionalize(units);
            second->nondimensionalize(units);
        }

        void initializeJoint()
        {
            for (int pass = 0; pass < 2; ++pass) {
                model->initializeLocally();
                model->initializeGlobally();
            }
            model->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
        }

        void translateAndRotate()
        {
            // Move by 0.125 m in X and 0.0625 m in Z, then turn 0.25 rad about Z.
            second->setqX(column({1.25, 0.0, 0.625}));
            second->setqE(column({0.0, 0.0, std::sin(0.125), std::cos(0.125)}));
            model->partsJointsMotionsLimitsDo([](auto item) { item->postDynCorrectorIteration(); });
        }
    };

    TEST_F(TransmissionScaling, GearPreservesSignedRatioAndOrbitResidual)
    {
        auto source = MbD::ASMTGearJoint::With();
        source->radiusI = -0.125;
        source->radiusJ = 0.25;
        bind(source);
        auto joint = std::dynamic_pointer_cast<MbD::GearJoint>(source->mbdObject);
        ASSERT_TRUE(joint);
        joint->nondimensionalize(units);
        EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        initializeJoint();
        auto gear = std::dynamic_pointer_cast<MbD::GearConstraintIeJe>(joint->constraints->at(0));
        ASSERT_TRUE(gear);
        EXPECT_DOUBLE_EQ(-0.125, source->radiusI);
        EXPECT_DOUBLE_EQ(0.25, source->radiusJ);
        EXPECT_DOUBLE_EQ(-0.25, gear->radiusI);
        EXPECT_DOUBLE_EQ(0.5, gear->radiusJ);
        EXPECT_DOUBLE_EQ(-0.5, gear->ratio());
        EXPECT_NEAR(0.0, gear->aG, 1.0e-12);
        // Both orbit angles advance by 0.25 rad with fixed body orientations.
        second->setqX(column({std::cos(0.25), std::sin(0.25), 0.5}));
        model->partsJointsMotionsLimitsDo([](auto item) { item->postDynCorrectorIteration(); });
        EXPECT_NEAR(0.125, gear->aG, 1.0e-12);
    }

    TEST_F(TransmissionScaling, RackPreservesSIAndScalesSignedPitchRadius)
    {
        auto source = MbD::ASMTRackPinionJoint::With();
        source->pitchRadius = -0.25;
        bind(source);
        auto joint = std::dynamic_pointer_cast<MbD::RackPinJoint>(source->mbdObject);
        ASSERT_TRUE(joint);
        joint->nondimensionalize(units);
        EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        initializeJoint();
        auto rack = std::dynamic_pointer_cast<MbD::RackPinConstraintIeJe>(joint->constraints->at(0));
        ASSERT_TRUE(rack);
        EXPECT_DOUBLE_EQ(-0.25, source->pitchRadius);
        EXPECT_DOUBLE_EQ(-0.5, rack->pitchRadius);
        EXPECT_NEAR(0.0, rack->aG, 1.0e-12);
        translateAndRotate();
        EXPECT_NEAR(0.0625, units->length * rack->aG, 1.0e-12);
    }

    TEST_F(TransmissionScaling, ScrewPreservesSIAndScalesSignedPitchPerTurn)
    {
        auto source = MbD::ASMTScrewJoint::With();
        source->pitch = -0.125;
        bind(source);
        auto joint = std::dynamic_pointer_cast<MbD::ScrewJoint>(source->mbdObject);
        ASSERT_TRUE(joint);
        joint->nondimensionalize(units);
        EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        initializeJoint();
        auto screw = std::dynamic_pointer_cast<MbD::ScrewConstraintIeJe>(joint->constraints->at(0));
        ASSERT_TRUE(screw);
        EXPECT_DOUBLE_EQ(-0.125, source->pitch);
        EXPECT_DOUBLE_EQ(-0.25, screw->pitch);
        EXPECT_NEAR(0.0, screw->aG, 1.0e-12);
        translateAndRotate();
        EXPECT_NEAR(std::numbers::pi / 8.0 + 0.03125, units->length * screw->aG, 1.0e-12);
    }

    TEST_F(TransmissionScaling, GearValidatesBothRadiiBeforeCommittingEither)
    {
        auto gear = MbD::GearJoint::With();
        gear->radiusI = 0.25;
        EXPECT_THROW(gear->nondimensionalize(units), SimulationStoppingError);
        for (double radius : {0.0, std::numeric_limits<double>::infinity(),
                              std::numeric_limits<double>::max(), std::numeric_limits<double>::denorm_min()}) {
            gear->radiusJ = radius;
            EXPECT_THROW(gear->nondimensionalize(units), SimulationStoppingError);
            EXPECT_DOUBLE_EQ(0.25, gear->radiusI);
            EXPECT_DOUBLE_EQ(radius, gear->radiusJ);
        }
        gear->radiusJ = 0.5;
        gear->nondimensionalize(units);
        EXPECT_DOUBLE_EQ(0.5, gear->radiusI);
        EXPECT_DOUBLE_EQ(1.0, gear->radiusJ);
    }

    TEST_F(TransmissionScaling, InvalidInputsAllowRetryAndZeroPitchIsPreserved)
    {
        auto rack = MbD::RackPinJoint::With();
        auto screw = MbD::ScrewJoint::With();
        rack->pitchRadius = -0.125;
        EXPECT_THROW(rack->nondimensionalize(nullptr), SimulationStoppingError);
        units->length = 0.0;
        EXPECT_THROW(rack->nondimensionalize(units), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(-0.125, rack->pitchRadius);
        units->length = 2.0;
        screw->pitch = std::numeric_limits<double>::denorm_min();
        EXPECT_THROW(screw->nondimensionalize(units), SimulationStoppingError);
        screw->pitch = std::numeric_limits<double>::quiet_NaN();
        EXPECT_THROW(screw->nondimensionalize(units), SimulationStoppingError);
        rack->pitchRadius = screw->pitch = 0.0;
        rack->nondimensionalize(units);
        screw->nondimensionalize(units);
        EXPECT_DOUBLE_EQ(0.0, rack->pitchRadius);
        EXPECT_DOUBLE_EQ(0.0, screw->pitch);
    }

    TEST_F(TransmissionScaling, ExistingConstraintsBlockLateConversion)
    {
        auto i = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        auto j = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        auto check = [&](const auto& joint) {
            joint->connectsItoJ(i, j);
            model->addJoint(joint);
            joint->initializeGlobally();
            EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        };
        auto gear = MbD::GearJoint::With();
        gear->radiusI = gear->radiusJ = 0.25;
        check(gear);
        check(MbD::RackPinJoint::With());
        check(MbD::ScrewJoint::With());
        check(MbD::PlanarJoint::With());
    }

    class CompoundJointScaling : public SystemDimensions
    {
    protected:
        void checkDistance(const std::shared_ptr<MbD::ASMTCompoundJoint>& source, bool planar)
        {
            auto assembly = MbD::ASMTAssembly::With();
            assembly->mbdSystem = model;
            auto first = body(2.0, 1.0);
            auto second = body(2.0, 1.0);
            first->setqX(column({0.0, 0.0, 0.0}));
            second->setqX(column({0.75, 0.0, 0.0}));
            assembly->addJoint(source);
            source->markerI = MbD::ASMTMarker::With();
            source->markerJ = MbD::ASMTMarker::With();
            source->markerI->mbdObject = endpoint(first->partFrame, 0.0);
            source->markerJ->mbdObject = endpoint(second->partFrame, 0.0);
            source->distanceIJ = 0.5;
            source->createMbD();
            auto joint = std::dynamic_pointer_cast<MbD::CompoundJoint>(source->mbdObject);
            ASSERT_TRUE(joint);
            auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
            first->nondimensionalize(units);
            second->nondimensionalize(units);
            joint->nondimensionalize(units);
            EXPECT_DOUBLE_EQ(0.5, source->distanceIJ);
            EXPECT_DOUBLE_EQ(1.0, joint->distanceIJ);
            EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);

            // The first global pass creates the constraints, the second initializes them.
            model->initializeLocally();
            model->initializeGlobally();
            model->initializeLocally();
            model->initializeGlobally();
            model->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
            ASSERT_FALSE(joint->constraints->empty());
            auto distance = joint->constraints->front();
            if (planar) {
                ASSERT_TRUE(std::dynamic_pointer_cast<MbD::DistancexyConstraintIeJe>(distance));
            } else {
                ASSERT_TRUE(std::dynamic_pointer_cast<MbD::DistanceConstraintIeJe>(distance));
            }
            EXPECT_DOUBLE_EQ(1.0, distance->aConstant);
            // At 0.75 m, the SI errors are 0.25 m and 0.3125 m^2 respectively.
            EXPECT_NEAR(planar ? 1.25 : 0.5, distance->aG, 1.0e-12);
            second->setqX(column({1.0, 0.0, 0.0}));
            model->partsJointsMotionsLimitsDo([](auto item) { item->postDynCorrectorIteration(); });
            EXPECT_NEAR(0.0, distance->aG, 1.0e-12);
            distance->lam = planar ? 0.5 : 1.0;
            auto reaction = column({0.0, 0.0, 0.0});
            distance->addToJointForceI(reaction);
            expectComponents(reaction->times(units->force), {-16.0, 0.0, 0.0});
        }
    };

    TEST_F(CompoundJointScaling, SphSphUsesDistance) { checkDistance(MbD::ASMTSphSphJoint::With(), false); }
    TEST_F(CompoundJointScaling, CylSphUsesSquaredDistance) { checkDistance(MbD::ASMTCylSphJoint::With(), true); }
    TEST_F(CompoundJointScaling, RevCylUsesSquaredDistance) { checkDistance(MbD::ASMTRevCylJoint::With(), true); }
    TEST_F(CompoundJointScaling, RevRevUsesSquaredDistance) { checkDistance(MbD::ASMTRevRevJoint::With(), true); }

    TEST_F(CompoundJointScaling, InvalidConversionPreservesDistanceForRetry)
    {
        auto joint = MbD::CompoundJoint::With();
        auto units = MbD::Units::With();
        joint->distanceIJ = 0.5;
        EXPECT_THROW(joint->nondimensionalize(nullptr), SimulationStoppingError);
        for (double length : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                              std::numeric_limits<double>::denorm_min()}) {
            units->length = length;
            EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
            EXPECT_DOUBLE_EQ(0.5, joint->distanceIJ);
        }
        units->length = 2.0;
        for (double distance : {-1.0, std::numeric_limits<double>::quiet_NaN(),
                                std::numeric_limits<double>::denorm_min()}) {
            joint->distanceIJ = distance;
            EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
        }
        joint->distanceIJ = 0.0;
        joint->nondimensionalize(units);
        EXPECT_DOUBLE_EQ(0.0, joint->distanceIJ);
        EXPECT_THROW(joint->nondimensionalize(units), SimulationStoppingError);
    }

    TEST_F(CompoundJointScaling, IdentityFinalizesOnceAndExistingConstraintsBlockConversion)
    {
        auto joint = MbD::CompoundJoint::With();
        joint->distanceIJ = 0.75;
        joint->nondimensionalize(model->mbdUnits);
        EXPECT_DOUBLE_EQ(0.75, joint->distanceIJ);
        EXPECT_THROW(joint->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        auto late = MbD::SphSphJoint::With();
        late->distanceIJ = 0.75;
        auto i = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        auto j = endpoint(body(2.0, 1.0)->partFrame, 0.0);
        late->connectsItoJ(i, j);
        model->addJoint(late);
        late->initializeGlobally();
        EXPECT_THROW(late->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(0.75, late->distanceIJ);
    }

    TEST_F(SystemDimensions, GravityScalingPreservesSIAndRecoversWeightInAllResiduals)
    {
        auto assembly = MbD::ASMTAssembly::With();
        auto source = MbD::ASMTConstantGravity::With();
        source->setg(2.0, 0.0, -9.81);
        assembly->setConstantGravity(source);
        assembly->mbdSystem = model;
        source->createMbD();
        auto field = model->fields->at(0);
        auto original = field->gXYZ;
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        auto part = body(4.0, 1.0);
        part->nondimensionalize(units);
        part->iqX(0);
        field->nondimensionalize(units);
        expectComponents(source->getg(), {2.0, 0.0, -9.81});
        expectComponents(original, {2.0, 0.0, -9.81});
        expectComponents(field->gXYZ, {0.25, 0.0, -1.22625});
        for (auto fill : {&MbD::ConstantGravity::fillDynError,
                          &MbD::ConstantGravity::fillStaticError,
                          &MbD::ConstantGravity::fillAccICIterError}) {
            auto residual = column({0.0, 0.0, 0.0});
            ((*field).*fill)(residual);
            expectComponents(residual->times(units->force), {8.0, 0.0, -39.24});
        }
        EXPECT_THROW(field->nondimensionalize(units), SimulationStoppingError);
    }

    TEST_F(SystemDimensions, GravityScalingRetainsIdentityAndRejectsLateConversion)
    {
        gravity(1.0, -2.0);
        auto field = model->fields->at(0);
        auto original = field->gXYZ;
        field->nondimensionalize(model->mbdUnits);
        EXPECT_EQ(original, field->gXYZ);
        EXPECT_THROW(field->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        gravity(0.0, 0.0);
        auto late = model->fields->at(1);
        late->initializeLocally();
        EXPECT_THROW(late->nondimensionalize(model->mbdUnits), SimulationStoppingError);
    }

    TEST_F(SystemDimensions, GravityScalingFailureLeavesOriginalComponentsForRetry)
    {
        auto field = MbD::ConstantGravity::With();
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        EXPECT_THROW(field->nondimensionalize(units), SimulationStoppingError);
        field->gXYZ = column({1.0, 2.0});
        EXPECT_THROW(field->nondimensionalize(units), SimulationStoppingError);
        auto original = column({1.0, 2.0, 3.0});
        field->gXYZ = original;
        EXPECT_THROW(field->nondimensionalize(nullptr), SimulationStoppingError);
        for (double scale : {0.0, -1.0, 4.0, std::numeric_limits<double>::quiet_NaN()}) {
            units->acceleration = scale;
            EXPECT_THROW(field->nondimensionalize(units), SimulationStoppingError);
        }
        units->acceleration = 8.0;
        for (double value : {std::numeric_limits<double>::infinity(),
                             std::numeric_limits<double>::denorm_min()}) {
            original->at(2) = value;
            EXPECT_THROW(field->nondimensionalize(units), SimulationStoppingError);
            EXPECT_EQ(original, field->gXYZ);
            EXPECT_DOUBLE_EQ(1.0, original->at(0));
            EXPECT_DOUBLE_EQ(2.0, original->at(1));
        }
        original->at(2) = 3.0;
        field->nondimensionalize(units);
        expectComponents(field->gXYZ, {0.125, 0.25, 0.375});
    }

    TEST_F(SystemDimensions, MarkerScalingPreservesSharedSIAndUpdatesBothEndFrames)
    {
        const auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        auto part = body(4.0, 2.0);
        part->qX(column({1.0, 2.0, 3.0}));
        part->qXdot(column({2.0, 3.0, 4.0}));
        const double h = std::sqrt(0.5);
        part->qE(MbD::EulerParameters<double>::With({0.0, 0.0, h, h}));
        part->omeOpO(column({0.0, 0.0, 2.0}));
        auto fixed = model->asmFrame->createMarkerFrame("fixed");
        model->asmFrame->addMarkerFrame(fixed);
        auto moving = std::dynamic_pointer_cast<MbD::MarkerFrameq>(part->partFrame->createMarkerFrame("moving"));
        ASSERT_TRUE(moving);
        part->partFrame->addMarkerFrame(moving);
        moving->addEndFrame(MbD::EndFrameq::With());
        ASSERT_EQ(2u, moving->endFrames->size());
        const auto source = column({0.5, 0.0, 0.0});
        fixed->rpmp = moving->rpmp = source;
        const auto orientation = moving->aApm;

        part->nondimensionalize(units);
        model->asmFrame->nondimensionalizeMarkers(units);
        expectComponents(moving->rpmp, {0.5, 0.0, 0.0});
        part->partFrame->nondimensionalizeMarkers(units);
        EXPECT_NE(fixed->rpmp, moving->rpmp);
        EXPECT_EQ(orientation, moving->aApm);
        expectComponents(source, {0.5, 0.0, 0.0});
        for (int pass = 0; pass < 2; ++pass) {
            model->initializeLocally();
            part->partFrame->simUpdateAll();
            fixed->simUpdateAll();
            moving->simUpdateAll();
            expectComponents(fixed->rOmO, {1.0, 0.0, 0.0});
            // The quarter turn maps the local x offset onto world y.
            expectComponents(moving->rOmO, {2.0, 5.0, 6.0});
            expectComponents(moving->vOmO(), {0.5, 1.5, 2.0});
            expectComponents(moving->pprOmOpEpE->at(0)->at(0), {2.0, 0.0, 0.0});
            for (const auto& end : *moving->endFrames) {
                end->simUpdateAll();
                expectComponents(end->rOeO, {2.0, 5.0, 6.0});
            }
        }
    }

    TEST_F(SystemDimensions, MarkerScalingVisitsEachOwnedMarkerOnceAndRejectsReentry)
    {
        const auto units = std::make_shared<MbD::Units>(1.0, 1.0, 2.0, 1.0);
        auto frame = model->asmFrame;
        auto marker = frame->createMarkerFrame("shared");
        marker->rpmp = column({-2.0, 4.0, 6.0});
        frame->addMarkerFrame(marker);
        frame->addMarkerFrame(marker);
        auto unused = frame->createMarkerFrame("unused");
        unused->rpmp = column({8.0, 0.0, 0.0});
        frame->addMarkerFrame(unused);
        frame->nondimensionalizeMarkers(units);
        expectComponents(marker->rpmp, {-1.0, 2.0, 3.0});
        expectComponents(unused->rpmp, {4.0, 0.0, 0.0});
        EXPECT_THROW(marker->nondimensionalize(units), SimulationStoppingError);
        EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        expectComponents(marker->rpmp, {-1.0, 2.0, 3.0});
    }

    TEST_F(SystemDimensions, MarkerScalingPreservesIdentityAndRejectsLateConversion)
    {
        auto marker = model->asmFrame->createMarkerFrame("fixed");
        const auto offset = marker->rpmp;
        const auto orientation = marker->aApm;
        marker->nondimensionalize(model->mbdUnits);
        EXPECT_EQ(offset, marker->rpmp);
        EXPECT_EQ(orientation, marker->aApm);
        EXPECT_THROW(marker->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        auto part = body(1.0, 1.0);
        endpoint(part->partFrame, 1.0);
        endpoint(model->asmFrame, 1.0);
        model->initializeLocally();
        EXPECT_THROW(part->partFrame->nondimensionalizeMarkers(model->mbdUnits), SimulationStoppingError);
        EXPECT_THROW(model->asmFrame->nondimensionalizeMarkers(model->mbdUnits), SimulationStoppingError);
    }

    TEST_F(SystemDimensions, MarkerScalingFailureLeavesTheWholeContainerInSI)
    {
        auto frame = model->asmFrame;
        auto first = frame->createMarkerFrame("first");
        auto last = frame->createMarkerFrame("last");
        frame->addMarkerFrame(first);
        frame->addMarkerFrame(last);
        const auto source = column({2.0, 0.0, -4.0});
        first->rpmp = source;
        EXPECT_THROW(frame->nondimensionalizeMarkers(nullptr), SimulationStoppingError);
        auto units = MbD::Units::With();
        for (double invalid : {0.0, -1.0, std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            units->length = invalid;
            EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        }
        units->length = 2.0;
        last->rpmp.reset();
        EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        last->rpmp = column({0.0, 0.0});
        EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        last->rpmp = column({0.0, 0.0, std::numeric_limits<double>::denorm_min()});
        EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        units->length = 0.5;
        last->rpmp->at(2) = std::numeric_limits<double>::max();
        EXPECT_THROW(frame->nondimensionalizeMarkers(units), SimulationStoppingError);
        EXPECT_EQ(source, first->rpmp);
        expectComponents(first->rpmp, {2.0, 0.0, -4.0});
        last->rpmp->at(2) = 1.0;
        frame->nondimensionalizeMarkers(units);
        expectComponents(first->rpmp, {4.0, 0.0, -8.0});
        expectComponents(last->rpmp, {0.0, 0.0, 2.0});
    }

    TEST_F(SystemDimensions, PartScalingIncludesBothAccelerationsAndPreservesSharedInputs)
    {
        auto part = body(4.0, 2.0);
        auto shared = column({8.0, -4.0, 2.0});
        part->qX(shared);
        part->qXdot(shared);
        part->qXddot(shared);
        part->setomeOpO(column({0.0, 0.0, 2.0}));
        part->qEddot(column({0.0, 0.0, 1.5, -1.0}));
        auto siInertia = part->aJ;
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        part->nondimensionalize(units);
        expectComponents(shared, {8.0, -4.0, 2.0});
        expectComponents(siInertia, {2.0, 2.0, 0.0});
        expectComponents(part->qX(), {16.0, -8.0, 4.0});
        expectComponents(part->qXdot(), {4.0, -2.0, 1.0});
        expectComponents(part->qXddot(), {1.0, -0.5, 0.25});
        expectComponents(part->qEdot(), {0.0, 0.0, 0.25, 0.0});
        expectComponents(part->qEddot(), {0.0, 0.0, 0.09375, -0.0625});
        expectComponents(part->alpOpO(), {0.0, 0.0, 0.1875});
        EXPECT_THROW(part->nondimensionalize(units), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(2.0, part->m);
        EXPECT_DOUBLE_EQ(16.0, part->qX()->at(0));
    }

    TEST_F(SystemDimensions, PartScalingAtIdentityRetainsObjectsAndRejectsLateConversion)
    {
        auto part = body(0.0, 0.0);
        auto inertia = part->aJ;
        auto x = part->qX(), v = part->qXdot(), a = part->qXddot(), eddot = part->qEddot();
        auto edot = part->qEdot();
        part->nondimensionalize(model->mbdUnits);
        EXPECT_EQ(inertia, part->aJ);
        EXPECT_EQ(x, part->qX());
        EXPECT_EQ(v, part->qXdot());
        EXPECT_EQ(a, part->qXddot());
        EXPECT_EQ(edot, part->qEdot());
        EXPECT_EQ(eddot, part->qEddot());
        EXPECT_THROW(part->nondimensionalize(model->mbdUnits), SimulationStoppingError);
        auto late = body(1.0, 1.0);
        late->initializeLocally();
        EXPECT_THROW(late->nondimensionalize(model->mbdUnits), SimulationStoppingError);
    }

    TEST_F(SystemDimensions, PartScalingFailurePreservesSIStateAndAllowsRetry)
    {
        auto part = body(4.0, 2.0);
        auto units = std::make_shared<MbD::Units>(0.25, 2.0, 0.5, 1.0);
        auto inertia = part->aJ;
        auto x = part->qX();
        x->at(0) = 1.0;
        EXPECT_THROW(part->nondimensionalize(nullptr), SimulationStoppingError);
        units->length = 2.0;
        EXPECT_THROW(part->nondimensionalize(units), SimulationStoppingError);
        units->length = 0.5;
        for (double bad : {std::numeric_limits<double>::infinity(),
                           std::numeric_limits<double>::denorm_min()}) {
            part->qEddot()->at(3) = bad;
            EXPECT_THROW(part->nondimensionalize(units), SimulationStoppingError);
            EXPECT_EQ(x, part->qX());
            EXPECT_EQ(inertia, part->aJ);
            EXPECT_DOUBLE_EQ(4.0, part->m);
            EXPECT_DOUBLE_EQ(1.0, x->at(0));
        }
        part->qEddot()->at(3) = 0.0;
        part->nondimensionalize(units);
        EXPECT_DOUBLE_EQ(2.0, part->m);
        EXPECT_DOUBLE_EQ(2.0, part->qX()->at(0));
    }

    TEST_F(SystemDimensions, GroundingIsTransitiveAndIndependentOfJointOrder)
    {
        auto base = body(100.0, 100.0);
        auto bracket = body(50.0, 50.0);
        auto first = body(2.0, 8.0);
        auto second = body(8.0, 128.0);
        auto ground = endpoint(model->asmFrame, 0.0);
        auto a = endpoint(base->partFrame, 1.0);
        auto b = endpoint(bracket->partFrame, 2.0);
        auto c = endpoint(first->partFrame, 3.0);
        auto d = endpoint(second->partFrame, 4.0);
        fix(b, a);
        fix(c, d);
        fix(a, ground);
        auto hinge = MbD::RevoluteJoint::With();
        hinge->connectsItoJ(b, c);
        model->addJoint(hinge);
        for (int order = 0; order < 2; ++order) {
            const auto scales = model->candidateDimensions();
            EXPECT_EQ(scales.counts().bodies, 4u);
            EXPECT_EQ(scales.counts().movingMasses, 2u);
            EXPECT_EQ(scales.counts().movingArms, 3u);
            EXPECT_EQ(scales.counts().endpoints, 8u);
            EXPECT_NEAR(scales.mass(), 4.0, 4.0e-12);
            EXPECT_NEAR(scales.length(), std::sqrt(8.0), 2.8e-12);
            std::reverse(model->joints->begin(), model->joints->end());
            std::reverse(model->parts->begin(), model->parts->end());
        }
    }

    TEST_F(SystemDimensions, LocalPointArmAndNetGravityBeforeInitialization)
    {
        auto part = body(2.0, 0.0);
        auto hinge = MbD::RevoluteJoint::With();
        auto moving = endpoint(part->partFrame, 0.2);
        auto ground = endpoint(model->asmFrame, 100.0);
        hinge->connectsItoJ(ground, moving);
        model->addJoint(hinge);
        gravity(3.0, -6.0);
        gravity(0.0, 2.0);
        model->systemSolver->tend = -2.0;
        const auto candidate = model->candidateDimensions();
        EXPECT_EQ(candidate.lengthSource(), Source::MovingArm);
        EXPECT_DOUBLE_EQ(candidate.length(), 0.2);
        EXPECT_EQ(candidate.timeSource(), Source::Gravity);
        EXPECT_DOUBLE_EQ(candidate.time(), 0.2);
        model->systemSolver->hout = 1.0e-5;
        part->setqX(column({3.0, 4.0, 5.0}));
        EXPECT_DOUBLE_EQ(model->candidateDimensions().time(), candidate.time());
        gravity(-3.0, 4.0);
        EXPECT_EQ(model->candidateDimensions().timeSource(), Source::Identity);
        moving->getMarkerFrame()->rpmp.reset();
        const auto fallback = model->candidateDimensions();
        EXPECT_EQ(fallback.counts().knownOffsets, 1u);
        EXPECT_EQ(fallback.lengthSource(), Source::AllOffsets);
        EXPECT_DOUBLE_EQ(fallback.length(), 100.0);
    }

    TEST_F(SystemDimensions, UsesInitialSpeedsAndLeavesUnitsAndStateUntouched)
    {
        auto part = body(2.0, 8.0);
        part->setqXdot(column({0.0, -6.0, 0.0}));
        part->setomeOpO(column({0.0, 0.0, 4.0}));
        auto motion = MbD::PrescribedMotion::With("unclassified");
        motion->connectsItoJ(endpoint(model->asmFrame, 0.0), endpoint(part->partFrame, 0.0));
        model->addMotion(motion);
        const auto units = model->mbdUnits;
        const auto rates = part->getqXdot();
        model->systemSolver->tend = 3.0;
        const auto scales = model->candidateDimensions();
        EXPECT_EQ(scales.counts().drives, 1u);
        EXPECT_EQ(scales.counts().knownFrequencies, 0u);
        EXPECT_EQ(scales.timeSource(), Source::InitialMotion);
        EXPECT_NEAR(scales.time(), 0.2, 2.0e-13);
        model->systemSolver->tend = model->systemSolver->tstart;
        EXPECT_EQ(model->candidateDimensions().timeSource(), Source::InitialConditions);
        EXPECT_EQ(model->mbdUnits, units);
        for (double value : {units->time, units->mass, units->length, units->angle, units->aJ,
                             units->velocity, units->omega, units->acceleration, units->alpha,
                             units->force, units->torque, units->impulse, units->angularImpulse})
            EXPECT_DOUBLE_EQ(value, 1.0);
        EXPECT_EQ(rates, part->getqXdot());
        EXPECT_DOUBLE_EQ(rates->at(1), -6.0);
        EXPECT_DOUBLE_EQ(part->getomeOpO()->at(2), 4.0);
    }

    TEST_F(SystemDimensions, FailedQueriesPreserveActiveUnitsAndAllowRecovery)
    {
        const auto active = model->mbdUnits;
        auto part = body(3.0, 12.0);
        part->aJ->at(2) = 100.0;
        EXPECT_THROW(model->candidateDimensions(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(part->aJ->at(2), 100.0);
        part->aJ->at(2) = 0.0;
        model->addJoint(MbD::FixedJoint::With());
        EXPECT_THROW(model->candidateDimensions(), SimulationStoppingError);
        model->joints->clear();
        EXPECT_NEAR(model->candidateDimensions().length(), 2.0, 2.0e-12);
        EXPECT_EQ(model->mbdUnits, active);
        EXPECT_DOUBLE_EQ(active->length, 1.0);
    }

    TEST(PartMassDistributionRadius, ThinRingAndSolidSphereGiveAnalyticalRadii)
    {
        auto body = Part::With("ring");
        body->m = 2.0;
        // A thin ring of radius 3.0 m has every mass element at the same distance.
        body->aJ = Inertia::With({9.0, 9.0, 18.0});
        const Part& part = *body;
        ASSERT_TRUE(part.massDistributionRadius());
        EXPECT_NEAR(*part.massDistributionRadius(), 3.0, 3.0e-12);
        EXPECT_DOUBLE_EQ(body->aJ->at(2), 18.0);
        body->aJ = Inertia::With({18.0, 9.0, 9.0});
        EXPECT_NEAR(part.massDistributionRadius().value(), 3.0, 3.0e-12);

        // Uniform sphere of radius 2.0 m and mass 5.0 kg.
        body->m = 5.0;
        body->aJ = Inertia::With({8.0, 8.0, 8.0});
        EXPECT_NEAR(part.massDistributionRadius().value(), 2.0 * std::sqrt(0.6), 1.6e-12);
    }

    TEST(PartMassDistributionRadius, MasslessAndPointBodiesSupplyNoRadius)
    {
        auto part = Part::With();
        EXPECT_FALSE(part->massDistributionRadius());
        part->m = 2.0;
        part->aJ = Inertia::With({0.0, 0.0, 0.0});
        EXPECT_FALSE(part->massDistributionRadius());
        part->aJ = Inertia::With({0.0, 8.0, 8.0});
        EXPECT_NEAR(part->massDistributionRadius().value(), 2.0, 2.0e-12);
    }

    TEST(PartMassDistributionRadius, RejectsMissingMalformedAndNonphysicalData)
    {
        auto part = Part::With("rotor");
        part->m = 1.0;
        EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
        part->aJ = Inertia::With({1.0, 1.0});
        EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
        part->aJ = Inertia::With({1.0, 1.0, 1.0, 1.0});
        EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
        for (double invalid : {-1.0, std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            part->m = 1.0;
            part->aJ = Inertia::With({1.0, invalid, 1.0});
            EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
            part->aJ->at(1) = 1.0;
            part->m = invalid;
            EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
        }
        part->m = 1.0;
        part->aJ = Inertia::With({1.0, 1.0, 2.0 + 1.0e-9});
        try {
            part->massDistributionRadius();
            FAIL() << "Invalid principal moments accepted";
        }
        catch (const SimulationStoppingError& error) {
            EXPECT_NE(std::string(error.what()).find("rotor"), std::string::npos);
            EXPECT_NE(std::string(error.what()).find("triangle"), std::string::npos);
        }
        part->aJ->at(2) = 2.0 + 1.0e-10;
        EXPECT_TRUE(part->massDistributionRadius());
    }

    TEST(PartMassDistributionRadius, ScalesBeforeSummingAndDividing)
    {
        auto part = Part::With();
        const double largest = std::numeric_limits<double>::max();
        const double smallest = std::numeric_limits<double>::denorm_min();
        part->m = largest;
        part->aJ = Inertia::With({largest, largest, largest});
        EXPECT_NEAR(part->massDistributionRadius().value(), std::sqrt(1.5), 1.3e-12);
        part->m = 1.0e-300;
        part->aJ = Inertia::With({1.0e300, 0.0, 1.0e300});
        EXPECT_NEAR(part->massDistributionRadius().value() / 1.0e300, 1.0, 1.0e-12);
        part->m = 1.0e300;
        part->aJ = Inertia::With({1.0e-300, 1.0e-300, 0.0});
        EXPECT_NEAR(part->massDistributionRadius().value() / 1.0e-300, 1.0, 1.0e-12);
        part->m = smallest;
        part->aJ = Inertia::With({largest, largest, 0.0});
        EXPECT_THROW(part->massDistributionRadius(), SimulationStoppingError);
    }

    TEST(PartMassDistributionRadius, SuppliesPhysicalSamplesToSelector)
    {
        auto first = Part::With();
        first->m = 2.0;
        first->aJ = Inertia::With({4.0, 6.0, 6.0});
        auto second = Part::With();
        second->m = 8.0;
        second->aJ = Inertia::With({64.0, 96.0, 96.0});
        Dimensions::Samples samples;
        for (const auto& part : {first, second})
            samples.bodies.push_back({part->m, part->massDistributionRadius(), 0.0, 0.0});
        const auto scales = Dimensions::select(samples);
        EXPECT_NEAR(scales.mass(), 4.0, 4.0e-12);
        EXPECT_NEAR(scales.length(), std::sqrt(8.0), 2.8e-12);
        EXPECT_EQ(scales.lengthSource(), Source::Radius);
    }

    TEST(CharacteristicDimensions, EmptyAndStaticInputsReportFallbacks)
    {
        Dimensions::Samples input;
        const auto empty = Dimensions::select(input);
        EXPECT_DOUBLE_EQ(empty.mass(), 1.0);
        EXPECT_DOUBLE_EQ(empty.length(), 1.0);
        EXPECT_DOUBLE_EQ(empty.time(), 1.0);
        EXPECT_DOUBLE_EQ(empty.angle(), 1.0);
        EXPECT_EQ(empty.massSource(), Source::Identity);
        EXPECT_EQ(empty.lengthSource(), Source::Identity);
        EXPECT_EQ(empty.timeSource(), Source::InitialConditions);
        EXPECT_EQ(empty.angleSource(), Source::Radian);
        input.end = 1.0;
        input.endpoints = {{0.0, false}, {std::nullopt, true}};
        input.driveFrequencies = {0.0, std::nullopt};
        const auto stationary = Dimensions::select(input);
        EXPECT_EQ(stationary.timeSource(), Source::Identity);
        EXPECT_EQ(stationary.lengthSource(), Source::Identity);
        EXPECT_EQ(stationary.counts().knownOffsets, 1u);
        EXPECT_EQ(stationary.counts().knownFrequencies, 0u);
    }

    TEST(CharacteristicDimensions, MovingSamplesDetermineMassAndRadiusInEitherOrder)
    {
        Dimensions::Samples input;
        input.bodies = {{2.0, 2.0, 0.0, 0.0}, {8.0, 4.0, 0.0, 0.0},
                        {500.0, 1.0, 10.0, 20.0, true}, {0.0, std::nullopt, 5.0, 9.0}};
        input.endpoints = {{100.0, false}};
        input.driveFrequencies = {8.0};
        for (int order = 0; order < 2; ++order) {
            const auto d = Dimensions::select(input);
            EXPECT_NEAR(d.mass(), 4.0, 4.0e-12);
            EXPECT_NEAR(d.length(), std::sqrt(8.0), 2.8e-12);
            EXPECT_EQ(d.massSource(), Source::MovingMass);
            EXPECT_EQ(d.lengthSource(), Source::Radius);
            EXPECT_EQ(d.timeSource(), Source::InitialConditions);
            EXPECT_DOUBLE_EQ(d.time(), 1.0);
            EXPECT_EQ(d.counts().bodies, 4u);
            EXPECT_EQ(d.counts().movingMasses, 2u);
            EXPECT_EQ(d.counts().radii, 2u);
            std::reverse(input.bodies.begin(), input.bodies.end());
        }
    }

    TEST(CharacteristicDimensions, PointPendulumUsesMovingArmAndGravity)
    {
        Dimensions::Samples input;
        input.end = 0.1;
        input.gravity = 5.0;
        input.bodies = {{0.2, std::nullopt, 0.0, 0.0}};
        input.endpoints = {{0.0, true}, {0.2, false}, {0.0, false}, {std::nullopt, false}};
        const auto d = Dimensions::select(input);
        EXPECT_EQ(d.lengthSource(), Source::MovingArm);
        EXPECT_DOUBLE_EQ(d.length(), 0.2);
        EXPECT_DOUBLE_EQ(d.time(), 0.2);
        EXPECT_EQ(d.timeSource(), Source::Gravity);
        EXPECT_EQ(d.counts().movingArms, 1u);
        EXPECT_EQ(d.counts().knownOffsets, 3u);
        EXPECT_EQ(d.counts().endpoints, 4u);
        input.endpoints.front().offset = 100.0;
        EXPECT_DOUBLE_EQ(Dimensions::select(input).length(), d.length());
    }

    TEST(CharacteristicDimensions, OffsetRmsIncludesRepeatedAndZeroSamples)
    {
        Dimensions::Samples input;
        input.endpoints = {{3.0, true}, {3.0, true}, {0.0, false}, {std::nullopt, false}};
        const auto d = Dimensions::select(input);
        EXPECT_EQ(d.lengthSource(), Source::AllOffsets);
        EXPECT_DOUBLE_EQ(d.length(), std::sqrt(6.0));
        input.endpoints.push_back({4.0, false});
        input.endpoints.push_back({3.0, false});
        EXPECT_DOUBLE_EQ(Dimensions::select(input).length(), std::sqrt(12.5));
    }

    TEST(CharacteristicDimensions, KnownDrivesTakePriorityOverBothRatesAndGravity)
    {
        Dimensions::Samples input;
        input.end = 1.0;
        input.gravity = 100.0;
        input.bodies = {{1.0, 1.0, 50.0, 0.0}};
        input.driveFrequencies = {2.0, std::nullopt, 8.0};
        const auto d = Dimensions::select(input);
        EXPECT_EQ(d.timeSource(), Source::Drive);
        EXPECT_NEAR(d.time(), 0.25, 2.5e-13);
        EXPECT_EQ(d.counts().drives, 3u);
        EXPECT_EQ(d.counts().knownFrequencies, 2u);
    }

    TEST(CharacteristicDimensions, CombinesRmsRatesAndPrefersGravityOnTie)
    {
        Dimensions::Samples input;
        input.end = 1.0;
        input.gravity = 2.0;
        input.bodies = {{3.0, 2.0, 6.0, 4.0}, {0.0, std::nullopt, 90.0, 90.0},
                        {8.0, 2.0, 80.0, 90.0, true}};
        const auto d = Dimensions::select(input);
        EXPECT_EQ(d.timeSource(), Source::InitialMotion);
        EXPECT_DOUBLE_EQ(d.time(), 0.2);
        input.gravity = 50.0;
        EXPECT_EQ(Dimensions::select(input).timeSource(), Source::Gravity);
        input.bodies.push_back({1.0, 0.0, 0.0, 0.0});
        input.gravity = 0.0;
        EXPECT_DOUBLE_EQ(Dimensions::select(input).time(), std::sqrt(2.0) / 5.0);
    }

    TEST(CharacteristicDimensions, DurationCutoffIsInclusiveInBothDirections)
    {
        Dimensions::Samples input;
        input.start = 5.0;
        input.bodies = {{1.0, 1.0, 0.0, 0.25}};
        for (double direction : {-1.0, 1.0}) {
            input.end = input.start + direction * 4.0;
            const auto d = Dimensions::select(input);
            EXPECT_DOUBLE_EQ(d.time(), 4.0);
            EXPECT_EQ(d.timeSource(), Source::InitialMotion);
            input.end = input.start + direction * 3.0;
            EXPECT_EQ(Dimensions::select(input).timeSource(), Source::Identity);
        }
        input.bodies.front().angularSpeed = 1.0e-55;
        EXPECT_EQ(Dimensions::select(input).timeSource(), Source::Identity);
    }

    TEST(CharacteristicDimensions, ExtremeFiniteScalesAvoidIntermediateOverflow)
    {
        Dimensions::Samples input;
        input.end = 1.0;
        input.bodies = {{1.0e300, std::nullopt, 0.0, 0.0}, {1.0e-300, std::nullopt, 0.0, 0.0}};
        input.endpoints = {{3.0e299, false}, {4.0e299, false}};
        input.gravity = 1.0e-300;
        const auto d = Dimensions::select(input);
        EXPECT_NEAR(d.mass(), 1.0, 1.0e-12);
        EXPECT_NEAR(d.length() / 1.0e299, std::sqrt(12.5), 3.6e-12);
        EXPECT_NEAR(d.time() / 1.0e300, std::sqrt(std::sqrt(0.125)), 6.0e-13);
        input.bodies = {{1.0, 1.0e-10, 1.0e300, 0.0}};
        input.gravity = 0.0;
        EXPECT_DOUBLE_EQ(Dimensions::select(input).time(), 1.0e-310);
        input.bodies = {{1.0, 1.0, 0.0, 1.0e308}};
        EXPECT_DOUBLE_EQ(Dimensions::select(input).time(), 1.0e-308);
        input.bodies.front().centerSpeed = 1.0e308;
        EXPECT_NEAR(Dimensions::select(input).time() * 1.0e308, std::sqrt(0.5), 1.0e-12);
    }

    TEST(CharacteristicDimensions, SlowCombinedMotionHasRepresentableTime)
    {
        Dimensions::Samples input;
        input.end = 1.7e308;
        input.bodies = {{1.0, 1.0, 5.0e-309, 5.0e-309}};
        const auto d = Dimensions::select(input);
        EXPECT_EQ(d.timeSource(), Source::InitialMotion);
        EXPECT_NEAR(d.time() / 1.0e308, std::sqrt(2.0), 1.5e-12);
    }

    TEST(CharacteristicDimensions, InvalidInputsFailWithoutChangingPriorSelection)
    {
        Dimensions::Samples input;
        input.end = 1.0;
        input.bodies = {{3.0, 2.0, 0.0, 0.0}};
        const auto prior = Dimensions::select(input);
        const double nan = std::numeric_limits<double>::quiet_NaN();
        for (double invalid : {-1.0, nan, std::numeric_limits<double>::infinity()}) {
            auto bad = input;
            bad.bodies.front().mass = invalid;
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
            bad = input;
            bad.bodies.front().radius = invalid;
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
            bad = input;
            bad.bodies.front().centerSpeed = invalid;
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
            bad = input;
            bad.gravity = invalid;
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
            bad = input;
            bad.endpoints = {{invalid, false}};
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
            bad = input;
            bad.driveFrequencies = {invalid};
            EXPECT_THROW(Dimensions::select(bad), SimulationStoppingError);
        }
        input.driveFrequencies = {std::numeric_limits<double>::denorm_min()};
        EXPECT_THROW(Dimensions::select(input), SimulationStoppingError);
        input.driveFrequencies = {2.0};
        EXPECT_DOUBLE_EQ(Dimensions::select(input).time(), 0.5);
        EXPECT_DOUBLE_EQ(prior.time(), 1.0);
        input.start = nan;
        EXPECT_THROW(Dimensions::select(input), SimulationStoppingError);
        Dimensions::Samples tiny;
        tiny.endpoints.resize(8, {0.0, true});
        tiny.endpoints.front().offset = std::numeric_limits<double>::denorm_min();
        EXPECT_THROW(Dimensions::select(tiny), SimulationStoppingError);
    }
}
