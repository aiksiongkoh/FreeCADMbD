#include "pch.h"
#include "ASMTAssembly.h"
#include "ASMTAnimationParameters.h"
#include "ASMTConstantGravity.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTRotationalMotion.h"
#include "ASMTSimulationParameters.h"
#include "ASMTPart.h"
#include "ASMTJoint.h"
#include "ASMTPointInPlaneJoint.h"
#include "ASMTRotationLimit.h"
#include "ASMTTranslationLimit.h"
#include "ASMTMotion.h"
#include "ASMTForceTorque.h"
#include "SimulationStoppingError.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <future>
#include <random>

namespace {
namespace fs = std::filesystem;
using MbD::ASMTAssembly;

const auto model = fs::path(TEST_DATA_PATH) / "ASMT" / "pointPendulumRevJt_XZ.asmt";

std::vector<std::string> modelBody()
{
    auto lines = ASMTAssembly::linesFromFile(model.string());
    lines.erase(lines.begin());
    lines.erase(std::find(lines.begin(), lines.end(), "TimeSeries"), lines.end());
    return lines;
}

TEST(ASMTParsing, RejectsEveryTruncatedModelPrefixBeforeMutation)
{
    auto body = modelBody();
    ASSERT_FALSE(body.empty());
    auto assembly = ASMTAssembly::With();
    assembly->name = "Original";
    while (!body.empty()) {
        body.pop_back();
        SCOPED_TRACE(body.size());
        auto prefix = body;
        EXPECT_THROW(assembly->parseASMT(prefix), std::invalid_argument);
        EXPECT_EQ(body, prefix);
        EXPECT_EQ("Original", assembly->name);
    }
}

TEST(ASMTParsing, RejectsReorderedSectionsAndIncompleteOrUnknownResults)
{
    auto body = modelBody();
    auto joints = std::find(body.begin(), body.end(), "\t\tJoints");
    auto motions = std::find(body.begin(), body.end(), "\t\tMotions");
    ASSERT_NE(body.end(), joints);
    ASSERT_NE(body.end(), motions);
    std::iter_swap(joints, motions);
    EXPECT_THROW(ASMTAssembly::With()->parseASMT(body), std::invalid_argument);
    for (const auto& suffix : std::vector<std::vector<std::string>>{
             {"TimeSeries"}, {"TimeSeries", "Number\tInput"}, {"TimeSeries", "Wrong"},
             {"PartSeries\t/Assembly1/Absent"}, {"JointSeries\t/Assembly1/Absent"},
             {"AssemblySeries\t/Assembly1"}, {"AssemblySeries\t/Assembly1", "VX\t0"}}) {
        auto lines = modelBody();
        lines.insert(lines.end(), suffix.begin(), suffix.end());
        EXPECT_THROW(ASMTAssembly::With()->parseASMT(lines), std::invalid_argument);
    }
}

// Isolate the compatibility entry points that intentionally use the working directory.
class ASMTFiles : public testing::Test {
    fs::path original = fs::current_path();
    fs::path directory = original / ("asmt-test-" + std::to_string(std::random_device{}()));
    bool created = false;
protected:
    void SetUp() override
    {
        created = fs::create_directory(directory);
        ASSERT_TRUE(created);
        fs::current_path(directory);
    }
    void TearDown() override
    {
        fs::current_path(original);
        if (created) fs::remove_all(directory);
    }
    static std::string read(const std::string& path)
    {
        std::ifstream input(path);
        return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    }
    static void makeModel(const std::string& path, const std::string& end)
    {
        auto body = modelBody();
        auto tend = std::find(body.begin(), body.end(), "\t\ttend");
        ASSERT_NE(body.end(), tend);
        *(tend + 1) = "\t\t\t" + end;
        body.at(1) = "\t\tTimeSeries in notes for " + path;
        std::ofstream file(path);
        file << "OndselSolver\nAssembly";
        for (const auto& line : body) file << '\n' << line;
        file.close();
        ASSERT_TRUE(file);
    }
};

template<class Error>
void expectLoadError(const fs::path& path, std::initializer_list<std::string> details)
{
    try {
        ASMTAssembly::assemblyFromFile(path.string());
        FAIL() << "Unexpectedly loaded " << path;
    } catch (const Error& error) {
        const std::string message = error.what();
        SCOPED_TRACE(message);
        EXPECT_NE(message.find(path.filename().string()), std::string::npos);
        for (const auto& detail : details)
            EXPECT_NE(message.find(detail), std::string::npos) << detail;
        EXPECT_EQ(message.find("To be implemented"), std::string::npos);
    }
}

TEST(ASMTDiagnostics, ExplainsLegacyHeadersAndContactMigration)
{
    expectLoadError<std::invalid_argument>(model.parent_path() / "CompoundPendulum.asmt",
        {"line 1", "MotionSim Workbench", "FreeCADMbD"});
    for (const auto* file : {"00camrocker.asmt", "camfollower.asmt"}) {
        const auto name = std::string(file) == "00camrocker.asmt" ? "CVCV1" : "Joint3";
        expectLoadError<MbD::SimulationStoppingError>(model.parent_path() / file,
            {"'CurveCurveContact'", "Joints", name, "IntermittentCurveCurveContact",
             "GeneralConstraintSets", "InitiallyInContact", "coeffRestitution"});
    }
}

TEST_F(ASMTFiles, IdentifiesUnknownAndMisplacedFeatures)
{
    for (const std::string type : {"UnknownJoint", "RotationalMotion"}) {
        auto text = read(model.string());
        const auto pos = text.find("RevoluteJoint");
        ASSERT_NE(pos, std::string::npos);
        const auto line = std::count(text.begin(), text.begin() + pos, '\n') + 1;
        text.replace(pos, std::string("RevoluteJoint").size(), type);
        std::ofstream("feature.asmt") << text;
        if (type == "UnknownJoint")
            expectLoadError<std::invalid_argument>("feature.asmt",
                {"line " + std::to_string(line), type, "Joints", "Joint1"});
        else
            expectLoadError<MbD::SimulationStoppingError>("feature.asmt", {type, "Joints", "Joint1"});
    }
}

TEST_F(ASMTFiles, ReportsInvalidMotionJointWithItsOwner)
{
    for (const std::string file : {"camfollower_spline.asmt", "pistonAllowZRotation.asmt", "pistonWithLimits.asmt"}) {
        SCOPED_TRACE(file);
        auto text = read((model.parent_path() / file).string());
        const auto field = text.find("\tMotionJoint");
        ASSERT_NE(field, std::string::npos);
        const auto path = text.find("/Assembly1/Joint1", field);
        ASSERT_NE(path, std::string::npos);
        text.replace(path, std::string("/Assembly1/Joint1").size(), "/Assembly1/Missing");
        std::ofstream("bad-joint.asmt") << text;
        const bool limit = file == "pistonWithLimits.asmt";
        expectLoadError<std::invalid_argument>("bad-joint.asmt",
            {"MotionJoint", "/Assembly1/Missing", limit ? "/Assembly1/Limit1" : "/Assembly1/Motion1"});
        if (!limit) {
            text.erase(path, std::string("/Assembly1/Missing").size());
            std::ofstream("empty-joint.asmt") << text;
            expectLoadError<std::invalid_argument>("empty-joint.asmt",
                {"MotionJoint", "MarkerI", "MarkerJ", "/Assembly1/Motion1"});
        }
    }
}

TEST_F(ASMTFiles, IdentifiesStaleResultReferencesBySeriesType)
{
    for (const std::string type : {"PartSeries", "RevoluteJointSeries", "RotationalMotionSeries",
                                   "AllowRotationSeries", "InLineForceTorqueSeries", "ContactSeries"}) {
        SCOPED_TRACE(type);
        std::ofstream output("stale.asmt");
        output << "FreeCADMbD\nAssembly\n";
        for (const auto& line : modelBody()) output << line << '\n';
        output << type << "\t/Assembly1/Absent\n";
        output.close();
        if (type == "ContactSeries")
            expectLoadError<MbD::SimulationStoppingError>("stale.asmt", {type, "/Assembly1/Absent"});
        else
            expectLoadError<std::invalid_argument>("stale.asmt", {type, "/Assembly1/Absent"});
    }
}

TEST_F(ASMTFiles, RejectsDuplicatePathsWithinEachObjectType)
{
    struct Example { const char* file; const char* header; const char* kind; const char* path; };
    const Example examples[] = {
        {"pointPendulumRevJt_XZ.asmt", "\t\tPart", "part", "/Assembly1/Part1"},
        {"pointPendulumRevJt_XZ.asmt", "\t\tRefPoint", "marker", "/Assembly1/Marker1"},
        {"camfollower_spline.asmt", "\t\t\tRevoluteJoint", "joint", "/Assembly1/Joint1"},
        {"camfollower_spline.asmt", "\t\t\tRotationalMotion", "motion", "/Assembly1/Motion1"},
        {"pistonWithLimits.asmt", "\t\t\tRotationLimit", "limit", "/Assembly1/Limit1"},
        {"converted/00camrocker.asmt", "\t\t\tIntermittentCurveCurveContact", "general constraint", "/Assembly1/CVCV1"},
        {"converted/00camrocker.asmt", "\t\tInLineForceTorque", "force or torque", "/Assembly1/SpringDamper1"}
    };
    for (const auto& example : examples) {
        SCOPED_TRACE(example.header);
        auto lines = ASMTAssembly::linesFromFile((model.parent_path() / example.file).string());
        const auto first = std::find(lines.begin(), lines.end(), example.header);
        ASSERT_NE(first, lines.end());
        const auto depth = first->find_first_not_of('\t');
        const auto end = std::find_if(first + 1, lines.end(), [depth](const auto& line) {
            return line.find_first_not_of('\t') <= depth;
        });
        const std::vector<std::string> copy(first, end);
        lines.insert(end, copy.begin(), copy.end());
        std::ofstream output("duplicate.asmt");
        output << "FreeCADMbD\n";
        for (const auto& line : lines) output << line << '\n';
        output.close();
        expectLoadError<std::invalid_argument>("duplicate.asmt",
            {"Ambiguous ASMT " + std::string(example.kind), example.path});
    }
}

TEST_F(ASMTFiles, MarkerPathsIncludeParentsAndPrincipalMassMarkers)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    std::string ground = "/Assembly1/Marker1", local = "/Assembly1/Part1/Marker1";
    ASSERT_TRUE(assembly->markerAt(ground));
    ASSERT_TRUE(assembly->markerAt(local));
    EXPECT_NE(assembly->markerAt(ground), assembly->markerAt(local));

    auto text = read(model.string());
    const auto pos = text.find("\tMassMarker\n");
    ASSERT_NE(pos, std::string::npos);
    text.replace(pos + 1, std::string("MassMarker").size(), "Marker1");
    std::ofstream("mass.asmt") << text;
    expectLoadError<std::invalid_argument>("mass.asmt", {"Ambiguous ASMT marker", local});
}

TEST_F(ASMTFiles, RejectsDuplicateSeriesEvenWithDifferentJointTypePrefixes)
{
    auto text = read(model.string());
    while (!text.empty() && (text.back() == '\r' || text.back() == '\n')) text.pop_back();
    std::ofstream("duplicate-series.asmt") << text << "\nTimeSeries\n";
    expectLoadError<std::invalid_argument>("duplicate-series.asmt", {"Duplicate ASMT TimeSeries"});
    struct Series { const char* type; const char* target; };
    const Series examples[] = {
        {"AssemblySeries", "/Assembly1"},
        {"PartSeries", "/Assembly1/Part1"},
        {"JointSeries", "/Assembly1/Joint1"}
    };
    for (const auto& [type, target] : examples) {
        SCOPED_TRACE(type);
        std::ofstream("duplicate-series.asmt") << text << '\n' << type << '\t' << target << '\n';
        expectLoadError<std::invalid_argument>("duplicate-series.asmt", {"Duplicate ASMT " + std::string(type), target});
    }
}

TEST(ASMTDiagnostics, RejectsAmbiguousLookupsAfterLoading)
{
    auto a = ASMTAssembly::assemblyFromFile((model.parent_path() / "converted/00camrocker.asmt").string());
    ASSERT_GE(a->parts->size(), 2u);
    EXPECT_THROW(a->partPartialNamed("/Assembly1/"), std::invalid_argument);
    auto duplicate = [](auto items) {
        const auto item = items->at(0);
        items->push_back(item);
        return item->fullName("");
    };
    auto part = duplicate(a->parts);
    auto joint = duplicate(a->joints);
    auto motion = duplicate(a->motions);
    auto force = duplicate(a->forcesTorques);
    EXPECT_THROW(a->partAt(part), std::invalid_argument);
    EXPECT_THROW(a->jointAt(joint), std::invalid_argument);
    EXPECT_THROW(a->motionAt(motion), std::invalid_argument);
    EXPECT_THROW(a->forceTorqueAt(force), std::invalid_argument);
}

TEST(ASMTDiagnostics, MissingNamedObjectsDoNotDereferenceEndIterators)
{
    auto a = ASMTAssembly::assemblyFromFile(model.string());
    std::string missing = "/Assembly1/Missing";
    EXPECT_FALSE(a->jointAt(missing));
    EXPECT_FALSE(a->markerAt(missing));
    EXPECT_FALSE(a->partAt(missing));
    EXPECT_THROW(a->motionAt(missing), std::invalid_argument);
    EXPECT_THROW(a->forceTorqueAt(missing), std::invalid_argument);
    EXPECT_THROW(a->partNamed(missing), std::invalid_argument);
    EXPECT_THROW(a->partPartialNamed("Missing"), std::invalid_argument);
    EXPECT_THROW(a->spatialContainerAt(a, missing), std::invalid_argument);
}

TEST_F(ASMTFiles, RejectsUnresolvedCompoundPendulumMarkersDuringLoad)
{
    const auto source = read((model.parent_path() / "converted" / "CompoundPendulum.asmt").string());
    for (const std::string field : {"MarkerI", "MarkerJ"}) {
        SCOPED_TRACE(field);
        auto text = source;
        const auto label = text.find("\t" + field);
        ASSERT_NE(label, std::string::npos);
        const auto start = text.find("/CompoundPendulum/", label);
        ASSERT_NE(start, std::string::npos);
        text.replace(start, std::string("/CompoundPendulum/").size(), "/Assembly1/");
        const auto path = text.substr(start, text.find_first_of("\r\n", start) - start);
        std::ofstream file("unresolved.asmt");
        file << text;
        file.close();
        ASSERT_TRUE(file);
        try {
            ASMTAssembly::assemblyFromFile("unresolved.asmt");
            FAIL() << "Accepted unresolved " << field;
        } catch (const std::invalid_argument& error) {
            const std::string message = error.what();
            EXPECT_NE(message.find("unresolved.asmt"), std::string::npos);
            EXPECT_NE(message.find(field), std::string::npos);
            EXPECT_NE(message.find(path), std::string::npos);
            EXPECT_NE(message.find("MbD_ELEMENT_joint_hinge_1010"), std::string::npos);
        }
    }
}

TEST_F(ASMTFiles, IndependentDestinationsPreserveInputsAndSeparateResults)
{
    makeModel("short.asmt", "0.02");
    makeModel("long.asmt", "0.04");
    std::ofstream("tempAssembly.asmt") << "untouched";
    std::ofstream("tempAssembly2.asmt") << "untouched";
    std::ofstream("short-result.asmt") << "previous";
    auto run = [](std::string name) {
        return ASMTAssembly::readWriteDynFile(name + ".asmt", name + "-result.asmt");
    };
    auto first = std::async(std::launch::async, run, "short");
    auto second = std::async(std::launch::async, run, "long");
    for (const auto& result : {first.get(), second.get()}) {
        ASSERT_TRUE(result->simulationSucceeded()) << result->simulationErrorMessage();
        EXPECT_TRUE(read(result->outFileName).starts_with(read(result->inFileName) + "\nTimeSeries\n"));
        auto saved = ASMTAssembly::assemblyFromFile(result->outFileName);
        ASSERT_FALSE(saved->itimes->empty());
        EXPECT_NEAR(result->inFileName == "short.asmt" ? 0.02 : 0.04, saved->itimes->back(), 1e-12);
    }
    EXPECT_EQ("untouched", read("tempAssembly.asmt"));
    EXPECT_EQ("untouched", read("tempAssembly2.asmt"));
}

TEST_F(ASMTFiles, OutputFailuresPropagateAndCleanUp)
{
    class FailedWriter final : public ASMTAssembly {
        void storeOnLevel(std::ofstream& stream, size_t) override
        {
            stream << "partial model";
            stream.setstate(std::ios::badbit);
        }
    };
    std::ofstream("existing.asmt") << "previous";
    FailedWriter writer;
    EXPECT_THROW(writer.outputFile("existing.asmt"), std::runtime_error);
    EXPECT_EQ("previous", read("existing.asmt"));
    makeModel("input.asmt", "0.02");
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    EXPECT_THROW(assembly->outputFile("missing/result.asmt"), std::runtime_error);
    fs::create_directory("blocked.asmt");
    EXPECT_THROW(ASMTAssembly::readWriteDynFile("input.asmt", "blocked.asmt"), std::runtime_error);
    EXPECT_TRUE(fs::is_directory("blocked.asmt"));
    for (const auto& entry : fs::directory_iterator("."))
        EXPECT_FALSE(entry.path().filename().string().starts_with(".asmt-"));
}

TEST_F(ASMTFiles, DefaultExportReplacesOldSeriesWithoutIntermediateFile)
{
    makeModel("input.asmt", "0.02");
    const auto initial = read("input.asmt");
    std::ofstream("input.asmt", std::ios::app) << "\nTimeSeries\nNumber\tInput\t1\nTime\tInput\t99.0\n";
    auto result = ASMTAssembly::readWriteDynFile("input.asmt");
    ASSERT_TRUE(result->simulationSucceeded()) << result->simulationErrorMessage();
    EXPECT_FALSE(fs::exists("tempAssembly.asmt"));
    EXPECT_TRUE(read("tempAssembly2.asmt").starts_with(initial + "\nTimeSeries\n"));
    auto saved = ASMTAssembly::assemblyFromFile("tempAssembly2.asmt");
    ASSERT_EQ(3u, saved->itimes->size());
    EXPECT_NEAR(0.02, saved->itimes->back(), 1e-12);
}

TEST_F(ASMTFiles, MissingCalculatedSeriesPreservesPreviousOutput)
{
    makeModel("input.asmt", "0.02");
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    std::ofstream("tempAssembly.asmt") << "TimeSeries in notes only\n";
    std::ofstream("tempAssembly2.asmt") << "previous";
    EXPECT_THROW(assembly->combineInputInitialConditionsWithCalculationResults(), std::invalid_argument);
    EXPECT_EQ("previous", read("tempAssembly2.asmt"));
}

TEST_F(ASMTFiles, PreservesImportedResultsAcrossTwoSavesWithoutTheSourceFile)
{
    const auto original = read(model.string());
    const auto start = original.find("\nTimeSeries\n");
    ASSERT_NE(start, std::string::npos);
    std::ofstream("original.asmt") << original;
    auto assembly = ASMTAssembly::assemblyFromFile("original.asmt");
    ASSERT_TRUE(fs::remove("original.asmt"));
    ASSERT_FALSE(assembly->itimes->empty());
    ASSERT_TRUE(assembly->times->empty());
    assembly->outputFile("saved.asmt");
    const auto saved = read("saved.asmt");
    const auto savedStart = saved.find("\nTimeSeries\n");
    ASSERT_NE(savedStart, std::string::npos);
    EXPECT_EQ(saved.substr(savedStart), original.substr(start));
    auto loaded = ASMTAssembly::assemblyFromFile("saved.asmt");
    EXPECT_EQ(*loaded->itimes, *assembly->itimes);
    EXPECT_TRUE(loaded->times->empty());
    loaded->outputFile("again.asmt");
    EXPECT_EQ(read("again.asmt"), saved);
}

TEST_F(ASMTFiles, ImportedHistoryRequiresTheSameSimulationInputs)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    const auto times = *assembly->itimes;
    ASSERT_FALSE(times.empty());
    auto& mass = assembly->parts->at(0)->principalMassMarker->mass;
    const double original = mass;
    mass = std::nextafter(original, original + 1.0);
    assembly->outputFile("mass.asmt");
    auto edited = ASMTAssembly::assemblyFromFile("mass.asmt");
    EXPECT_EQ(edited->parts->at(0)->principalMassMarker->mass, mass);
    EXPECT_TRUE(edited->itimes->empty());
    EXPECT_EQ(*assembly->itimes, times);

    mass = original;
    assembly->notes = "Updated notes";
    assembly->animationParameters->framesPerSecond = 17.0;
    assembly->outputFile("restored.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("restored.asmt")->itimes, times);

    assembly->constantGravity->setg(0, 0, -1.0);
    assembly->outputFile("gravity.asmt");
    EXPECT_TRUE(ASMTAssembly::assemblyFromFile("gravity.asmt")->itimes->empty());
}

TEST_F(ASMTFiles, ReorderingPreservesHistoryButEditingMotionOrOffsetDropsIt)
{
    auto crank = ASMTAssembly::assemblyFromFile((model.parent_path() / "crank_slider.asmt").string());
    ASSERT_FALSE(crank->itimes->empty());
    std::reverse(crank->parts->begin(), crank->parts->end());
    crank->outputFile("reordered.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("reordered.asmt")->itimes, *crank->itimes);
    auto motion = std::dynamic_pointer_cast<MbD::ASMTRotationalMotion>(crank->motions->at(0));
    ASSERT_TRUE(motion);
    motion->setRotationZ("123.0*time");
    crank->outputFile("motion.asmt");
    EXPECT_TRUE(ASMTAssembly::assemblyFromFile("motion.asmt")->itimes->empty());

    auto planar = ASMTAssembly::assemblyFromFile((model.parent_path() / "mateproblembobcat.asmt").string());
    ASSERT_FALSE(planar->itimes->empty());
    for (const auto& joint : *planar->joints) {
        if (auto plane = std::dynamic_pointer_cast<MbD::ASMTInPlaneJoint>(joint)) {
            plane->offset = 0.125;
            planar->outputFile("offset.asmt");
            EXPECT_TRUE(ASMTAssembly::assemblyFromFile("offset.asmt")->itimes->empty());
            return;
        }
    }
    FAIL() << "Expected a planar joint";
}

TEST_F(ASMTFiles, RecalculationReplacesStaleResultsAfterAnEdit)
{
    makeModel("input.asmt", "0.02");
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->simulationParameters->settend(0.04);
    assembly->outputFile("edited.asmt");
    EXPECT_TRUE(ASMTAssembly::assemblyFromFile("edited.asmt")->itimes->empty());
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("rerun.asmt");
    auto saved = ASMTAssembly::assemblyFromFile("rerun.asmt");
    ASSERT_FALSE(saved->itimes->empty());
    EXPECT_EQ(saved->itimes->back(), 0.04);
}

TEST_F(ASMTFiles, DirectSaveUsesCalculatedResultsAndDoesNotReviveClearedHistory)
{
    makeModel("input.asmt", "0.02");
    std::ofstream("input.asmt", std::ios::app) << "\nTimeSeries\nNumber\tInput\t1\nTime\tInput\t99.0\n";
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    const auto imported = *assembly->itimes;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("calculated.asmt");
    auto saved = ASMTAssembly::assemblyFromFile("calculated.asmt");
    ASSERT_EQ(saved->itimes->size(), 3u);
    EXPECT_EQ(saved->itimes->back(), assembly->times->back());
    EXPECT_NE(saved->itimes->back(), imported.back());
    assembly->clearSimulationResults();
    EXPECT_EQ(*assembly->itimes, imported);
    assembly->outputFile("cleared.asmt");
    EXPECT_EQ(read("cleared.asmt").find("\nTimeSeries\n"), std::string::npos);
    EXPECT_TRUE(ASMTAssembly::assemblyFromFile("cleared.asmt")->itimes->empty());
}

TEST_F(ASMTFiles, DirectSaveSkipsHistoryWhenResultTargetsChange)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    assembly->parts->at(0)->name = "Renamed";
    assembly->outputFile("renamed.asmt");
    auto renamed = ASMTAssembly::assemblyFromFile("renamed.asmt");
    EXPECT_EQ(renamed->parts->at(0)->name, "Renamed");
    EXPECT_TRUE(renamed->itimes->empty());

    assembly->parts->at(0)->name = "Part1";
    assembly->joints->clear();
    assembly->outputFile("removed.asmt");
    auto removed = ASMTAssembly::assemblyFromFile("removed.asmt");
    EXPECT_TRUE(removed->joints->empty());
    EXPECT_TRUE(removed->itimes->empty());
}

TEST_F(ASMTFiles, PreservesEmptyAndOrderedExtrusionBlocksAcrossTwoSaves)
{
    const std::string start = "\t\t\tFeatureOrder\n";
    const std::string end = "\t\t\tPrincipalMassMarker\n";
    const auto text = read(model.string());
    const auto header = text.find(start);
    ASSERT_NE(header, std::string::npos);
    const auto first = header + start.size();
    const auto last = text.find(end, first);
    ASSERT_NE(last, std::string::npos);
    const auto extrusion = text.substr(first, last - first);
    auto second = extrusion;
    const auto sketch = second.find("Sketch1");
    ASSERT_NE(sketch, std::string::npos);
    // A sketch name is a value, even when it matches the following section header.
    second.replace(sketch, std::string("Sketch1").size(), "PrincipalMassMarker");
    const auto depth = second.find("-0.005");
    ASSERT_NE(depth, std::string::npos);
    second.replace(depth, std::string("-0.005").size(), "-1.2500e-2");
    for (const auto& features : {std::string{}, extrusion + second}) {
        SCOPED_TRACE(features.size());
        std::ofstream("source.asmt") << text.substr(0, first) << features << text.substr(last);
        auto source = ASMTAssembly::assemblyFromFile("source.asmt");
        source->outputFile("first.asmt");
        auto saved = ASMTAssembly::assemblyFromFile("first.asmt");
        saved->outputFile("second.asmt");
        const auto output = read("first.asmt");
        EXPECT_NE(output.find(start + features + end), std::string::npos);
        EXPECT_EQ(output, read("second.asmt"));
        EXPECT_EQ(source->reportComparisonWith(saved), "");
    }
}

TEST_F(ASMTFiles, KeepsPolylineVerticesWithTheirPartWhenWritingInNameOrder)
{
    const auto path = (model.parent_path() / "00backhoe.asmt").string();
    const auto text = read(path);
    const auto bucket = text.find("\t\tPart\n\t\t\tName\n\t\t\t\tbucket\n");
    ASSERT_NE(bucket, std::string::npos);
    const auto first = text.find("\t\t\tFeatureOrder\n", bucket);
    const auto last = text.find("\t\t\tPrincipalMassMarker\n", first);
    ASSERT_NE(first, std::string::npos);
    ASSERT_NE(last, std::string::npos);
    const auto features = text.substr(first, last - first);
    ASSERT_NE(features.find("Vertices"), std::string::npos);
    auto source = ASMTAssembly::assemblyFromFile(path);
    std::reverse(source->parts->begin(), source->parts->end());
    source->outputFile("backhoe.asmt");
    const auto output = read("backhoe.asmt");
    const auto savedBucket = output.find("\t\tPart\n\t\t\tName\n\t\t\t\tbucket\n");
    ASSERT_NE(savedBucket, std::string::npos);
    const auto savedFirst = output.find("\t\t\tFeatureOrder\n", savedBucket);
    ASSERT_NE(savedFirst, std::string::npos);
    EXPECT_EQ(output.substr(savedFirst, features.size()), features);
    auto saved = ASMTAssembly::assemblyFromFile("backhoe.asmt");
    EXPECT_EQ(source->reportComparisonWith(saved), "");
}

TEST_F(ASMTFiles, WritesPortablePlanarJointLabels)
{
    auto source = ASMTAssembly::assemblyFromFile((model.parent_path() / "mateproblembobcat.asmt").string());
    source->outputFile("planar.asmt");
    EXPECT_NE(read("planar.asmt").find("\n\t\t\tPlanarJoint\n"), std::string::npos);
    auto saved = ASMTAssembly::assemblyFromFile("planar.asmt");
    EXPECT_EQ(source->reportComparisonWith(saved), "");
}

TEST_F(ASMTFiles, RoundTripsMandatoryPointInPlaneOffsets)
{
    auto source = ASMTAssembly::assemblyFromFile((model.parent_path() / "converted/00camrocker.asmt").string());
    std::string first = "/Assembly1/InPlane1", second = "/Assembly1/InPlane2";
    auto joint = std::dynamic_pointer_cast<MbD::ASMTPointInPlaneJoint>(source->jointAt(first));
    ASSERT_TRUE(joint);
    for (const double offset : {0.0, -0.012345678901234567, 0.125}) {
        SCOPED_TRACE(offset);
        joint->offset = offset;
        source->outputFile("rocker.asmt");
        auto saved = ASMTAssembly::assemblyFromFile("rocker.asmt");
        auto one = std::dynamic_pointer_cast<MbD::ASMTPointInPlaneJoint>(saved->jointAt(first));
        auto two = std::dynamic_pointer_cast<MbD::ASMTPointInPlaneJoint>(saved->jointAt(second));
        ASSERT_TRUE(one);
        ASSERT_TRUE(two);
        EXPECT_EQ(one->offset, offset);
        EXPECT_EQ(two->offset, 0.0);
        EXPECT_EQ(source->reportComparisonWith(saved), "");
    }
}

TEST_F(ASMTFiles, RoundTripsBothLimitTypesWithDirectAndJointBindings)
{
    for (const std::string file : {"runPreDrag.asmt", "pistonWithLimits.asmt"}) {
        SCOPED_TRACE(file);
        const bool direct = file == "runPreDrag.asmt";
        auto source = ASMTAssembly::assemblyFromFile((model.parent_path() / file).string());
        ASSERT_EQ(source->limits->size(), 2u);
        std::reverse(source->limits->begin(), source->limits->end());
        source->outputFile("limits.asmt");
        EXPECT_EQ(source->limits->front()->name, "Limit2");
        auto saved = ASMTAssembly::assemblyFromFile("limits.asmt");
        ASSERT_EQ(saved->limits->size(), 2u);
        auto rotation = std::dynamic_pointer_cast<MbD::ASMTRotationLimit>(saved->limits->at(0));
        auto translation = std::dynamic_pointer_cast<MbD::ASMTTranslationLimit>(saved->limits->at(1));
        ASSERT_TRUE(rotation);
        ASSERT_TRUE(translation);
        EXPECT_EQ(rotation->name, "Limit1");
        EXPECT_EQ(rotation->motionJoint, direct ? "" : "/Assembly1/Joint1");
        EXPECT_EQ(rotation->limit, direct ? "30.0*pi/180.0" : "0.0");
        EXPECT_EQ(rotation->type, "=>");
        EXPECT_EQ(rotation->tol, "1.0e-9");
        EXPECT_EQ(translation->name, "Limit2");
        EXPECT_EQ(translation->motionJoint, direct ? "" : "/Assembly1/Joint4");
        EXPECT_EQ(translation->limit, "1.2");
        EXPECT_EQ(translation->type, "=<");
        EXPECT_EQ(translation->tol, "1.0e-9");
        EXPECT_EQ(source->reportComparisonWith(saved), "");
    }
}

TEST_F(ASMTFiles, ResolvesUninitializedLimitMarkersBeforeWriting)
{
    auto source = ASMTAssembly::assemblyFromFile((model.parent_path() / "pistonWithLimits.asmt").string());
    auto limit = source->limits->at(0);
    limit->markerI.reset();
    limit->markerJ.reset();
    source->outputFile("limits.asmt");
    auto saved = ASMTAssembly::assemblyFromFile("limits.asmt");
    std::string joint = "/Assembly1/Joint1";
    ASSERT_TRUE(saved->jointAt(joint));
    EXPECT_EQ(saved->limits->at(0)->markerI, saved->jointAt(joint)->markerI);
    EXPECT_EQ(saved->limits->at(0)->markerJ, saved->jointAt(joint)->markerJ);
}

TEST_F(ASMTFiles, RoundTripUsesPrivateFile)
{
    makeModel("input.asmt", "0.02");
    auto result = ASMTAssembly::readWriteReadDynFile("input.asmt");
    ASSERT_TRUE(result->simulationSucceeded()) << result->simulationErrorMessage();
    EXPECT_FALSE(fs::exists("tempAssembly.asmt"));
    EXPECT_FALSE(fs::exists("tempAssembly2.asmt"));
    EXPECT_EQ("input.asmt", result->inFileName);
    ASSERT_FALSE(result->itimes->empty());
    EXPECT_NEAR(0.02, result->itimes->back(), 1e-12);
}
}
