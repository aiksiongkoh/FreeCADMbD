/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "KinematicVectorIeJe.h"
#include "DispIeJeO.h"

namespace MbD {
    // System schedules this object after its registered world displacement and
    // all endpoint frames, before joints/contacts/forces consume its results.
    // calcVector() projects the current world cache; it is not an independent
    // update entry point. Getters read the last scheduled result.
    class DispIeJeKe : public KinematicVectorIeJe
    {
    public:
        DispIeJeKe() {}
        DispIeJeKe(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeJeKe(frmi, frmj, frmi) {}
        DispIeJeKe(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk) : KinematicVectorIeJe(frmi, frmj), eFrmK(frmk ? frmk : frmi) {}
        static std::shared_ptr<DispIeJeKe> With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk);

        void initialize() override;
        void initializeGlobally() override;
        void useUniqueDispIeJeO() override;
        void simUpdateAll() override;
        void calcVector() override;
        EndFrmsptr geteFrmK() override { return eFrmK; }
        // Ordinary blocks differentiate independent I/J/K roles; parameterized
        // blocks already include every contribution sharing a physical coordinate.
        virtual bool usesPhysicalCoordinates() const { return false; }
        FColDsptr getVector() override;
        FMatDsptr getpVectorpXI() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getpVectorpEJ() override;
        FMatFColDsptr getppVectorpXIpXI() override;
        FMatFColDsptr getppVectorpXIpEI() override;
        FMatFColDsptr getppVectorpEIpEI() override;
        FMatFColDsptr getppVectorpXIpXJ() override;
        FMatFColDsptr getppVectorpXIpEJ() override;
        FMatFColDsptr getppVectorpEIpXJ() override;
        FMatFColDsptr getppVectorpEIpEJ() override;
        FMatFColDsptr getppVectorpXJpXJ() override;
        FMatFColDsptr getppVectorpXJpEJ() override;
        FMatFColDsptr getppVectorpEJpEJ() override;
        FMatDsptr getpVectorpEK() override;
        FMatFColDsptr getppVectorpXIpEK() override;
        FMatFColDsptr getppVectorpEIpEK() override;
        FMatFColDsptr getppVectorpXJpEK() override;
        FMatFColDsptr getppVectorpEJpEK() override;
        FMatFColDsptr getppVectorpEKpEK() override;
        FMatDsptr getppCompipEIpEI(size_t axis) override;
        FMatDsptr getppCompipEJpEJ(size_t axis) override;
        FColDsptr getpVectorpt() override;
        FColDsptr getppVectorptpt() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getppVectorpEJpt() override;
        FMatDsptr getppVectorpEKpt() override;
        bool hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const override;

        EndFrmsptr eFrmK;
        // dispIeJeO is updated at global level
        std::shared_ptr<DispIeJeO> dispIeJeO; 
        FMatDsptr aAOKe;
        FColDsptr rIeJeO;
        FColDsptr rIeJeKe;
    };
}

