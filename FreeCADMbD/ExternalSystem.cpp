/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ExternalSystem.h"
#include "CADSystem.h"
#include "ASMTAssembly.h"
#include "System.h"
#include "SolverStatistics.h"
#include "SimulationStoppingError.h"
#include <charconv>
#include <cmath>
#include <sstream>

using namespace MbD;

std::shared_ptr<ExternalSystem> ExternalSystem::With()
{
    auto inst = std::make_shared<ExternalSystem>();
    inst->initialize();
    return inst;
}

void ExternalSystem::initialize()
{
    //Do nothing.
}

void ExternalSystem::noop()
{
    //Do nothing.
}

void ExternalSystem::preMbDrun(std::shared_ptr<System> mbdSys)
{
    if (cadSystem) {
        cadSystem->preMbDrun(mbdSys);
    }
    else if (asmtAssembly) {
        asmtAssembly->preMbDrun(mbdSys);
    }
    else {
        throw SimulationStoppingError("To be implemented.");
    }
}

void ExternalSystem::nondimensionalizeInputs(const System& model)
{
    const auto input = inputAssembly.lock();
    if (auto* source = input ? input.get() : asmtAssembly)
        source->nondimensionalizeInputs(model);
}

void ExternalSystem::discardFailedPreparation(const System& model)
{
    const auto input = inputAssembly.lock();
    if (auto* source = input ? input.get() : asmtAssembly)
        source->discardFailedPreparation(model);
    inputAssembly.reset();
    asmtAssembly = nullptr;
}

void ExternalSystem::updateFromMbD()
{
    if (cadSystem) {
        cadSystem->updateFromMbD();
    }
    else if (asmtAssembly) {
        asmtAssembly->updateFromMbD();
    }
    else {
        throw SimulationStoppingError("To be implemented.");
    }
}

void ExternalSystem::outputFor(AnalysisType type)
{
    if (cadSystem) {
        cadSystem->updateFromMbD();
    }
    else if (asmtAssembly) {
        asmtAssembly->updateFromMbD();
        asmtAssembly->compareResults2(type);
        asmtAssembly->outputResults(type);
    }
    else {
        throw SimulationStoppingError("To be implemented.");
    }
}

void ExternalSystem::logString(const std::string& str)
{
    std::cout << str << std::endl;
}

void ExternalSystem::logString(double)
{
    throw SimulationStoppingError("To be implemented.");
}

void ExternalSystem::runOndselPiston()
{
    throw SimulationStoppingError("To be implemented.");
}

void ExternalSystem::runPiston()
{
    throw SimulationStoppingError("To be implemented.");
}

void ExternalSystem::postMbDrun()
{
    //Do nothing
}

namespace {
    std::string progressValue(double value)
    {
        // Shortest round-trip representation with an explicit fractional part.
        char buffer[64];
        const auto result = std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::general);
        if (result.ec != std::errc{}) return "unavailable";
        std::string text(buffer, result.ptr);
        if (std::isfinite(value) && text.find('.') == std::string::npos) {
            const auto exponent = text.find_first_of("eE");
            text.insert(exponent == std::string::npos ? text.size() : exponent, ".0");
        }
        return text;
    }

    std::string trialStepText(const SolverStatistics& stats, double secondsPerUnit, bool showBdf)
    {
        // The trial's time can differ from the live clock during a retry.
        std::ostringstream line;
        line << stats.istep << " t=" << progressValue(stats.t * secondsPerUnit) << " s";
        if (showBdf) line << " o=" << stats.order;
        line << " h=" << progressValue(stats.h * secondsPerUnit) << " s";
        if (showBdf)
            line << " it=" << stats.corIterNo + 1 << " e=" << progressValue(stats.truncError);
        return line.str();
    }
}

void ExternalSystem::useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats, double secondsPerUnit)
{
    // Quasi-static steps share this path but do not populate BDF statistics.
    logString(trialStepText(*stats, secondsPerUnit, stats->order != SIZE_MAX));
}

void ExternalSystem::useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats, double secondsPerUnit)
{
    logString(trialStepText(*stats, secondsPerUnit, false));
}
