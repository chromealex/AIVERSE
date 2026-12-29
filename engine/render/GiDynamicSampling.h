// CPU reference matching the four-probe tetrahedral interpolation in GiDynamicShaders.h.
// Used by tests and optional software validation, never for authoritative ECS state.
// The code is Fledge: engine/fledge/gi_bounce.fdg.
#pragma once
#include "GiDynamicProbeReference.h"

namespace nemi::render {

float3 sampleDynamicGi(const GiDynamicProbeReference& gi, float3 origin,
                       float spacing, int nx, int ny, int nz,
                       float3 world, float3 normal);

} // namespace nemi::render
