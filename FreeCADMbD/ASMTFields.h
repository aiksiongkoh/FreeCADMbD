#pragma once

#include "ASMTItem.h"

#include <charconv>
#include <cmath>
#include <stdexcept>
#include <string_view>
#include <type_traits>

namespace MbD::detail::asmt {
inline constexpr std::string_view whitespace = " \t\r\n";

inline std::string_view trim(std::string_view text)
{
    const auto start = text.find_first_not_of(whitespace);
    if (start == text.npos) return {};
    return text.substr(start, text.find_last_not_of(whitespace) - start + 1);
}

template<class T>
T number(std::string_view text, std::string_view field)
{
    text = trim(text);
    // from_chars accepts a leading minus but requires us to handle plus.
    auto token = text;
    if (token.starts_with('+')) token.remove_prefix(1);
    if (!token.empty() && !(text.starts_with('+') && token.starts_with('-'))) {
        T value{};
        const auto end = token.data() + token.size();
        const auto result = std::from_chars(token.data(), end, value);
        if (result.ec == std::errc{} && result.ptr == end) {
            if constexpr (std::is_integral_v<T>) return value;
            else if (std::isfinite(value)) return value;
        }
    }
    const char* expected = std::is_unsigned_v<T> ? "a nonnegative integer" :
        std::is_integral_v<T> ? "an integer" : "a finite number";
    throw std::invalid_argument(std::string(field) + " requires " + expected + ", found '" + std::string(text) + "'");
}

inline bool boolean(std::string_view text, std::string_view field)
{
    text = trim(text);
    if (text == "true") return true;
    if (text == "false") return false;
    throw std::invalid_argument(std::string(field) + " requires true or false, found '" + std::string(text) + "'");
}

template<class Vector>
void readValues(std::string_view text, std::string_view field, Vector& values)
{
    while (true) {
        const auto start = text.find_first_not_of(whitespace);
        if (start == text.npos) break;
        text.remove_prefix(start);
        const auto end = text.find_first_of(whitespace);
        values.push_back(number<typename Vector::value_type>(text.substr(0, end), field));
        if (end == text.npos) break;
        text.remove_prefix(end);
    }
}

template<class Vector>
std::shared_ptr<Vector> triple(std::string_view text, std::string_view field)
{
    auto values = std::make_shared<Vector>();
    readValues(text, field, *values);
    if (values->size() != 3)
        throw std::invalid_argument(std::string(field) + " requires three components, found " +
                                    std::to_string(values->size()));
    return values;
}

inline auto rotationOrder(std::string_view text)
{
    auto axes = triple<std::vector<size_t>>(text, "RotationOrder");
    for (auto axis : *axes)
        if (axis < 1 || axis > 3)
            throw std::invalid_argument("RotationOrder requires axes in the range 1 to 3.");
    return axes;
}

// Inspect a fixed record without consuming any input until all its fields pass.
class Fields {
    std::vector<std::string>& lines;
    size_t next = 0;

public:
    explicit Fields(std::vector<std::string>& input) : lines(input) {}

    std::string_view peek() const
    {
        return next < lines.size() ? trim(lines[next]) : std::string_view{};
    }

    const std::string& value(std::string_view field)
    {
        if (next == lines.size()) throw std::invalid_argument("Missing ASMT value for " + std::string(field));
        return lines[next++];
    }

    const std::string& read(std::string_view field)
    {
        const auto label = trim(value(field));
        if (label != field)
            throw std::invalid_argument("Expected ASMT field " + std::string(field) + ", found '" + std::string(label) + "'");
        return value(field);
    }

    template<class T = double>
    T scalar(std::string_view field) { return number<T>(read(field), field); }

    FColDsptr column(std::string_view field) { return triple<FullColumn<double>>(read(field), field); }

    FMatDsptr rotation()
    {
        auto matrix = FullMatrix<double>::With(3, 0);
        for (size_t i = 0; i < 3; ++i) {
            const auto& line = i == 0 ? read("RotationMatrix") : value("RotationMatrix");
            matrix->at(i) = triple<FullRow<double>>(line, "RotationMatrix");
        }
        return matrix;
    }

    void consume() { lines.erase(lines.begin(), lines.begin() + next); }
};
}
