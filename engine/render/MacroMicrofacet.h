#pragma once
// Rougher and smoother places of a surface, and highlights along its scratches: engine/fledge/macro_optics.fdg. Takes the packed numbers of the shader.
#include "MacroAppearanceShared.h"
#include "Math3D.h"

namespace nemi::render::macro {
constexpr float microfacetMinRoughness=.045f;
struct MicrofacetField {float roughnessDelta=0.f,anisotropy=0.f;};
inline bool microfacetAlongV(AppearancePattern p) noexcept {return p==AppearancePattern::FibresV||p==AppearancePattern::BrushedV;}
// `metres` on the surface, `footprint` the size of a pixel there.
MicrofacetField evaluateMicrofacetField(const AppearanceGpuParams& p,float2 metres,float footprint) noexcept;
float refineMicrofacetRoughness(float rough,float delta) noexcept;
struct MicrofacetAlpha {float along=0.f,across=0.f;};
MicrofacetAlpha microfacetAlpha(float rough,float strength) noexcept;
// The highlight of the sun. H, L and V: x along the pattern, z up. With no strength it is legacyD*legacyVis.
float microfacetDirectLobe(float legacyD,float legacyVis,float rough,float strength,float3 H,float3 L,float3 V) noexcept;
} // namespace nemi::render::macro
