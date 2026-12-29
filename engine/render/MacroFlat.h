#pragma once
// MACRO profiles as engine/fledge/macro_profile.fdg takes them. Only for .cpp files that call Fledge.
#include "Macro.h"
#include "MacroScreen.h"
#include "engine/fledge/Call.h"

namespace nemi::render::macro {
MacroMaterial flatGrain(const GrainProfile& g);
MacroMaterial flatMaterial(const MaterialProfile& p);
GrainProfile grainOf(const MacroMaterial& m);
::GrainPatch flatPatch(const Patch& p, DetailLevel most = DetailLevel::Macro3, bool ready = true);
Grain grainOf(const ::Grain& g);
// A number of cells that Fledge refuses when it does not fit into its numbers.
int32_t whole(uint32_t v);
::ScreenRaster flatGrid(const ScreenGrid& g);
} // namespace nemi::render::macro
