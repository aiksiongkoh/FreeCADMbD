#include "NumericalChecks.h"
#include "ASMTAssembly.h"
#include "AssemblyFrame.h"
#include "Constant.h"
#include "ConstantGravity.h"
#include "Constraint.h"
#include "DiagonalMatrix.h"
#include "ExternalSystem.h"
#include "MarkerFrame.h"
#include "Part.h"
#include "PartFrame.h"
#include "PosICNewtonRaphson.h"
#include "PrescribedMotion.h"
#include "SystemSolver.h"
#include "Units.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <map>
#include <set>

namespace {
using namespace MbD;

struct TreePullerCase {
    const char* file;
    size_t equations;
};

struct AssemblyResult {
    double length, mass;
    // Centre of mass in original-size metres and principal frame orientation.
    std::map<std::string, std::array<double, 12>> poses;
};

// The test changes only the position problem after importing an SI model.
// Seconds are unchanged. No force evaluation or integration is requested.
void assemble(TreePullerCase model, double size, double unitsPerMetre,
              double unitsPerKg, AssemblyResult& result)
{
    auto assembly = ASMTAssembly::assemblyFromFile(
        std::string(TEST_DATA_PATH) + "/ASMT/" + model.file + ".asmt");
    assembly->simulationParameters->seterrorTol(1.0e-6);
    assembly->storeInputState();
    assembly->clearSimulationResults();
    auto system = System::With();
    assembly->mbdSystem = system;
    system->externalSystem->asmtAssembly = assembly.get();
    system->externalSystem->preMbDrun(system);
    auto solver = system->systemSolver;
    ASSERT_EQ(solver->tstart, 0.0);
    ASSERT_EQ(system->parts->size(), 6u);
    ASSERT_TRUE(system->contacts->empty() && system->limits->empty());

    const double length = size * unitsPerMetre;
    const double mass = size * size * size * unitsPerKg; // constant density
    std::set<MarkerFrame*> visited;
    auto scaleMarkers = [&](const auto& frame) {
        frame->markerFramesDo([&](auto marker) {
            if (visited.insert(marker.get()).second)
                for (double& x : *marker->rpmp) x *= length;
        });
    };
    scaleMarkers(system->asmFrame);
    double maxMass = 0.0, maxMoment = 0.0;
    for (auto& part : *system->parts) {
        regression::recordMaximum(maxMass, part->m);
        for (double j : *part->aJ) regression::recordMaximum(maxMoment, j);
    }
    // Calculate the expected weights from the original SI data, independently
    // of the solver's scale selection and conversion of the mass properties.
    std::map<std::string, std::array<double, 4>> expected;
    for (auto& part : *system->parts) {
        auto& w = expected[part->name];
        w[0] = 1.0e3 + 1.0e6 * (part->m / maxMass);
        for (size_t i = 0; i < 3; ++i)
            w[i + 1] = 1.0e3 + 1.0e6 * (part->aJ->at(i) / maxMoment);
        part->m *= mass;
        for (double& j : *part->aJ) j *= mass * length * length;
        auto frame = part->partFrame;
        for (double& x : *frame->qXState) x *= length;
        for (double& x : *frame->qXdotState) x *= length;
        for (double& x : *frame->qXddotState) x *= length;
        scaleMarkers(frame);
    }
    for (auto& field : *system->fields)
        for (double& x : *field->gXYZ) x *= unitsPerMetre;
    if (length != 1.0) {
        for (auto& motion : *system->motions) {
            auto& blocks = motion->dispIJIBlks;
            ASSERT_TRUE(blocks && blocks->size() == 3);
            for (auto& block : *blocks)
                block = Symbolic::times(block, Constant::With(length));
        }
    }

    system->nondimensionalize();
    result.length = system->mbdUnits->length / length;
    result.mass = system->mbdUnits->mass / mass;
    ASSERT_PRED2(regression::finiteGreaterThan, result.length, 0.0);
    ASSERT_PRED2(regression::finiteGreaterThan, result.mass, 0.0);
    do {
        system->initializeLocally();
        system->initializeGlobally();
    } while (system->hasChanged);
    system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
    solver->initializeLocally();
    solver->initializeGlobally();
    do {
        solver->runPosIC();
    } while (solver->needToRedoPosIC());

    auto pos = std::dynamic_pointer_cast<PosICNewtonRaphson>(solver->icTypeSolver);
    ASSERT_TRUE(pos && pos->qsuWeights);
    ASSERT_EQ(pos->qsuWeights->size(), 42u);
    for (auto& part : *system->parts) {
        SCOPED_TRACE(part->name);
        const auto& w = expected.at(part->name);
        auto& pose = result.poses[part->name];
        auto x = part->getqX();
        auto R = part->aAOp();
        auto frame = part->partFrame;
        for (size_t i = 0; i < 3; ++i) {
            EXPECT_NEAR(pos->qsuWeights->at(frame->iqX() + i), w[0], 1.0e-13 * w[0]);
            EXPECT_NEAR(pos->qsuWeights->at(frame->iqE() + i), w[i+1], 1.0e-13 * w[i+1]);
            pose[i] = x->at(i) * result.length;
            for (size_t j = 0; j < 3; ++j)
                pose[3 + 3*i + j] = R->at(i)->at(j);
        }
        EXPECT_DOUBLE_EQ(pos->qsuWeights->at(frame->iqE() + 3), 1.0e3);
    }
    ASSERT_EQ(result.poses.size(), 6u);

    // Check closure even for equations omitted during redundant constraint
    // removal. Input frame roundoff leaves residuals up to 1.1e-11.
    solver->partsJointsMotionsLimitsDo([](auto item) { item->reactivateRedundantConstraints(); });
    solver->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    auto equations = solver->allConstraints();
    ASSERT_EQ(equations->size(), model.equations);
    for (auto& c : *equations)
        EXPECT_NEAR(c->aG, 0.0, 1.0e-9) << c->name;
}

using PositionAssembly = testing::TestWithParam<TreePullerCase>;

TEST_P(PositionAssembly, PreservesSimilarityAndUnits)
{
    AssemblyResult reference;
    ASSERT_NO_FATAL_FAILURE(assemble(GetParam(), 1.0, 1.0, 1.0, reference));
    auto compare = [&](double size, double length, double mass) {
        SCOPED_TRACE(testing::Message() << "size=" << size << " units/m=" << length
                                        << " units/kg=" << mass);
        AssemblyResult actual;
        ASSERT_NO_FATAL_FAILURE(assemble(GetParam(), size, length, mass, actual));
        // Allow platform roundoff above observed relative scale errors (2.3e-15)
        // and pose errors (1.5e-15) while resolving millimetre-scale regressions.
        EXPECT_NEAR(actual.length, reference.length, 1.0e-13 * reference.length);
        EXPECT_NEAR(actual.mass, reference.mass, 1.0e-13 * reference.mass);
        for (const auto& [name, pose] : reference.poses) {
            SCOPED_TRACE(name);
            const auto& other = actual.poses.at(name);
            for (size_t i = 0; i < pose.size(); ++i)
                EXPECT_NEAR(other[i], pose[i], 1.0e-12) << "pose component " << i;
        }
    };
    for (double size : {0.01, 0.1, 10.0, 100.0}) compare(size, 1.0, 1.0);
    compare(1.0, 1000.0, 1.0);
    compare(1.0, 100.0, 1000.0);
    compare(1.0, 1.0, 1000.0);
    compare(1.0, 1.0 / 0.0254, 1.0 / 0.45359237);
}

constexpr TreePullerCase models[] = {
    {"TreePuller", 42}, {"TreePuller2", 43}, {"TreePuller-Handle", 45},
    {"TreePuller1152026", 45}, {"TreePullerInitialVel", 45},
    {"TreePuller20260116a", 45}, {"TreePuller20260116b", 46}, {"TreePuller20260116c", 45},
    {"TreePullerToDebug", 45}, {"TreePullerToDebugX", 45},
    {"TreePullerToDebugXX", 45}, {"TreePullerToDebugXXX", 45}
};
INSTANTIATE_TEST_SUITE_P(TreePullerModels, PositionAssembly, testing::ValuesIn(models),
    [](const testing::TestParamInfo<TreePullerCase>& info) {
        std::string name = info.param.file;
        std::replace(name.begin(), name.end(), '-', '_');
        return name;
    });
} // namespace
