// Shared compositing contract for independent GI layers (CPU reference; shaders must mirror it).
// A scene MUST designate exactly one static indirect owner, never sum lightmap +
// baked probes + scalable grid. Dynamic light sources must be excluded from that
// owner's bake to prevent double counting. No gameplay/ECS state lives here.
// The code is Fledge: engine/fledge/gi_bounce.fdg.
#pragma once
#include "Math3D.h"
#include <cstdint>

namespace nemi::render {

enum class GiBaseSource : uint8_t {
    Hemisphere = 0, BakedLightmap = 1, BakedProbes = 2, ScalableProbes = 3
};
struct GiIndirectLayers {
    GiBaseSource baseSource = GiBaseSource::Hemisphere;
    float3 hemisphere{}, bakedLightmap{}, bakedProbes{}, scalableProbes{};
    float3 dynamicBounce{};   // ONLY indirect, exclude any sources already baked into selected base
    float3 screenBounce{};    // optional additional INCIDENT light, never post-tonemapped color
    float indirectOcclusion = 1.0f;
};
struct GiIndirectResult {
    GiBaseSource owner = GiBaseSource::Hemisphere;
    float3 incident{};       // apply surface diffuse albedo and BRDF later
    float3 unoccluded{};     // useful for debugger and independent specular occlusion
};
GiIndirectResult composeIndirectGi(const GiIndirectLayers& layers);

} // namespace nemi::render
