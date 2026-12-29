#pragma once
// The maps of lamps as lamp_choice.fdg takes them.
#include "engine/render/VirtualShadowLocalRaster.h"
#include "engine/fledge/Call.h"
#include <array>

namespace nemi::render {

inline LampView seen(const LocalShadowProjection& p) {
    const auto v = [](float3 a) { return vec3{a.x, a.y, a.z}; };
    return {v(p.position), v(p.forward), v(p.up), v(p.right), p.nearPlane, p.farPlane, p.halfTangent};
}

struct GivenLampMaps {
    std::array<LampMap, kLocalShadowLayers> maps{};
    std::array<LampView, kLocalShadowLayers> views{};
    explicit GivenLampMaps(const LocalShadowFrame& frame) {
        for (size_t i = 0; i < maps.size(); ++i) {
            const auto& m = frame.maps[i];
            maps[i].key = m.light, maps[i].lifetime = m.lifetime, maps[i].owner = int(m.owner), maps[i].kind = int(m.kind);
            maps[i].side = m.face, maps[i].live = m.valid();
        }
    }
    explicit GivenLampMaps(const LocalShadowProjectionSet& set) : GivenLampMaps(set.frame) {
        for (size_t i = 0; i < maps.size(); ++i) views[i] = seen(set.projections[i]);
    }
};

inline vec4 layout(const LocalShadowRasterBank::Binding& b) {
    return {float(b.layout.columns), float(b.layout.rows), float(b.layout.capacity), b.renderTargetFlipY ? 1.f : 0.f};
}

} // namespace nemi::render
