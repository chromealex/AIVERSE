#pragma once
// A coat of water, dust, rust or snow on a surface: engine/fledge/macro_optics.fdg.
#include "MacroMicrofacet.h"

namespace nemi::render::macro {
struct CoatingField {CoatingKind kind=CoatingKind::None;float coverage=0.f,weight=0.f;};
CoatingField evaluateCoatingField(const AppearanceGpuParams& p,float2 metres,float footprint) noexcept;
struct CoatingSurface {float3 baseLinear{};float roughness=1.f,metallic=0.f;};
CoatingSurface applyCoating(CoatingSurface s,CoatingField layer) noexcept;
} // namespace nemi::render::macro
