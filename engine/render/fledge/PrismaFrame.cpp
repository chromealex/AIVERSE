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

constexpr size_t kNumbers = 64; // as post_effects.MOST
static void copyNumbers(float* to, const PrismaEffect& e) {
    if (!e.values.empty()) std::memcpy(to, e.values.data(), std::min(e.values.size(), kNumbers) * sizeof(float));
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

static_assert(sizeof(PrismaStep) == 6 * sizeof(int32_t) && sizeof(PrismaStepGroup) == 8 * sizeof(int32_t));

void prismaPictureSteps(PrismaPictureSteps& out, std::span<const PrismaEffect* const> effects, int width, int height, PrismaQuality quality,
                        bool flipped, const PrismaSunPlace& sun) {
    Effects e(effects);
    PostSource s{};
    s.width = width, s.height = height, s.level = int32_t(quality), s.flipped = flipped;
    const PostGlow g = nemi_fdg_post_picture_steps({&out.steps[0].program, 40 * 6}, {&out.groups[0].which, 6 * 8}, {&out.numbers[0][0], 40 * 20}, e.kind(), e.number(), s,
                                                   {sun.x, sun.y, sun.strength});
    out.stepCount = g.steps, out.groupCount = g.groups, out.bloomShare = g.bloom_share, out.shafts = {g.red, g.green, g.blue};
}

void prismaMeterSteps(PrismaMeterSteps& out, const PrismaEffect& exposure, int width, int height, bool flipped, const Prisma::ExposureMeterRegion& region, bool histogram) {
    float values[kNumbers] = {};
    copyNumbers(values, exposure);
    PostSource s{};
    s.width = width, s.height = height, s.flipped = flipped;
    MeterRegion r{};
    r.x = region.centerX, r.y = region.centerY, r.radius = region.radius, r.feather = region.feather, r.outside = region.outsideWeight;
    r.half_width = region.halfWidth, r.half_height = region.halfHeight, r.on = region.enabled, r.box = region.box;
    const Metered m = nemi_fdg_post_meter_steps({&out.steps[0].program, 17 * 6}, {&out.numbers[0][0], 17 * 20}, {values, kNumbers}, s, r, histogram);
    out.count = m.steps, out.bins = m.bins;
}

PrismaComposeRows composePrisma(const PrismaComposeInput& in) {
    PrismaComposeRows out;
    Effects e(in.effects);
    static_assert(sizeof(PrismaShockwave) == 6 * sizeof(float));
    std::vector<PrismaShockwave> waves(in.waves.begin(), in.waves.end());
    View view(in.viewProj, in.inverse, in.camera);
    PostView f{};
    f.seconds = in.seconds, f.seed = in.seed, f.jitter_x = in.jitterX, f.jitter_y = in.jitterY, f.bloom_share = in.bloomShare;
    f.shaft_red = in.shafts.x, f.shaft_green = in.shafts.y, f.shaft_blue = in.shafts.z, f.gain = in.gain;
    f.width = in.width, f.height = in.height, f.scene_width = in.sceneWidth, f.scene_height = in.sceneHeight, f.out_width = in.outWidth;
    f.level = int32_t(in.quality), f.has = in.has, f.table = in.tableSide;
    f.flipped = in.flipped, f.hdr = in.hdr, f.tone = in.tone, f.straight = in.orthographic, f.deep = in.depthZeroToOne, f.depth = in.depthReadable;
    const Composed c = nemi_fdg_post_compose({&out.rows[0][0], 39 * 4}, e.kind(), e.number(), {view.v, 35},
                                             {waves.empty() ? nullptr : &waves[0].position.x, int64_t(waves.size() * 6)}, given(in.water), given(in.lens), f);
    out.does = uint32_t(c.does), out.waterEffects = c.more;
    return out;
}

static PassView given(const PrismaPassView& s) {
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
template <size_t N> static fl_arr_f32 all(float (&rows)[N][4]) { return {rows[0], int64_t(N * 4)}; }
static fl_arr_f32 numbers(const mat4& m) { return {const_cast<float*>(&m.m[0]), 16}; }

void prismaCornerRows(PrismaSpaceRows (&rows)[2], const PrismaEffect& e, const PrismaPassView& s) {
    View view(s.viewProj, s.inverse, s.camera);
    nemi_fdg_post_corners({rows[0][0], 28 * 4}, Numbers(&e), {view.v, 35}, given(s));
}
void prismaMirrorRows(PrismaSpaceRows& rows, const PrismaEffect& e, const PrismaPassView& s, int turn, bool plain, bool models) {
    View view(s.viewProj, s.inverse, s.camera);
    nemi_fdg_post_mirrors(all(rows), Numbers(&e), {view.v, 35}, given(s), turn, plain, models);
}
void prismaTracedTogetherRows(PrismaSpaceRows& rows, const PrismaPassView& s, const mat4& before, int width, int height, bool history) {
    View view(s.viewProj, s.inverse, s.camera);
    nemi_fdg_post_traced_together(all(rows), {view.v, 35}, numbers(before), given(s), width, height, history);
}
void prismaTracedRows(PrismaSpaceRows& rows, const PrismaPassView& s, const PrismaTraced& t) {
    View view(s.viewProj, s.inverse, s.camera);
    Traced r{};
    r.strength = t.intensity, r.rough = t.maxRoughness, r.fog = t.fogDensity, r.width = t.width, r.height = t.height, r.cleaned = t.denoised, r.names = t.debugInstances;
    nemi_fdg_post_traced_use(all(rows), {view.v, 35}, given(s), r);
}
void prismaMovementRows(float (&rows)[11][4], const PrismaPassView& s, const mat4& before, bool known) {
    View view(s.viewProj, s.inverse, s.camera);
    nemi_fdg_post_movement(all(rows), {view.v, 35}, numbers(before), given(s), known);
}
void prismaShutterRows(float (&rows)[5][4], const PrismaEffect& e, const PrismaPassView& s, bool reactive) {
    nemi_fdg_post_shutter(all(rows), Numbers(&e), given(s), reactive);
}
PrismaFocused prismaFocusRows(float (&rows)[4][4], const PrismaEffect& e, const PrismaPassView& s, const Prisma::DepthOfFieldOverride* lens) {
    ViewLens l{};
    if (lens) l.distance = lens->focusDistance, l.range = lens->focusRangeMeters, l.blur = lens->maxBlur, l.set = true;
    const Focused f = nemi_fdg_post_focus(all(rows), Numbers(&e), given(s), l);
    return {f.asked, f.used};
}
void prismaTogetherRows(float (&rows)[13][4], const PrismaEffect& e, const PrismaPassView& s, const mat4& before, const PrismaTogether& t) {
    View view(s.viewProj, s.inverse, s.camera);
    Together g{};
    g.x = t.jitter.x, g.y = t.jitter.y, g.before_x = t.jitterBefore.x, g.before_y = t.jitterBefore.y, g.width = t.width, g.height = t.height;
    g.history = t.history, g.covered = t.reactive, g.local = t.local, g.phases = t.phases, g.drawn = t.drawn, g.mapped = t.mapped;
    nemi_fdg_post_together(all(rows), Numbers(&e), {view.v, 35}, numbers(before), given(s), g);
}
void prismaAdaptRows(float (&rows)[3][4], const PrismaEffect& exposure, bool flipped, float seconds, bool before) {
    nemi_fdg_post_adapt(all(rows), Numbers(&exposure), flipped, seconds, before);
}
void prismaScreenRows(PrismaSpaceRows& rows, PrismaScreenPass pass, const PrismaScreenInput& in) {
    nemi_fdg_post_screen(all(rows), int32_t(pass), Numbers(in.effect), in.width, in.height, in.fromWidth, in.fromHeight, int32_t(in.quality), in.samplesPerAxis, in.flipped);
}

PrismaSizing prismaSizing(const PrismaSizeAsk& a) {
    PostAsk q{};
    q.width = a.width, q.height = a.height, q.level = int32_t(a.quality), q.history_mib = int32_t(std::min(a.maxHistoryMiB, 0x7fffffffu));
    q.wanted = a.temporal && a.temporal->enabled && a.together, q.least = a.temporal ? int32_t(a.temporal->minQuality) : 0;
    q.works = a.healthy, q.hdr = a.hdr, q.shift = a.jitter, q.larger = a.upscale, q.follows = a.adaptive;
    const PostSizing s = nemi_fdg_post_sizing(Numbers(a.temporal), q);
    return {PrismaSizing::Mode(s.mode), s.scale, s.follows, s.memory};
}
std::pair<int, int> prismaDrawnSize(int width, int height, float scale) {
    const PostSize s = nemi_fdg_post_drawn_size(width, height, scale);
    return {s.width, s.height};
}
uint64_t prismaKnownBytes(std::initializer_list<uint64_t> parts) { return nemi_fdg_post_known_bytes({const_cast<uint64_t*>(parts.begin()), int64_t(parts.size())}); }
bool prismaOwnTime(uint64_t sequence, uint64_t fenceAtRead, uint64_t completedFence) {
    PostTimed t{};
    t.sequence = sequence, t.read = fenceAtRead, t.done = completedFence;
    return nemi_fdg_post_own_time(t);
}
PrismaShifted prismaShift(PrismaShift& s, const Camera& camera, float pixels, int width, int height) {
    PostShift b{};
    b.sequence = s.jitterSequence, b.x = s.currentJitterUv.x, b.y = s.currentJitterUv.y, b.before_x = s.previousJitterUv.x, b.before_y = s.previousJitterUv.y;
    b.most = s.lastJitterPixels, b.angle = s.previousFovY, b.closest = s.previousNear, b.farthest = s.previousFar;
    b.known = s.projectionKnown, b.straight = s.previousOrtho, b.on = s.jitterActive;
    PostLens l{};
    l.angle = camera.fovY, l.closest = camera.zNear, l.farthest = camera.zFar, l.straight = camera.ortho;
    const Shifted out = nemi_fdg_post_shift(b, l, pixels, width, height);
    const PostShift& n = out.shift;
    s = {n.sequence, {n.x, n.y}, {n.before_x, n.before_y}, n.on, n.most, n.known, n.straight, n.angle, n.closest, n.farthest};
    return {{out.x, out.y}, out.changed, out.fresh};
}
float2 prismaPhase(uint64_t sequence) {
    const auto p = nemi_fdg_post_phase(sequence);
    return {p.x, p.y};
}

} // namespace nemi::render
