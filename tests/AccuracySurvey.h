#pragma once

#include "SimulationStoppingError.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Opt-in measurement, independent of the regression acceptance limits.
struct AccuracySurvey {
    const std::string name;
    const int digits;
    const bool automatic;
    const double length, time, mass;
    enum Quantity { Position, Velocity, Acceleration, Force, EventTime, Spin, Count };
    std::array<double,Count> peaks{};
    std::array<bool,Count> measured{};
    size_t samples = 0;

    void observe(Quantity quantity, double errorSI) {
        if (!std::isfinite(errorSI)) throw std::runtime_error("Nonfinite benchmark result");
        peaks[quantity] = std::max(peaks[quantity], std::abs(errorSI));
        measured[quantity] = true;
    }

    void run(auto&& solve) {
        std::string stop;
        try { solve(); }
        catch (const MbD::SimulationStoppingError& e) {
            stop = e.what();
            if (stop.empty()) stop = "Simulation stopped";
            for (char& c : stop) if (c == ',' || c == '\n' || c == '\r') c = ' ';
        }
        if (stop.empty() && !samples) throw std::runtime_error("Missing benchmark observations");
        std::ostringstream row;
        row << "SURVEY," << name << ',' << digits << ',' << (automatic ? "automatic" : "identity")
            << ',' << samples << std::scientific << std::setprecision(12)
            << ',' << length << ',' << time << ',' << mass;
        for (size_t i = 0; i < Count; ++i) {
            row << ',';
            if (stop.empty() && measured[i]) row << peaks[i];
        }
        std::cout << row.str() << ',' << stop << std::endl;
    }
};
