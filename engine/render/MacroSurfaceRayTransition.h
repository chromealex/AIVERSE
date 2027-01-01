#pragma once
// How the relief of rays goes over into the picture of heights, on one chart: no memory of earlier frames, no random mask, no other mesh.
// engine/fledge/relief_graph.fdg.

namespace nemi::render::macro {
// The zero endpoint is outside the graph's physical morphology fade (1..3 resolved feature pixels). CPU admission begins
// conservatively earlier, at 0.5 pixels using the projected upper bound.
inline constexpr float surfaceRayBlendStartPixels=1.f,surfaceRayBlendEndPixels=3.f;
inline constexpr float surfaceRayBlendStartCosine=.6f,surfaceRayBlendEndCosine=.8f;
inline constexpr float surfaceRayAdmissionPixels=.5f;
// The reference for the shader's continuous transition weight. Relief that stays at any distance fades only by the angle.
float surfaceRayBlendWeight(float footprint,float feature,bool positiveBaseline,float cosine)noexcept;
// Interpolation along ONE original camera ray, not a new intersection of an interpolated field. A certified miss has distance zero.
float surfaceRayBlendDistance(float baked,float direct,float weight)noexcept;
} // namespace nemi::render::macro
