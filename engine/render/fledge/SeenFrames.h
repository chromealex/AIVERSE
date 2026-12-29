// What a pass over a finished picture tells engine/fledge/seen_frame.fdg of the frame.
#pragma once
#include "engine/fledge/Call.h"
#include "engine/gfx/Gfx.h"
#include "engine/render/PostProcess.h"
#include <bit>

namespace nemi::render::detail {

inline vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
inline ::mat4 flat(const render::mat4& m) { return std::bit_cast<::mat4>(m); }

inline SeenFrame seenFrame(const gfx::Device& d, const PostFrame& f) {
    SeenFrame s{};
    s.view = flat(f.viewProj), s.shadow = flat(f.lightViewProj);
    s.eye = flat(f.cameraPos), s.sun = flat(f.lighting.sunDir), s.sun_colour = flat(f.lighting.sunColor), s.sky = flat(f.lighting.skyColor);
    s.sun_power = f.lighting.sunIntensity;
    s.wide = f.width, s.tall = f.height;
    s.has_shadow = f.sunShadow.valid(), s.flipped = d.info().renderTargetFlipY, s.from_zero = d.info().clipDepthZeroToOne;
    return s;
}

} // namespace nemi::render::detail
