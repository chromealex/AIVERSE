#pragma once
// What engine/render gives to post_*.fdg: the camera, the numbers of an effect, the frame.
#include "../PrismaFrame.h"
#include "../../fledge/Call.h"
#include <algorithm>
#include <cstring>

namespace nemi::render {
using namespace fledge::detail;

// The camera for post_frame.fdg: its matrix, the inverse, where it is.
struct View {
    float v[35];
    View(const mat4& m, const mat4& inverse, float3 at) {
        std::memcpy(v, m.m, sizeof m.m), std::memcpy(v + 16, inverse.m, sizeof inverse.m);
        v[32] = at.x, v[33] = at.y, v[34] = at.z;
    }
};

inline constexpr size_t kNumbers = 64; // as post_effects.MOST
inline void copyNumbers(float* to, const PrismaEffect& e) {
    if (!e.values.empty()) std::memcpy(to, e.values.data(), std::min(e.values.size(), kNumbers) * sizeof(float));
}
inline PassView given(const PrismaPassView& s) {
    PassView out{};
    out.depth_from = s.depthNear, out.depth_to = s.depthFar, out.seed = s.seed, out.width = s.width, out.height = s.height, out.level = int32_t(s.quality);
    out.flipped = s.flipped, out.straight = s.orthographic, out.deep = s.depthZeroToOne;
    return out;
}
// The numbers of one effect.
struct Numbers {
    float v[kNumbers] = {};
    explicit Numbers(const PrismaEffect* e) { if (e) copyNumbers(v, *e); }
    operator fl_arr_f32() { return {v, kNumbers}; }
};
inline fl_arr_f32 numbers(const mat4& m) { return {const_cast<float*>(&m.m[0]), 16}; }

inline ViewLens given(const Prisma::DepthOfFieldOverride* lens) {
    ViewLens l{};
    if (lens) l.distance = lens->focusDistance, l.range = lens->focusRangeMeters, l.blur = lens->maxBlur, l.set = true;
    return l;
}

inline LensWet given(const PrismaLensWaterState& s) {
    LensWet out{};
    out.wetness = s.wetness, out.age = s.age, out.under = s.submerged;
    return out;
}

inline Underwater given(const PrismaUnderwaterState& s) {
    Underwater out{};
    out.blend = s.blend, out.red = s.tintR, out.green = s.tintG, out.blue = s.tintB, out.absorption = s.absorption, out.depth = s.depthMetres;
    out.distortion = s.distortion, out.scattering = s.scattering, out.crossing = s.crossing, out.surface = s.surfaceBlend, out.offset = s.surfaceOffset;
    out.under = s.wasSubmerged;
    return out;
}

// Effects as post_frame.fdg and post_chain.fdg take them.
struct Effects {
    int32_t kinds[size_t(PrismaType::Count)] = {};
    float values[size_t(PrismaType::Count) * kNumbers] = {};
    size_t count;
    explicit Effects(std::span<const PrismaEffect* const> list) : count(std::min(list.size(), size_t(PrismaType::Count))) {
        for (size_t i = 0; i < count; ++i) kinds[i] = int32_t(list[i]->type), copyNumbers(values + i * kNumbers, *list[i]);
    }
    fl_arr_int kind() { return {kinds, int64_t(count)}; }
    fl_arr_f32 number() { return {values, int64_t(count * kNumbers)}; }
};

inline MeterRegion given(const Prisma::ExposureMeterRegion& region) {
    MeterRegion r{};
    r.x = region.centerX, r.y = region.centerY, r.radius = region.radius, r.feather = region.feather, r.outside = region.outsideWeight;
    r.half_width = region.halfWidth, r.half_height = region.halfHeight, r.on = region.enabled, r.box = region.box;
    return r;
}

} // namespace nemi::render
