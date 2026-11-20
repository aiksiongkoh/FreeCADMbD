#pragma once

#include "ContactIJ.h"

namespace MbD {
    // Maintained curve-curve contact, following Smalltalk MbDCVCVJoint.
    // Constrains displacement along I's tangent and normal, and makes the
    // contact normals parallel. Translation along I's transverse axis is free.
    // Does not impose a world plane, select a normal branch, or handle lift-off.
    class CVCVContact : public ContactIJ {
    public:
        static std::shared_ptr<CVCVContact> With();
        static std::shared_ptr<CVCVContact> With(const std::string& name);
        static std::shared_ptr<CVCVContact> With(EndFrmsptr frameI, EndFrmsptr frameJ);
        void connectsItoJ(EndFrmsptr frameI, EndFrmsptr frameJ) override;
        void initializeGlobally() override;
        void prePosIC() override;
        void useEquationNumbers() override;
        void postPosIC() override;
        void postStatic() override;
        void postDynStep() override;
        // Compression is positive, as in MbDCVCVJoint>>contactForce.
        double contactForce() const;
    private:
        void checkParameterUniqueness() const;
    };
}
