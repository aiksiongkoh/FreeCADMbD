#include <gtest/gtest.h>

#include "ASMTAssembly.h"
#include "AssemblyFrame.h"
#include "Constant.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "MarkerFrameq.h"
#include "MotionEvaluation.h"
#include "Part.h"
#include "PartFrame.h"
#include "ASMTPart.h"
#include "ArcTan.h"
#include "DynIntegrator.h"
#include "FullMotion.h"
#include "GeneralSpline.h"
#include "MotionSplineEvents.h"
#include "PhysicalTime.h"
#include "PosVelAccData.h"
#include "SymTime.h"
#include "System.h"
#include "SystemSolver.h"

#include <algorithm>

namespace {
using namespace MbD;

class MotionReuse : public testing::Test {
protected:
    std::shared_ptr<System> model = System::With();
    std::shared_ptr<Part> body = Part::With();
    MkrFrmsptr ground, moving;
    std::shared_ptr<EndFramet> fixed = EndFramet::With("fixed");
    std::shared_ptr<EndFrameqt> mobile = EndFrameqt::With("moving");

    void SetUp() override
    {
        body->name = "body";
        body->m = 2;
        body->aJ = DiagonalMatrix<double>::With({1, 1, 1});
        auto column = [](std::initializer_list<double> x) {
            return std::make_shared<FullColumn<double>>(x);
        };
        body->setqX(column({0, 0, 0}));
        body->setqE(column({0, 0, 0, 1}));
        body->setqXdot(column({0, 0, 0}));
        body->setomeOpO(column({0, 0, 0}));
        model->addPart(body);
        ground = model->asmFrame->createMarkerFrame("g");
        model->asmFrame->addMarkerFrame(ground);
        moving = body->partFrame->createMarkerFrame("m");
        body->partFrame->addMarkerFrame(moving);
        model->systemSolver->initialize();
        do {
            model->initializeLocally();
            model->initializeGlobally();
        } while (model->hasChanged);
        model->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        fixed->setMarkerFrame(ground.get());
        mobile->setMarkerFrame(moving.get());
        model->mbdTimeValue(0.5);
    }

    template<class Frame>
    void prescribe(Frame& frame, Symsptr expression)
    {
        frame.rmemBlks = FullColumn<Symsptr>::With(3, expression);
        frame.eulerAnglesBlks = EulerAngles<Symsptr>::With(3, Constant::With(0));
        frame.eulerAnglesBlks->at(2) = model->time;
        frame.initializeLocally();
        frame.initializeGlobally();
    }
};

TEST_F(MotionReuse, OnlyLocalValuesRepeatAtTheExactClockTime)
{
    auto check = [&](auto& frame) {
        prescribe(frame, Symbolic::times(model->time, model->time));
        detail::MotionEvaluation attempt;
        for (double t : {0.5, std::nextafter(0.5, 1.0), 0.75, 0.125, 0.5}) {
            model->mbdTimeValue(t);
            auto previous = frame.aAme;
            frame.simUpdateAll();
            auto rotation = frame.aAme;
            EXPECT_NE(rotation, previous);
            frame.simUpdateAll();
            // EulerAngles::calc allocates a new rotation on each evaluation.
            EXPECT_EQ(frame.aAme, rotation);
            EXPECT_EQ(frame.rmem->at(0), t * t);
            EXPECT_EQ(frame.prmempt->at(1), 2 * t);
            EXPECT_EQ(frame.pprmemptpt->at(2), 2.);
            EXPECT_DOUBLE_EQ(frame.aAme->atij(0, 0), std::cos(t));
        }
    };
    check(*fixed);
    check(*mobile);
    detail::MotionEvaluation attempt;
    mobile->simUpdateAll();
    auto before = mobile->rOeO->at(0);
    moving->rOmO->at(0) += 1.;
    mobile->simUpdateAll();
    EXPECT_DOUBLE_EQ(mobile->rOeO->at(0), before + 1.);
}

TEST_F(MotionReuse, ReusesArctangentDerivativesOnlyWithTheFinalizedLocalClock)
{
    const auto time = PhysicalTime::With(model->time, 1.);
    const auto angle = ArcTan::With(time);
    detail::MotionEvaluation attempt;
    prescribe(*fixed, model->time);
    fixed->rmemBlks->at(0) = angle;
    fixed->simUpdateAll();
    auto rotation = fixed->aAme;
    fixed->simUpdateAll();
    EXPECT_NE(rotation, fixed->aAme);
    time->finalizeScale(2.);
    prescribe(*fixed, angle);
    fixed->simUpdateAll();
    rotation = fixed->aAme;
    fixed->simUpdateAll();
    EXPECT_EQ(rotation, fixed->aAme);
    EXPECT_DOUBLE_EQ(fixed->rmem->at(0), std::atan(1.));
    EXPECT_DOUBLE_EQ(fixed->prmempt->at(0), 1.);
    EXPECT_DOUBLE_EQ(fixed->pprmemptpt->at(0), -2.);

    auto other = System::With();
    other->mbdTimeValue(0.5);
    fixed->rmemBlks->at(0) = ArcTan::With(other->time);
    fixed->simUpdateAll();
    rotation = fixed->aAme;
    fixed->simUpdateAll();
    EXPECT_NE(rotation, fixed->aAme);
}

TEST_F(MotionReuse, ParameterAndDefinitionChangesInvalidateAtSameTime)
{
    auto check = [&](auto& frame) {
        auto value = Constant::With(3.);
        prescribe(frame, value);
        detail::MotionEvaluation attempt;
        frame.simUpdateAll();
        EXPECT_EQ(frame.rmem->at(0), 3.);
        value->setValue(7.);
        frame.simUpdateAll();
        EXPECT_EQ(frame.rmem->at(0), 7.);
        frame.rmemBlks->at(0) = Constant::With(9.);
        frame.simUpdateAll();
        EXPECT_EQ(frame.rmem->at(0), 9.);
        frame.rmemBlks.reset();
        frame.eulerAnglesBlks.reset();
        frame.initializeGlobally();
        frame.simUpdateAll();
        EXPECT_EQ(frame.rmem->maxMagnitude(), 0.);
        EXPECT_EQ(frame.prmempt->maxMagnitude(), 0.);
        EXPECT_EQ(frame.pAmept->maxMagnitude(), 0.);
        prescribe(frame, Symbolic::times(model->time, model->time));
        frame.simUpdateAll();
        EXPECT_EQ(frame.rmem->at(0), 0.25);
        EXPECT_EQ(frame.pprmemptpt->at(0), 2.);
    };
    check(*fixed);
    check(*mobile);
}

TEST_F(MotionReuse, RejectedAttemptRetryAndOutputDoNotShareValues)
{
    prescribe(*fixed, model->time);
    auto rotation = fixed->aAme;
    auto update = [&] {
        fixed->simUpdateAll();
        EXPECT_NE(rotation, fixed->aAme);
        rotation = fixed->aAme;
        fixed->simUpdateAll();
        EXPECT_EQ(rotation, fixed->aAme);
    };
    EXPECT_THROW({
        detail::MotionEvaluation attempt;
        update();
        throw std::runtime_error("rejected");
    }, std::runtime_error);
    {
        detail::MotionEvaluation retry;
        update();
    }
    {
        detail::MotionEvaluation output;
        update();
    }
    fixed->simUpdateAll();
    EXPECT_NE(rotation, fixed->aAme);
}

TEST_F(MotionReuse, CustomExpressionIsReevaluatedEvenAfterAnException)
{
    struct ChangingValue : Constant {
        ChangingValue() : Constant(0.) {}
        int calls = 0;
        double getValue() override
        {
            if (++calls == 1) throw std::runtime_error("interrupted");
            return calls;
        }
    };
    prescribe(*fixed, model->time);
    fixed->rmemBlks->at(1) = std::make_shared<ChangingValue>();
    detail::MotionEvaluation attempt;
    EXPECT_THROW(fixed->simUpdateAll(), std::runtime_error);
    fixed->simUpdateAll();
    EXPECT_EQ(fixed->rmem->at(1), 2.);
    fixed->simUpdateAll();
    EXPECT_EQ(fixed->rmem->at(1), 3.);
}

TEST_F(MotionReuse, EulerSamplesAreLocalToOneDerivativeCall)
{
    auto check = [&](auto& frame) {
        prescribe(frame, model->time);
        frame.eulerAnglesBlks->setRotOrder(2, 3, 1);
        auto angle = Constant::With(0.);
        auto rate = Constant::With(1.);
        auto acceleration = Constant::With(0.);
        frame.eulerAnglesBlks->at(2) = angle;
        frame.eulerAnglesDotBlks->at(2) = rate;
        frame.eulerAnglesDDotBlks->at(2) = acceleration;
        detail::MotionEvaluation attempt;
        for (double x : {0., 0.5, -0.25}) {
            // The last rotation is about X. Differentiate cos(x) at a fixed clock.
            angle->setValue(x);
            rate->setValue(2 * x);
            acceleration->setValue(2.);
            ASSERT_TRUE(detail::MotionEvaluation::tryRotationRate(frame));
            EXPECT_DOUBLE_EQ(frame.eulerAnglesDotBlks->aAdot->atij(1, 1), -std::sin(x) * 2 * x);
            rate->setValue(1.);
            ASSERT_TRUE(detail::MotionEvaluation::tryRotationAcceleration(frame));
            EXPECT_DOUBLE_EQ(frame.eulerAnglesDotBlks->aAdot->atij(1, 1), -std::sin(x));
            EXPECT_DOUBLE_EQ(frame.eulerAnglesDDotBlks->aAddot->atij(1, 1),
                             -2 * std::sin(x) - std::cos(x));
            frame.simUpdateAll();
            EXPECT_DOUBLE_EQ(frame.pAmept->atij(1, 1), -std::sin(x));
            EXPECT_DOUBLE_EQ(frame.ppAmeptpt->atij(1, 1), -2 * std::sin(x) - std::cos(x));
            auto saved = frame.ppAmeptpt;
            frame.simUpdateAll();
            EXPECT_EQ(saved, frame.ppAmeptpt);
        }
    };
    check(*fixed);
    check(*mobile);
}

TEST_F(MotionReuse, StatefulEulerExpressionsRetainReadOrderAfterFailure)
{
    struct Stateful : Constant {
        Stateful() : Constant(0.) {}
        int calls = 0;
        double getValue() override {
            if (++calls == 1) throw std::runtime_error("interrupted");
            return calls;
        }
    };
    auto check = [&](auto& frame) {
        prescribe(frame, model->time);
        auto angle = std::make_shared<Stateful>();
        frame.eulerAnglesBlks->at(2) = angle;
        EXPECT_FALSE(detail::MotionEvaluation::tryRotationAcceleration(frame));
        EXPECT_EQ(angle->calls, 0);
        EXPECT_THROW(frame.evalppAmeptpt(), std::runtime_error);
        frame.evalppAmeptpt();
        EXPECT_EQ(angle->calls, 4);
        EXPECT_DOUBLE_EQ(frame.ppAmeptpt->atij(0, 0), -std::cos(4.));
        frame.evalpAmept();
        EXPECT_EQ(angle->calls, 6);
        EXPECT_DOUBLE_EQ(frame.pAmept->atij(0, 0), -std::sin(6.));
    };
    check(*fixed);
    check(*mobile);
}

TEST_F(MotionReuse, EulerFallbackHonorsOverridesAndDependencyLinks)
{
    struct CustomAngles : EulerAngles<Symsptr> {
        int calls = 0;
        void calc() override {
            ++calls;
            EulerAngles<Symsptr>::calc();
        }
    };
    prescribe(*fixed, model->time);
    auto original = fixed->eulerAnglesBlks;
    auto custom = std::make_shared<CustomAngles>();
    custom->initialize();
    for (auto& term : *custom) term = Constant::With(0.);
    fixed->eulerAnglesBlks = custom;
    fixed->eulerAnglesDotBlks->aEulerAngles = custom.get();
    fixed->evalppAmeptpt();
    EXPECT_EQ(custom->calls, 1);
    fixed->eulerAnglesBlks = original;
    EXPECT_FALSE(detail::MotionEvaluation::tryRotationRate(*fixed));
    fixed->evalpAmept();
    EXPECT_EQ(custom->calls, 2);
    fixed->eulerAnglesDotBlks->aEulerAngles = original.get();
    auto other = System::With();
    fixed->eulerAnglesDDotBlks->at(2) = other->time;
    EXPECT_TRUE(detail::MotionEvaluation::tryRotationRate(*fixed));
    EXPECT_FALSE(detail::MotionEvaluation::tryRotationAcceleration(*fixed));
}

TEST_F(MotionReuse, ChangingSplineSideRecomputesVelocityAtTheSameKnot)
{
    auto clock = model->physicalTime();
    const double scale = clock->secondsPerUnit();
    auto spline = GeneralSpline::With(clock);
    auto nodes = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2, 3});
    auto values = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2, 1});
    spline->initxdegreexsys(clock, 1, nodes, values, false);
    auto drive = FullMotion::With();
    model->motions->push_back(drive);
    drive->dispIJIBlks->at(0) = spline;
    prescribe(*fixed, spline);
    prescribe(*mobile, spline);
    fixed->eulerAnglesBlks->at(2) = spline;
    fixed->initializeGlobally();
    EXPECT_FALSE(detail::MotionEvaluation::tryRotationRate(*fixed));
    EXPECT_FALSE(detail::MotionEvaluation::tryRotationAcceleration(*fixed));
    MotionSplineEvents events(*model);
    const double knot = 2.0 / scale;
    ASSERT_EQ(events.select(0, knot), knot);
    model->mbdTimeValue(knot);
    detail::MotionEvaluation attempt;
    auto check = [&](double velocity) {
        fixed->simUpdateAll();
        mobile->simUpdateAll();
        EXPECT_EQ(fixed->prmempt->at(0), velocity);
        EXPECT_EQ(mobile->prmempt->at(0), velocity);
        EXPECT_DOUBLE_EQ(fixed->pAmept->atij(0, 0), -std::sin(2.) * velocity);
    };
    check(scale);
    events.switchToOutgoing();
    check(-scale);
}

class MotionSplineTest : public testing::Test {
protected:
    std::shared_ptr<System> model = System::With();
    std::shared_ptr<FullMotion> drive = FullMotion::With();

    void SetUp() override {
        model->physicalTime()->finalizeScale(0.25);
        model->motions->push_back(drive);
    }

    std::shared_ptr<GeneralSpline> command(std::vector<double> values, bool cyclic) {
        const auto time = model->physicalTime();
        auto spline = GeneralSpline::With(time);
        spline->initxdegreexsys(time, 1,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2, 3}),
            std::make_shared<std::vector<double>>(values), cyclic);
        return spline;
    }
};

TEST_F(MotionSplineTest, SkipsCollinearKnotsAndMergesSimultaneousChanges)
{
    auto x = command({0, 1, 2, 1}, false);
    drive->dispIJIBlks->at(0) = x;
    drive->eulerAngleIJJBlks->at(2) = command({0, 2, 4, 1}, false);
    auto rate = x->differentiateWRT(model->time)->simplified();
    model->time->setValue(8.0);
    {
        MotionSplineEvents events(*model);
        EXPECT_FALSE(events.select(0, 7));
        EXPECT_EQ(events.select(0, 8), 8.0);
        EXPECT_DOUBLE_EQ(x->getValue(), 2.0);
        EXPECT_DOUBLE_EQ(rate->getValue(), 0.25);
        events.switchToOutgoing();
        EXPECT_DOUBLE_EQ(rate->getValue(), -0.25);
        EXPECT_EQ(events.select(8, 16), 12.0);
        model->time->setValue(12.0);
        EXPECT_DOUBLE_EQ(rate->getValue(), -0.25);
        events.switchToOutgoing();
        EXPECT_DOUBLE_EQ(rate->getValue(), 0.0);
        EXPECT_FALSE(events.select(12, 16));
        EXPECT_EQ(events.select(0, 8), 8.0);
    }
    model->time->setValue(8.0);
    EXPECT_DOUBLE_EQ(rate->getValue(), -0.25);
}

TEST_F(MotionSplineTest, CyclicKnotsUseTheDirectionOfTravel)
{
    auto x = command({0, 1, 2, 0}, true);
    drive->dispIJIBlks->at(0) = x;
    MotionSplineEvents events(*model);
    EXPECT_EQ(events.select(-1, 16), 0.0);
    EXPECT_EQ(events.select(8, 16), 12.0);
    EXPECT_DOUBLE_EQ(x->derivativeAt(1, 3), -2.0);
    events.switchToOutgoing();
    EXPECT_DOUBLE_EQ(x->derivativeAt(1, 3), 1.0);
    EXPECT_EQ(events.select(12, 24), 20.0);
    EXPECT_EQ(events.select(13, -4), 12.0);
    EXPECT_DOUBLE_EQ(x->derivativeAt(1, 3), 1.0);
    events.switchToOutgoing();
    EXPECT_DOUBLE_EQ(x->derivativeAt(1, 3), -2.0);
    EXPECT_EQ(events.select(12, -4), 8.0);
    EXPECT_DOUBLE_EQ(x->derivativeAt(1, 3), -2.0);
    EXPECT_EQ(events.select(0, -8), -4.0);
}

TEST_F(MotionSplineTest, NoEventsFromConstantOrUnrelatedClock)
{
    drive->dispIJIBlks->at(0) = command({1, 1, 1, 1}, true);
    auto other = command({0, 1, 2, 0}, true)->copyWith(std::make_shared<SymTime>());
    drive->eulerAngleIJJBlks->at(1) = other;
    MotionSplineEvents events(*model);
    EXPECT_FALSE(events.select(-20, 20));
}

TEST(MotionSplineIntegration, ScaledOutputIndexCanRoundJustBelowTheInteger)
{
    auto model = System::With();
    auto integrator = DynIntegrator::With();
    integrator->setSystem(model->systemSolver.get());
    constexpr double scale = 0.13675039014431450;
    integrator->hout = 0.1 / scale;
    integrator->tend = 36.0 / scale;
    integrator->tstart = 4.0 / scale;
    model->systemSolver->tstartPasts->push_back(0.0);
    integrator->tout = integrator->tstart + integrator->hout;
    const double knot = 4.1 / scale;
    ASSERT_GT(integrator->tout, knot);
    integrator->motionBoundary = knot;
    integrator->checkForOutputThrough(knot);
    EXPECT_TRUE(integrator->outputAtMotionBoundary);
    EXPECT_EQ(integrator->tout, knot + integrator->hout);
}

TEST(MotionSplineIntegration, FourbotRestartsOncePerKnotAndPreservesOutputGrid)
{
    for (const double spacing : {0.1, 0.15}) {
        SCOPED_TRACE(spacing);
        auto a = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/00fourbot.asmt");
        a->simulationParameters->hout = spacing;
        a->simulationParameters->tend = 0.6;
        a->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
        ASSERT_TRUE(a->simulationSucceeded()) << a->simulationErrorMessage();
        const auto steps = spacing == 0.1 ? 6u : 4u;
        ASSERT_EQ(a->times->size(), steps + 2); // INPUT, initial conditions, scheduled outputs
        for (size_t i = 0; i <= steps; ++i)
            EXPECT_NEAR(a->times->at(i + 1), i * spacing, 1e-14);
        ASSERT_EQ(a->mbdSystem->systemSolver->tstartPasts->size(), 6u);
        const auto part = std::find_if(a->parts->begin(), a->parts->end(),
            [](const auto& p) { return p->name == "deburrer"; });
        ASSERT_NE(part, a->parts->end());
        const auto sample = std::dynamic_pointer_cast<PosVelAccData>((*part)->dataSeries->at(steps + 1));
        ASSERT_TRUE(sample);
        // The right-hand slope at the last knot comes from the next two table values.
        EXPECT_NEAR(sample->rFfF->at(1), 1.5 - 0.425939, 1e-12);
        EXPECT_NEAR(sample->vFfF->at(1), (0.425939 - 0.416871) / 0.1, 1e-12);
    }
}
}
