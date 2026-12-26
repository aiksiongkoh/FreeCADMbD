#include "pch.h"
#include "ASMTAssembly.h"
#include <algorithm>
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
