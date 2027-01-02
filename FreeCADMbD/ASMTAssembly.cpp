/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <string>
#include <random>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <locale>
#include <numbers>
#include <sstream>
#include <utility>
#include <array>

#include "ASMTAssembly.h"
#include "ASMTFields.h"
#include "ASMTRevoluteJoint.h"
#include "ASMTCylindricalJoint.h"
#include "ASMTRotationalMotion.h"
#include "ASMTTranslationalMotion.h"
#include "ASMTMarker.h"
#include "ASMTPart.h"
#include "ASMTTranslationalJoint.h"
#include "ASMTSphericalJoint.h"
#include "ASMTFixedJoint.h"
#include "ASMTGeneralMotion.h"
#include "ASMTAllowRotation.h"
#include "ASMTUniversalJoint.h"
#include "ASMTPointInPlaneJoint.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTForceTorque.h"
#include "ForceTorqueIJ.h"
#include "ASMTConstantGravity.h"
#include "ASMTSimulationParameters.h"
#include "ASMTSimulationOptions.h"
#include "ASMTAnimationParameters.h"
#include "Numeric.h"
#include "Part.h"
#include "ASMTTime.h"
#include "ASMTItem.h"
#include "ASMTItemIJ.h"
#include "ASMTAngleJoint.h"
#include "ASMTConstantVelocityJoint.h"
#include "ASMTCylSphJoint.h"
#include "ASMTGearJoint.h"
#include "ASMTPointInLineJoint.h"
#include "ASMTRevCylJoint.h"
#include "ASMTSphSphJoint.h"
#include "ASMTLineInPlaneJoint.h"
#include "ASMTPlanarJoint.h"
#include "ASMTNoRotationJoint.h"
#include "ASMTParallelAxesJoint.h"
#include "ASMTPerpendicularJoint.h"
#include "ASMTRackPinionJoint.h"
#include "ASMTScrewJoint.h"
#include "SimulationStoppingError.h"
#include "ASMTKinematicIJ.h"
#include "ASMTRefPoint.h"
#include "ASMTRefCurve.h"
#include "ASMTCVCVContact.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "IntermittentCVCVContact.h"
#include "ASMTRefSurface.h"
#include "ExternalSystem.h"
#include "SystemSolver.h"
#include "TravelVerification.h"
#include "ASMTRevRevJoint.h"
#include "ASMTForceTorqueInLine.h"
#include "ASMTForceTorqueGeneral.h"
#include "ASMTLimit.h"
#include "ASMTRotationLimit.h"
#include "ASMTTranslationLimit.h"
#include "PosVelAccData.h"
#include "ForceTorqueData.h"
#include "Units.h"
#include "EulerAngles.h"
#include <set>
namespace
{
    // Keep floating-point tokens distinct from integer fields without adding
    // trailing zeroes to the existing round-trip precision.
    class ASMTNumPut : public std::num_put<char>
    {
    protected:
        iter_type do_put(iter_type out, std::ios_base& stream, char_type, double value) const override
        {
            std::ostringstream formatted;
            formatted.imbue(std::locale::classic());
            formatted.flags(stream.flags());
            formatted.precision(stream.precision());
            formatted << value;
            auto token = formatted.str();
            if (std::isfinite(value) && token.find('.') == std::string::npos) {
                auto exponent = token.find_first_of("eE");
                token.insert(exponent == std::string::npos ? token.size() : exponent, ".0");
            }
            return std::copy(token.begin(), token.end(), out);
        }
    };

    constexpr auto FreeCADMotionHeader = "freeCAD: 3D CAD with Motion Simulation  by  askoh.com";
    constexpr auto OndselSolverHeader = "OndselSolver";
    constexpr auto FreeCADMbDHeader = "FreeCADMbD";
    constexpr auto SmallPendulumAmplitude = 1.0e-12;
    constexpr auto SmallPendulumVelocity = 1.0e-12;

    std::string inputItemsByName(const std::string& input)
    {
        // Keep every input line verbatim, including numeric precision and line endings.
        std::vector<std::string> lines;
        for (size_t start = 0; start < input.size();) {
            auto end = input.find('\n', start);
            end = end == std::string::npos ? input.size() : end + 1;
            lines.push_back(input.substr(start, end - start));
            start = end;
        }
        auto level = [](const std::string& line) { return line.find_first_not_of('\t'); };
        auto text = [&](const std::string& line) {
            auto start = level(line);
            auto end = line.find_last_not_of("\r\n");
            return start == std::string::npos || end < start ? std::string{} : line.substr(start, end - start + 1);
        };
        // Work from the leaves upward so nested marker sections are sorted first.
        for (size_t section = lines.size(); section-- > 0;) {
            auto label = text(lines[section]);
            if (label != "Parts" && label != "Joints" && label != "Motions" &&
                label != "ForceTorques" && label != "Markers" &&
                label != "KinematicIJs" && label != "GeneralConstraintSets")
                continue;
            auto depth = level(lines[section]);
            auto end = section + 1;
            while (end < lines.size() && level(lines[end]) > depth)
                ++end;
            std::vector<std::pair<std::string, std::vector<std::string>>> blocks;
            bool named = true;
            for (auto begin = section + 1; begin < end;) {
                auto next = begin + 1;
                while (next < end && level(lines[next]) > depth + 1)
                    ++next;
                auto nameLine = begin + 1;
                while (nameLine < next && !(level(lines[nameLine]) == depth + 2 && text(lines[nameLine]) == "Name"))
                    ++nameLine;
                if (nameLine + 1 >= next) {
                    named = false;
                    break;
                }
                blocks.emplace_back(text(lines[nameLine + 1]), std::vector<std::string>(lines.begin() + begin, lines.begin() + next));
                begin = next;
            }
            if (!named)
                continue;
            std::stable_sort(blocks.begin(), blocks.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
            auto destination = lines.begin() + section + 1;
            for (const auto& block : blocks)
                destination = std::copy(block.second.begin(), block.second.end(), destination);
        }
        std::string result;
        for (const auto& line : lines)
            result += line;
        return result;
    }

    namespace fs = std::filesystem;

    // Reserve a private directory in one filesystem operation, even across processes.
    class ASMTStagingFile
    {
    public:
        explicit ASMTStagingFile(const fs::path& parent)
        {
            std::random_device random;
            for (int attempt = 0; attempt < 32; ++attempt) {
                directory = parent / (".asmt-" + std::to_string(random()));
                if (fs::create_directory(directory)) return;
            }
            throw std::runtime_error("Cannot reserve ASMT staging directory in " + parent.string());
        }
        ASMTStagingFile(const ASMTStagingFile&) = delete;
        ASMTStagingFile& operator=(const ASMTStagingFile&) = delete;
        ~ASMTStagingFile()
        {
            std::error_code ignored;
            fs::remove(path(), ignored);
            fs::remove(directory, ignored);
        }
        fs::path path() const { return directory / "result.asmt"; }
    private:
        fs::path directory;
    };

    template<class Writer>
    void writeASMT(const fs::path& destination, Writer write)
    {
        if (destination.empty()) throw std::invalid_argument("Empty ASMT output path.");
        ASMTStagingFile staged(destination.parent_path());
        std::ofstream os(staged.path());
        if (!os) throw std::runtime_error("Cannot open ASMT output: " + destination.string());
        os.imbue(std::locale(std::locale::classic(), new ASMTNumPut));
        os << std::setprecision(std::numeric_limits<double>::max_digits10);
        write(os);
        os.close();
        if (!os) throw std::runtime_error("Cannot write ASMT output: " + destination.string());
        fs::rename(staged.path(), destination);
    }

    std::string readASMTText(const std::string& filename)
    {
        std::ifstream input(filename);
        if (!input) throw std::runtime_error("Cannot open ASMT input: " + filename);
        input.exceptions(std::ios::badbit);
        std::string text, line;
        while (std::getline(input, line)) {
            text += line;
            if (!input.eof()) text += '\n';
        }
        return text;
    }

    size_t timeSeriesOffset(std::string_view text)
    {
        size_t start = 0;
        while (start < text.size()) {
            const auto end = text.find('\n', start);
            const auto line = text.substr(start, end - start);
            if (line == "TimeSeries" || line == "TimeSeries\r") return start;
            if (end == std::string_view::npos) break;
            start = end + 1;
        }
        return std::string_view::npos;
    }

    std::string originalConditions(const std::string& filename)
    {
        auto text = readASMTText(filename);
        const auto series = timeSeriesOffset(text);
        if (series != std::string::npos) text.resize(series);
        if (text.empty()) throw std::invalid_argument("Empty ASMT input: " + filename);
        if (text.back() != '\n') text += '\n';
        return inputItemsByName(text);
    }

    void writeResults(MbD::ASMTAssembly& assembly, const fs::path& destination)
    {
        if (assembly.times->empty()) throw std::runtime_error("Missing calculated ASMT TimeSeries.");
        const auto initial = originalConditions(assembly.inFileName);
        writeASMT(destination, [&](std::ofstream& os) {
            os << initial;
            assembly.storeOnTimeSeries(os);
        });
    }

    void consumeHeader(std::vector<std::string>& lines, const std::string& header)
    {
        if (lines.empty() || lines.front() != header)
            throw std::invalid_argument("Expected ASMT header " + header);
        lines.erase(lines.begin());
    }

    bool isASMTHeader(const std::string &line)
    {
        return line == FreeCADMotionHeader || line == OndselSolverHeader || line == FreeCADMbDHeader;
    }

    std::string trimmed(const std::string& line)
    {
        const auto first = line.find_first_not_of(" \t\r\n");
        return first == std::string::npos ? "" : line.substr(first, line.find_last_not_of(" \t\r\n") - first + 1);
    }

    [[noreturn]] void unsupportedItem(const std::string& section, const std::vector<std::string>& lines)
    {
        const auto type = trimmed(lines.at(0));
        std::string message = "Unsupported ASMT item '" + type + "' in " + section;
        if (lines.size() >= 3 && trimmed(lines[1]) == "Name")
            message += " named '" + trimmed(lines[2]) + "'";
        if (type == "CurveCurveContact")
            message += ". Migrate to IntermittentCurveCurveContact under GeneralConstraintSets. "
                       "Specify InitiallyInContact and preserve coeffRestitution.";
        throw MbD::SimulationStoppingError(message);
    }

    [[noreturn]] void ambiguousPath(const std::string& kind, const std::string& path)
    {
        throw std::invalid_argument("Ambiguous ASMT " + kind + " reference '" + path +
            "'. Rename duplicate objects and update their references.");
    }

    template<class T>
    void requireDistinctPaths(const std::vector<std::shared_ptr<T>>& items, const std::string& kind)
    {
        std::set<std::string> paths;
        for (const auto& item : items) {
            const auto path = item->fullName("");
            if (!paths.insert(path).second) ambiguousPath(kind, path);
        }
    }

    // Collections can also be built or renamed after parsing.
    template<class T>
    std::shared_ptr<T> uniqueAt(const std::vector<std::shared_ptr<T>>& items,
                                const std::string& path, const std::string& kind)
    {
        std::shared_ptr<T> found;
        for (const auto& item : items) {
            if (item->fullName("") != path) continue;
            if (found) ambiguousPath(kind, path);
            found = item;
        }
        return found;
    }

    auto allMarkers(const MbD::ASMTAssembly& assembly)
    {
        auto markers = assembly.markerList();
        for (const auto& part : *assembly.parts) {
            const auto local = part->markerList();
            markers->insert(markers->end(), local->begin(), local->end());
            if (part->principalMassMarker) markers->push_back(part->principalMassMarker);
        }
        return markers;
    }

    std::string unknownSeriesTarget(const std::string& header, const std::string& path)
    {
        const auto type = header.substr(0, header.find_first_of(" \t"));
        return "Unknown ASMT series target '" + path + "' in " + type +
            ". Check the model path or regenerate the saved results.";
    }

    // Validate the assembly text before the legacy readers consume it. Some
    // readers discard whitespace, and others use assertions: neither establishes
    // the file's nesting contract in both Debug and Release builds.
    class ASMTIndentationReader
    {
    public:
        explicit ASMTIndentationReader(const std::vector<std::string>& input) : lines(input) {}

        void validate() const
        {
            if (lines.empty()) fail(0, "missing assembly body");
            static const std::set<std::string> fields{
                "Notes", "Name", "MarkerI", "MarkerJ", "MarkerK", "MotionJoint", "Limit", "Type", "Tol",
                "Position3D", "RotationMatrix", "Velocity3D", "Omega3D", "Mass", "MomentOfInertias", "Density",
                "tstart", "tend", "hmin", "hmax", "hout", "errorTol", "nframe", "icurrent", "istart", "iend",
                "isForward", "framesPerSecond", "Angle", "Position2D", "xLength", "yLength", "zLength",
                "Radius", "Height", "xRadius", "yRadius", "zStart", "zEnd", "tension", "twist",
                "FxOnI", "FyOnI", "FzOnI", "TxOnI", "TyOnI", "TzOnI", "RotationZ", "TranslationZ",
                "RotationOrder", "rIJI1", "rIJI2", "rIJI3", "angIJJ1", "angIJJ2", "angIJJ3",
                "offset", "pitch", "pitchRadius", "radiusI", "radiusJ", "theIzJz", "distanceIJ",
                "coeffRestitution", "Order", "s", "Direction3D", "Point0", "Point1", "InitiallyInContact"};
            static const std::set<std::string> constraintItems{
                "AngleJoint", "GearJoint", "NoRotationJoint", "ParallelAxesJoint", "PerpendicularJoint",
                "RackPinionJoint", "ScrewJoint", "ConstantVelocityJoint", "FixedJoint", "RevoluteJoint",
                "SphericalJoint", "UniversalJoint", "SphSphJoint", "CylSphJoint", "RevCylJoint", "RevRevJoint",
                "CylindricalJoint", "PointInLineJoint", "TranslationalJoint", "LineInPlaneJoint", "PlanarJoint",
                "PointInPlaneJoint", "RotationalMotion", "TranslationalMotion", "GeneralMotion", "AllowRotation",
                "RotationLimit", "TranslationLimit", "CurveCurveContact", "CVCVContact",
                "IntermittentCurveCurveContact"};
            // Check the required model structure before any reader mutates the assembly.
            // Limits is optional in older files.
            static constexpr std::string_view required[] = {
                "Notes", "Name", "Position3D", "RotationMatrix", "Velocity3D", "Omega3D",
                "RefPoints", "RefCurves", "RefSurfaces", "Parts", "KinematicIJs", "ConstraintSets",
                "Joints", "Motions", "GeneralConstraintSets", "ForceTorques", "ConstantGravity",
                "SimulationParameters", "tstart", "tend", "hmin", "hmax", "hout", "errorTol",
                "AnimationParameters", "nframe", "icurrent", "istart", "iend", "isForward", "framesPerSecond"
            };
            static constexpr std::string_view massFields[] = {
                "Name", "Position3D", "RotationMatrix", "Mass", "MomentOfInertias", "Density"
            };
            size_t nextMassField = std::size(massFields);
            size_t next = 0;
            bool limitsSeen = false;
            std::set<std::string> simulationOptions;
            size_t fieldLevel = 1, refLevel = 2, remaining = 0, valueLevel = 0;
            bool part = false, series = false;
            size_t tableLevel = 0;
            bool table = false;
            std::string valueField, section, partName;
            for (size_t i = 0; i < lines.size(); ++i) {
                const auto label = trimmed(lines[i]);
                if (remaining) {
                    check(i, valueLevel, valueField + " value", true);
                    if (label.empty() && valueField != "MotionJoint")
                        fail(i, "empty " + valueField + " value");
                    if (part && valueField == "Name" && fieldLevel == 3) partName = label;
                    try {
                        validateValue(valueField, label);
                    } catch (const std::invalid_argument& error) {
                        fail(i, (part ? "Part '" + partName + "' " : section + " ") + error.what());
                    }
                    --remaining;
                    continue;
                }
                if (label.empty()) fail(i, "unexpected blank line");
                if (section == "SimulationParameters" && next < std::size(required) &&
                    required[next] == "AnimationParameters" && label != "AnimationParameters") {
                    check(i, 2, label);
                    if (!simulationOptions.insert(label).second) fail(i, "duplicate " + label);
                    if (++i == lines.size()) fail(i, "missing " + label + " value");
                    check(i, 3, label + " value", true);
                    try {
                        MbD::ASMTSimulationParameters options;
                        MbD::detail::asmt::readSimulationOption(options, label, lines[i]);
                    } catch (const std::invalid_argument& error) {
                        fail(i, error.what());
                    }
                    continue;
                }
                if (nextMassField < std::size(massFields)) {
                    if (label != massFields[nextMassField])
                        fail(i, "Part '" + partName + "' PrincipalMassMarker expected " +
                            std::string(massFields[nextMassField]) + ", found '" + label + "'");
                    ++nextMassField;
                }
                if (label == "TimeSeries" || label.find("Series\t") != std::string::npos ||
                    label.find("Series ") != std::string::npos) {
                    check(i, 0, label, false, true);
                    series = true;
                    continue;
                }
                if (series) {
                    // Result headers and rows are all unindented. Numerical
                    // shapes and model references remain the domain readers' job.
                    check(i, 0, "result row", false, true);
                    continue;
                }
                const auto token = label.substr(0, label.find_first_of(" \t"));
                if (table && (token == "Number" || token == "s" || token == "x" || token == "y" || token == "z")) {
                    check(i, tableLevel, "geometry table row", false, true);
                    continue;
                }
                table = false;
                size_t level = 0;
                if (label == "Parts") { level = 1; part = false; }
                else if (label == "Part") { level = 2; part = true; fieldLevel = 3; }
                else if (label == "FeatureOrder") level = 3;
                else if (label == "Extrusion") { level = 4; fieldLevel = 5; }
                else if (label == "Sketch") { level = 5; fieldLevel = 6; }
                else if (label == "Graphics") level = 6;
                else if (label == "Rectangle" || label == "Circle" || label == "Ellipse" || label == "Polyline") {
                    level = 7; fieldLevel = 8;
                }
                else if (label == "Vertices") { level = 8; table = true; tableLevel = 8; }
                else if (label == "PrincipalMassMarker") { level = 3; fieldLevel = 4; nextMassField = 0; }
                else if (label == "RefPoints" || label == "RefCurves" || label == "RefSurfaces") {
                    level = part ? 3 : 1; refLevel = level + 1; fieldLevel = level;
                }
                else if (label == "RefPoint" || label == "RefCurve" || label == "RefSurface") {
                    level = refLevel; fieldLevel = level + 1;
                }
                else if (label == "Markers") level = refLevel + 1;
                else if (label == "Marker") { level = refLevel + 2; fieldLevel = level + 1; }
                else if (label == "GeneralSpline") { level = refLevel + 1; fieldLevel = level + 1; }
                else if (label == "AnalyticCircle" || label == "AnalyticEllipse" || label == "AnalyticLine") {
                    level = refLevel + 1; fieldLevel = level + 1;
                }
                else if (label == "DataPoints") { level = refLevel + 2; table = true; tableLevel = level; }
                else if (label == "CurveMarkers") level = refLevel + 1;
                else if (label == "CurveMarker") { level = refLevel + 2; fieldLevel = level + 1; }
                else if (label == "KinematicIJs" || label == "ConstraintSets" || label == "ForceTorques") {
                    level = 1; part = false;
                }
                else if (label == "Joints" || label == "Motions" || label == "Limits" || label == "GeneralConstraintSets") level = 2;
                else if (label == "InLineForceTorque" || label == "GeneralForceTorque") { level = 2; fieldLevel = 3; }
                else if (label == "SimulationParameters" || label == "AnimationParameters") { level = 1; fieldLevel = 2; }
                else if (label == "ConstantGravity") { level = 1; remaining = 1; valueLevel = 2; valueField = label; }
                else if (constraintItems.count(label)) { level = 3; fieldLevel = 4; }
                else if (fields.count(label)) {
                    level = fieldLevel;
                    valueLevel = level + 1;
                    remaining = label == "RotationMatrix" ? 3 : 1;
                    valueField = label;
                }
                else {
                    auto reason = "unsupported field or item '" + label + "'";
                    if (!section.empty()) reason += " in " + section;
                    if (i + 2 < lines.size() && trimmed(lines[i + 1]) == "Name")
                        reason += " named '" + trimmed(lines[i + 2]) + "'";
                    fail(i, reason);
                }
                check(i, level, label);
                if (level == 1 || (level == 2 && (label == "Joints" || label == "Motions" ||
                    label == "Limits" || label == "GeneralConstraintSets")))
                    section = label;
                if (level == 2 && label == "Limits") {
                    if (limitsSeen || next == std::size(required) || required[next] != "GeneralConstraintSets")
                        fail(i, "unexpected Limits");
                    limitsSeen = true;
                }
                else if (level == 1 || (level == 2 && (fieldLevel == 2 || label == "Joints" ||
                    label == "Motions" || label == "GeneralConstraintSets"))) {
                    if (next == std::size(required)) fail(i, "unexpected " + label);
                    if (required[next] != label) fail(i, "expected " + std::string(required[next]));
                    ++next;
                }
            }
            if (remaining) fail(lines.size(), "missing " + valueField + " value");
            if (next != std::size(required)) fail(lines.size(), "missing " + std::string(required[next]));
        }

    private:
        const std::vector<std::string>& lines;
        static void validateValue(const std::string& field, std::string_view text)
        {
            using namespace MbD::detail::asmt;
            // Limit, Tol, force and prescribed motion expressions have their own grammar.
            static const std::set<std::string> scalars{
                "Mass", "Density", "tstart", "tend", "hmin", "hmax", "hout", "errorTol",
                "framesPerSecond", "offset", "pitch", "pitchRadius", "radiusI", "radiusJ",
                "theIzJz", "distanceIJ", "Order", "s", "Radius", "xRadius", "yRadius"
            };
            if (scalars.count(field) || (field == "coeffRestitution" && text != "Unset"))
                number<double>(text, field);
            else if (field == "nframe" || field == "icurrent" || field == "istart" || field == "iend")
                number<size_t>(text, field);
            else if (field == "isForward" || field == "InitiallyInContact") boolean(text, field);
            else if (field == "RotationOrder") rotationOrder(text);
            else if (field == "Position3D" || field == "RotationMatrix" || field == "Velocity3D" ||
                     field == "Omega3D" || field == "MomentOfInertias" || field == "ConstantGravity" ||
                     field == "Point0" || field == "Point1" || field == "Direction3D")
                triple<std::vector<double>>(text, field);
        }

        [[noreturn]] void fail(size_t index, const std::string& reason) const
        {
            // parseASMT receives the body after the file header and Assembly.
            throw std::invalid_argument("ASMT format error at line " + std::to_string(index + 3) + ": " + reason);
        }
        void check(size_t index, size_t level, const std::string& label, bool value = false, bool row = false) const
        {
            const auto& line = lines[index];
            const auto first = line.find_first_not_of('\t');
            const auto actual = first == std::string::npos ? line.size() : first;
            const bool badText = row ? (line.size() > level && line[level] == ' ')
                : line != std::string(level, '\t') + trimmed(line);
            if (actual != level || (!value && badText))
                fail(index, label + ": expected " + std::to_string(level) + " leading tabs, found " + std::to_string(actual));
        }
    };

    std::string positionFailureDetail(const MbD::PositionAssemblyAttempt& attempt)
    {
        const auto& report = attempt.report;
        if (!report || !report->worst || !report->violations) return {};
        const auto& row = report->equations.at(*report->worst);
        std::ostringstream out;
        out.imbue(std::locale::classic());
        out << std::setprecision(17) << ". Largest normalized constraint error at '" << row.owner
            << "' (" << row.residual.kind << ", equation " << row.slot + 1;
        if (row.role == MbD::PositionRole::Removed) out << ", removed as redundant";
        out << "). Residual = " << row.errorSI;
        if (row.residual.unit == MbD::PositionUnit::Metre) out << " m";
        if (row.residual.unit == MbD::PositionUnit::Radian) out << " rad";
        out << ", normalized error = " << row.normalizedError
            << ", tolerance = " << report->tolerance << ". Check marker placement and conflicting constraints.";
        return out.str();
    }

    double signum(double value)
    {
        if (value < 0.0)
            return -1.0;
        if (value > 0.0)
            return 1.0;
        return 0.0;
    }

    double inverseJacobiSn(double sn, double modulus)
    {
        sn = std::clamp(sn, -1.0, 1.0);
        return std::ellint_1(modulus, std::asin(sn));
    }

    std::pair<double, double> jacobiSnCnFromU(double u, double modulus)
    {
        const auto kComplete = std::comp_ellint_1(modulus);
        const auto period = 4.0 * kComplete;
        auto reducedU = std::fmod(u, period);
        if (reducedU < 0.0)
            reducedU += period;

        auto signSn = 1.0;
        auto signCn = 1.0;
        if (reducedU > 2.0 * kComplete)
        {
            reducedU -= 2.0 * kComplete;
            signSn = -1.0;
            signCn = -1.0;
        }
        if (reducedU > kComplete)
        {
            reducedU = 2.0 * kComplete - reducedU;
            signCn = -signCn;
        }

        double phi = std::clamp(reducedU, 0.0, std::numbers::pi / 2.0);
        for (size_t i = 0; i < 12; ++i)
        {
            const auto sinPhi = std::sin(phi);
            const auto cosPhi = std::cos(phi);
            const auto root = std::sqrt(std::max(0.0, 1.0 - modulus * modulus * sinPhi * sinPhi));
            const auto residual = std::ellint_1(modulus, phi) - reducedU;
            const auto correction = residual * root;
            phi -= correction;
            if (std::abs(correction) <= 2.0 * std::numeric_limits<double>::epsilon() * std::max(1.0, std::abs(phi)))
                break;
            if (cosPhi == 0.0)
                break;
        }
        return {signSn * std::sin(phi), signCn * std::cos(phi)};
    }
}

using namespace MbD;

namespace
{
    using RotationMatrixValues = std::array<double, 9>;

    template <typename T>
    void setRotationMatrix(const std::shared_ptr<T> &item, const RotationMatrixValues &rotation)
    {
        item->setRotationMatrix(
            rotation[0], rotation[1], rotation[2],
            rotation[3], rotation[4], rotation[5],
            rotation[6], rotation[7], rotation[8]);
    }

    std::shared_ptr<ASMTAssembly> pointPendulumRevJt(
        const RotationMatrixValues &rotation,
        double gravityX,
        double gravityY,
        double gravityZ)
    {
        auto assembly = ASMTAssembly::With();

        assembly->setNotes("");
        assembly->setName("Assembly1");
        assembly->setPosition3D(0, 0, 0);
        assembly->setRotationMatrix(
            1, 0, 0,
            0, 1, 0,
            0, 0, 1);
        assembly->setVelocity3D(0, 0, 0);
        assembly->setOmega3D(0, 0, 0);

        auto mkrAM1 = ASMTMarker::With();
        mkrAM1->setName("Marker1");
        mkrAM1->setPosition3D(0, 0, 0);
        setRotationMatrix(mkrAM1, rotation);
        assembly->addMarker(mkrAM1);

        auto part1 = ASMTPart::With();
        part1->setName("Part1");
        part1->setPosition3D(0, 0, 0);
        setRotationMatrix(part1, rotation);
        part1->setVelocity3D(0, 0, 0);
        part1->setOmega3D(0, 0, 0);
        assembly->addPart(part1);

        auto massMarker = ASMTPrincipalMassMarker::With();
        massMarker->setMass(0.2);
        massMarker->setDensity(1000.0);
        massMarker->setMomentOfInertias(0, 0, 0);
        massMarker->setPosition3D(0.2, 0, 0);
        massMarker->setRotationMatrix(
            1, 0, 0,
            0, 1, 0,
            0, 0, 1);
        part1->setPrincipalMassMarker(massMarker);

        auto mkrP1M1 = ASMTMarker::With();
        mkrP1M1->setName("Marker1");
        mkrP1M1->setPosition3D(0, 0, 0);
        mkrP1M1->setRotationMatrix(
            1, 0, 0,
            0, 1, 0,
            0, 0, 1);
        part1->addMarker(mkrP1M1);

        auto joint = ASMTRevoluteJoint::With();
        joint->setName("Joint1");
        joint->setMarkerI(mkrAM1);
        joint->setMarkerJ(mkrP1M1);
        assembly->addJoint(joint);

        auto constantGravity = ASMTConstantGravity::With();
        constantGravity->setg(gravityX, gravityY, gravityZ);
        assembly->setConstantGravity(constantGravity);

        auto simulationParameters = ASMTSimulationParameters::With();
        simulationParameters->settstart(0.0);
        simulationParameters->settend(2.0);
        simulationParameters->sethmin(1.0e-9);
        simulationParameters->sethmax(1.0);
        simulationParameters->sethout(0.02);
        simulationParameters->seterrorTol(1.0e-8);
        assembly->setSimulationParameters(simulationParameters);
        return assembly;
    }

    std::string optionalAssemblyItemComparisonWith(
        const std::string &label,
        const std::shared_ptr<ASMTItem> &item,
        const std::shared_ptr<ASMTItem> &otherItem)
    {
        if (!item && !otherItem)
        {
            return std::string{};
        }
        if (!item)
        {
            return "Missing " + label + ".\n";
        }
        if (!otherItem)
        {
            return "Missing comparison " + label + ".\n";
        }
        return item->reportComparisonWith(otherItem);
    }
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::With()
{
    auto inst = std::make_shared<ASMTAssembly>();
    inst->initialize();
    return inst;
}

void ASMTAssembly::initialize()
{
    ASMTSpatialContainer::initialize();
    setConstantGravity(ASMTConstantGravity::With());
    setSimulationParameters(ASMTSimulationParameters::With());
    setAnimationParameters(ASMTAnimationParameters::With());
    addTime(ASMTTime::With());
    times = FullRow<double>::With();
}

void ASMTAssembly::runSinglePendulumSuperSimplified()
{
    // In this version we skip declaration of variables that don't need as they use default values.
    auto assembly = ASMTAssembly::With();

    assembly->setName("Assembly1");

    auto mkrI = ASMTMarker::With();
    mkrI->setName("Marker1");
    assembly->addMarker(mkrI);

    auto part1 = ASMTPart::With();
    part1->setName("Part1");
    part1->setPosition3D(-0.1, -0.1, -0.1);
    assembly->addPart(part1);

    auto mkrJ = ASMTMarker::With();
    mkrJ->setName("Marker1");
    mkrJ->setPosition3D(0.1, 0.1, 0.1);
    part1->addMarker(mkrJ);

    auto joint = ASMTFixedJoint::With();
    joint->setName("Joint1");
    joint->setMarkerI(mkrI);
    joint->setMarkerJ(mkrJ);
    assembly->addJoint(joint);

    auto simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->settstart(0.0);
    simulationParameters->settend(0.0); // tstart == tend Initial Conditions only.
    simulationParameters->sethmin(1.0e-9);
    simulationParameters->sethmax(1.0);
    simulationParameters->sethout(0.04);
    simulationParameters->seterrorTol(1.0e-6);
    assembly->setSimulationParameters(simulationParameters);

    assembly->runKINEMATIC();
}

void ASMTAssembly::runSinglePendulumSuperSimplified2()
{
    // In this version we skip declaration of variables that don't need as they use default values.
    auto assembly = ASMTAssembly::With();
    assembly->setName("OndselAssembly");

    auto mkrAM1 = ASMTMarker::With();
    mkrAM1->setName("marker1");
    assembly->addMarker(mkrAM1);

    auto part1 = ASMTPart::With();
    part1->setName("part1");
    assembly->addPart(part1);

    auto mkrP1Fix = ASMTMarker::With();
    mkrP1Fix->setName("FixingMarker");
    part1->addMarker(mkrP1Fix);

    auto mkrP1M2 = ASMTMarker::With();
    mkrP1M2->setName("marker2");
    mkrP1M2->setPosition3D(20.0, 10.0, 0.0);
    part1->addMarker(mkrP1M2);

    auto part2 = ASMTPart::With();
    part2->setName("part2");
    part2->setPosition3D(20.0, 10.0, 0.0);
    assembly->addPart(part2);

    auto mkrP2M2 = ASMTMarker::With();
    mkrP2M2->setName("marker2");
    mkrP2M2->setPosition3D(50.0, 10.0, 0.0);
    part2->addMarker(mkrP2M2);

    /*Ground joint*/
    auto joint = ASMTFixedJoint::With();
    joint->setName("Joint1");
    joint->setMarkerI(mkrAM1);
    joint->setMarkerJ(mkrP1Fix);
    assembly->addJoint(joint);

    auto joint2 = ASMTRevoluteJoint::With();
    joint2->setName("Joint2");
    joint2->setMarkerI(mkrP1M2);
    joint2->setMarkerJ(mkrP2M2);
    assembly->addJoint(joint2);

    auto simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->settstart(0.0);
    simulationParameters->settend(0.0); // tstart == tend Initial Conditions only.
    simulationParameters->sethmin(1.0e-9);
    simulationParameters->sethmax(1.0);
    simulationParameters->sethout(0.04);
    simulationParameters->seterrorTol(1.0e-6);
    assembly->setSimulationParameters(simulationParameters);

    assembly->runKINEMATIC();
}

void ASMTAssembly::runSinglePendulumSimplified()
{
    auto assembly = ASMTAssembly::With();

    assembly->setNotes("");
    assembly->setName("Assembly1");
    assembly->setPosition3D(0, 0, 0);
    assembly->setRotationMatrix(
        1, 0, 0,
        0, 1, 0,
        0, 0, 1);
    assembly->setVelocity3D(0, 0, 0);
    assembly->setOmega3D(0, 0, 0);

    auto mkrAM1 = ASMTMarker::With();
    mkrAM1->setName("Marker1");
    mkrAM1->setPosition3D(0, 0, 0);
    mkrAM1->setRotationMatrix(
        1, 0, 0,
        0, 1, 0,
        0, 0, 1);
    assembly->addMarker(mkrAM1);

    auto part1 = ASMTPart::With();
    part1->setName("Part1");
    part1->setPosition3D(-0.1, -0.1, -0.1);
    part1->setRotationMatrix(
        1, 0, 0,
        0, 1, 0,
        0, 0, 1);
    part1->setVelocity3D(0, 0, 0);
    part1->setOmega3D(0, 0, 0);
    assembly->addPart(part1);

    auto massMarker = ASMTPrincipalMassMarker::With();
    massMarker->setMass(0.2);
    massMarker->setDensity(10.0);
    massMarker->setMomentOfInertias(8.3333333333333e-4, 0.016833333333333, 0.017333333333333);
    massMarker->setPosition3D(0.5, 0.1, 0.05);
    massMarker->setRotationMatrix(
        1, 0, 0,
        0, 1, 0,
        0, 0, 1);
    part1->setPrincipalMassMarker(massMarker);

    auto mkrP1M1 = ASMTMarker::With();
    mkrP1M1->setName("Marker1");
    mkrP1M1->setPosition3D(0.1, 0.1, 0.1);
    mkrP1M1->setRotationMatrix(
        1, 0, 0,
        0, 1, 0,
        0, 0, 1);
    part1->addMarker(mkrP1M1);

    auto joint = ASMTRevoluteJoint::With();
    joint->setName("Joint1");
    joint->setMarkerI(mkrAM1);
    joint->setMarkerJ(mkrP1M1);
    assembly->addJoint(joint);

    auto motion = ASMTRotationalMotion::With();
    motion->setName("Motion1");
    motion->setMotionJoint("/Assembly1/Joint1");
    motion->setRotationZ("0.0");
    assembly->addMotion(motion);

    auto constantGravity = ASMTConstantGravity::With();
    constantGravity->setg(0.0, 0.0, 0.0);
    assembly->setConstantGravity(constantGravity);

    auto simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->settstart(0.0);
    simulationParameters->settend(0.0); // tstart == tend Initial Conditions only.
    simulationParameters->sethmin(1.0e-9);
    simulationParameters->sethmax(1.0);
    simulationParameters->sethout(0.04);
    simulationParameters->seterrorTol(1.0e-6);
    assembly->setSimulationParameters(simulationParameters);

    assembly->runKINEMATIC();
}

void ASMTAssembly::runSinglePendulum()
{
    auto assembly = ASMTAssembly::With();
    std::string str = "";
    assembly->setNotes(str);
    str = "Assembly1";
    assembly->setName(str);
    auto pos3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    assembly->setPosition3D(pos3D);
    auto rotMat = FullMatrix<double>::With(ListListD{
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}});
    assembly->setRotationMatrix(rotMat);
    auto vel3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    assembly->setVelocity3D(vel3D);
    auto ome3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    assembly->setOmega3D(ome3D);
    //
    auto mkrAM1 = ASMTMarker::With();
    str = "Marker1";
    mkrAM1->setName(str);
    pos3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    mkrAM1->setPosition3D(pos3D);
    rotMat = FullMatrix<double>::With(ListListD{
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}});
    mkrAM1->setRotationMatrix(rotMat);
    assembly->addMarker(mkrAM1);
    //
    auto part1 = ASMTPart::With();
    str = "Part1";
    part1->setName(str);
    pos3D = std::make_shared<FullColumn<double>>(ListD{-0.1, -0.1, -0.1});
    part1->setPosition3D(pos3D);
    rotMat = FullMatrix<double>::With(ListListD{
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}});
    part1->setRotationMatrix(rotMat);
    vel3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    part1->setVelocity3D(vel3D);
    ome3D = std::make_shared<FullColumn<double>>(ListD{0, 0, 0});
    part1->setOmega3D(ome3D);
    assembly->addPart(part1);
    //
    auto massMarker = ASMTPrincipalMassMarker::With();
    massMarker->setMass(0.2);
    massMarker->setDensity(10.0);
    auto aJ = DiagonalMatrix<double>::With(ListD{8.3333333333333e-4, 0.016833333333333, 0.017333333333333});
    massMarker->setMomentOfInertias(aJ);
    pos3D = std::make_shared<FullColumn<double>>(ListD{0.5, 0.1, 0.05});
    massMarker->setPosition3D(pos3D);
    rotMat = FullMatrix<double>::With(ListListD{
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}});
    massMarker->setRotationMatrix(rotMat);
    part1->setPrincipalMassMarker(massMarker);
    //
    auto mkrP1M1 = ASMTMarker::With();
    str = "Marker1";
    mkrP1M1->setName(str);
    pos3D = std::make_shared<FullColumn<double>>(ListD{0.1, 0.1, 0.1});
    mkrP1M1->setPosition3D(pos3D);
    rotMat = FullMatrix<double>::With(ListListD{
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}});
    mkrP1M1->setRotationMatrix(rotMat);
    part1->addMarker(mkrP1M1);
    //
    auto joint = ASMTRevoluteJoint::With();
    str = "Joint1";
    joint->setName(str);
    joint->setMarkerI(mkrAM1);
    joint->setMarkerJ(mkrP1M1);
    assembly->addJoint(joint);
    //
    auto motion = ASMTRotationalMotion::With();
    str = "Motion1";
    motion->setName(str);
    str = "/Assembly1/Joint1";
    motion->setMotionJoint(str);
    str = "0.0";
    motion->setRotationZ(str);
    assembly->addMotion(motion);
    //
    auto constantGravity = ASMTConstantGravity::With();
    auto gAcceleration = FullColumn<double>::With(3, 0.0);
    constantGravity->setg(gAcceleration);
    assembly->setConstantGravity(constantGravity);
    //
    auto simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->settstart(0.0);
    simulationParameters->settend(0.0); // tstart == tend Initial Conditions only.
    simulationParameters->sethmin(1.0e-9);
    simulationParameters->sethmax(1.0);
    simulationParameters->sethout(0.04);
    simulationParameters->seterrorTol(1.0e-6);
    assembly->setSimulationParameters(simulationParameters);
    //
    assembly->runKINEMATIC();
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::pointPendulumRevJt_XY()
{
    return pointPendulumRevJt(
        {1, 0, 0,
         0, 1, 0,
         0, 0, 1},
        0.0, -9.81, 0.0);
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::pointPendulumRevJt_YZ()
{
    return pointPendulumRevJt(
        {0, 0, 1,
         1, 0, 0,
         0, 1, 0},
        0.0, 0.0, -9.81);
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::pointPendulumRevJt_ZX()
{
    return pointPendulumRevJt(
        {0, 1, 0,
         0, 0, 1,
         1, 0, 0},
        -9.81, 0.0, 0.0);
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::pointPendulumRevJt_XZ()
{
    return pointPendulumRevJt(
        {1, 0, 0,
         0, 0, -1,
         0, 1, 0},
        0.0, 0.0, -9.81);
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::pointPendulumRevJt_YX()
{
    return pointPendulumRevJt(
        {0, 1, 0,
         1, 0, 0,
         0, 0, -1},
        -9.81, 0.0, 0.0);
}

ASMTAssembly::SimplePendulumMotion ASMTAssembly::exactSimplePendulumMotion(
    double time,
    double length,
    double gravity,
    double initialTheta,
    double initialOmega)
{
    // Origin is at pivot.
    // x is to the right.
    // y is up
    // Point mass hanging down.
    // Positive gravity is down.
    // theta is counter clockwise rotation from down direction (-y dir).
    if (length <= 0.0)
        throw SimulationStoppingError("Simple pendulum length must be positive.");
    if (gravity <= 0.0)
        throw SimulationStoppingError("Simple pendulum gravity must be positive.");

    const auto naturalFrequency = std::sqrt(gravity / length);
    const auto energy = (0.5 * initialOmega * initialOmega) - (naturalFrequency * naturalFrequency * std::cos(initialTheta));
    if (energy >= naturalFrequency * naturalFrequency)
    {
        throw SimulationStoppingError("Exact simple pendulum motion supports bounded oscillation only.");
    }

    const auto thetaMax = std::acos(-energy / (naturalFrequency * naturalFrequency));
    const auto modulus = std::sin(0.5 * thetaMax);
    double theta = 0.0;
    double omega = 0.0;

    if (std::abs(modulus) <= SmallPendulumAmplitude)
    {
        theta = initialTheta * std::cos(naturalFrequency * time) + (initialOmega / naturalFrequency) * std::sin(naturalFrequency * time);
        omega = -initialTheta * naturalFrequency * std::sin(naturalFrequency * time) + initialOmega * std::cos(naturalFrequency * time);
    }
    else
    {
        const auto initialSn = std::sin(0.5 * initialTheta) / modulus;
        const auto u0 = inverseJacobiSn(initialSn, modulus);
        auto direction = signum(initialOmega);
        if (direction == 0.0)
            direction = initialTheta >= 0.0 ? -1.0 : 1.0;
        const auto u = u0 + (direction * naturalFrequency * time);
        const auto [sn, cn] = jacobiSnCnFromU(u, modulus);
        theta = 2.0 * std::asin(std::clamp(modulus * sn, -1.0, 1.0));
        omega = 2.0 * modulus * cn * direction * naturalFrequency;
        if (std::abs(omega) <= SmallPendulumVelocity)
            omega = 0.0;
    }

    SimplePendulumMotion motion;
    motion.theta = theta;
    motion.omega = omega;
    // theta = 0 hangs straight down, so positive theta moves the bob toward +x.
    motion.x = length * std::sin(theta);
    motion.y = -length * std::cos(theta);
    motion.vx = length * std::cos(theta) * omega;
    motion.vy = length * std::sin(theta) * omega;
    return motion;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::assemblyFromFile(const std::string &fileName)
{
    auto lines = linesFromFile(fileName);
    auto assembly = ASMTAssembly::With();
    assembly->readStringNoSpacesOffTopEqualOrThrow(lines, "Assembly");
    assembly->setinFileName(fileName);
    try {
        assembly->parseASMT(lines);
    } catch (const std::invalid_argument& error) {
        throw std::invalid_argument(fileName + ": " + error.what());
    } catch (const SimulationStoppingError& error) {
        throw SimulationStoppingError(fileName + ": " + error.what());
    }
    return assembly;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::runDynFile(const std::string &fileName)
{
    auto assembly = ASMTAssembly::assemblyFromFile(fileName);
    const std::string &str("\n\n\nStarting DYNAMIC simulation");
    assembly->logString(str);
    assembly->runDYNAMIC();
    return assembly;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::runKineFile(const std::string &fileName)
{
    auto assembly = ASMTAssembly::assemblyFromFile(fileName);
    const std::string &str("\n\n\nStarting KINEMATIC simulation");
    assembly->logString(str);
    assembly->runKINEMATIC();
    return assembly;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::runQuasiStaticFile(const std::string &fileName)
{
    auto assembly = ASMTAssembly::assemblyFromFile(fileName);
    const std::string &str("\n\n\nStarting QUASI STATIC simulation");
    assembly->logString(str);
    assembly->runQUASISTATIC();
    return assembly;
}

std::vector<std::string> ASMTAssembly::linesFromFile(const std::string &fileName)
{
    std::ifstream stream(fileName);
    if (stream.fail())
    {
        std::cout << "Failed to open: "
                  << std::filesystem::absolute(fileName) << "\n";
        std::cout << "Current working directory: "
                  << std::filesystem::current_path() << "\n";
        throw std::invalid_argument("Cannot open ASMT input '" + fileName + "'.");
    }
    std::string line;
    std::vector<std::string> lines;
    stream.exceptions(std::ios::badbit);
    while (std::getline(stream, line))
    {
        lines.push_back(line);
    }
    if (lines.empty() || !isASMTHeader(lines.front()))
    {
        std::string message = fileName + ": Invalid ASMT file header at line 1. "
            "Expected FreeCADMbD, OndselSolver or the freeCAD motion simulation header.";
        if (!lines.empty() && lines.front().find("MotionSim Workbench") != std::string::npos)
            message += " Convert the MotionSim Workbench model to ASMT before loading it.";
        throw std::invalid_argument(message);
    }
    if (lines.size() < 2 || lines[1] != "Assembly")
        throw std::invalid_argument(fileName + ": ASMT format error at line 2: expected unindented Assembly");
    lines.erase(lines.begin());
    return lines;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::readWriteKineFile(const std::string &fileName)
{
    auto assembly = ASMTAssembly::runKineFile(fileName);
    if (assembly->simulationFailed()) return assembly;
    writeResults(*assembly, "tempAssembly2.asmt");
    return assembly;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::readWriteDynFile(const std::string &fileName)
{
    return readWriteDynFile(fileName, "tempAssembly2.asmt");
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::readWriteDynFile(const std::string &infilename, const std::string &outfilename)
{
    auto assembly = runDynFile(infilename);
    if (assembly->simulationFailed()) return assembly;
    assembly->setoutFileName(outfilename);
    writeResults(*assembly, outfilename);
    return assembly;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::readWriteReadDynFile(const std::string &fileName)
{
    auto assembly = runDynFile(fileName);
    if (assembly->simulationFailed()) return assembly;
    ASMTStagingFile roundTrip(fs::temp_directory_path());
    writeResults(*assembly, roundTrip.path());
    auto reloaded = runDynFile(roundTrip.path().string());
    reloaded->setinFileName(fileName);
    return reloaded;
}

std::shared_ptr<ASMTAssembly> ASMTAssembly::runDraggingTest()
{
    auto assembly = ASMTAssembly::assemblyFromFile("../testapp/dragCrankSlider.asmt");
    auto dragPart = assembly->parts->at(0);
    auto dragParts = std::make_shared<std::vector<std::shared_ptr<ASMTPart>>>();
    dragParts->push_back(dragPart);
    assembly->runPreDrag(); // Do this before first drag
    if (assembly->simulationFailed()) return assembly;
    FColDsptr pos3D, delta;
    pos3D = dragPart->position3D;
    delta = std::make_shared<FullColumn<double>>(ListD{0.1, 0.2, 0.3});
    dragPart->updateMbDFromPosition3D(pos3D->plusFullColumn(delta));
    assembly->runDragStep(dragParts);
    pos3D = dragPart->position3D;
    delta = std::make_shared<FullColumn<double>>(ListD{0.3, 0.2, 0.1});
    dragPart->updateMbDFromPosition3D(pos3D->plusFullColumn(delta));
    assembly->runDragStep(dragParts);
    assembly->runPostDrag(); // Do this after last drag
    return assembly;
}

ASMTAssembly *ASMTAssembly::root()
{
    return this;
}

void ASMTAssembly::setNotes(const std::string &str)
{
    notes = str;
}

void ASMTAssembly::parseASMT(std::vector<std::string> &lines)
{
    ASMTIndentationReader(lines).validate();
    readNotes(lines);
    readName(lines);
    readPosition3D(lines);
    readRotationMatrix(lines);
    readVelocity3D(lines);
    readOmega3D(lines);
    readRefPoints(lines);
    readRefCurves(lines);
    readRefSurfaces(lines);
    readParts(lines);
    requireDistinctPaths(*parts, "part");
    requireDistinctPaths(*allMarkers(*this), "marker");
    readKinematicIJs(lines);
    readConstraintSets(lines);
    readForcesTorques(lines);
    requireDistinctPaths(*forcesTorques, "force or torque");
    readConstantGravity(lines);
    readSimulationParameters(lines);
    readAnimationParameters(lines);
    readSeries(lines);
}

void ASMTAssembly::readNotes(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tNotes");
    notes = readStringTrimmedOffTop(lines);
}

void ASMTAssembly::readParts(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tParts");
    parts->clear();
    auto it = std::find(lines.begin(), lines.end(), "\tKinematicIJs");
    std::vector<std::string> partsLines(lines.begin(), it);
    while (!partsLines.empty())
    {
        readPart(partsLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readPart(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\t\tPart");
    auto part = ASMTPart::With();
    part->owner = this;
    part->parseASMT(lines);
    parts->push_back(part);
}

void ASMTAssembly::readKinematicIJs(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tKinematicIJs");
    kinematicIJs->clear();
    auto it = std::find(lines.begin(), lines.end(), "\tConstraintSets");
    std::vector<std::string> kinematicIJsLines(lines.begin(), it);
    while (!kinematicIJsLines.empty())
    {
        readKinematicIJ(kinematicIJsLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readKinematicIJ(std::vector<std::string> &lines)
{
    unsupportedItem("KinematicIJs", lines);
}

void ASMTAssembly::readConstraintSets(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tConstraintSets");
    readJoints(lines);
    requireDistinctPaths(*joints, "joint");
    readMotions(lines);
    requireDistinctPaths(*motions, "motion");
    readLimits(lines);
    requireDistinctPaths(*limits, "limit");
    readGeneralConstraintSets(lines);
    requireDistinctPaths(*constraintSets, "general constraint");
}

void ASMTAssembly::readJoints(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\t\tJoints");
    joints->clear();
    auto it = std::find(lines.begin(), lines.end(), "\t\tMotions");
    std::vector<std::string> jointsLines(lines.begin(), it);
    std::shared_ptr<ASMTJoint> joint;
    while (!jointsLines.empty())
    {
        if (jointsLines[0] == "\t\t\tAngleJoint")
        {
            joint = ASMTAngleJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tGearJoint")
        {
            joint = ASMTGearJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tNoRotationJoint")
        {
            joint = ASMTNoRotationJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tParallelAxesJoint")
        {
            joint = ASMTParallelAxesJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tPerpendicularJoint")
        {
            joint = ASMTPerpendicularJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tRackPinionJoint")
        {
            joint = ASMTRackPinionJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tScrewJoint")
        {
            joint = ASMTScrewJoint::With();
        }
        // AtPointJoints
        else if (jointsLines[0] == "\t\t\tConstantVelocityJoint")
        {
            joint = ASMTConstantVelocityJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tFixedJoint")
        {
            joint = ASMTFixedJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tRevoluteJoint")
        {
            joint = ASMTRevoluteJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tSphericalJoint")
        {
            joint = ASMTSphericalJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tUniversalJoint")
        {
            joint = ASMTUniversalJoint::With();
        }
        // CompoundJoints
        else if (jointsLines[0] == "\t\t\tSphSphJoint")
        {
            joint = ASMTSphSphJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tCylSphJoint")
        {
            joint = ASMTCylSphJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tRevCylJoint")
        {
            joint = ASMTRevCylJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tRevRevJoint")
        {
            joint = ASMTRevRevJoint::With();
        }
        // InLineJoints
        else if (jointsLines[0] == "\t\t\tCylindricalJoint")
        {
            joint = ASMTCylindricalJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tPointInLineJoint")
        {
            joint = ASMTPointInLineJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tTranslationalJoint")
        {
            joint = ASMTTranslationalJoint::With();
        }
        // InPlaneJoints
        else if (jointsLines[0] == "\t\t\tLineInPlaneJoint")
        {
            joint = ASMTLineInPlaneJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tPlanarJoint")
        {
            joint = ASMTPlanarJoint::With();
        }
        else if (jointsLines[0] == "\t\t\tPointInPlaneJoint")
        {
            joint = ASMTPointInPlaneJoint::With();
        }
        else
        {
            unsupportedItem("Joints", jointsLines);
        }
        jointsLines.erase(jointsLines.begin());
        joint->owner = this;
        joint->parseASMT(jointsLines);
        joints->push_back(joint);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readMotions(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\t\tMotions");
    motions->clear();
    auto it = std::find(lines.begin(), lines.end(), "\t\tLimits");
    if (it == lines.end())
    {
        it = std::find(lines.begin(), lines.end(), "\t\tGeneralConstraintSets");
    }
    std::vector<std::string> motionsLines(lines.begin(), it);
    std::shared_ptr<ASMTMotion> motion;
    while (!motionsLines.empty())
    {
        if (motionsLines[0] == "\t\t\tRotationalMotion")
        {
            motion = ASMTRotationalMotion::With();
        }
        else if (motionsLines[0] == "\t\t\tTranslationalMotion")
        {
            motion = ASMTTranslationalMotion::With();
        }
        else if (motionsLines[0] == "\t\t\tGeneralMotion")
        {
            motion = ASMTGeneralMotion::With();
        }
        else if (motionsLines[0] == "\t\t\tAllowRotation")
        {
            motion = ASMTAllowRotation::With();
        }
        else
        {
            unsupportedItem("Motions", motionsLines);
        }
        motionsLines.erase(motionsLines.begin());
        motion->owner = this;
        motion->parseASMT(motionsLines);
        motions->push_back(motion);
        motion->initMarkers();
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readLimits(std::vector<std::string> &lines)
{
    if (lines.empty() || lines[0] != "\t\tLimits")
    {
        return;
    }
    lines.erase(lines.begin());
    limits->clear();
    auto it = std::find(lines.begin(), lines.end(), "\t\tGeneralConstraintSets");
    std::vector<std::string> limitsLines(lines.begin(), it);
    std::shared_ptr<ASMTLimit> limit;
    while (!limitsLines.empty())
    {
        if (limitsLines[0] == "\t\t\tRotationLimit")
        {
            limit = ASMTRotationLimit::With();
        }
        else if (limitsLines[0] == "\t\t\tTranslationLimit")
        {
            limit = ASMTTranslationLimit::With();
        }
        else
        {
            unsupportedItem("Limits", limitsLines);
        }
        limitsLines.erase(limitsLines.begin());
        limit->owner = this;
        limit->parseASMT(limitsLines);
        limits->push_back(limit);
        limit->initMarkers();
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readGeneralConstraintSets(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\t\tGeneralConstraintSets");
    constraintSets->clear();
    auto it = std::find(lines.begin(), lines.end(), "\tForceTorques");
    std::vector<std::string> generalConstraintSetsLines(lines.begin(), it);
    while (!generalConstraintSetsLines.empty())
    {
        std::shared_ptr<ASMTContact> contact;
        if (generalConstraintSetsLines.front() == "\t\t\tCVCVContact")
            contact = ASMTCVCVContact::With();
        else if (generalConstraintSetsLines.front() == "\t\t\tIntermittentCurveCurveContact")
            contact = ASMTIntermittentCurveCurveContact::With();
        else
            unsupportedItem("GeneralConstraintSets", generalConstraintSetsLines);
        generalConstraintSetsLines.erase(generalConstraintSetsLines.begin());
        contact->owner = this;
        contact->parseASMT(generalConstraintSetsLines);
        constraintSets->push_back(contact);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readForcesTorques(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tForceTorques");
    forcesTorques->clear();
    auto it = std::find(lines.begin(), lines.end(), "\tConstantGravity");
    std::vector<std::string> forcesTorquesLines(lines.begin(), it);
    std::shared_ptr<ASMTForceTorque> forceTorque;
    while (!forcesTorquesLines.empty())
    {
        if (forcesTorquesLines[0] == "\t\tInLineForceTorque")
        {
            forceTorque = ASMTForceTorqueInLine::With();
        }
        else if (forcesTorquesLines[0] == "\t\tGeneralForceTorque")
        {
            forceTorque = ASMTForceTorqueGeneral::With();
        }
        else
        {
            unsupportedItem("ForceTorques", forcesTorquesLines);
        }

        forcesTorquesLines.erase(forcesTorquesLines.begin());
        forceTorque->owner = this;
        forceTorque->parseASMT(forcesTorquesLines);
        forcesTorques->push_back(forceTorque);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readConstantGravity(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tConstantGravity");
    constantGravity = ASMTConstantGravity::With();
    constantGravity->owner = this;
    constantGravity->parseASMT(lines);
}

void ASMTAssembly::readSimulationParameters(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tSimulationParameters");
    simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->owner = this;
    simulationParameters->parseASMT(lines);
}

void ASMTAssembly::readAnimationParameters(std::vector<std::string> &lines)
{
    consumeHeader(lines, "\tAnimationParameters");
    animationParameters = ASMTAnimationParameters::With();
    animationParameters->owner = this;
    animationParameters->parseASMT(lines);
}

std::string ASMTAssembly::simulationDefinition()
{
    // The ASMT writers take ofstream references. Redirect their output to
    // memory so the comparison follows the same fields and ordering as a save.
    std::stringbuf buffer;
    std::ofstream os;
    static_cast<std::ostream&>(os).rdbuf(&buffer);
    os.exceptions(std::ios::failbit | std::ios::badbit);
    os.imbue(std::locale::classic());
    os << std::setprecision(std::numeric_limits<double>::max_digits10);
    storeSimulationDefinition(os, 0);
    return buffer.str();
}

namespace {
    // Empty final tabs are used by legacy input-only histories. An empty
    // interior cell would move later samples into the wrong columns.
    std::string_view historyValues(std::string_view line, std::string_view label)
    {
        if (!line.starts_with(label) || (line.size() > label.size() &&
            line[label.size()] != '\t' && line[label.size()] != ' '))
            throw std::invalid_argument("Expected ASMT history row " + std::string(label));
        line.remove_prefix(label.size());
        for (size_t tab = line.find('\t'); tab != line.npos; tab = line.find('\t', tab + 1)) {
            const auto next = line.find_first_not_of(' ', tab + 1);
            if (next != line.npos && line[next] == '\t')
                throw std::invalid_argument("Empty ASMT cell in " + std::string(label));
        }
        return line;
    }

    auto historyTimes(const std::string& line, bool reverse)
    {
        auto samples = std::make_shared<std::vector<double>>();
        detail::asmt::readValues(historyValues(line, "Time\tInput"), "Time", *samples);
        for (size_t i = 1; i < samples->size(); ++i) {
            if (reverse ? samples->at(i) >= samples->at(i - 1) : samples->at(i) <= samples->at(i - 1))
                throw std::invalid_argument("ASMT Time samples out of order at column " + std::to_string(i + 1));
        }
        // The input column has no numerical time in the file.
        const double initial = samples->empty() ? 0.0 : samples->front();
        samples->insert(samples->begin(), initial);
        return samples;
    }

    auto historyHeader(const std::vector<std::string>& lines, bool reverse)
    {
        if (lines.size() < 3 || lines.front() != "TimeSeries")
            throw std::invalid_argument("Expected ASMT TimeSeries, Number/Input and Time/Input rows.");
        std::vector<size_t> numbers;
        detail::asmt::readValues(historyValues(lines[1], "Number\tInput"), "Number", numbers);
        // Legacy sample identifiers can have gaps (dummy.asmt ends in 100, 102).
        for (size_t i = 0; i < numbers.size(); ++i) {
            if (i == 0 ? numbers[i] != 1 : numbers[i] <= numbers[i - 1])
                throw std::invalid_argument("ASMT Number labels must start at 1 and increase.");
        }
        auto times = historyTimes(lines[2], reverse);
        if (numbers.size() + 1 != times->size())
            throw std::invalid_argument("ASMT Number and Time rows have different sample counts.");
        return times;
    }
}

void ASMTAssembly::readSeries(std::vector<std::string>& lines)
{
    if (lines.empty()) {
        importedResultLines.clear();
        resultDefinition.clear();
        return;
    }
    const bool hasTime = lines.front() == "TimeSeries";
    auto samples = hasTime ? historyHeader(lines, simulationParameters->tend < simulationParameters->tstart) : nullptr;

    // Only objects serialized by storeOnTimeSeries participate. A joint and
    // a motion can share a path, so the category is part of the key.
    using Key = std::pair<std::string, std::string>;
    struct Target { std::string type; ASMTItem* item; };
    std::map<Key, Target> expected;
    auto require = [&](ASMTItem& item, const std::string& category, const std::string& label) {
        const auto path = item.fullName("");
        if (!expected.emplace(Key{category, path}, Target{label + "Series", &item}).second)
            ambiguousPath(category, path);
    };
    require(*this, "Assembly", "Assembly");
    for (auto& part : *parts) require(*part, "Part", "Part");
    for (auto& joint : *joints) require(*joint, "Joint", joint->classname().substr(4));
    for (auto& motion : *motions) require(*motion, "Motion", motion->classname().substr(4));
    for (auto& contact : *constraintSets) require(*contact, "Contact", "Contact");
    for (auto& force : *forcesTorques)
        require(*force, "ForceTorque", std::dynamic_pointer_cast<ASMTForceTorqueInLine>(force)
            ? "InLineForceTorque" : "GeneralForceTorque");

    static constexpr std::string_view spatial[] = {
        "X", "Y", "Z", "Bryantx", "Bryanty", "Bryantz", "VX", "VY", "VZ",
        "OmegaX", "OmegaY", "OmegaZ", "AX", "AY", "AZ", "AlphaX", "AlphaY", "AlphaZ"
    };
    static constexpr std::string_view loads[] = {"FXonI", "FYonI", "FZonI", "TXonI", "TYonI", "TZonI"};
    std::set<Key> seen;
    std::vector<double> values;
    // Validate complete blocks before the object readers index parallel rows
    // or append any samples to the previously imported history.
    size_t cursor = hasTime ? 3 : 0;
    while (cursor < lines.size()) {
        const auto& header = lines[cursor++];
        if (header == "TimeSeries") throw std::invalid_argument("Duplicate ASMT TimeSeries");
        const auto separator = header.find_first_of(" \t");
        const auto type = header.substr(0, separator);
        const auto path = separator == header.npos ? std::string{} : readString(header.substr(separator));
        std::string category;
        if (type == "AllowRotationSeries") category = "Motion";
        else for (const auto* kind : {"Assembly", "Part", "Joint", "Motion", "Contact", "ForceTorque"}) {
            if (type.ends_with(std::string(kind) + "Series")) {
                category = kind;
                break;
            }
        }
        if (category.empty())
            throw std::invalid_argument("Unexpected ASMT history row '" + header.substr(0, 100) + "'");
        const Key key{category, path};
        const auto target = expected.find(key);
        if (target == expected.end()) {
            if (category == "Contact") throw SimulationStoppingError(unknownSeriesTarget(header, path));
            throw std::invalid_argument(unknownSeriesTarget(header, path));
        }
        if (!samples) throw std::invalid_argument("Missing ASMT TimeSeries before " + header);
        if (!seen.insert(key).second)
            throw std::invalid_argument("Duplicate ASMT " + type + " target '" + path + "'.");
        if (type != target->second.type && type != category + "Series")
            throw std::invalid_argument("Expected " + target->second.type + " for " + path + ", found " + type);
        const auto checkRows = [&](const auto& labels) {
            for (auto label : labels) {
                if (cursor == lines.size())
                    throw std::invalid_argument("Missing ASMT row " + std::string(label) + " for " + header);
                values.clear();
                try {
                    detail::asmt::readValues(historyValues(lines[cursor++], label), label, values);
                } catch (const std::invalid_argument& error) {
                    throw std::invalid_argument(header + ": " + error.what());
                }
                if (values.size() != samples->size())
                    throw std::invalid_argument(header + " row " + std::string(label) + " expected " +
                        std::to_string(samples->size()) + " values including Input, found " + std::to_string(values.size()));
            }
        };
        if (category == "Assembly" || category == "Part") checkRows(spatial);
        else checkRows(loads);
    }
    for (const auto& [key, target] : expected)
        if (!seen.count(key)) throw std::invalid_argument("Missing ASMT " + target.type + " for " + key.second);

    auto definition = simulationDefinition();
    auto original = lines;
    lines.erase(lines.begin(), lines.begin() + 3);
    itimes = std::move(samples);
    for (const auto& [key, target] : expected) target.item->dataSeriesIn->clear();
    while (!lines.empty()) {
        const auto& header = lines.front();
        const auto separator = header.find_first_of(" \t");
        const auto type = header.substr(0, separator);
        if (type == "AssemblySeries") readAssemblySeries(lines);
        else if (type == "PartSeries") readPartSeries(lines);
        else if (type == "ContactSeries") {
            auto contact = std::dynamic_pointer_cast<ASMTContact>(
                uniqueAt(*constraintSets, readString(header.substr(separator)), "general constraint"));
            if (!contact) throw SimulationStoppingError("Invalid ASMT contact series target.");
            contact->readJointSeries(lines);
        }
        else if (type.ends_with("JointSeries")) readJointSeries(lines);
        else if (type.ends_with("MotionSeries")) readMotionSeries(lines);
        else if (type.ends_with("ForceTorqueSeries")) readForceTorqueSeries(lines);
        else readAllowRotationSeries(lines);
    }
    resultDefinition = std::move(definition);
    importedResultLines = std::move(original);
}

void ASMTAssembly::readTimeSeries(std::vector<std::string>& lines)
{
    itimes = historyHeader(lines, simulationParameters->tend < simulationParameters->tstart);
    lines.erase(lines.begin(), lines.begin() + 3);
}

void ASMTAssembly::readTimes(std::vector<std::string>& lines)
{
    if (lines.empty()) throw std::invalid_argument("Missing ASMT Time/Input row");
    itimes = historyTimes(lines.front(), simulationParameters->tend < simulationParameters->tstart);
    lines.erase(lines.begin());
}


void ASMTAssembly::readPartSeriesMany(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    if (lines[0].find("PartSeries") == std::string::npos) throw std::invalid_argument("Expected ASMT PartSeries");
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string &s)
                           { return s.find("JointSeries") != std::string::npos; });
    std::vector<std::string> partSeriesLines(lines.begin(), it);
    while (!partSeriesLines.empty())
    {
        readPartSeries(partSeriesLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readJointSeriesMany(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    if (lines[0].find("JointSeries") == std::string::npos) throw std::invalid_argument("Expected ASMT JointSeries");
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string &s)
                           { return s.find("tionSeries") != std::string::npos; });
    std::vector<std::string> jointSeriesLines(lines.begin(), it);
    while (!jointSeriesLines.empty())
    {
        readJointSeries(jointSeriesLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTAssembly::readAssemblySeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "AssemblySeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    if (fullName("") != seriesName) throw std::invalid_argument("Unknown ASMT assembly: " + seriesName);
    lines.erase(lines.begin());

    auto inxs2 = readSeriesOf(lines, "X");
    auto inys2 = readSeriesOf(lines, "Y");
    auto inzs2 = readSeriesOf(lines, "Z");
    auto inbryxs2 = readSeriesOf(lines, "Bryantx");
    auto inbryys2 = readSeriesOf(lines, "Bryanty");
    auto inbryzs2 = readSeriesOf(lines, "Bryantz");
    auto invxs2 = readSeriesOf(lines, "VX");
    auto invys2 = readSeriesOf(lines, "VY");
    auto invzs2 = readSeriesOf(lines, "VZ");
    auto inomexs2 = readSeriesOf(lines, "OmegaX");
    auto inomeys2 = readSeriesOf(lines, "OmegaY");
    auto inomezs2 = readSeriesOf(lines, "OmegaZ");
    auto inaxs2 = readSeriesOf(lines, "AX");
    auto inays2 = readSeriesOf(lines, "AY");
    auto inazs2 = readSeriesOf(lines, "AZ");
    auto inalpxs2 = readSeriesOf(lines, "AlphaX");
    auto inalpys2 = readSeriesOf(lines, "AlphaY");
    auto inalpzs2 = readSeriesOf(lines, "AlphaZ");

    for (size_t i = 0; i < inxs2->size(); ++i)
    {
        auto data = PosVelAccData::With();
        auto lambda = [&](FRowDsptr rowx, FRowDsptr rowy, FRowDsptr rowz) -> FColDsptr
        {
            auto col = FullColumn<double>::With(3);
            col->at(0) = rowx->at(i);
            col->at(1) = rowy->at(i);
            col->at(2) = rowz->at(i);
            return col;
        };
        data->rFfF = lambda(inxs2, inys2, inzs2);
        data->bryAngFf = EulerAngles<double>::With(lambda(inbryxs2, inbryys2, inbryzs2));
        data->vFfF = lambda(invxs2, invys2, invzs2);
        data->omeFfF = lambda(inomexs2, inomeys2, inomezs2);
        data->aFfF = lambda(inaxs2, inays2, inazs2);
        data->alpFfF = lambda(inalpxs2, inalpys2, inalpzs2);
        dataSeriesIn->push_back(data);
    }

    // readXs(lines);
    // readYs(lines);
    // readZs(lines);
    // readBryantxs(lines);
    // readBryantys(lines);
    // readBryantzs(lines);
    // readVXs(lines);
    // readVYs(lines);
    // readVZs(lines);
    // readOmegaXs(lines);
    // readOmegaYs(lines);
    // readOmegaZs(lines);
    // readAXs(lines);
    // readAYs(lines);
    // readAZs(lines);
    // readAlphaXs(lines);
    // readAlphaYs(lines);
    // readAlphaZs(lines);
}

void ASMTAssembly::readPartSeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "PartSeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    auto target = uniqueAt(*parts, seriesName, "part");
    if (!target) throw std::invalid_argument(unknownSeriesTarget(lines.front(), seriesName));
    target->readPartSeries(lines);
}

void ASMTAssembly::readJointSeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "JointSeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    auto target = uniqueAt(*joints, seriesName, "joint");
    if (!target) throw std::invalid_argument(unknownSeriesTarget(lines.front(), seriesName));
    target->readJointSeries(lines);
}

void ASMTAssembly::readMotionSeriesMany(std::vector<std::string> &lines)
{
    while (!lines.empty())
    {
        if (lines[0].find("tionSeries") == std::string::npos) throw std::invalid_argument("Expected ASMT tionSeries");
        readMotionSeries(lines);
    }
}

void ASMTAssembly::readMotionSeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "tionSeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    auto target = uniqueAt(*motions, seriesName, "motion");
    if (!target) throw std::invalid_argument(unknownSeriesTarget(lines.front(), seriesName));
    target->readMotionSeries(lines);
}

void ASMTAssembly::readForceTorqueSeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "ForceTorqueSeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    auto target = uniqueAt(*forcesTorques, seriesName, "force or torque");
    if (!target) throw std::invalid_argument(unknownSeriesTarget(lines.front(), seriesName));
    target->readForceTorqueSeries(lines);
}

void ASMTAssembly::readAllowRotationSeries(std::vector<std::string> &lines)
{
    if (lines.empty())
        return;
    std::string str = lines[0];
    std::string substr = "AllowRotationSeries";
    auto pos = str.find(substr);
    if (pos == std::string::npos) throw std::invalid_argument("Expected ASMT " + substr);
    str.erase(0, pos + substr.length());
    auto seriesName = readString(str);
    auto target = uniqueAt(*motions, seriesName, "motion");
    if (!target) throw std::invalid_argument(unknownSeriesTarget(lines.front(), seriesName));
    target->readAllowRotationSeries(lines);
}

void ASMTAssembly::runDraggingLog(const std::string &fileName)
{
    std::ifstream stream(fileName);
    if (stream.fail())
    {
        throw std::invalid_argument("File not found.");
    }
    std::string line;
    std::vector<std::string> lines;
    while (std::getline(stream, line))
    {
        lines.push_back(line);
    }
    readStringNoSpacesOffTopEqualOrThrow(lines, "runPreDrag");
    runPreDrag();
    if (simulationFailed()) return;
    while (lines[0].find("runDragStep") != std::string::npos)
    {
        readStringNoSpacesOffTopEqualOrThrow(lines, "runDragStep");
        auto dragParts = std::make_shared<std::vector<std::shared_ptr<ASMTPart>>>();
        while (lines[0].find("Name") != std::string::npos)
        {
            readStringNoSpacesOffTopEqualOrThrow(lines, "Name");
            auto dragPartName = readStringNoSpacesOffTop(lines);
            std::string longerName = "/" + name + "/" + dragPartName;
            auto dragPart = partAt(longerName);
            dragParts->push_back(dragPart);
            detail::asmt::Fields fields(lines);
            auto position = fields.column("Position3D");
            auto rotation = fields.rotation();
            fields.consume();
            dragPart->setPosition3D(position);
            dragPart->setRotationMatrix(rotation);
        }
        runDragStep(dragParts);
    }
    readStringNoSpacesOffTopEqualOrThrow(lines, "runPostDrag");
    runPostDrag();
}

void ASMTAssembly::outputFor(AnalysisType type)
{
    throw SimulationStoppingError("To be implemented.");
}

void ASMTAssembly::preMbDrun(std::shared_ptr<System> mbdSys)
{
    deleteMbD();
    createMbD();
}

void ASMTAssembly::nondimensionalizeInputs(const System& model)
{
    if (mbdSystem.get() != &model || forcesTorques->size() != model.forcesTorques->size())
        throw SimulationStoppingError("Load preparation requires the current ASMT graph.");
    for (size_t i = 0; i < forcesTorques->size(); ++i) {
        const auto& source = forcesTorques->at(i);
        if (!source || source->mbdObject != model.forcesTorques->at(i))
            throw SimulationStoppingError("ASMT load does not match its solver binding.");
        source->nondimensionalizeInputs(model.mbdUnits);
    }
}

void ASMTAssembly::discardFailedPreparation(const System& model)
{
    if (mbdSystem.get() != &model) return;
    releaseSolverBindings();
}

void ASMTAssembly::releaseSolverBindings()
{
    if (!mbdSystem) return;
    mbdSystem->externalSystem->asmtAssembly = nullptr;
    mbdSystem->externalSystem->inputAssembly.reset();
    const auto releaseMarkers = [](const ASMTSpatialContainer& container) {
        const auto markers = container.markerList();
        for (const auto& marker : *markers) marker->deleteMbD();
    };
    releaseMarkers(*this);
    for (const auto& part : *parts) {
        releaseMarkers(*part);
        if (part->principalMassMarker) part->principalMassMarker->deleteMbD();
    }
    deleteMbD();
    mbdSystem.reset();
}

void ASMTAssembly::reconstructScheduledInput(std::shared_ptr<System> previous)
{
    // The caller owns eligibility. Do not resolve the start selector again,
    // invalidate the input snapshot, or replay output callbacks.
    if (!previous || previous != mbdSystem || previous != mbdObject ||
        !previous->externalSystem || !previous->systemSolver || !previous->mbdUnits ||
        previous->externalSystem->asmtAssembly != this ||
        previous->externalSystem->inputAssembly.lock().get() != this ||
        !hasInputState() || assemblyInitial || times->size() != 1 || dataSeries->size() != 1)
        throw SimulationStoppingError("Reconstruction requires the current unsolved ASMT input.");
    previous->requireUsablePreparation();
    const auto mode = previous->selectedDimensions() ? ScalingMode::Automatic : ScalingMode::Identity;
    const Units expected = *previous->mbdUnits;
    expected.validate();
    const double start = previous->systemSolver->tstart;
    auto travel = previous->systemSolver->travelVerification;

    releaseSolverBindings();
    previous.reset();
    updateFromInputState();
    try {
        mbdSystem = System::With();
        mbdSystem->externalSystem->asmtAssembly = this;
        mbdSystem->systemSolver->travelVerification = travel;
        mbdSystem->initializeScheduledInput(mbdSystem, mode);
        const auto& actual = *mbdSystem->mbdUnits;
        if (actual.time != expected.time || actual.length != expected.length ||
            actual.mass != expected.mass || actual.angle != expected.angle ||
            mbdSystem->systemSolver->tstart != start)
            throw SimulationStoppingError("Reconstructed ASMT input changed characteristic units or start time.");
        verifyReconstructedInput();
    }
    catch (...) {
        // A failed automatic preparation may already have detached this graph.
        releaseSolverBindings();
        updateFromInputState();
        throw;
    }
}

void ASMTAssembly::verifyReconstructedInput()
{
    if (synchronizeClock() != times->front())
        throw SimulationStoppingError("Reconstructed ASMT clock differs from INPUT.");
    const auto sameVector = [](const auto& a, const auto& b) {
        return a && b && a->size() == 3 && b->size() == 3 &&
            std::equal(a->begin(), a->end(), b->begin(),
                [](double x, double y) { return std::isfinite(x) && x == y; });
    };
    for (const auto& part : *parts) {
        // dataFromMbD synchronizes the live SI frame without appending any series.
        const auto current = std::dynamic_pointer_cast<PosVelAccData>(part->dataFromMbD());
        const auto saved = part->dataSeries->size() == 1
            ? std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->front()) : nullptr;
        if (!current || !saved || !sameVector(current->rFfF, saved->rFfF) ||
            !sameVector(current->vFfF, saved->vFfF) || !sameVector(current->omeFfF, saved->omeFfF) ||
            !sameVector(current->aFfF, saved->aFfF) || !sameVector(current->alpFfF, saved->alpFfF) ||
            !current->aAFf || !saved->aAFf || current->aAFf->size() != 3 || saved->aAFf->size() != 3)
            throw SimulationStoppingError("Reconstructed ASMT part differs from INPUT: " + part->name);
        for (size_t i = 0; i < 3; ++i)
            if (!sameVector(current->aAFf->at(i), saved->aAFf->at(i)))
                throw SimulationStoppingError("Reconstructed ASMT orientation differs from INPUT: " + part->name);
    }
    const auto verifyLoads = [&](const auto& items) {
        for (const auto& item : *items) {
            const auto current = std::dynamic_pointer_cast<ForceTorqueData>(item->dataFromMbD());
            const auto saved = item->dataSeries->size() == 1
                ? std::dynamic_pointer_cast<ForceTorqueData>(item->dataSeries->front()) : nullptr;
            if (!current || !saved || !sameVector(current->aFIO, saved->aFIO) ||
                !sameVector(current->aTIO, saved->aTIO))
                throw SimulationStoppingError("Reconstructed ASMT load differs from INPUT: " + item->name);
        }
    };
    verifyLoads(joints);
    verifyLoads(constraintSets);
    verifyLoads(motions);
    verifyLoads(forcesTorques);
}

void ASMTAssembly::postMbDrun()
{
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<std::vector<std::shared_ptr<ASMTItemIJ>>> ASMTAssembly::connectorList() const
{
    auto list = std::make_shared<std::vector<std::shared_ptr<ASMTItemIJ>>>();
    list->insert(list->end(), joints->begin(), joints->end());
    list->insert(list->end(), constraintSets->begin(), constraintSets->end());
    list->insert(list->end(), motions->begin(), motions->end());
    list->insert(list->end(), kinematicIJs->begin(), kinematicIJs->end());
    list->insert(list->end(), forcesTorques->begin(), forcesTorques->end());
    return list;
}

void ASMTAssembly::deleteMbD()
{
    ASMTSpatialContainer::deleteMbD();
    constantGravity->deleteMbD();
    for (auto part : *parts)
    {
        part->deleteMbD();
    }
    for (auto joint : *joints)
    {
        joint->deleteMbD();
    }
    for (auto constraintSet : *constraintSets)
        constraintSet->deleteMbD();
    for (auto motion : *motions)
    {
        motion->deleteMbD();
    }
    for (auto limit : *limits)
    {
        limit->deleteMbD();
    }
    for (auto forceTorque : *forcesTorques)
    {
        forceTorque->deleteMbD();
    }
}

namespace {
    // Legacy circular.asmt has fixed-frame row dot-product errors up to 8.30e-6.
    constexpr double fixedFrameTolerance = 1.0e-5;
    // A part can restart from integrated output. The pistonAllowZRotation
    // trajectory reaches 8.04e-5, including 1.08e-5 at its last sample.
    constexpr double partPoseTolerance = 1.0e-4;

    void checkRotation(const ASMTSpatialItem& item, const std::string& path,
                       double tolerance = fixedFrameTolerance)
    {
        const auto& matrix = item.rotationMatrix;
        const auto reject = [&](const char* reason) {
            throw SimulationStoppingError("Invalid RotationMatrix for " + path + ": " + reason);
        };
        if (!matrix || matrix->size() != 3) reject("expected three rows.");
        for (const auto& row : *matrix)
            if (!row || row->size() != 3) reject("expected three columns.");

        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j <= i; ++j) {
                double dot = 0.0;
                for (size_t k = 0; k < 3; ++k)
                    dot += matrix->atij(i, k) * matrix->atij(j, k);
                if (!std::isfinite(dot) || std::abs(dot - (i == j ? 1.0 : 0.0)) > tolerance)
                    reject("expected finite orthonormal axes.");
            }
        }
        // Orthogonality bounds the determinant magnitude but permits reflections.
        const auto& x = *matrix->at(0);
        const auto& y = *matrix->at(1);
        const auto& z = *matrix->at(2);
        const double determinant = x[0] * (y[1]*z[2] - y[2]*z[1])
                                 + x[1] * (y[2]*z[0] - y[0]*z[2])
                                 + x[2] * (y[0]*z[1] - y[1]*z[0]);
        if (determinant <= 0.0) reject("expected a right-handed frame.");
    }

    void checkContainerRotations(ASMTSpatialContainer& container, double poseTolerance)
    {
        const auto path = container.fullName("");
        checkRotation(container, path, poseTolerance);
        const auto checkReferences = [&](const auto& references, const char* kind) {
            size_t index = 0;
            for (const auto& reference : *references) {
                checkRotation(*reference, path + "/" + kind + " " + std::to_string(++index));
                for (const auto& marker : *reference->markers) {
                    if (!marker) throw SimulationStoppingError("Missing marker in " + path);
                    checkRotation(*marker, path + "/" + marker->name);
                }
            }
        };
        checkReferences(container.refPoints, "RefPoint");
        checkReferences(container.refCurves, "RefCurve");
        checkReferences(container.refSurfaces, "RefSurface");
    }
}

void ASMTAssembly::createMbD()
{
    checkContainerRotations(*this, fixedFrameTolerance);
    for (const auto& part : *parts) {
        checkContainerRotations(*part, partPoseTolerance);
        const auto& principal = part->principalMassMarker;
        if (!principal) throw SimulationStoppingError("Missing principal mass marker in " + part->fullName(""));
        checkRotation(*principal, part->fullName("") + "/" + principal->name);
    }

    mbdSystem->externalSystem->inputAssembly = std::static_pointer_cast<ASMTAssembly>(weak_from_this().lock());
    mbdObject = mbdSystem;
    constantGravity->createMbD();
    for (auto refPoint : *refPoints)
    {
        refPoint->createMbD();
    }
    for (auto refCurve : *refCurves)
    {
        refCurve->createMbD();
    }
    for (auto refSurface : *refSurfaces)
    {
        refSurface->createMbD();
    }
    std::sort(parts->begin(), parts->end(), [](std::shared_ptr<ASMTPart> a, std::shared_ptr<ASMTPart> b)
              { return a->name < b->name; });
    auto jointsMotions = std::make_shared<std::vector<std::shared_ptr<ASMTConstraintSet>>>();
    jointsMotions->insert(jointsMotions->end(), joints->begin(), joints->end());
    jointsMotions->insert(jointsMotions->end(), constraintSets->begin(), constraintSets->end());
    jointsMotions->insert(jointsMotions->end(), motions->begin(), motions->end());
    jointsMotions->insert(jointsMotions->end(), limits->begin(), limits->end());
    std::sort(jointsMotions->begin(), jointsMotions->end(), [](std::shared_ptr<ASMTConstraintSet> a, std::shared_ptr<ASMTConstraintSet> b)
              { return a->name < b->name; });
    std::sort(forcesTorques->begin(), forcesTorques->end(), [](std::shared_ptr<ASMTForceTorque> a, std::shared_ptr<ASMTForceTorque> b)
              { return a->name < b->name; });
    for (auto part : *parts)
    {
        part->createMbD();
    }
    for (auto joint : *jointsMotions)
    {
        joint->createMbD();
    }
    for (auto forceTorque : *forcesTorques)
    {
        forceTorque->createMbD();
    }

    // Create MbD in SI units
    auto mbdSysSolver = mbdSys()->systemSolver;
    mbdSysSolver->errorTolPosKine = simulationParameters->errorTolPosKine;
    mbdSysSolver->errorTolAccKine = simulationParameters->errorTolAccKine;
    mbdSysSolver->iterMaxPosKine = simulationParameters->iterMaxPosKine;
    mbdSysSolver->iterMaxAccKine = simulationParameters->iterMaxAccKine;
    mbdSysSolver->tstart = simulationParameters->tstart;
    mbdSysSolver->tend = simulationParameters->tend;
    mbdSysSolver->hmin = simulationParameters->hmin;
    mbdSysSolver->hmax = simulationParameters->hmax;
    mbdSysSolver->hout = simulationParameters->hout;
    mbdSysSolver->corAbsTol = simulationParameters->corAbsTol;
    mbdSysSolver->corRelTol = simulationParameters->corRelTol;
    mbdSysSolver->intAbsTol = simulationParameters->intAbsTol;
    mbdSysSolver->intRelTol = simulationParameters->intRelTol;
    mbdSysSolver->iterMaxDyn = simulationParameters->iterMaxDyn;
    mbdSysSolver->orderMax = simulationParameters->orderMax;
    mbdSysSolver->highAccuracy = simulationParameters->highAccuracy;
    mbdSysSolver->diagnoseRemovedDerivatives = simulationParameters->diagnoseRemovedDerivatives;
    mbdSysSolver->translationLimit = simulationParameters->translationLimit;
    mbdSysSolver->rotationLimit = simulationParameters->rotationLimit;
    if (mbdSysSolver->travelVerification)
        mbdSysSolver->travelVerification->configure(*mbdSysSolver);
    // animationParameters = nullptr;
}

void ASMTAssembly::outputFile(std::string filename)
{
    writeASMT(filename, [&](std::ofstream& os) {
        os << "OndselSolver" << '\n';
        storeOnLevel(os, 0);
    });
}

void ASMTAssembly::storeOnLevel(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Assembly");
    storeOnLevelNotes(os, level + 1);
    storeSimulationDefinition(os, level);
    animationParameters->storeOnLevel(os, level + 1);
    storeOnTimeSeries(os);
}

void ASMTAssembly::storeSimulationDefinition(std::ofstream& os, size_t level)
{
    storeOnLevelName(os, level + 1);
    ASMTSpatialContainer::storeOnLevel(os, level);

    storeOnLevelParts(os, level + 1);
    storeOnLevelKinematicIJs(os, level + 1);
    storeOnLevelConstraintSets(os, level + 1);
    storeOnLevelForceTorques(os, level + 1);
    constantGravity->storeOnLevel(os, level + 1);
    simulationParameters->storeOnLevel(os, level + 1);
}

void ASMTAssembly::solve()
{
    auto simulationParameters = ASMTSimulationParameters::With();
    simulationParameters->settstart(0.0);
    simulationParameters->settend(0.0); // tstart == tend Initial Conditions only.
    simulationParameters->sethmin(1.0e-9);
    simulationParameters->sethmax(1.0);
    simulationParameters->sethout(0.04);
    simulationParameters->seterrorTol(1.0e-6);
    setSimulationParameters(simulationParameters);

    runKINEMATIC();
}

void ASMTAssembly::clearSimulationResults()
{
    const auto connectors = connectorList();
    ASMTSpatialContainer::clearSimulationResults();
    // Do not re-export stale history after a clear or a failed rerun. Keep
    // itimes and dataSeriesIn available for the solver's reference checks.
    importedResultLines.clear();
    resultDefinition.clear();
    times->clear();
    for (const auto& part : *parts)
        part->clearSimulationResults();
    for (const auto& connector : *connectors)
        connector->clearSimulationResults();
    for (const auto& limit : *limits)
        limit->clearSimulationResults();
}

void ASMTAssembly::runScheduledWithPositionRetry(ScheduledAnalysis analysis, ScalingMode mode, StartState start)
{
    runSimulation(analysis, mode, start, true);
}

void ASMTAssembly::runWithPositionRetry(ScheduledAnalysis analysis, ScalingMode mode)
{
    using Outcome = PositionAssemblyAttempt::Outcome;
    const auto reason = [](Outcome outcome) {
        switch (outcome) {
        case Outcome::IterationLimit: return "iteration limit";
        case Outcome::ExcessResidual: return "excess constraint residual";
        case Outcome::Incomplete: return "incomplete constraint verification";
        case Outcome::Accepted: return "accepted";
        case Outcome::Stopped: return "position solve stopped";
        case Outcome::NotStarted: return "input preparation stopped";
        }
        return "unknown outcome";
    };
    attempts.emplace_back();
    try {
        mbdSystem->runScheduled(mbdSystem, analysis, mode, &attempts.front());
        if (attempts.front().retryable()) {
            // The first solver stack is gone. Reuse the resolved SI input and
            // its one published row, never the rejected coordinates.
            reconstructScheduledInput(mbdSystem);
            auto& retry = attempts.emplace_back();
            retry.safeguarded = true;
            mbdSystem->continueScheduled(analysis, &retry);
        }
        if (attempts.back().outcome != Outcome::Accepted)
            throw SimulationStoppingError(reason(attempts.back().outcome));
    }
    catch (const SimulationStoppingError& error) {
        // A later velocity, event or integration failure retains its original
        // diagnostics and any valid solution history. It cannot trigger replay.
        if (attempts.back().outcome == Outcome::Accepted ||
            attempts.front().outcome == Outcome::NotStarted) throw;
        if (mbdSystem) releaseSolverBindings();
        std::string message = "Initial position assembly failed (ordinary ";
        message += reason(attempts.front().outcome);
        if (attempts.size() == 2)
            message += std::string(", safeguarded ") + reason(attempts.back().outcome);
        message += ")";
        if (std::string(error.what()) != reason(attempts.back().outcome))
            message += std::string(". ") + error.what();
        message += positionFailureDetail(attempts.back());
        throw SimulationStoppingError(message);
    }
}

void ASMTAssembly::runSimulation(std::optional<ScheduledAnalysis> analysis, ScalingMode mode, StartState start,
                                 bool allowPositionRetry)
{
    attempts.clear();
    lastSimulationError.clear();
    lastSimulationState = SimulationState::Running;
    const auto rememberDisplay = [&] {
        if (!analysis || !resultInput || displayedState || times->empty()) return;
        displayedState = dataFromCurrentState();
        for (const auto& part : *parts) part->displayedState = part->dataFromCurrentState();
    };
    try
    {
        if (analysis) {
            // Resolve the request before replacing either snapshot or discarding results.
            switch (start) {
            case StartState::Current:
                break;
            case StartState::PreviousInput:
                updateFromInputState();
                break;
            case StartState::InitiallyAssembled:
                updateFromInitiallyAssembledState();
                break;
            default:
                throw SimulationStoppingError("Unknown ASMT simulation start state.");
            }
            // A failed new run must not expose the previous run's solved state.
            assemblyInitial.reset();
            initiallyAssembledState.reset();
            for (const auto& part : *parts)
                if (part) part->initiallyAssembledState.reset();
            storeInputState();
            clearSimulationResults();
            resultInput = inputState;
            for (const auto& part : *parts) part->resultInput = part->inputState;
        }
        std::shared_ptr<TravelVerification> travel;
        if (analysis == ScheduledAnalysis::Dynamic && !limits->empty())
            travel = std::make_shared<TravelVerification>();
        for (;;) {
            mbdSystem = System::With();
            mbdSystem->externalSystem->asmtAssembly = this;
            mbdSystem->systemSolver->travelVerification = travel;
            try {
                if (analysis && allowPositionRetry)
                    runWithPositionRetry(*analysis, mode);
                else if (analysis)
                    mbdSystem->runScheduled(mbdSystem, *analysis, mode);
                else
                    mbdSystem->runPreDrag(mbdSystem);
                if (travel) travel->finish();
                break;
            }
            catch (const TravelVerification::Retry&) {
                // A smaller local step cannot remove accumulated trajectory
                // error. Rebuild from the resolved input, never the last pose.
                travel->refine(simulationParameters->hmin);
                releaseSolverBindings();
                updateFromInputState();
                attempts.clear();
                clearSimulationResults();
                resultInput = inputState;
                for (const auto& part : *parts) part->resultInput = part->inputState;
            }
        }
        rememberDisplay();
        lastSimulationState = SimulationState::Completed;
    }
    catch (const SimulationStoppingError& error)
    {
        lastSimulationState = SimulationState::Failed;
        lastSimulationError = *error.what() ? error.what() : "Simulation stopped without a diagnostic.";
        // A partial trajectory can remain on display. Do not mask the
        // original diagnostic if the stopped state itself is invalid.
        try { rememberDisplay(); }
        catch (const SimulationStoppingError&) {}
    }
    catch (const std::exception& error)
    {
        lastSimulationState = SimulationState::Failed;
        lastSimulationError = error.what();
        throw;
    }
    catch (...)
    {
        lastSimulationState = SimulationState::Failed;
        lastSimulationError = "Unknown simulation error.";
        throw;
    }
}

void ASMTAssembly::runPreDrag()
{
    runSimulation(std::nullopt, ScalingMode::Identity, StartState::Current);
}

void ASMTAssembly::runDragStep(std::shared_ptr<std::vector<std::shared_ptr<ASMTPart>>> dragParts) const
{
    auto dragMbDParts = std::make_shared<std::vector<std::shared_ptr<Part>>>();
    for (auto dragPart : *dragParts)
    {
        auto dragMbDPart = std::static_pointer_cast<Part>(dragPart->mbdObject);
        dragMbDParts->push_back(dragMbDPart);
    }
    mbdSystem->runDragStep(dragMbDParts);
}

void ASMTAssembly::runPostDrag()
{
    runPreDrag();
}

void ASMTAssembly::runKINEMATIC()
{
    runScheduledWithPositionRetry(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
}

void ASMTAssembly::runDYNAMIC()
{
    runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
}

void ASMTAssembly::runQUASISTATIC()
{
    runScheduledWithPositionRetry(ScheduledAnalysis::QuasiStatic, ScalingMode::Automatic);
}

void ASMTAssembly::runScheduled(ScheduledAnalysis analysis, ScalingMode mode)
{
    runScheduled(analysis, mode, StartState::Current);
}

void ASMTAssembly::runScheduled(ScheduledAnalysis analysis, ScalingMode mode, StartState start)
{
    runSimulation(analysis, mode, start);
}

std::shared_ptr<ASMTSpatialContainer> ASMTAssembly::spatialContainerAt(std::shared_ptr<ASMTAssembly> self, std::string &longname) const
{
    if ((self->fullName("")) == longname)
        return self;
    return partNamed(longname);
}

std::shared_ptr<ASMTPart> ASMTAssembly::partAt(const std::string &longname) const
{
    return uniqueAt(*parts, longname, "part");
}

std::shared_ptr<ASMTMarker> ASMTAssembly::markerAt(std::string &longname) const
{
    return uniqueAt(*allMarkers(*this), longname, "marker");
}
std::shared_ptr<ASMTJoint> ASMTAssembly::jointAt(std::string &longname) const
{
    return uniqueAt(*joints, longname, "joint");
}

std::shared_ptr<ASMTMotion> ASMTAssembly::motionAt(std::string &longname) const
{
    if (auto item = uniqueAt(*motions, longname, "motion")) return item;
    throw std::invalid_argument("Unknown ASMT motion '" + longname + "'.");
}

std::shared_ptr<ASMTForceTorque> ASMTAssembly::forceTorqueAt(std::string &longname) const
{
    if (auto item = uniqueAt(*forcesTorques, longname, "force or torque")) return item;
    throw std::invalid_argument("Unknown ASMT force or torque '" + longname + "'.");
}

FColDsptr ASMTAssembly::rOcmO()
{
    return FullColumn<double>::With(3, 0.0);
}

FColDsptr ASMTAssembly::vOcmO()
{
    return FullColumn<double>::With(3, 0.0);
}

FColDsptr ASMTAssembly::omeOpO()
{
    return FullColumn<double>::With(3, 0.0);
}

std::shared_ptr<ASMTTime> ASMTAssembly::geoTime() const
{
    return asmtTime;
}

double ASMTAssembly::synchronizeClock()
{
    if (!mbdSystem || !mbdSystem->time || !mbdSystem->mbdUnits)
        throw SimulationStoppingError("ASMT output requires a solver clock and units.");
    mbdSystem->requireUsablePreparation();
    const auto mbdUnts = mbdUnits();
    const double solverTime = mbdSystem->mbdTimeValue();
    double seconds = solverTime * mbdUnts->time;
    if (!std::isfinite(mbdUnts->time) || mbdUnts->time <= 0.0 ||
        !std::isfinite(seconds) || (solverTime != 0.0 && seconds == 0.0))
        throw SimulationStoppingError("ASMT output time cannot be represented in seconds.");
    // Division followed by multiplication can move the endpoint one ulp
    // outside the requested interval. Only restore an exact solver match.
    if (simulationParameters && solverTime == simulationParameters->tend / mbdUnts->time)
        seconds = simulationParameters->tend;
    asmtTime->setValue(seconds);
    return seconds;
}

void ASMTAssembly::updateFromMbD()
{
    const double seconds = synchronizeClock();
    auto data = dataFromMbD();
    dataSeries->push_back(data);

    xs->push_back(0.0);
    ys->push_back(0.0);
    zs->push_back(0.0);
    bryxs->push_back(0.0);
    bryys->push_back(0.0);
    bryzs->push_back(0.0);
    vxs->push_back(0.0);
    vys->push_back(0.0);
    vzs->push_back(0.0);
    omexs->push_back(0.0);
    omeys->push_back(0.0);
    omezs->push_back(0.0);
    axs->push_back(0.0);
    ays->push_back(0.0);
    azs->push_back(0.0);
    alpxs->push_back(0.0);
    alpys->push_back(0.0);
    alpzs->push_back(0.0);
    times->push_back(seconds);
    for (auto part : *parts)
        part->updateFromMbD();
    for (auto joint : *joints)
        joint->updateFromMbD();
    for (auto constraintSet : *constraintSets)
        constraintSet->updateFromMbD();
    for (auto motion : *motions)
        motion->updateFromMbD();
    for (auto forceTorque : *forcesTorques)
        forceTorque->updateFromMbD();
    if (times->size() == 1) {
        // The definition and the writer share the scheduled run's exact input.
        // A simulation-only object may have no ASMT writer.
        try {
            resultDefinition = simulationDefinition();
        }
        catch (const SimulationStoppingError&) {
            resultDefinition.clear();
        }
    }
}

std::shared_ptr<StateData> ASMTAssembly::dataFromMbD()
{
    auto data = PosVelAccData::With();
    auto zeroCol = FullColumn<double>::With(3, 0.0);
    data->rFfF = zeroCol;
    data->aAFf = FullMatrix<double>::identitysptr(3);
    data->bryAngFf = EulerAngles<double>::With(3, 0.0);
    data->vFfF = zeroCol;
    data->omeFfF = zeroCol;
    data->aFfF = zeroCol;
    data->alpFfF = zeroCol;
    return data;
}

void ASMTAssembly::compareResults2(AnalysisType type)
{
    ASMTSpatialContainer::compareResults2(type);
    for (auto part : *parts)
        part->compareResults2(type);
    for (auto joint : *joints)
        joint->compareResults2(type);
    for (auto constraintSet : *constraintSets)
        constraintSet->compareResults2(type);
    for (auto motion : *motions)
        motion->compareResults2(type);
    for (auto forceTorque : *forcesTorques)
        forceTorque->compareResults2(type);
}

std::string ASMTAssembly::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem)
{
    auto report = ASMTSpatialContainer::reportComparisonWith(otherItem);
    if (!report.empty())
    {
        return report;
    }
    auto other = std::dynamic_pointer_cast<ASMTAssembly>(otherItem);
    if (!other)
    {
        return "Missing comparison assembly.\n";
    }
    report = ASMTItem::itemCollectionComparisonWith("part", parts, other->parts);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("kinematicIJ", kinematicIJs, other->kinematicIJs);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("constraintSet", constraintSets, other->constraintSets);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("joint", joints, other->joints);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("motion", motions, other->motions);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("limit", limits, other->limits);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTItem::itemCollectionComparisonWith("forceTorque", forcesTorques, other->forcesTorques);
    if (!report.empty())
    {
        return report;
    }
    report = optionalAssemblyItemComparisonWith("constantGravity", constantGravity, other->constantGravity);
    if (!report.empty())
    {
        return report;
    }
    report = optionalAssemblyItemComparisonWith("simulationParameters", simulationParameters, other->simulationParameters);
    if (!report.empty())
    {
        return report;
    }
    // report = optionalAssemblyItemComparisonWith("animationParameters", animationParameters, other->animationParameters);
    // if (!report.empty()) {
    //     return report;
    // }
    if (!asmtTime && other->asmtTime)
    {
        return "Missing time.\n";
    }
    if (asmtTime && !other->asmtTime)
    {
        return "Missing comparison time.\n";
    }
    if (asmtTime && other->asmtTime)
    {
        if (asmtTime->getName() != other->asmtTime->getName())
        {
            return asmtTime->getName() + " != " + other->asmtTime->getName() + "\n";
        }
        // if (!Numeric::equaltol(asmtTime->getValue(), other->asmtTime->getValue(), 1.0e-9)) {
        //     return asmtTime->getName() + " value differs.\n";
        // }
    }
    return std::string{};
}

void ASMTAssembly::outputResults(AnalysisType type)
{
    // Only scheduled initial output qualifies. Later steps and event restarts
    // must retain the first solved state, even if integration subsequently stops.
    if (lastSimulationState == SimulationState::Running && !assemblyInitial &&
        (type == INITIALCONDITION || type == STATIC))
        storeInitiallyAssembledState();
}

void ASMTAssembly::addTime(std::shared_ptr<ASMTTime> time)
{
    asmtTime = time;
}

void ASMTAssembly::addPart(std::shared_ptr<ASMTPart> part)
{
    parts->push_back(part);
    part->owner = this;
}

void ASMTAssembly::addJoint(std::shared_ptr<ASMTJoint> joint)
{
    joints->push_back(joint);
    joint->owner = this;
}

void ASMTAssembly::addMotion(std::shared_ptr<ASMTMotion> motion)
{
    motions->push_back(motion);
    motion->owner = this;
    motion->initMarkers();
}

void ASMTAssembly::addForceTorque(std::shared_ptr<ASMTForceTorque> forTor)
{
    forcesTorques->push_back(forTor);
    forTor->owner = this;
}

void ASMTAssembly::setConstantGravity(std::shared_ptr<ASMTConstantGravity> gravity)
{
    constantGravity = gravity;
    gravity->owner = this;
}

void ASMTAssembly::setSimulationParameters(std::shared_ptr<ASMTSimulationParameters> parameters)
{
    simulationParameters = parameters;
    parameters->owner = this;
}

void ASMTAssembly::setAnimationParameters(std::shared_ptr<ASMTAnimationParameters> parameters)
{
    animationParameters = parameters;
    parameters->owner = this;
}

std::shared_ptr<ASMTPart> ASMTAssembly::partNamed(std::string partName) const
{
    if (auto part = partAt(partName)) return part;
    throw std::invalid_argument("Unknown ASMT part '" + partName + "'.");
}

std::shared_ptr<ASMTPart> ASMTAssembly::partPartialNamed(std::string partialName) const
{
    std::shared_ptr<ASMTPart> found;
    for (const auto& part : *parts) {
        const auto path = part->fullName("");
        if (path.find(partialName) == std::string::npos) continue;
        if (found)
            throw std::invalid_argument("Ambiguous ASMT partial part reference '" + partialName +
                "' matches '" + found->fullName("") + "' and '" + path + "'. Use a unique path.");
        found = part;
    }
    if (!found) throw std::invalid_argument("No ASMT part matches '" + partialName + "'.");
    return found;
}

void ASMTAssembly::storeOnLevelNotes(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Notes");
    storeOnLevelString(os, level + 1, notes);
}

void ASMTAssembly::storeOnLevelParts(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Parts");
    for (auto part : itemsByName(*parts))
    {
        part->storeOnLevel(os, level + 1);
    }
}

void ASMTAssembly::storeOnLevelKinematicIJs(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "KinematicIJs");
    for (auto KinematicScalarIeJe : itemsByName(*kinematicIJs))
    {
        KinematicScalarIeJe->storeOnLevel(os, level);
    }
}

void ASMTAssembly::storeOnLevelConstraintSets(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "ConstraintSets");
    storeOnLevelJoints(os, level + 1);
    storeOnLevelMotions(os, level + 1);
    if (!limits->empty()) {
        storeOnLevelString(os, level + 1, "Limits");
        for (const auto& limit : itemsByName(*limits))
            limit->storeOnLevel(os, level + 2);
    }
    storeOnLevelGeneralConstraintSets(os, level + 1);
}

void ASMTAssembly::storeOnLevelForceTorques(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "ForceTorques");
    for (auto forceTorque : itemsByName(*forcesTorques))
    {
        forceTorque->storeOnLevel(os, level + 1);
    }
}

void ASMTAssembly::storeOnLevelJoints(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Joints");
    for (auto joint : itemsByName(*joints))
    {
        joint->storeOnLevel(os, level + 1);
    }
}

void ASMTAssembly::storeOnLevelMotions(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Motions");
    for (auto motion : itemsByName(*motions))
    {
        motion->storeOnLevel(os, level + 1);
    }
}

void ASMTAssembly::storeOnLevelGeneralConstraintSets(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "GeneralConstraintSets");
    for (auto constraintSet : itemsByName(*constraintSets))
        constraintSet->storeOnLevel(os, level + 1);
}

void ASMTAssembly::storeOnTimeSeries(std::ofstream &os)
{
    if (times->empty()) {
        if (lastSimulationState == SimulationState::NotStarted && !itimes->empty() &&
            !importedResultLines.empty() && resultDefinition == simulationDefinition()) {
            for (const auto& line : importedResultLines)
                os << line << '\n';
        }
        return;
    }
    // A stopped run can have complete rows for only part of the schedule.
    // Keep those samples available for diagnostics in memory.
    if (!simulationSucceeded() || resultDefinition.empty() || resultDefinition != simulationDefinition()) return;
    os << "TimeSeries" << std::endl;
    os << "Number\tInput";
    for (size_t i = 1; i < times->size(); ++i) os << '\t' << i;
    os << "\nTime\tInput";
    for (size_t i = 1; i < times->size(); ++i) os << '\t' << times->at(i);
    os << '\n';
    os << "AssemblySeries\t" << fullName("") << std::endl;
    ASMTSpatialContainer::storeOnTimeSeries(os);
    for (auto part : itemsByName(*parts))
        part->storeOnTimeSeries(os);
    for (auto joint : itemsByName(*joints))
        joint->storeOnTimeSeries(os);
    for (auto constraintSet : itemsByName(*constraintSets))
        constraintSet->storeOnTimeSeries(os);
    for (auto motion : itemsByName(*motions))
        motion->storeOnTimeSeries(os);
    for (auto forTor : itemsByName(*forcesTorques))
        forTor->storeOnTimeSeries(os);
}

void ASMTAssembly::setinFileName(const std::string &str)
{
    std::stringstream ss;
    ss << "FileName = " << str;
    auto str2 = ss.str();
    logString(str2);
    inFileName = str;
}

void ASMTAssembly::setoutFileName(const std::string &str)
{
    std::stringstream ss;
    ss << "FileName = " << str;
    auto str2 = ss.str();
    logString(str2);
    outFileName = str;
}

struct ASMTAssembly::AssemblyState {
    struct Connection {
        std::string joint;
        std::weak_ptr<ASMTMarker> i, j;
    };
    // Named motions and limits resolve their marker pointers during createMbD().
    static Connection connection(const std::shared_ptr<ASMTItemIJ>& item)
    {
        if (auto motion = std::dynamic_pointer_cast<ASMTMotion>(item); motion && !motion->motionJoint.empty())
            return {motion->motionJoint, {}, {}};
        if (auto limit = std::dynamic_pointer_cast<ASMTLimit>(item); limit && !limit->motionJoint.empty())
            return {limit->motionJoint, {}, {}};
        return {{}, item->markerI, item->markerJ};
    }

    StateKind kind;
    Snapshot frame;
    double seconds;
    std::weak_ptr<ASMTTime> clock;
    std::map<std::weak_ptr<ASMTPart>, Snapshot, std::owner_less<>> bodies;
    std::map<std::weak_ptr<ASMTItemIJ>, Connection, std::owner_less<>> connections;
    std::map<std::weak_ptr<ASMTIntermittentCurveCurveContact>, bool, std::owner_less<>> contacts;
};

void ASMTAssembly::storeInputState()
{
    storeState(StateKind::Input);
}

void ASMTAssembly::storeInitiallyAssembledState()
{
    storeState(StateKind::InitiallyAssembled);
}

void ASMTAssembly::storeState(StateKind kind)
{
    if (!asmtTime || !std::isfinite(asmtTime->getValue()))
        throw SimulationStoppingError("ASMT state requires a finite physical time.");
    auto state = std::make_shared<AssemblyState>();
    state->kind = kind;
    state->clock = asmtTime;
    state->seconds = asmtTime->getValue();
    state->frame = captureState(kind);
    for (const auto& part : *parts) {
        if (!part || !state->bodies.emplace(part,part->captureState(kind)).second)
            throw SimulationStoppingError("Missing or duplicate part in ASMT state.");
    }
    auto connectors = connectorList();
    connectors->insert(connectors->end(), limits->begin(), limits->end());
    for (const auto& item : *connectors) {
        if (!item || !state->connections.emplace(item,AssemblyState::connection(item)).second)
            throw SimulationStoppingError("Missing or duplicate connector in ASMT state.");
        if (auto contact = std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(item)) {
            bool engaged = contact->initiallyInContact();
            if (kind == StateKind::InitiallyAssembled) {
                const auto solved = std::dynamic_pointer_cast<IntermittentCVCVContact>(contact->mbdObject);
                if (!solved || solved->isInCollision())
                    throw SimulationStoppingError("Missing settled initial contact state.");
                engaged = solved->isInContact();
            }
            state->contacts.emplace(contact,engaged);
        }
    }

    // Publish only after all copies and checks have succeeded.
    const bool input = kind == StateKind::Input;
    (input ? inputState : initiallyAssembledState) = state->frame;
    for (const auto& [part, snapshot] : state->bodies) {
        auto body = part.lock();
        (input ? body->inputState : body->initiallyAssembledState) = snapshot;
    }
    (input ? assemblyInput : assemblyInitial) = std::move(state);
}

bool ASMTAssembly::hasInputState() const
{
    return compatibleAssemblyState(assemblyInput);
}

bool ASMTAssembly::hasInitiallyAssembledState() const
{
    return compatibleAssemblyState(assemblyInitial);
}

bool ASMTAssembly::compatibleAssemblyState(const AssemblySnapshot& state) const
{
    if (!state || !asmtTime || state->clock.lock() != asmtTime ||
        !compatibleState(state->frame) || state->bodies.size() != parts->size())
        return false;
    std::set<const ASMTItem*> seen;
    for (const auto& part : *parts) {
        const auto found = state->bodies.find(part);
        if (!part || !seen.insert(part.get()).second || found == state->bodies.end()) return false;
        const auto& snapshot = state->kind == StateKind::Input ? part->inputState : part->initiallyAssembledState;
        if (snapshot != found->second || !part->compatibleState(snapshot)) return false;
    }
    auto connectors = connectorList();
    connectors->insert(connectors->end(), limits->begin(), limits->end());
    if (connectors->size() != state->connections.size()) return false;
    for (const auto& item : *connectors) {
        const auto found = state->connections.find(item);
        if (!item || !seen.insert(item.get()).second || found == state->connections.end()) return false;
        const auto current = AssemblyState::connection(item);
        const auto& saved = found->second;
        if (current.joint != saved.joint || current.i.owner_before(saved.i) || saved.i.owner_before(current.i) ||
            current.j.owner_before(saved.j) || saved.j.owner_before(current.j)) return false;
    }
    return true;
}

void ASMTAssembly::updateFromInputState()
{
    restoreState(StateKind::Input);
}

void ASMTAssembly::updateFromInitiallyAssembledState()
{
    restoreState(StateKind::InitiallyAssembled);
}

void ASMTAssembly::restoreState(StateKind kind)
{
    const auto& state = kind == StateKind::Input ? assemblyInput : assemblyInitial;
    if (!compatibleAssemblyState(state))
        throw SimulationStoppingError(kind == StateKind::InitiallyAssembled
            ? "Missing or incompatible initially assembled ASMT state."
            : "Missing or incompatible previous ASMT input state.");
    const auto frame = prepareRestore(state->frame);
    std::vector<std::pair<Snapshot, std::shared_ptr<PosVelAccData>>> restored;
    restored.reserve(parts->size());
    for (const auto& part : *parts) {
        const auto& snapshot = state->bodies.at(part);
        restored.emplace_back(snapshot, part->prepareRestore(snapshot));
    }

    asmtTime->setValue(state->seconds);
    applyRestore(state->frame, *frame);
    for (size_t i = 0; i < parts->size(); ++i)
        parts->at(i)->applyRestore(restored[i].first, *restored[i].second);
    for (const auto& [contact, engaged] : state->contacts)
        contact.lock()->initiallyInContact(engaged);
}

void MbD::ASMTAssembly::combineInputInitialConditionsWithCalculationResults()
{
    // Compatibility entry point for callers supplying a separately calculated file.
    const auto initial = originalConditions(inFileName);
    const auto calculated = readASMTText("tempAssembly.asmt");
    const auto series = timeSeriesOffset(calculated);
    if (series == std::string::npos)
        throw std::invalid_argument("Missing TimeSeries in tempAssembly.asmt");
    writeASMT("tempAssembly2.asmt", [&](std::ofstream& os) {
        os << initial << std::string_view(calculated).substr(series);
    });
}
