#include "ASMTSymbolicFunctionIJ.h"
#include "MbDSymbolicFunction.h"
#include "Constant.h"
#include <cmath>
#include <unordered_map>
#include "SimulationStoppingError.h"
#include "EndFrameqt.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "EndFrame.h"

using namespace MbD;

std::shared_ptr<ASMTSymbolicFunctionIJ> ASMTSymbolicFunctionIJ::With()
{
    auto inst = std::make_shared<ASMTSymbolicFunctionIJ>();
    inst->initialize();
    return inst;
}

ASMTSymbolicFunctionIJ::ASMTSymbolicFunctionIJ(std::shared_ptr<ASMTItemIJ> itemIJ) : geoIJ(itemIJ)
{
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<KinematicScalarIeJe> ASMTSymbolicFunctionIJ::mbdClassNew()
{
    //Should not create abstract class.
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<KinematicScalarIeJe> MbD::ASMTSymbolicFunctionIJ::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    throw SimulationStoppingError("To be implemented.");
}

void ASMTSymbolicFunctionIJ::createMbD()
{
    if (!owner || !geoIJ || !geoIJ->markerI || !geoIJ->markerJ)
        throw SimulationStoppingError("ASMT quantity binding requires an owner and both markers.");
    auto eFrmI = std::dynamic_pointer_cast<EndFrame>(geoIJ->markerI->mbdObject);
    auto eFrmJ = std::dynamic_pointer_cast<EndFrame>(geoIJ->markerJ->mbdObject);
    if (!eFrmI || !eFrmJ) throw SimulationStoppingError("ASMT quantity binding requires bound endpoint frames.");
    // Let the kinematic factory select the supported moving/ground frame pair.
    auto kineIJ = mbdKineIeJeWith(eFrmI, eFrmJ);
    if (!kineIJ) throw SimulationStoppingError("ASMT quantity factory did not provide a kinematic quantity.");
    bindQuantity(kineIJ);
}

void ASMTSymbolicFunctionIJ::bindQuantity(const std::shared_ptr<KinematicScalarIeJe>& quantity)
{
    if (scaleFinalized)
        throw SimulationStoppingError("Cannot rebind a finalized ASMT quantity.");
    auto native = MbDSymbolicFunction::With(quantity);
    xexpression(native, native);
}

double ASMTSymbolicFunctionIJ::characteristicScale(const std::shared_ptr<Units>&) const
{
    throw SimulationStoppingError("This ASMT quantity has no defined characteristic scale.");
}

void ASMTSymbolicFunctionIJ::nondimensionalize(const std::shared_ptr<Units>& units)
{
    expression = scaledExpression(units);
    scaleFinalized = true;
}

void ASMTSymbolicFunctionIJ::nondimensionalizeAll(
    const std::vector<std::weak_ptr<ASMTSymbolicFunctionIJ>>& inputs, const std::shared_ptr<Units>& units)
{
    // Simplification can discard inputs. Stage each surviving object once before publishing any scale.
    std::unordered_map<std::shared_ptr<ASMTSymbolicFunctionIJ>, Symsptr> prepared;
    for (const auto& input : inputs) {
        if (auto quantity = input.lock(); quantity && !prepared.contains(quantity))
            prepared.emplace(quantity, quantity->scaledExpression(units));
    }
    for (auto& [quantity, scaled] : prepared) {
        quantity->expression = std::move(scaled);
        quantity->scaleFinalized = true;
    }
}

Symsptr ASMTSymbolicFunctionIJ::scaledExpression(const std::shared_ptr<Units>& units) const
{
    if (scaleFinalized)
        throw SimulationStoppingError("ASMT quantity scale is already finalized.");
    if (!xx || expression != xx)
        throw SimulationStoppingError("ASMT quantity requires its original MbD binding.");
    if (!units || !std::isfinite(units->length) || units->length <= 0.0 ||
        !std::isfinite(units->time) || units->time <= 0.0 || units->angle != 1.0 ||
        units->velocity != units->length / units->time || units->omega != units->angle / units->time)
        throw SimulationStoppingError("ASMT quantity requires consistent length, time and angular units.");

    const double scale = characteristicScale(units);
    if (!std::isfinite(scale) || scale <= 0.0)
        throw SimulationStoppingError("ASMT quantity requires a finite positive scale.");
    // Keep xx as the solver variable for dependency discovery and differentiation.
    return scale == 1.0 ? xx : Symbolic::times(Constant::With(scale), xx);
}

void MbD::ASMTSymbolicFunctionIJ::useUniqueDispIeJeO()
{
    xx->useUniqueDispIeJeO();
}

void MbD::ASMTSymbolicFunctionIJ::useUniqueDispIeJeKe()
{
    xx->useUniqueDispIeJeKe();
}
