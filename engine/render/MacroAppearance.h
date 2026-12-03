#pragma once
// Material-space procedural albedo refinement. No textures, meshes, ECS state
// or pixel-seeded noise. A CPU oracle for the future fused GPU material path.
#include "Macro.h"

namespace aiverse::render::macro {

struct AppearanceSample {
    float3 baseLinear{.5f,.5f,.5f}; // renderer-evaluated unlit linear albedo
    uint64_t domainKey=0; // stable surface chart or grain-local domain, not a draw ID
    double uMetres=0,vMetres=0; // canonical unwrapped metric coordinates
    double footprintMetres=0;  // conservative maximum projected footprint
    float mask=1;              // authored material mask, 0..1
    DetailLevel detail=DetailLevel::Macro3;
};
struct AppearanceResult {
    float3 baseLinear{};  // refined albedo, never shaded colour
    uint32_t evaluatedBands=0;
    bool precisionLimited=false;
};

// Adds signed, continuous, approximately zero-mean detail in linear albedo.
// Fade subpixel frequencies before shading; do not normalize by visible bands
// (otherwise coarse colour changes on zoom). No claim of recovering true
// unobserved structure. Authored profile sets physically meaningful minimum.
// Invalid inputs leave out unchanged. Disabled detail returns the exact base.
bool evaluateAppearance(const MaterialProfile& profile,const AppearanceSample& sample,
                        AppearanceResult& out);

struct AnalyticHit;

// Chart appearance is blended toward grain-specific pigment and a local
// multiband field only on a valid Macro3 hit. Both fields share the master
// strength and use the same material albedo reference. evaluatedBands is the
// total count across the chart and (if evaluated) grain-local fields.
bool evaluateGrainAppearance(const MaterialProfile& profile,const AppearanceSample& sample,
                             const AnalyticHit& hit,AppearanceResult& out);

} // namespace aiverse::render::macro
