#pragma once

#include "ASMTFields.h"
#include "ASMTSimulationParameters.h"

namespace MbD::detail::asmt {
// Shared by the file validator, the record reader and the canonical writer.
template<class T>
struct SimulationOption {
    const char* name;
    T ASMTSimulationParameters::*member;
};

inline constexpr SimulationOption<double> realOptions[] = {
    {"errorTolPosKine", &ASMTSimulationParameters::errorTolPosKine},
    {"errorTolAccKine", &ASMTSimulationParameters::errorTolAccKine},
    {"corAbsTol", &ASMTSimulationParameters::corAbsTol},
    {"corRelTol", &ASMTSimulationParameters::corRelTol},
    {"intAbsTol", &ASMTSimulationParameters::intAbsTol},
    {"intRelTol", &ASMTSimulationParameters::intRelTol},
    {"translationLimit", &ASMTSimulationParameters::translationLimit},
    {"rotationLimit", &ASMTSimulationParameters::rotationLimit}
};
inline constexpr SimulationOption<size_t> countOptions[] = {
    {"iterMaxPosKine", &ASMTSimulationParameters::iterMaxPosKine},
    {"iterMaxAccKine", &ASMTSimulationParameters::iterMaxAccKine},
    {"iterMaxDyn", &ASMTSimulationParameters::iterMaxDyn},
    {"orderMax", &ASMTSimulationParameters::orderMax}
};
inline constexpr SimulationOption<bool> switchOptions[] = {
    {"highAccuracy", &ASMTSimulationParameters::highAccuracy},
    {"diagnoseRemovedDerivatives", &ASMTSimulationParameters::diagnoseRemovedDerivatives}
};

inline void readSimulationOption(ASMTSimulationParameters& settings,
                                 std::string_view name, std::string_view text)
{
    for (auto option : realOptions) {
        if (name != option.name) continue;
        const auto value = number<double>(text, name);
        const bool relative = name == "corRelTol" || name == "intRelTol";
        if (value < 0 || (!relative && value == 0))
            throw std::invalid_argument(std::string(name) + " is outside its permitted range");
        settings.*option.member = value;
        return;
    }
    for (auto option : countOptions) {
        if (name != option.name) continue;
        const auto value = number<size_t>(text, name);
        // The BDF error estimate indexes the ten-entry factorial table at order+1.
        if (value == 0 || (name == "orderMax" && value > 8))
            throw std::invalid_argument(std::string(name) + " is outside its permitted range");
        settings.*option.member = value;
        return;
    }
    for (auto option : switchOptions) {
        if (name != option.name) continue;
        settings.*option.member = boolean(text, name);
        return;
    }
    throw std::invalid_argument("Unknown simulation option " + std::string(name));
}
}
