#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTCurveMarker.h"
#include "IntermittentCVCVContact.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<ASMTIntermittentCurveCurveContact> ASMTIntermittentCurveCurveContact::With()
{
    auto contact = std::make_shared<ASMTIntermittentCurveCurveContact>();
    contact->initialize();
    return contact;
}

void ASMTIntermittentCurveCurveContact::coefficientOfRestitution(std::optional<double> value)
{
    if (value && (!std::isfinite(*value) || *value < 0 || *value > 1))
        throw SimulationStoppingError("Coefficient of restitution must be finite and between zero and one.");
    restitution_ = value;
}

void ASMTIntermittentCurveCurveContact::parseASMT(std::vector<std::string>& lines)
{
    ASMTItemIJ::parseASMT(lines);
    if (!std::dynamic_pointer_cast<ASMTCurveMarker>(markerI) ||
        !std::dynamic_pointer_cast<ASMTCurveMarker>(markerJ) || markerI == markerJ)
        throw SimulationStoppingError("Intermittent curve contact requires two distinct curve markers.");
    readStringNoSpacesOffTopEqualOrThrow(lines, "InitiallyInContact");
    const auto initial = readStringTrimmedOffTop(lines);
    if (initial != "true" && initial != "false")
        throw SimulationStoppingError("InitiallyInContact must be true or false.");
    readStringNoSpacesOffTopEqualOrThrow(lines, "coeffRestitution");
    const auto text = readStringTrimmedOffTop(lines);
    try {
        if (text == "Unset") coefficientOfRestitution(std::nullopt);
        else coefficientOfRestitution(readDouble(text));
    } catch (const std::invalid_argument&) {
        throw SimulationStoppingError("coeffRestitution requires a finite number or Unset.");
    }
    initiallyInContact_ = initial == "true";
}

std::shared_ptr<ConstraintSet> ASMTIntermittentCurveCurveContact::mbdClassNew()
{
    if (!std::dynamic_pointer_cast<ASMTCurveMarker>(markerI) ||
        !std::dynamic_pointer_cast<ASMTCurveMarker>(markerJ))
        throw SimulationStoppingError("Intermittent curve contact requires curve markers.");
    auto i = std::dynamic_pointer_cast<EndFrame>(markerI->mbdObject);
    auto j = std::dynamic_pointer_cast<EndFrame>(markerJ->mbdObject);
    auto contact = initiallyInContact_ ? IntermittentCVCVContact::With(i, j)
                                      : IntermittentCVCVContact::WithSeparated(i, j);
    if (restitution_) contact->coefficientOfRestitution(*restitution_);
    return contact;
}

void ASMTIntermittentCurveCurveContact::storeOnLevel(std::ofstream& os, size_t level)
{
    storeOnLevelString(os, level, "IntermittentCurveCurveContact");
    ASMTContact::storeOnLevel(os, level);
    storeOnLevelString(os, level + 1, "InitiallyInContact");
    storeOnLevelString(os, level + 2, initiallyInContact_ ? "true" : "false");
    storeOnLevelString(os, level + 1, "coeffRestitution");
    if (restitution_) storeOnLevelDouble(os, level + 2, *restitution_);
    else storeOnLevelString(os, level + 2, "Unset");
}

std::string ASMTIntermittentCurveCurveContact::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem)
{
    const auto report = ASMTItemIJ::reportComparisonWith(otherItem);
    if (!report.empty()) return report;
    auto other = std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(otherItem);
    return !other || initiallyInContact_ != other->initiallyInContact_ || restitution_ != other->restitution_
        ? fullName("") + " intermittent contact settings differ.\n" : "";
}
