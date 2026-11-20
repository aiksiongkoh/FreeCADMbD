/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ASMTContact.h"
#include "ForceTorqueData.h"
#include "ContactIJ.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<ASMTContact> ASMTContact::With()
{
    auto contact = std::make_shared<ASMTContact>();
    contact->initialize();
    return contact;
}

void ASMTContact::createMbD()
{
    ASMTConstraintSet::createMbD();
    auto contact = std::dynamic_pointer_cast<ContactIJ>(mbdObject);
    if (!contact) throw SimulationStoppingError("ASMT contact requires a ContactIJ solver object.");
    mbdSys()->addContact(contact);
}

void ASMTContact::storeOnLevel(std::ofstream& os, size_t level)
{
    storeOnLevelString(os, level + 1, "Name");
    storeOnLevelString(os, level + 2, name);
    ASMTItemIJ::storeOnLevel(os, level);
}

void ASMTContact::updateFromMbD()
{
    // A curve marker follows the contact point. Like Smalltalk GEOCVCVJoint,
    // report the couple there, without a moment arm to the reference-curve origin.
    auto data = std::static_pointer_cast<ForceTorqueData>(dataFromMbD());
    dataSeries->push_back(data);
    cFIO->push_back(data->aFIO);
    cTIO->push_back(data->aTIO);
}

void ASMTContact::storeOnTimeSeries(std::ofstream& os)
{
    os << "ContactSeries\t" << fullName("") << std::endl;
    ASMTItemIJ::storeOnTimeSeries(os);
}

void ASMTContact::readJointSeries(std::vector<std::string>& lines)
{
    const auto header = popOffTop(lines);
    const auto pos = header.find("ContactSeries");
    if (pos == std::string::npos || readString(header.substr(pos + 13)) != fullName(""))
        throw SimulationStoppingError("Contact series does not match its ASMT contact.");
    const auto fx = readSeriesOf(lines, "FXonI"), fy = readSeriesOf(lines, "FYonI"), fz = readSeriesOf(lines, "FZonI");
    const auto tx = readSeriesOf(lines, "TXonI"), ty = readSeriesOf(lines, "TYonI"), tz = readSeriesOf(lines, "TZonI");
    for (const auto& row : {fy, fz, tx, ty, tz})
        if (row->size() != fx->size()) throw SimulationStoppingError("Contact series rows have different lengths.");
    for (size_t i = 0; i < fx->size(); ++i) {
        auto data = ForceTorqueData::With();
        data->aFIO = std::make_shared<FullColumn<double>>(std::vector<double>{fx->at(i), fy->at(i), fz->at(i)});
        data->aTIO = std::make_shared<FullColumn<double>>(std::vector<double>{tx->at(i), ty->at(i), tz->at(i)});
        dataSeriesIn->push_back(data);
    }
}
