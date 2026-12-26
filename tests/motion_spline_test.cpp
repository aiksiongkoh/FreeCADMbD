#include <gtest/gtest.h>

#include "ASMTAssembly.h"
#include "ASMTPart.h"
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
