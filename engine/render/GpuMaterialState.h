// GPU material equivalence for batching. Material object identity is irrelevant:
// only shader programs, pipeline state, uniforms and resolved texture resources matter.
// The code is engine/fledge/material_match.fdg.
#pragma once
#include "Model.h"
#include "MacroReliefGpu.h"
#include "MaterialSubsurface.h"

namespace nemi::render {
// PBR material uniform light.w carries two independent features:
// floor() = thin diffuse transmission quantised to 1/255 (0 = legacy PBR),
// fract() = backlit SSS max transmitted world depth in [0, 0.999] (0 = artistic backlight).
float gpuPackThinSss(float thinTransmission, float sssThickness);

bool equivalentGpuMaterial(const Model& ma, const Material& a, const Model& mb, const Material& b);
// Fast, collision-safe grouping key. Hash collisions are resolved with
// equivalentGpuMaterial(), never treated as automatic material equivalence.
uint64_t gpuMaterialStateHash(const Model& model, const Material& m);

// Experimental Metal GPU-ICB *built-in opaque* material compatibility.
// U2 factors and textures 1..6 are per-command only with the opt-in
// descriptor ABI. Pipeline-sensitive features remain equal. Graph,
// masked/transparent, and alpha coverage variants remain excluded.
// The normal-texture presence affects the NORMAL_MAP shader permutation.
bool equivalentGpuIcbPbrPipelineMaterial(const Material& a, const Material& b);
uint64_t gpuIcbPbrPipelineHash(const Material& m);

// Experimental fragment-only Shader Graph compatibility for Metal GPU ICB.
// Nodes may differ in texture *path* only if their compiled shader source,
// graph wiring, output map and sampler count are identical. Actual source
// textures and U2 are distinct per-command resource-table signatures.
bool gpuIcbFragmentGraphEligible(const Material& m);
bool equivalentGpuIcbGraphPipelineMaterial(const Material& a, const Material& b);
uint64_t gpuIcbGraphPipelineHash(const Material& material);

// Indirect per-instance material palette: base colour, metallic and roughness
// travel with each indexed command instead of being inherited from U2. Every other
// shader factor, texture handle, sampler/alpha mode and graph remains part of
// the batching key.
Material withoutGpuPaletteFactors(const Material& source);
bool equivalentGpuPaletteState(const Model& aModel, const Material& a, const Model& bModel, const Material& b);
uint64_t gpuPaletteStateHash(const Model& model, const Material& material);
} // namespace nemi::render
