/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ASMTSpatialItem.h"

namespace MbD
{
    class ASMTRefPoint;
    class ASMTRefCurve;
    class ASMTRefSurface;
    class ASMTPart;
    class ASMTJoint;
    class ASMTMotion;
    class ASMTMarker;
    class ASMTPrincipalMassMarker;
    class PosVelAccData;

    class ASMTSpatialContainer : public ASMTSpatialItem
    {
        //
    public:
        ASMTSpatialContainer() {}
        void initialize() override;
        // Discard calculated history, retaining the current pose and reference data.
        virtual void clearSimulationResults();

        void readRefPoints(std::vector<std::string> &lines);
        void readRefPoint(std::vector<std::string> &lines);
        void readRefCurves(std::vector<std::string> &lines);
        void readRefCurve(std::vector<std::string> &lines);
        void readRefSurfaces(std::vector<std::string> &lines);
        void readRefSurface(std::vector<std::string> &lines);
        void readXs(std::vector<std::string> &lines);
        void readYs(std::vector<std::string> &lines);
        void readZs(std::vector<std::string> &lines);
        void readBryantxs(std::vector<std::string> &lines);
        void readBryantys(std::vector<std::string> &lines);
        void readBryantzs(std::vector<std::string> &lines);
        void readVXs(std::vector<std::string> &lines);
        void readVYs(std::vector<std::string> &lines);
        void readVZs(std::vector<std::string> &lines);
        void readOmegaXs(std::vector<std::string> &lines);
        void readOmegaYs(std::vector<std::string> &lines);
        void readOmegaZs(std::vector<std::string> &lines);
        void readAXs(std::vector<std::string> &lines);
        void readAYs(std::vector<std::string> &lines);
        void readAZs(std::vector<std::string> &lines);
        void readAlphaXs(std::vector<std::string> &lines);
        void readAlphaYs(std::vector<std::string> &lines);
        void readAlphaZs(std::vector<std::string> &lines);
        void createMbD() override;
        ASMTSpatialContainer *partOrAssembly() override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;
        void compareResults2(AnalysisType type) override;
        void outputResults(AnalysisType type) override;
        void addRefPoint(std::shared_ptr<ASMTRefPoint> refPoint);
        void addMarker(std::shared_ptr<ASMTMarker> marker);
        std::string generateUniqueMarkerName() const;
        std::shared_ptr<std::vector<std::shared_ptr<ASMTMarker>>> markerList() const;
        void setVelocity3D(FColDsptr velocity3D);
        void setOmega3D(FColDsptr omega3D);
        void readVelocity3D(std::vector<std::string> &lines);
        void readOmega3D(std::vector<std::string> &lines);
        void setVelocity3D(double a, double b, double c);
        void setOmega3D(double a, double b, double c);
        void storeOnLevel(std::ofstream &os, size_t level) override;
        void storeOnLevelVelocity(std::ofstream &os, size_t level);
        void storeOnLevelOmega(std::ofstream &os, size_t level);
        void storeOnLevelRefPoints(std::ofstream &os, size_t level);
        void storeOnLevelRefCurves(std::ofstream &os, size_t level);
        void storeOnLevelRefSurfaces(std::ofstream &os, size_t level);
        void storeOnTimeSeries(std::ofstream &os) override;
        FColDsptr getVelocity3D(size_t i) const;
        FColDsptr getOmega3D(size_t i) const;
        FColDsptr vFfF(size_t i) override;
        FColDsptr omeFfF(size_t i) override;
        std::shared_ptr<PosVelAccData> dataFromCurrentState() const;
        virtual void storeInputState();
        virtual bool hasInputState() const;
        virtual void updateFromInputState();
        virtual bool hasInitiallyAssembledState() const;
        virtual void updateFromInitiallyAssembledState();
        void updateFromMbD() override;
        std::shared_ptr<StateData> dataFromMbD() override;
        FColDsptr rOPO();
        FMatDsptr aAOP();
        FColDsptr vOPO();
        FColDsptr omeOPO();
        FColDsptr aOPO();
        FColDsptr alpOPO();
        virtual FColDsptr rOcmO() = 0;
        virtual FColDsptr vOcmO() = 0;
        virtual FColDsptr omeOpO() = 0;
        template <typename T>
        static std::string itemCollectionComparisonWith(
            const std::string &label,
            const std::shared_ptr<std::vector<std::shared_ptr<T>>> &items,
            const std::shared_ptr<std::vector<std::shared_ptr<T>>> &otherItems);

        FColDsptr velocity3D = std::make_shared<FullColumn<double>>(3);
        FColDsptr omega3D = std::make_shared<FullColumn<double>>(3);
        FColDsptr acceleration3D = std::make_shared<FullColumn<double>>(3);
        FColDsptr alpha3D = std::make_shared<FullColumn<double>>(3);
        std::shared_ptr<std::vector<std::shared_ptr<ASMTRefPoint>>> refPoints;
        std::shared_ptr<std::vector<std::shared_ptr<ASMTRefCurve>>> refCurves;
        std::shared_ptr<std::vector<std::shared_ptr<ASMTRefSurface>>> refSurfaces;
        FRowDsptr vxs, vys, vzs, omexs, omeys, omezs;
        FRowDsptr axs, ays, azs, alpxs, alpys, alpzs;
        FRowDsptr invxs, invys, invzs, inomexs, inomeys, inomezs;
        FRowDsptr inaxs, inays, inazs, inalpxs, inalpys, inalpzs;

    protected:
        void storeSpatialInputs(std::ofstream& os, size_t level);

    private:
        // Assembly stages every participant before committing a capture or restore.
        friend class ASMTAssembly;
        enum class StateKind { Input, InitiallyAssembled };
        struct SpatialState;
        using Snapshot = std::shared_ptr<const SpatialState>;
        Snapshot inputState, initiallyAssembledState;
        // A later storeInputState() must not change the definition of existing results.
        Snapshot resultInput;
        std::shared_ptr<const PosVelAccData> displayedState;
        Snapshot captureState(StateKind kind) const;
        bool compatibleState(const Snapshot& state) const;
        std::shared_ptr<PosVelAccData> prepareRestore(const Snapshot& state) const;
        void applyRestore(const Snapshot& state, const PosVelAccData& data) noexcept;
    };

    template <typename T>
    inline std::string ASMTSpatialContainer::itemCollectionComparisonWith(
        const std::string &label,
        const std::shared_ptr<std::vector<std::shared_ptr<T>>> &items,
        const std::shared_ptr<std::vector<std::shared_ptr<T>>> &otherItems)
    {
        if (!items && !otherItems)
        {
            return std::string{};
        }
        if (!items)
        {
            return "Missing " + label + ".\n";
        }
        if (!otherItems)
        {
            return "Missing comparison " + label + ".\n";
        }
        assert(std::all_of(items->cbegin(), items->cend(), [](auto refItem) { return refItem->markers->size() == 1; }));
        assert(std::all_of(otherItems->cbegin(), otherItems->cend(), [](auto refItem) { return refItem->markers->size() == 1; }));
        for (const auto &item : *items)
        {
            auto markerName = item->markers->front()->fullName("");
            auto found = std::find_if(
                otherItems->begin(),
                otherItems->end(),
                [&markerName](const auto &otherItem)
                {
                    return otherItem->markers->front()->fullName("") == markerName;
                });
            if (found == otherItems->end())
            {
                return "Missing " + label + ": " + markerName + "\n";
            }
            auto report = item->reportComparisonWith(*found);
            if (!report.empty())
            {
                return report;
            }
        }
        for (const auto &otherItem : *otherItems)
        {
            auto otherMarkerName = otherItem->markers->front()->fullName("");
            auto found = std::find_if(
                items->begin(),
                items->end(),
                [&otherMarkerName](const auto &item)
                {
                    return item->markers->front()->fullName("") == otherMarkerName;
                });
            if (found == items->end())
            {
                return "Extra " + label + ": " + otherMarkerName + "\n";
            }
        }
        return std::string{};
    }

}
