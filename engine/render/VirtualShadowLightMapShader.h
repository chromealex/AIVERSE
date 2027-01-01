// Opt-in legacy XZ light-map receiver. This is intentionally NOT full
// world-position material visibility: the receiver is the existing light's
// authored ground plane, shared by every consumer of the legacy light map.
#pragma once
#include "VirtualShadowLocalSampling.h"

namespace nemi::render {
struct alignas(16) LocalVsmLightMapUniforms {
    float spotVP[16]{};
    float spotInfo[4]{};
    LocalShadowSampleUniforms local{};
};
static_assert(sizeof(LocalVsmLightMapUniforms)==496);
} // namespace nemi::render
