#include "ASMTCVCVContact.h"
#include "ASMTCurveMarker.h"
#include "CVCVContact.h"

using namespace MbD;

std::shared_ptr<ASMTCVCVContact> ASMTCVCVContact::With() {
    auto contact = std::make_shared<ASMTCVCVContact>();
    contact->initialize();
    return contact;
}

void ASMTCVCVContact::parseASMT(std::vector<std::string>& lines) {
    ASMTItemIJ::parseASMT(lines);
    if (!std::dynamic_pointer_cast<ASMTCurveMarker>(markerI) ||
        !std::dynamic_pointer_cast<ASMTCurveMarker>(markerJ) || markerI == markerJ)
        throw SimulationStoppingError("Curve-curve contact requires two distinct curve markers.");
}

std::shared_ptr<ConstraintSet> ASMTCVCVContact::mbdClassNew() {
    auto i = std::dynamic_pointer_cast<EndFrame>(markerI->mbdObject);
    auto j = std::dynamic_pointer_cast<EndFrame>(markerJ->mbdObject);
    return CVCVContact::With(i,j);
}

void ASMTCVCVContact::storeOnLevel(std::ofstream& os, size_t level) {
    storeOnLevelString(os,level,"CVCVContact");
    ASMTContact::storeOnLevel(os,level);
}
