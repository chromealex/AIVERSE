// U1: frame uniforms every lit shader of Renderer3D reads (Shaders.h), and their virtual shadow extension.
#pragma once
#include "ReflectionProbes.h"
#include "SunShadowSamplingShaders.h"
#include <cstddef>

namespace aiverse::render::renderer3d_detail {

struct FrameUniforms {
    float viewProj[16];
    float lightViewProj[16];
    float invViewProj[16];
    float sunDir[4], sunColor[4], skyColor[4], groundColor[4], fog[4], camPos[4], shadow[4], quality[4];
    float trace0[4], trace1[4], trace2[4], trace3[4];   // Shaders.h: traced terrain shadows + SSR
    float sunFarViewProj[16], sunFar[4];   // Shaders.h: far sun cascade (setSunShadowCascade)
    // Read only by model shaders built with AIVERSE_REFLECTION_PROBES (ReflectionProbeShaders.h).
    float reflectionProbe[reflection_probe::kUniformVec4 * 4];
};
struct SunVsmExtendedFrameUniforms {
    FrameUniforms base;
    SunVsmSamplingUniforms vsm;
};
static_assert(reflection_probe::kUniformVec4==25);
static_assert(offsetof(SunVsmExtendedFrameUniforms,vsm)==sizeof(FrameUniforms));
static_assert(sizeof(SunVsmExtendedFrameUniforms)<=4096);

} // namespace aiverse::render::renderer3d_detail
