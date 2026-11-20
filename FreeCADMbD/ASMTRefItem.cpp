/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ASMTRefItem.h"
#include <algorithm>

using namespace MbD;

std::shared_ptr<ASMTRefItem> ASMTRefItem::With()
{
    auto inst = std::make_shared<ASMTRefItem>();
    inst->initialize();
    return inst;
}

void ASMTRefItem::addMarker(std::shared_ptr<ASMTMarker> marker)
{
    markers->push_back(marker);
    marker->owner = this;
}

void ASMTRefItem::readMarkers(std::vector<std::string>& lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "Markers");
    markers->clear();
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string& s) {
        return s.find("RefPoint") != std::string::npos;
        });
    std::vector<std::string> markersLines(lines.begin(), it);
    while (!markersLines.empty()) {
        readMarker(markersLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTRefItem::readMarker(std::vector<std::string>& lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "Marker");
    auto marker = ASMTMarker::With();
    marker->owner = this;
    marker->parseASMT(lines);
    markers->push_back(marker);
}

void ASMTRefItem::storeOnLevel(std::ofstream& os, size_t level)
{
    storeOnLevelString(os, level, "RefPoints");
    ASMTSpatialItem::storeOnLevel(os, level+1);
    for (auto marker : itemsByName(*markers)) {
        marker->storeOnLevel(os, level);
    }
}

void ASMTRefItem::updateFromInputState()
{
    for (auto marker : *markers) {
        marker->updateFromInputState();
    }
}

std::string ASMTRefItem::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem)
{
    auto report = ASMTSpatialItem::reportComparisonWith(otherItem);
    if (!report.empty()) {
        return report;
    }
    auto other = std::dynamic_pointer_cast<ASMTRefItem>(otherItem);
    if (!other) {
        return fullName("") + " comparison item is not an ASMTRefItem.\n";
    }
    return ASMTItem::itemCollectionComparisonWith("marker", markers, other->markers);
}
