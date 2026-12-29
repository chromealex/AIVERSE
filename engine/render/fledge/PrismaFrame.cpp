#include "engine/render/PrismaFrame.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;

static PostScale given(const PrismaAdaptiveResolution& s) {
    PostScale out{};
    out.last = s.lastCompletedFence;
    out.scale = s.scale;
    out.slow = int32_t(s.slowSamples), out.fast = int32_t(s.fastSamples), out.pause = int32_t(s.cooldown);
    out.part = s.lastSampleSourceScoped, out.ready = s.initialized;
    return out;
}
static void take(PrismaAdaptiveResolution& s, const PostScale& v) {
    s.scale = v.scale, s.lastCompletedFence = v.last, s.lastSampleSourceScoped = v.part;
    s.slowSamples = unsigned(v.slow), s.fastSamples = unsigned(v.fast), s.cooldown = unsigned(v.pause);
    s.initialized = v.ready;
}

float PrismaAdaptiveResolution::quantize(float s) { return nemi_fdg_post_scale_step(s); }

void PrismaAdaptiveResolution::reset(float authoredScale) { take(*this, nemi_fdg_post_scale_from(authoredScale)); }

bool PrismaAdaptiveResolution::observe(double gpuMs, uint64_t completedFence, float targetGpuMs, float floor, float ceiling, bool memoryPressure,
                                       bool scopedSample, uint8_t viewPriority) {
    PostSample m{};
    m.ms = gpuMs, m.done = completedFence, m.target = targetGpuMs, m.least = floor, m.most = ceiling;
    m.priority = viewPriority, m.tight = memoryPressure, m.part = scopedSample;
    const PostScale before = given(*this), after = nemi_fdg_post_scale_next(before, m);
    take(*this, after);
    // A step is what starts a pause; that the scale was brought into its range is none.
    return after.pause == 48 && after.last != before.last;
}

static LensWet given(const PrismaLensWaterState& s) {
    LensWet out{};
    out.wetness = s.wetness, out.age = s.age, out.under = s.submerged;
    return out;
}
PrismaLensWaterState advancePrismaLensWater(PrismaLensWaterState state, bool submerged, float seconds, float drySeconds) {
    const LensWet s = nemi_fdg_post_lens_next(given(state), submerged, seconds, drySeconds);
    return {s.wetness, s.age, s.under};
}

static Underwater given(const PrismaUnderwaterState& s) {
    Underwater out{};
    out.blend = s.blend, out.red = s.tintR, out.green = s.tintG, out.blue = s.tintB, out.absorption = s.absorption, out.depth = s.depthMetres;
    out.distortion = s.distortion, out.scattering = s.scattering, out.crossing = s.crossing, out.surface = s.surfaceBlend, out.offset = s.surfaceOffset;
    out.under = s.wasSubmerged;
    return out;
}
PrismaUnderwaterState advancePrismaUnderwater(PrismaUnderwaterState state, PrismaUnderwater target, float seconds) {
    Underwater want{};
    want.red = target.tintR, want.green = target.tintG, want.blue = target.tintB, want.absorption = target.absorption, want.depth = target.depthMetres;
    want.distortion = target.distortion, want.scattering = target.scattering, want.surface = target.surfaceBlend, want.offset = target.surfaceOffset;
    want.under = target.submerged;
    const Underwater s = nemi_fdg_post_under_next(given(state), want, seconds);
    return {s.blend, s.red, s.green, s.blue, s.absorption, s.depth, s.distortion, s.scattering, s.crossing, s.under, s.surface, s.offset};
}
float prismaUnderwaterRayFraction(float a, float b) { return nemi_fdg_post_under_part(a, b); }
PrismaUnderwaterBudget prismaUnderwaterBudget(PrismaQuality quality) {
    const UnderBudget b = nemi_fdg_post_under_budget(int32_t(quality));
    return {b.distortion, b.scattering, b.crossing, uint32_t(b.samples)};
}

// The camera for post_frame.fdg: its matrix, the inverse, where it is.
struct View {
    float v[35];
    View(const mat4& m, const mat4& inverse, float3 at) {
        std::memcpy(v, m.m, sizeof m.m), std::memcpy(v + 16, inverse.m, sizeof inverse.m);
        v[32] = at.x, v[33] = at.y, v[34] = at.z;
    }
};

PrismaSunPlace prismaSunPlace(const mat4& viewProj, const mat4& inverse, float3 camera, float3 sun, float intensity) {
    View view(viewProj, inverse, camera);
    const SunPlace s = nemi_fdg_post_sun_place({view.v, 35}, {sun.x, sun.y, sun.z}, intensity);
    return {s.x, s.y, s.strength};
}

PrismaComposeRows composePrisma(const PrismaComposeInput& in) {
    constexpr size_t kNumbers = 64; // as post_effects.MOST
    PrismaComposeRows out;
    int32_t kinds[size_t(PrismaType::Count)] = {};
    float values[size_t(PrismaType::Count) * kNumbers] = {};
    const size_t count = std::min(in.effects.size(), size_t(PrismaType::Count));
    for (size_t i = 0; i < count; ++i) {
        const PrismaEffect& e = *in.effects[i];
        kinds[i] = int32_t(e.type);
        if (!e.values.empty()) std::memcpy(values + i * kNumbers, e.values.data(), std::min(e.values.size(), kNumbers) * sizeof(float));
    }
    static_assert(sizeof(PrismaShockwave) == 6 * sizeof(float));
    std::vector<PrismaShockwave> waves(in.waves.begin(), in.waves.end());
    View view(in.viewProj, in.inverse, in.camera);
    PostView f{};
    f.seconds = in.seconds, f.seed = in.seed, f.jitter_x = in.jitterX, f.jitter_y = in.jitterY, f.bloom_share = in.bloomShare;
    f.shaft_red = in.shafts.x, f.shaft_green = in.shafts.y, f.shaft_blue = in.shafts.z, f.gain = in.gain;
    f.width = in.width, f.height = in.height, f.scene_width = in.sceneWidth, f.scene_height = in.sceneHeight, f.out_width = in.outWidth;
    f.level = int32_t(in.quality), f.has = in.has, f.table = in.tableSide;
    f.flipped = in.flipped, f.hdr = in.hdr, f.tone = in.tone, f.straight = in.orthographic, f.deep = in.depthZeroToOne, f.depth = in.depthReadable;
    const Composed c = nemi_fdg_post_compose({&out.rows[0][0], 39 * 4}, {kinds, int64_t(count)}, {values, int64_t(count * kNumbers)}, {view.v, 35},
                                             {waves.empty() ? nullptr : &waves[0].position.x, int64_t(waves.size() * 6)}, given(in.water), given(in.lens), f);
    out.does = uint32_t(c.does), out.waterEffects = c.more;
    return out;
}

} // namespace nemi::render
