#include <gtest/gtest.h>

#include "ASMTAssembly.h"
#include "ASMTGeneralMotion.h"
#include "ASMTTime.h"
#include "PhysicalTime.h"
#include "Constant.h"
#include "Cosine.h"
#include "FullMotion.h"
#include "Negative.h"
#include "Orientation.h"
#include "Product.h"
#include "Reciprocal.h"
#include "SimulationStoppingError.h"
#include "Sine.h"
#include "Sum.h"
#include "SymTime.h"
#include "System.h"
#include "SystemSolver.h"
#include "Translation.h"
#include "ZRotation.h"
#include "ZTranslation.h"

#include <limits>
#include <numbers>

namespace {
    using namespace MbD;

    struct NeverSample : Symbolic {
        double getValue() override { throw std::logic_error("Sampled live expression"); }
        Symsptr differentiateWRT(Symsptr) override { throw std::logic_error("Differentiated live expression"); }
    };

    class MotionFrequency : public testing::Test
    {
    protected:
        std::shared_ptr<SymTime> clockNode = std::make_shared<SymTime>();
        std::shared_ptr<ZRotation> rotation = ZRotation::With();
        std::shared_ptr<ZTranslation> translation = ZTranslation::With();

        static Symsptr scale(double multiplier, Symsptr x)
        {
            return std::make_shared<Product>(Constant::With(multiplier), x);
        }

        std::optional<double> angular(Symsptr expression)
        {
            rotation->eulerAngleIJJBlks->at(2) = expression;
            return rotation->characteristicAngularFrequency(*clockNode);
        }

        std::optional<double> linear(Symsptr expression)
        {
            translation->dispIJIBlks->at(2) = expression;
            return translation->characteristicAngularFrequency(*clockNode);
        }
    };

    TEST_F(MotionFrequency, OnlyAngularSlopeIsAFrequency)
    {
        auto ramp = std::make_shared<Sum>(Constant::With(0.5), scale(-4.0, clockNode));
        clockNode->setValue(3.5);
        EXPECT_DOUBLE_EQ(angular(ramp).value(), 4.0);
        EXPECT_FALSE(linear(ramp));
        EXPECT_DOUBLE_EQ(clockNode->getValue(), 3.5);
        EXPECT_EQ(rotation->eulerAngleIJJBlks->at(2), ramp);
        EXPECT_EQ(translation->dispIJIBlks->at(2), ramp);
        EXPECT_FALSE(angular(Constant::With(5.0)));
        EXPECT_FALSE(PrescribedMotion::With("base")->characteristicAngularFrequency(*clockNode));
    }

    TEST_F(MotionFrequency, PhaseSlopeSurvivesOffsetsSignsAndConstantDivision)
    {
        const auto phase = std::make_shared<Sum>(Constant::With(3.0), scale(-8.0, clockNode));
        auto wave = std::make_shared<Cosine>(phase);
        auto signal = std::make_shared<Sum>(Constant::With(1.0), scale(-0.2, wave));
        EXPECT_DOUBLE_EQ(angular(signal).value(), 8.0);
        EXPECT_DOUBLE_EQ(linear(signal).value(), 8.0);
        auto half = std::make_shared<Reciprocal>(Constant::With(2.0));
        auto argument = std::make_shared<Product>(half, std::make_shared<Negative>(phase));
        EXPECT_DOUBLE_EQ(linear(Sine::With(argument)).value(), 4.0);
        EXPECT_FALSE(linear(scale(0.0, wave)));
        EXPECT_FALSE(angular(Sine::With(Constant::With(1.0))));
    }

    TEST_F(MotionFrequency, UnsupportedAndNonlinearFormsStayUnknownWithoutSampling)
    {
        auto live = std::make_shared<NeverSample>();
        auto wave = Sine::With(clockNode);
        EXPECT_FALSE(angular(std::make_shared<Product>(clockNode, live)));
        EXPECT_FALSE(angular(std::make_shared<Sum>(wave, live)));
        EXPECT_FALSE(linear(Sine::With(std::make_shared<Product>(clockNode, clockNode))));
        EXPECT_FALSE(angular(std::make_shared<Reciprocal>(clockNode)));
        EXPECT_FALSE(angular(std::make_shared<Product>(wave, wave)));
        EXPECT_FALSE(linear(std::make_shared<Sum>(wave, Sine::With(scale(2.0, clockNode)))));
        auto unrelated = std::make_shared<Variable>("time");
        EXPECT_FALSE(angular(unrelated));
    }

    TEST_F(MotionFrequency, ModelTimeCannotImpersonateEitherSystemClock)
    {
        auto assembly = ASMTAssembly::With();
        auto first = System::With();
        auto second = System::With();
        assembly->mbdSystem = first;
        rotation->eulerAngleIJJBlks->at(2) = scale(3.0, assembly->geoTime());
        EXPECT_FALSE(rotation->characteristicAngularFrequency(*first->time));
        rotation->eulerAngleIJJBlks->at(2) = scale(3.0, first->physicalTime());
        assembly->mbdSystem = second;
        EXPECT_DOUBLE_EQ(rotation->characteristicAngularFrequency(*first->time).value(), 3.0);
        EXPECT_FALSE(rotation->characteristicAngularFrequency(*second->time));
    }

    TEST_F(MotionFrequency, SharedNodesCancellationAndExtendedRange)
    {
        auto shared = scale(2.0, clockNode);
        EXPECT_DOUBLE_EQ(angular(std::make_shared<Sum>(shared, shared)).value(), 4.0);
        auto large = scale(1.0e100, clockNode);
        auto cancel = std::make_shared<Negative>(large);
        EXPECT_FALSE(angular(std::make_shared<Sum>(large, cancel)));
        EXPECT_DOUBLE_EQ(angular(std::make_shared<Sum>(large, shared, cancel)).value(), 2.0);
        auto overflow = scale(1.0e200, scale(1.0e200, clockNode));
        EXPECT_NEAR(angular(scale(1.0e-200, overflow)).value() / 1.0e200, 1.0, 1.0e-12);
        EXPECT_THROW(angular(overflow), SimulationStoppingError);
        EXPECT_THROW(angular(scale(1.0e-200, scale(1.0e-200, clockNode))), SimulationStoppingError);
    }

    TEST_F(MotionFrequency, RejectsMalformedExpressionsAndRecovers)
    {
        rotation->name = "spindle";
        auto loop = std::make_shared<Negative>();
        loop->xx = loop;
        EXPECT_THROW(angular(loop), SimulationStoppingError);
        loop->xx.reset();
        EXPECT_THROW(angular(nullptr), SimulationStoppingError);
        EXPECT_THROW(angular(Constant::With(std::numeric_limits<double>::infinity())), SimulationStoppingError);
        try {
            angular(std::make_shared<Reciprocal>(Constant::With(0.0)));
            FAIL() << "Zero divisor accepted";
        }
        catch (const SimulationStoppingError& e) {
            EXPECT_NE(std::string(e.what()).find("spindle"), std::string::npos);
            EXPECT_NE(std::string(e.what()).find("angle[2]"), std::string::npos);
        }
        translation->dispIJIBlks.reset();
        EXPECT_THROW(translation->characteristicAngularFrequency(*clockNode), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(angular(clockNode).value(), 1.0);
    }

    TEST_F(MotionFrequency, OrientationPermitsOneSpinAndRejectsMixedAngularForms)
    {
        auto motion = std::make_shared<Orientation>();
        motion->initialize();
        motion->dispIJIBlks.reset(); // Orientation does not prescribe displacement.
        auto& angles = *motion->eulerAngleIJJBlks;
        const PrescribedMotion& drive = *motion;
        EXPECT_FALSE(drive.characteristicAngularFrequency(*clockNode));
        angles.at(0) = scale(-4.0, clockNode);
        angles.at(2) = Constant::With(0.75);
        EXPECT_DOUBLE_EQ(drive.characteristicAngularFrequency(*clockNode).value(), 4.0);
        angles.at(1) = scale(4.0, clockNode);
        EXPECT_FALSE(drive.characteristicAngularFrequency(*clockNode));
        angles.at(1) = Sine::With(scale(4.0, clockNode));
        EXPECT_FALSE(drive.characteristicAngularFrequency(*clockNode));
        angles.at(0) = std::make_shared<Cosine>(scale(-4.0, clockNode));
        EXPECT_DOUBLE_EQ(drive.characteristicAngularFrequency(*clockNode).value(), 4.0);
    }

    TEST_F(MotionFrequency, TranslationRecognizesQuadratureButRejectsDriftAndDifferentRates)
    {
        auto motion = std::make_shared<Translation>();
        motion->initialize();
        motion->eulerAngleIJJBlks.reset();
        auto& xyz = *motion->dispIJIBlks;
        auto phase = scale(6.0, clockNode);
        xyz.at(0) = Sine::With(phase);
        xyz.at(1) = scale(-0.5, std::make_shared<Cosine>(phase));
        EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), 6.0);
        xyz.at(2) = scale(6.0, clockNode);
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        xyz.at(2) = Sine::With(scale(8.0, clockNode));
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        xyz.at(2) = std::make_shared<NeverSample>();
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
    }

    TEST_F(MotionFrequency, FullMotionChecksBothBlocksAndAcceptsOneSharedFrequency)
    {
        auto motion = FullMotion::With();
        auto& xyz = *motion->dispIJIBlks;
        auto& angles = *motion->eulerAngleIJJBlks;
        auto phase = scale(8.0, clockNode);
        angles.at(2) = phase;
        EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), 8.0);
        xyz.at(1) = Sine::With(phase);
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        angles.at(2) = std::make_shared<Cosine>(phase);
        xyz.at(0) = scale(0.1, angles.at(2));
        EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), 8.0);
        angles.at(0) = Sine::With(scale(2.0, clockNode));
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        angles.at(0) = Sine::With(std::make_shared<SymTime>());
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
    }

    TEST_F(MotionFrequency, RelativeToleranceChecksExtremesRegardlessOfAxisOrder)
    {
        auto motion = FullMotion::With();
        auto& xyz = *motion->dispIJIBlks;
        for (const double rate : {1.0e-200, 1.0, 1.0e200}) {
            const double high = rate * (1.0 + 0.75e-12);
            xyz.at(0) = Sine::With(scale(rate, clockNode));
            xyz.at(1) = Sine::With(scale(high, clockNode));
            xyz.at(2) = Constant::With(0.0);
            EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), high);
            std::swap(xyz.at(0), xyz.at(1));
            EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), high);
            // Both extremes are near the middle rate, but too far from each other.
            xyz.at(2) = Sine::With(scale(rate * (1.0 + 1.5e-12), clockNode));
            EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        }
    }

    TEST_F(MotionFrequency, UnknownComponentDoesNotMaskErrorsInLaterAxes)
    {
        auto motion = FullMotion::With();
        motion->name = "platform";
        motion->dispIJIBlks->at(0) = std::make_shared<NeverSample>();
        motion->eulerAngleIJJBlks->at(2).reset();
        try {
            motion->characteristicAngularFrequency(*clockNode);
            FAIL() << "Missing angle accepted";
        }
        catch (const SimulationStoppingError& e) {
            EXPECT_NE(std::string(e.what()).find("platform"), std::string::npos);
            EXPECT_NE(std::string(e.what()).find("angle[2]"), std::string::npos);
        }
        motion->eulerAngleIJJBlks->at(2) = Sine::With(clockNode);
        EXPECT_FALSE(motion->characteristicAngularFrequency(*clockNode));
        motion->dispIJIBlks->at(0) = Constant::With(0.0);
        EXPECT_DOUBLE_EQ(motion->characteristicAngularFrequency(*clockNode).value(), 1.0);
        motion->dispIJIBlks->resize(2);
        EXPECT_THROW(motion->characteristicAngularFrequency(*clockNode), SimulationStoppingError);
    }

    TEST_F(MotionFrequency, SystemCombinesDistinctDrivesOnceAndTracksUnknowns)
    {
        const auto model = System::With();
        auto general = FullMotion::With();
        auto phase = scale(8.0, model->time);
        general->dispIJIBlks->at(0) = Sine::With(phase);
        general->eulerAngleIJJBlks->at(2) = std::make_shared<Cosine>(phase);
        rotation->eulerAngleIJJBlks->at(2) = scale(-2.0, model->time);
        translation->dispIJIBlks->at(2) = Sine::With(scale(3.0, clockNode)); // foreign clock
        model->addMotion(general);
        model->addMotion(rotation);
        model->addMotion(translation);
        const auto units = model->mbdUnits;
        model->mbdTimeValue(0.75);
        const auto scales = model->candidateDimensions();
        EXPECT_EQ(scales.counts().drives, 3u);
        EXPECT_EQ(scales.counts().knownFrequencies, 2u);
        EXPECT_EQ(scales.timeSource(), CharacteristicDimensions::Source::Drive);
        EXPECT_NEAR(scales.time(), 0.25, 2.5e-13);

        general->dispIJIBlks->at(0) = Sine::With(scale(4.0, model->time));
        const auto conflict = model->candidateDimensions();
        EXPECT_EQ(conflict.counts().knownFrequencies, 1u);
        EXPECT_DOUBLE_EQ(conflict.time(), 0.5);
        rotation->eulerAngleIJJBlks->at(2) = Constant::With(0.0);
        const auto unknown = model->candidateDimensions();
        EXPECT_EQ(unknown.counts().knownFrequencies, 0u);
        EXPECT_EQ(unknown.timeSource(), CharacteristicDimensions::Source::Identity);
        EXPECT_EQ(model->mbdUnits, units);
        EXPECT_DOUBLE_EQ(model->mbdTimeValue(), 0.75);
    }

    TEST_F(MotionFrequency, FailedSystemQueryPreservesTheClockAndCanBeRetried)
    {
        const auto model = System::With();
        const auto units = model->mbdUnits;
        const auto clock = model->time;
        model->mbdTimeValue(0.125);
        model->addMotion(rotation);
        rotation->eulerAngleIJJBlks->at(2) = std::make_shared<Reciprocal>(Constant::With(0.0));
        EXPECT_THROW(model->candidateDimensions(), SimulationStoppingError);
        EXPECT_EQ(model->time, clock);
        EXPECT_DOUBLE_EQ(model->mbdTimeValue(), 0.125);
        EXPECT_EQ(model->mbdUnits, units);
        EXPECT_DOUBLE_EQ(units->time, 1.0);
        rotation->eulerAngleIJJBlks->at(2) = scale(4.0, clock);
        model->time.reset();
        EXPECT_THROW(model->candidateDimensions(), SimulationStoppingError);
        model->time = clock;
        EXPECT_DOUBLE_EQ(model->candidateDimensions().time(), 0.25);
    }

    TEST_F(MotionFrequency, BoundGeneralMotionUsesTheAssemblyClockWithoutSampling)
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/converted/robot.asmt");
        std::shared_ptr<ASMTGeneralMotion> general;
        for (const auto& motion : *assembly->motions) {
            general = std::dynamic_pointer_cast<ASMTGeneralMotion>(motion);
            if (general) break;
        }
        ASSERT_TRUE(general);
        // Keep the real marker bindings but isolate this drive from the robot's
        // other motions, which include legacy quoted expressions.
        assembly->motions->assign(1, general);
        general->rIJI->at(0) = "0.5 + 0.3*sin(6.0*time)";
        general->rIJI->at(1) = "0.3*cos(6.0*time)";
        general->rIJI->at(2) = "0.0";
        general->angIJJ->at(0) = "0.0";
        general->angIJJ->at(1) = "0.0";
        general->angIJJ->at(2) = "0.2*sin(1.0 - 6.0*time)";
        auto model = System::With();
        assembly->mbdSystem = model;
        assembly->createMbD();
        auto drive = std::dynamic_pointer_cast<FullMotion>(general->mbdObject);
        ASSERT_TRUE(drive);
        model->mbdTimeValue(0.375);
        const auto expression = drive->dispIJIBlks->at(0);
        EXPECT_DOUBLE_EQ(drive->characteristicAngularFrequency(*model->time).value(), 6.0);
        EXPECT_FALSE(drive->characteristicAngularFrequency(*clockNode));
        const auto scales = model->candidateDimensions();
        EXPECT_EQ(scales.counts().drives, 1u);
        EXPECT_EQ(scales.counts().knownFrequencies, 1u);
        EXPECT_EQ(scales.timeSource(), CharacteristicDimensions::Source::Drive);
        EXPECT_NEAR(scales.time(), 1.0 / 6.0, 1.7e-13);
        EXPECT_EQ(expression, drive->dispIJIBlks->at(0));
        EXPECT_DOUBLE_EQ(model->mbdTimeValue(), 0.375);
    }

    TEST_F(MotionFrequency, BoundAsmtBuildersExposeSingleAxisDrivesBeforeInitialization)
    {
        for (const auto& file : {"piston.asmt", "00backhoe.asmt"}) {
            SCOPED_TRACE(file);
            auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + file);
            const auto model = System::With();
            assembly->mbdSystem = model;
            assembly->createMbD();
            const auto units = model->mbdUnits;
            model->mbdTimeValue(0.375);
            const auto expected = std::string(file) == "piston.asmt" ? 1u : 4u;
            ASSERT_EQ(model->motions->size(), expected);
            for (const auto& motion : *model->motions) {
                SCOPED_TRACE(motion->name);
                const auto frequency = motion->characteristicAngularFrequency(*model->time);
                ASSERT_TRUE(frequency);
                EXPECT_NEAR(*frequency, 2.0 * std::numbers::pi, 6.3e-12);
            }
            auto& solver = *model->systemSolver;
            for (double end : {1.0, -1.0}) {
                solver.tend = end;
                for (double interval : {0.01, 0.1}) {
                    solver.hout = interval;
                    const auto scales = model->candidateDimensions();
                    EXPECT_EQ(scales.counts().drives, expected);
                    EXPECT_EQ(scales.counts().knownFrequencies, expected);
                    EXPECT_EQ(scales.timeSource(), CharacteristicDimensions::Source::Drive);
                    EXPECT_NEAR(scales.time(), 1.0 / (2.0 * std::numbers::pi), 1.6e-13);
                    EXPECT_DOUBLE_EQ(solver.hout, interval);
                    EXPECT_DOUBLE_EQ(solver.tend, end);
                }
            }
            solver.tend = solver.tstart;
            const auto initial = model->candidateDimensions();
            EXPECT_EQ(initial.timeSource(), CharacteristicDimensions::Source::InitialConditions);
            EXPECT_DOUBLE_EQ(initial.time(), 1.0);
            EXPECT_EQ(initial.counts().knownFrequencies, expected);
            EXPECT_DOUBLE_EQ(model->mbdTimeValue(), 0.375);
            EXPECT_EQ(model->mbdUnits, units);
            EXPECT_DOUBLE_EQ(units->time, 1.0);
        }
    }
}
