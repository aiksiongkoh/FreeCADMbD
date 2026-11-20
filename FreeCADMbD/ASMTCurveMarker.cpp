#include "ASMTCurveMarker.h"
#include "ASMTRefCurve.h"
#include "EndFrames.h"
#include "Units.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<ASMTCurveMarker> ASMTCurveMarker::With() {
    auto marker = std::make_shared<ASMTCurveMarker>();
    marker->initialize();
    return marker;
}
void ASMTCurveMarker::parseASMT(std::vector<std::string>& lines) {
    readName(lines);
    readStringNoSpacesOffTopEqualOrThrow(lines,"s");
    parameter = readDouble(popOffTop(lines));
    if (!std::isfinite(parameter)) throw SimulationStoppingError("Curve marker parameter must be finite.");
}
void ASMTCurveMarker::createMbD() {
    auto curve = dynamic_cast<ASMTRefCurve*>(owner);
    if (!curve) throw SimulationStoppingError("Curve marker must belong to a reference curve.");
    ASMTMarker::createMbD();
    auto ordinary = std::static_pointer_cast<EndFrame>(mbdObject);
    auto marker = std::static_pointer_cast<MarkerFrame>(ordinary->getMarkerFrame()->shared_from_this());
    const auto scale = asmtUnits()->length;
    mbdObject = EndFrames::With(marker,curve->contactGeometry(scale),{parameter*(curve->hasLengthParameter() ? scale : 1)});
}
void ASMTCurveMarker::storeOnLevel(std::ofstream& os, size_t level) {
    storeOnLevelString(os,level,"CurveMarker");
    storeOnLevelString(os,level+1,"Name"); storeOnLevelString(os,level+2,name);
    storeOnLevelString(os,level+1,"s"); storeOnLevelDouble(os,level+2,parameter);
}
std::string ASMTCurveMarker::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem) {
    const auto report = ASMTSpatialItem::reportComparisonWith(otherItem);
    if (!report.empty()) return report;
    auto other = std::dynamic_pointer_cast<ASMTCurveMarker>(otherItem);
    return !other || parameter != other->parameter ? fullName("")+" curve parameter differs.\n" : "";
}
