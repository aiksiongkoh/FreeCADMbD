#include "pch.h"
#include "ASMTAssembly.h"
#include "ASMTAnimationParameters.h"
#include "ASMTConstantGravity.h"
#include "ASMTGeneralMotion.h"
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
#include "ASMTForceTorqueGeneral.h"
#include "ASMTMarker.h"
#include "ForceTorqueData.h"
#include "SimulationStoppingError.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <future>
#include <limits>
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

// A complete one-sample history for the pendulum in modelBody(). The
// intentionally stale time lets export tests distinguish a fresh simulation.
std::vector<std::string> pendulumHistory()
{
    std::vector<std::string> lines{"TimeSeries", "Number\tInput\t1", "Time\tInput\t99.0"};
    for (auto header : {"AssemblySeries\t/Assembly1", "PartSeries\t/Assembly1/Part1"}) {
        lines.emplace_back(header);
        for (auto label : {"X", "Y", "Z", "Bryantx", "Bryanty", "Bryantz", "VX", "VY", "VZ",
                           "OmegaX", "OmegaY", "OmegaZ", "AX", "AY", "AZ", "AlphaX", "AlphaY", "AlphaZ"})
            lines.push_back(std::string(label) + "\t0\t1");
    }
    lines.emplace_back("RevoluteJointSeries\t/Assembly1/Joint1");
    for (auto label : {"FXonI", "FYonI", "FZonI", "TXonI", "TYonI", "TZonI"})
        lines.push_back(std::string(label) + "\t0\t1");
    return lines;
}

void appendStaleHistory()
{
    std::ofstream output("input.asmt", std::ios::app);
    for (const auto& row : pendulumHistory()) output << '\n' << row;
    output << '\n';
}

TEST(ASMTParsing, RejectsEveryIncompleteHistoryWithoutAppendingSamples)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    const auto times = assembly->itimes;
    const auto original = *assembly->dataSeriesIn;
    const auto part = *assembly->parts->front()->dataSeriesIn;
    const auto joint = *assembly->joints->front()->dataSeriesIn;
    auto complete = pendulumHistory();
    for (size_t n = 1; n < complete.size(); ++n) {
        SCOPED_TRACE(n);
        std::vector<std::string> lines(complete.begin(), complete.begin() + n);
        EXPECT_THROW(assembly->readSeries(lines), std::invalid_argument);
        EXPECT_EQ(lines.size(), n);
    }
    EXPECT_EQ(assembly->itimes, times);
    EXPECT_EQ(*assembly->dataSeriesIn, original);
    EXPECT_EQ(*assembly->parts->front()->dataSeriesIn, part);
    EXPECT_EQ(*assembly->joints->front()->dataSeriesIn, joint);
    assembly->readSeries(complete);
    EXPECT_TRUE(complete.empty());
    EXPECT_EQ(*assembly->itimes, (std::vector<double>{99, 99}));
    EXPECT_EQ(assembly->dataSeriesIn->size(), 2u);
    EXPECT_EQ(assembly->parts->front()->dataSeriesIn->size(), 2u);
    EXPECT_EQ(assembly->joints->front()->dataSeriesIn->size(), 2u);
}

TEST(ASMTParsing, ValidatesSampleNumbersTimeOrderAndDirection)
{
    auto assembly = ASMTAssembly::With();
    for (auto numbers : {"0", "2", "1.0", "1junk", "-1", "1\t1", "1\t3\t2", "1\t\t2"}) {
        SCOPED_TRACE(numbers);
        std::vector<std::string> lines{"TimeSeries", std::string("Number\tInput\t") + numbers,
                                      "Time\tInput\t0"};
        EXPECT_THROW(assembly->readTimeSeries(lines), std::invalid_argument);
        EXPECT_EQ(lines.size(), 3u);
    }
    for (auto times : {"Time\tInput0\t1", "Time\tInput\t0", "Time\tInput\t0\t0",
                       "Time\tInput\t1\t0", "Time\tInput\t0\tbad", "Time\tInput\t0\t1\t2"}) {
        SCOPED_TRACE(times);
        std::vector<std::string> lines{"TimeSeries", "Number\tInput\t1\t2", times};
        EXPECT_THROW(assembly->readTimeSeries(lines), std::invalid_argument);
    }
    EXPECT_TRUE(assembly->itimes->empty());
    assembly->simulationParameters->settstart(2);
    assembly->simulationParameters->settend(0);
    std::vector<std::string> reverse{"TimeSeries", "Number\tInput\t1\t3", "Time\tInput\t2\t1"};
    assembly->readTimeSeries(reverse);
    EXPECT_EQ(*assembly->itimes, (std::vector<double>{2, 2, 1}));
}

TEST(ASMTParsing, ReorderedPhysicalPropertiesAreRejectedBeforeAssemblyMutation)
{
    auto lines = modelBody();
    auto mass = std::find(lines.begin(), lines.end(), "\t\t\t\tMass");
    auto density = std::find(lines.begin(), lines.end(), "\t\t\t\tDensity");
    ASSERT_NE(lines.end(), mass);
    ASSERT_NE(lines.end(), density);
    std::iter_swap(mass, density);
    std::iter_swap(mass + 1, density + 1);
    const auto original = lines;
    auto assembly = ASMTAssembly::With();
    assembly->name = "Original";
    try {
        assembly->parseASMT(lines);
        FAIL() << "Accepted Density in place of Mass";
    } catch (const std::invalid_argument& error) {
        for (auto text : {"Part1", "PrincipalMassMarker", "expected Mass", "Density", "line "})
            EXPECT_NE(std::string(error.what()).find(text), std::string::npos) << error.what();
    }
    EXPECT_EQ(lines, original);
    EXPECT_EQ(assembly->name, "Original");
}

TEST(ASMTParsing, RejectsMalformedNumbersAndDimensionsBeforeAssemblyMutation)
{
    for (const auto& [field, value] : std::vector<std::pair<std::string, std::string>>{
        {"\t\terrorTol", "garbage"}, {"\t\thmax", "1.2e"}, {"\t\ttstart", "0 1"},
        {"\t\t\t\tMass", "0.2kg"}, {"\t\t\t\tDensity", "1e999"},
        {"\t\t\t\tMomentOfInertias", "1 2 3 4"}, {"\tPosition3D", "1 2"},
        {"\tVelocity3D", "1 2 3 extra"}, {"\tOmega3D", "1 2 nan"},
        {"\tRotationMatrix", "1 0 0 0"}, {"\tConstantGravity", "0 0 -9.81oops"},
        {"\t\tnframe", "-1"}, {"\t\tistart", "1.5"}, {"\t\tisForward", "untrue"},
        {"\t\tframesPerSecond", "30fps"}}) {
        SCOPED_TRACE(field + " " + value);
        auto lines = modelBody();
        auto header = std::find(lines.begin(), lines.end(), field);
        ASSERT_NE(header, lines.end());
        const auto lineNumber = header - lines.begin() + 4;
        auto& row = *(header + 1);
        row.replace(row.find_first_not_of('\t'), std::string::npos, value);
        const auto original = lines;
        auto assembly = ASMTAssembly::With();
        assembly->name = "Original";
        try {
            assembly->parseASMT(lines);
            FAIL() << "Accepted invalid value";
        } catch (const std::invalid_argument& error) {
            const std::string message = error.what();
            EXPECT_NE(message.find(field.substr(field.find_first_not_of('\t'))), std::string::npos) << message;
            EXPECT_NE(message.find("line " + std::to_string(lineNumber)), std::string::npos);
        }
        EXPECT_EQ(lines, original);
        EXPECT_EQ(assembly->name, "Original");
    }
}

TEST(ASMTParsing, MarkerCommitsOnlyCompleteRecordsAndCanRecover)
{
    auto marker = MbD::ASMTPrincipalMassMarker::With();
    const auto oldPosition = marker->position3D;
    const auto oldRotation = marker->rotationMatrix;
    const auto oldInertia = marker->momentOfInertias;
    const std::vector<std::string> valid{
        "Name", "New", "Position3D", "1 2 3", "RotationMatrix", "0 -1 0", "1 0 0", "0 0 1",
        "Mass", "2.5", "MomentOfInertias", "4 5 6", "Density", "123"};
    for (size_t n = 0; n < valid.size(); ++n) {
        auto lines = valid;
        lines.resize(n);
        EXPECT_THROW(marker->parseASMT(lines), std::invalid_argument);
        EXPECT_EQ(lines.size(), n);
    }
    for (size_t index : {7u, 8u, 11u, 13u}) {
        auto lines = valid;
        lines[index] = index == 8 ? "Density" : "1 2 bad";
        auto before = lines;
        EXPECT_THROW(marker->parseASMT(lines), std::invalid_argument);
        EXPECT_EQ(lines, before);
        EXPECT_EQ(marker->name, "MassMarker");
        EXPECT_EQ(marker->position3D, oldPosition);
        EXPECT_EQ(marker->rotationMatrix, oldRotation);
        EXPECT_EQ(marker->momentOfInertias, oldInertia);
        EXPECT_EQ(marker->mass, 1.0);
        EXPECT_EQ(marker->density, 10.0);
    }
    auto lines = valid;
    lines.push_back("RefPoints");
    marker->parseASMT(lines);
    EXPECT_EQ(lines, std::vector<std::string>{"RefPoints"});
    EXPECT_EQ(marker->mass, 2.5);
    EXPECT_EQ(marker->density, 123);
    EXPECT_EQ(marker->position3D->at(2), 3);
    EXPECT_EQ(marker->rotationMatrix->at(0)->at(1), -1);
    EXPECT_EQ(marker->momentOfInertias->at(1), 5);
}

TEST(ASMTParsing, ParameterReadersRejectMislabelledAndInvalidFieldsWithoutPartialUpdates)
{
    auto simulation = MbD::ASMTSimulationParameters::With();
    simulation->seterrorTol(0.125);
    std::vector<std::string> parameters{
        "tstart", "3", "tend", "5", "hmin", "0.01", "hmax", "1", "hout", "0.1", "errorTol", "bad"};
    const auto before = parameters;
    EXPECT_THROW(simulation->parseASMT(parameters), std::invalid_argument);
    EXPECT_EQ(parameters, before);
    EXPECT_EQ(simulation->tstart, 0);
    EXPECT_EQ(simulation->corAbsTol, 0.125);
    parameters.back() = "1e-8";
    std::swap(parameters[4], parameters[6]);
    EXPECT_THROW(simulation->parseASMT(parameters), std::invalid_argument);
    std::swap(parameters[4], parameters[6]);
    simulation->parseASMT(parameters);
    EXPECT_TRUE(parameters.empty());
    EXPECT_EQ(simulation->tstart, 3);
    EXPECT_EQ(simulation->corAbsTol, 1e-8);

    auto animation = MbD::ASMTAnimationParameters::With();
    std::vector<std::string> frames{
        "nframe", "21", "icurrent", "1", "istart", "1", "iend", "21",
        "isForward", "false", "framesPerSecond", "60Hz"};
    const auto original = frames;
    EXPECT_THROW(animation->parseASMT(frames), std::invalid_argument);
    EXPECT_EQ(frames, original);
    EXPECT_EQ(animation->nframe, 1000000u);
    EXPECT_TRUE(animation->isForward);
    frames.back() = "60";
    animation->parseASMT(frames);
    EXPECT_EQ(animation->nframe, 21u);
    EXPECT_FALSE(animation->isForward);
}

TEST(ASMTParsing, RequiresWholeFiniteTokensAndValidAxes)
{
    auto item = ASMTAssembly::With();
    for (auto token : {"", "  ", "1e-999", "1e999", "nan", "inf", "+-2", "0x1", "2.5mm"})
        EXPECT_THROW(item->readDouble(token), std::invalid_argument) << token;
    EXPECT_EQ(item->readDouble("  +1.25E-2\t"), 0.0125);
    EXPECT_EQ(item->readDouble("4.9406564584124654e-324"), std::numeric_limits<double>::denorm_min());
    EXPECT_EQ(item->readInt("-12"), -12);
    EXPECT_EQ(item->readSize_t("+12"), 12u);
    EXPECT_THROW(item->readSize_t("-1"), std::invalid_argument);
    EXPECT_THROW(item->readSize_t("18446744073709551616"), std::invalid_argument);
    EXPECT_THROW(item->readInt("2.5"), std::invalid_argument);
    EXPECT_THROW(item->readRowOfDoubles("0 1-2"), std::invalid_argument);
    EXPECT_THROW(item->readColumnOfDoubles("1 2 3 ..."), std::invalid_argument);
    auto motion = MbD::ASMTGeneralMotion::With();
    auto old = motion->rotationOrder;
    for (auto token : {"1 2", "1 2 3 1", "0 2 3", "1 4 3", "1 2 3foo"}) {
        std::vector<std::string> lines{"RotationOrder", token};
        EXPECT_THROW(motion->readRotationOrder(lines), std::invalid_argument);
        EXPECT_EQ(motion->rotationOrder, old);
        EXPECT_EQ(lines.size(), 2u);
    }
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

TEST_F(ASMTFiles, GeneralForceRejectsUnknownMarkerKOnLoadAndBeforeSolving)
{
    const auto path = model.parent_path() / "mcpherson.asmt";
    const auto source = read(path.string());
    const auto label = source.find("\n\t\t\tMarkerK\n");
    ASSERT_NE(label, source.npos);
    const auto value = source.find_first_not_of("\t ", source.find('\n', label + 1) + 1);
    ASSERT_EQ(source.at(value), 'I');
    for (const std::string frame : {"j", "junk", "0", "I J"}) {
        auto text = source;
        text.replace(value, 1, frame);
        std::ofstream("invalid.asmt") << text;
        expectLoadError<std::invalid_argument>("invalid.asmt", {"Force2", "MarkerK", frame});
    }

    auto assembly = ASMTAssembly::assemblyFromFile(path.string());
    auto force = std::dynamic_pointer_cast<MbD::ASMTForceTorqueGeneral>(assembly->forcesTorques->back());
    ASSERT_TRUE(force);
    force->markerKSign = "j";
    assembly->runDYNAMIC();
    EXPECT_TRUE(assembly->simulationFailed());
    EXPECT_NE(assembly->simulationErrorMessage().find("MarkerK"), std::string::npos);
    EXPECT_NE(assembly->simulationErrorMessage().find(force->name), std::string::npos);
    EXPECT_TRUE(assembly->times->empty());
}

TEST_F(ASMTFiles, GeneralForceUsesSelectedMarkerKAfterReload)
{
    for (const std::string frame : {"I", "J", "O"}) {
        SCOPED_TRACE(frame);
        auto source = ASMTAssembly::assemblyFromFile((model.parent_path() / "mcpherson.asmt").string());
        auto load = std::dynamic_pointer_cast<MbD::ASMTForceTorqueGeneral>(source->forcesTorques->back());
        ASSERT_TRUE(load);
        load->markerKSign = frame;
        std::string markerPath = "/mcpherson/Marker6";
        source->markerAt(markerPath)->setRotationMatrix(0,0,1, 0,1,0, -1,0,0);
        source->simulationParameters->tend = 0.0;
        source->outputFile("frame.asmt");
        auto assembly = ASMTAssembly::assemblyFromFile("frame.asmt");
        assembly->runDYNAMIC();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        auto force = std::dynamic_pointer_cast<MbD::ASMTForceTorqueGeneral>(assembly->forcesTorques->back());
        ASSERT_TRUE(force);
        ASSERT_EQ(force->markerKSign, frame);
        const auto result = std::dynamic_pointer_cast<MbD::ForceTorqueData>(force->dataSeries->at(1));
        ASSERT_TRUE(result && result->aFIO);
        // Force2 applies -3500 N along the selected Z axis. We turned I
        // toward global X. J is the wheel's principal frame.
        auto wheel = assembly->partNamed("/mcpherson/wheel");
        ASSERT_TRUE(wheel);
        const auto axes = wheel->rotationMatrix->timesFullMatrix(wheel->principalMassMarker->rotationMatrix);
        const size_t fixedAxis = frame == "I" ? 0 : 2;
        for (size_t i = 0; i < 3; ++i) {
            const double z = frame == "J" ? axes->atij(i, 2) : double(i == fixedAxis);
            EXPECT_NEAR(result->aFIO->at(i), -3500.0 * z, 1.0e-8);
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

TEST_F(ASMTFiles, RejectsMalformedResultRowsAndMissingObjectBlocks)
{
    makeModel("body.asmt", "1");
    const auto body = read("body.asmt");
    const auto reject = [&](const std::vector<std::string>& lines, const std::string& diagnostic) {
        std::ofstream file("bad.asmt");
        file << body;
        for (const auto& line : lines) file << '\n' << line;
        file.close();
        expectLoadError<std::invalid_argument>("bad.asmt", {diagnostic});
    };
    for (const auto& [label, replacement] : std::vector<std::pair<std::string, std::string>>{
             {"Number", "Number\tInputX\t1"}, {"Time", "Time\tInput\tgarbage"},
             {"X", "X\t1"}, {"AlphaZ", "AlphaZ\t1\t2\t3"}, {"FXonI", "FXonI\t1\t\t2"},
             {"TZonI", "TZonI\t0\t1oops"}, {"FYonI", "FXonI\t0\t1"}}) {
        SCOPED_TRACE(replacement);
        auto lines = pendulumHistory();
        auto it = std::find_if(lines.begin(), lines.end(),
                               [&](const auto& line) { return line.starts_with(label + "\t"); });
        ASSERT_NE(it, lines.end());
        *it = replacement;
        reject(lines, label);
    }
    auto lines = pendulumHistory();
    lines.push_back("UnknownRow\t5");
    reject(lines, "UnknownRow");
    lines.pop_back();
    const auto part = std::find(lines.begin(), lines.end(), "PartSeries\t/Assembly1/Part1");
    const auto joint = std::find(lines.begin(), lines.end(), "RevoluteJointSeries\t/Assembly1/Joint1");
    ASSERT_LT(part, joint);
    lines.erase(part, joint);
    reject(lines, "Missing ASMT PartSeries");
    lines = pendulumHistory();
    lines.erase(lines.begin(), lines.begin() + 3);
    reject(lines, "Missing ASMT TimeSeries");
}

TEST_F(ASMTFiles, RejectedHistoryPreservesExportAndInputOnlyHistoriesRoundTrip)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    assembly->outputFile("before.asmt");
    auto lines = pendulumHistory();
    lines.back() = "TZonI\t1";
    EXPECT_THROW(assembly->readSeries(lines), std::invalid_argument);
    assembly->outputFile("after.asmt");
    EXPECT_EQ(read("before.asmt"), read("after.asmt"));

    lines = pendulumHistory();
    for (auto& line : lines)
        if (line.find("Series") == std::string::npos) line.erase(line.rfind('\t'));
    assembly->readSeries(lines);
    ASSERT_EQ(assembly->itimes->size(), 1u);
    EXPECT_EQ(assembly->itimes->front(), 0.0);
    assembly->outputFile("input-only.asmt");
    auto loaded = ASMTAssembly::assemblyFromFile("input-only.asmt");
    EXPECT_EQ(loaded->parts->front()->dataSeriesIn->size(), 1u);
    EXPECT_EQ(loaded->joints->front()->dataSeriesIn->size(), 1u);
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
    appendStaleHistory();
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

TEST_F(ASMTFiles, SimulationOptionsRoundTripExactlyAndInvalidateStaleResults)
{
    auto assembly = ASMTAssembly::assemblyFromFile(model.string());
    auto& p = *assembly->simulationParameters;
    ASSERT_FALSE(p.highAccuracy);
    ASSERT_FALSE(p.diagnoseRemovedDerivatives);
    assembly->outputFile("legacy.asmt");
    const auto legacy = read("legacy.asmt");
    ASSERT_NE(legacy.find("\nTimeSeries\n"), std::string::npos);
    EXPECT_EQ(legacy.find("\t\thighAccuracy\n"), std::string::npos);
    EXPECT_EQ(legacy.find("\t\tintAbsTol\n"), std::string::npos);

    p.highAccuracy = true;
    assembly->outputFile("edited.asmt");
    EXPECT_EQ(read("edited.asmt").find("\nTimeSeries\n"), std::string::npos);
    p.highAccuracy = false;
    assembly->outputFile("restored.asmt");
    EXPECT_EQ(read("restored.asmt"), legacy);

    p.seterrorTol(1e-9);
    p.errorTolPosKine = std::nextafter(p.errorTol, 1.0);
    p.errorTolAccKine = 2e-11;
    p.corAbsTol = 3e-12;
    p.corRelTol = 0;
    p.intAbsTol = 5e-13;
    p.intRelTol = 6e-10;
    p.translationLimit = 0.025;
    p.rotationLimit = 0.8;
    p.iterMaxPosKine = 31;
    p.iterMaxAccKine = 32;
    p.iterMaxDyn = 9;
    p.orderMax = 4;
    p.highAccuracy = true;
    p.diagnoseRemovedDerivatives = true;
    assembly->outputFile("options.asmt");
    auto loaded = ASMTAssembly::assemblyFromFile("options.asmt");
    const auto& q = *loaded->simulationParameters;
    EXPECT_EQ(p.errorTol, q.errorTol);
    EXPECT_EQ(p.errorTolPosKine, q.errorTolPosKine);
    EXPECT_EQ(p.errorTolAccKine, q.errorTolAccKine);
    EXPECT_EQ(p.corAbsTol, q.corAbsTol);
    EXPECT_EQ(p.corRelTol, q.corRelTol);
    EXPECT_EQ(p.intAbsTol, q.intAbsTol);
    EXPECT_EQ(p.intRelTol, q.intRelTol);
    EXPECT_EQ(p.translationLimit, q.translationLimit);
    EXPECT_EQ(p.rotationLimit, q.rotationLimit);
    EXPECT_EQ(p.iterMaxPosKine, q.iterMaxPosKine);
    EXPECT_EQ(p.iterMaxAccKine, q.iterMaxAccKine);
    EXPECT_EQ(p.iterMaxDyn, q.iterMaxDyn);
    EXPECT_EQ(p.orderMax, q.orderMax);
    EXPECT_TRUE(q.highAccuracy);
    EXPECT_TRUE(q.diagnoseRemovedDerivatives);
    loaded->outputFile("again.asmt");
    EXPECT_EQ(read("options.asmt"), read("again.asmt"));
}

TEST(ASMTParsing, SimulationOptionsAreOptionalAndTransactional)
{
    const std::vector<std::string> legacy{"tstart","0","tend","1","hmin","1e-12","hmax","1",
                                          "hout","0.1","errorTol","1e-8"};
    auto p = MbD::ASMTSimulationParameters::With();
    auto lines = legacy;
    lines.insert(lines.end(), {"highAccuracy","true","rotationLimit","0.8","intRelTol","1e-10",
                               "AnimationParameters"});
    p->parseASMT(lines);
    ASSERT_EQ(lines, std::vector<std::string>{"AnimationParameters"});
    EXPECT_EQ(p->intRelTol, 1e-10);
    EXPECT_EQ(p->intAbsTol, 1e-8);
    for (const auto& invalid : std::vector<std::vector<std::string>>{
             {"orderMax","0"}, {"orderMax","9"}, {"iterMaxDyn","1.5"}, {"rotationLimit","-1"},
             {"highAccuracy","1"}, {"corAbsTol","nan"}, {"translationLimit","0"},
             {"intRelTol","1e-6","intRelTol","2e-6"}, {"unknown","1"}, {"iterMaxAccKine"}}) {
        lines = legacy;
        lines.insert(lines.end(), invalid.begin(), invalid.end());
        const auto before = lines;
        EXPECT_THROW(p->parseASMT(lines), std::invalid_argument);
        EXPECT_EQ(lines,before);
        EXPECT_TRUE(p->highAccuracy);
        EXPECT_EQ(p->rotationLimit,0.8);
        EXPECT_EQ(p->intRelTol,1e-10);
    }
    lines = legacy;
    p->parseASMT(lines);
    EXPECT_FALSE(p->highAccuracy);
    EXPECT_EQ(p->rotationLimit,MbD::ASMTSimulationParameters::With()->rotationLimit);
    EXPECT_EQ(p->intRelTol,1e-8);
}

TEST(ASMTParsing, SimulationOptionsRequireCorrectSectionAndIndentation)
{
    for (const auto& bad : std::vector<std::vector<std::string>>{
             {"\t\thighAccuracy","\t\ttrue"}, {"\thighAccuracy","\t\t\ttrue"},
             {"\t\torderMax","\t\t\t4","\t\torderMax","\t\t\t5"},
             {"\t\tintAbsTol","\t\t\tbad"}, {"\t\tunknown","\t\t\t1"}}) {
        auto lines = modelBody();
        lines.insert(std::find(lines.begin(),lines.end(),"\tAnimationParameters"),bad.begin(),bad.end());
        auto assembly = ASMTAssembly::With();
        assembly->name = "Original";
        EXPECT_THROW(assembly->parseASMT(lines),std::invalid_argument);
        EXPECT_EQ(assembly->name,"Original");
    }
}

TEST_F(ASMTFiles, SimulationOptionsPreserveGearMotionAcrossRerun)
{
    auto assembly = ASMTAssembly::assemblyFromFile((model.parent_path() / "Gears.asmt").string());
    auto& p = *assembly->simulationParameters;
    p.tend = p.hmax = p.hout = 1.0;
    p.hmin = 0.1;
    p.rotationLimit = 0.8;
    auto run = [](const auto& a) {
        a->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Kinematic,MbD::ScalingMode::Automatic);
    };
    run(assembly);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("gears.asmt");
    auto loaded = ASMTAssembly::assemblyFromFile("gears.asmt");
    EXPECT_EQ(loaded->simulationParameters->rotationLimit,0.8);
    EXPECT_EQ(loaded->itimes->size(),assembly->times->size());
    run(loaded);
    ASSERT_TRUE(loaded->simulationSucceeded()) << loaded->simulationErrorMessage();
    EXPECT_EQ(*loaded->times,*assembly->times);
    ASSERT_EQ(loaded->parts->size(),assembly->parts->size());
    for (size_t i = 0; i < assembly->parts->size(); ++i) {
        const auto& a = assembly->parts->at(i);
        const auto& b = loaded->parts->at(i);
        ASSERT_EQ(a->omezs->size(),b->omezs->size());
        for (size_t j = 1; j < a->omezs->size(); ++j)
            EXPECT_NEAR(a->omezs->at(j),b->omezs->at(j),1e-12);
    }
}

TEST_F(ASMTFiles, ExactInputsReproduceBackhoeReactions)
{
    auto assembly = ASMTAssembly::assemblyFromFile((model.parent_path() / "00backhoe.asmt").string());
    assembly->simulationParameters->tend = 0.02;
    assembly->outputFile("before.asmt");
    const auto before = read("before.asmt");
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("after.asmt");
    const auto after = read("after.asmt");
    const auto history = after.find("\nTimeSeries\n");
    ASSERT_NE(history, std::string::npos);
    EXPECT_EQ(after.substr(0, history + 1), before);
    ASSERT_NE(after.find("RevoluteJointSeries\t/backhoe/rev7"), std::string::npos);

    auto replay = ASMTAssembly::assemblyFromFile("after.asmt");
    replay->runDYNAMIC();
    ASSERT_TRUE(replay->simulationSucceeded()) << replay->simulationErrorMessage();
    replay->outputFile("replay.asmt");
    EXPECT_EQ(read("replay.asmt"), after);
}

TEST_F(ASMTFiles, ExactInputsPreserveEditsAndIgnoreLaterSnapshotCapture)
{
    makeModel("input.asmt", "0.02");
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    auto part = assembly->parts->front();
    const auto initialPosition = *part->position3D;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    const auto finalPosition = *part->position3D;
    ASSERT_NE(finalPosition, initialPosition);
    assembly->storeInputState();
    assembly->outputFile("solved.asmt");
    auto solved = ASMTAssembly::assemblyFromFile("solved.asmt");
    EXPECT_FALSE(solved->itimes->empty());
    EXPECT_EQ(*solved->parts->front()->position3D, initialPosition);
    EXPECT_EQ(*part->position3D, finalPosition);

    part->velocity3D->at(0) = 1.25;
    part->setOmega3D(0.5, 0.25, 0.125);
    part->setRotationMatrix(0,-1,0, 1,0,0, 0,0,1);
    assembly->setPosition3D(2,3,4);
    assembly->outputFile("edited.asmt");
    auto edited = ASMTAssembly::assemblyFromFile("edited.asmt");
    EXPECT_TRUE(edited->itimes->empty());
    EXPECT_EQ(*edited->position3D, *assembly->position3D);
    auto saved = edited->parts->front();
    EXPECT_EQ(*saved->position3D, initialPosition);
    EXPECT_EQ(*saved->velocity3D, *part->velocity3D);
    EXPECT_EQ(*saved->omega3D, *part->omega3D);
    for (size_t i = 0; i < 3; ++i)
        EXPECT_EQ(*saved->rotationMatrix->at(i), *part->rotationMatrix->at(i));

    assembly->clearSimulationResults();
    assembly->outputFile("cleared.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("cleared.asmt")->parts->front()->position3D, finalPosition);
}

TEST_F(ASMTFiles, ExactInputsFollowTheSelectedRestart)
{
    makeModel("input.asmt", "0.02");
    auto assembly = ASMTAssembly::assemblyFromFile("input.asmt");
    auto part = assembly->parts->front();
    const auto initialPosition = *part->position3D;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    const auto finalPosition = *part->position3D;
    assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, MbD::ScalingMode::Automatic,
                                            ASMTAssembly::StartState::PreviousInput);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("previous.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("previous.asmt")->parts->front()->position3D, initialPosition);
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("current.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("current.asmt")->parts->front()->position3D, finalPosition);

    assembly->updateFromInitiallyAssembledState();
    const auto assembledPosition = *part->position3D;
    assembly->updateFromInputState();
    assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic, MbD::ScalingMode::Automatic,
                                            ASMTAssembly::StartState::InitiallyAssembled);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("assembled.asmt");
    EXPECT_EQ(*ASMTAssembly::assemblyFromFile("assembled.asmt")->parts->front()->position3D, assembledPosition);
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

TEST_F(ASMTFiles, FailedRunKeepsDiagnosticSamplesButSavesOnlyTheModel)
{
    auto assembly = ASMTAssembly::assemblyFromFile((model.parent_path() / "pistonKine.asmt").string());
    auto motion = std::dynamic_pointer_cast<MbD::ASMTRotationalMotion>(assembly->motions->front());
    ASSERT_TRUE(motion);
    assembly->simulationParameters->hout = 0.1;
    assembly->simulationParameters->tend = 0.2;
    motion->setRotationZ("1/(time-0.1)");
    assembly->runScheduled(MbD::ScheduledAnalysis::Kinematic, MbD::ScalingMode::Identity);
    ASSERT_TRUE(assembly->simulationFailed());
    const auto error = assembly->simulationErrorMessage();
    ASSERT_NE(error.find("denominator"), std::string::npos) << error;
    const auto times = *assembly->times;
    ASSERT_EQ(times.size(), 2u); // Input and the valid initial solution.
    const auto samples = *assembly->parts->front()->dataSeries;
    assembly->outputFile("stopped.asmt");
    EXPECT_EQ(read("stopped.asmt").find("\nTimeSeries\n"), std::string::npos);
    auto saved = ASMTAssembly::assemblyFromFile("stopped.asmt");
    EXPECT_TRUE(saved->itimes->empty());
    EXPECT_EQ(saved->simulationParameters->tend, 0.2);
    EXPECT_EQ(*assembly->times, times);
    EXPECT_EQ(*assembly->parts->front()->dataSeries, samples);
    EXPECT_EQ(assembly->simulationErrorMessage(), error);

    motion->setRotationZ("2*pi*time");
    assembly->runScheduled(MbD::ScheduledAnalysis::Kinematic, MbD::ScalingMode::Identity,
                           ASMTAssembly::StartState::PreviousInput);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->outputFile("recovered.asmt");
    auto recovered = ASMTAssembly::assemblyFromFile("recovered.asmt");
    ASSERT_EQ(recovered->itimes->size(), 4u);
    EXPECT_EQ(recovered->itimes->back(), 0.2);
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
    appendStaleHistory();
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
