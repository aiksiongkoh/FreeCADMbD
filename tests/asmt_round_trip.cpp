// One process per input so a crashing reader cannot hide other survey results.
#include "ASMTAssembly.h"
#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "Usage: asmt_round_trip <input.asmt> (run in a private scratch directory)\n";
        return 2;
    }
    using MbD::ASMTAssembly;
    const char* stage = "check output directory";
    try {
        if (std::filesystem::exists("first.asmt") || std::filesystem::exists("second.asmt")) {
            std::cerr << "Refusing to overwrite existing survey files\n";
            return 2;
        }
        stage = "load";
        auto original = ASMTAssembly::assemblyFromFile(argv[1]);
        stage = "save";
        original->outputFile("first.asmt");
        stage = "reload";
        auto saved = ASMTAssembly::assemblyFromFile("first.asmt");
        stage = "second save";
        saved->outputFile("second.asmt");
        stage = "compare";
        const auto difference = original->reportComparisonWith(saved);
        if (!difference.empty()) {
            std::cerr << difference << '\n';
            return 1;
        }
        if (*original->itimes != *saved->itimes) {
            std::cerr << "Imported time samples changed\n";
            return 1;
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << stage << ": " << error.what() << '\n';
        return 1;
    }
}
