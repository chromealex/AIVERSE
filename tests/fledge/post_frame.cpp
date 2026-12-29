// The numbers of PRISMA in a frame (engine/render/PrismaFrame.h, PrismaAdaptiveResolution.h, PrismaLensWater.h, water over the camera).
// The recorded results are those of the C++ before.
#include "engine/render/PrismaFrame.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }
static float odd(double lo, double hi) { // sometimes not a number
    static const float strange[] = {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), 0, -1, 1e9f};
    if (chance(4)) return strange[below(6)];
    return real(lo, hi);
}
static float3 place(double r) {
    const float x = real(-r, r), y = real(-r, r), z = real(-r, r);
    return {x, y, z};
}

static uint32_t hash = 2166136261u;
static void add(double v) {
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
// Where exp, tan and acos take part: the system's functions differ in the last bits.
static void rough(double v) { add(std::isfinite(v) ? double(std::llround(v * 4096.0 / std::max(1.0, std::pow(2.0, std::ceil(std::log2(std::fabs(v) + 1e-30)))))) : v); }
static uint32_t taken() {
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
#ifdef PRISMA_EXACT // both sides on one machine
#define SAME(v) add(double(v))
#else
#define SAME(v) rough(double(v))
#endif
static constexpr uint32_t SCALE = 0x5d06c221, WATER = 0x7f6d3d95, FRAME = 0xf91f7569, CHAIN = 0x76fe32a5, METER = 0x23398211;
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}

static void scales() {
    for (int run = 0; run < 400; ++run) {
        PrismaAdaptiveResolution s;
        if (chance(50)) s.reset(odd(0.3, 1.2));
        uint64_t done = below(50);
        const float target = odd(3, 52), low = odd(0.4, 1), high = odd(0.5, 1);
        const double pace = real(0.3, 1.8);
        const bool tight = chance(30), part = chance(50);
        const auto priority = uint8_t(below(256));
        for (int i = 0; i < 300; ++i) {
            if (chance(95)) done += below(3);
            const bool other = chance(1);
            const double ms = chance(3) ? double(odd(-3, 300)) : double(target) * pace;
            add(s.observe(ms, done, target, low, high, tight, part != other, priority));
            add(double(s.scale)), add(double(s.lastCompletedFence)), add(s.slowSamples), add(s.fastSamples), add(s.cooldown), add(s.lastSampleSourceScoped), add(s.initialized);
        }
    }
    for (int i = 0; i < 2000; ++i) add(double(PrismaAdaptiveResolution::quantize(real(0, 1.5))));
    expect("scale", taken(), SCALE);
}

static void waters() {
    for (int run = 0; run < 300; ++run) {
        PrismaLensWaterState wet;
        const float dry = odd(0.05, 8);
        PrismaUnderwaterState under;
        PrismaUnderwater want;
        for (int i = 0; i < 200; ++i) {
            const bool in = chance(20);
            const float dt = odd(0, 0.3);
            wet = advancePrismaLensWater(wet, in, dt, dry);
            add(double(wet.wetness)), add(double(wet.age)), add(wet.submerged);
            if (chance(10)) {
                want.submerged = chance(50);
                want.tintR = odd(0, 1), want.tintG = odd(0, 1), want.tintB = odd(0, 1), want.absorption = odd(0, 5), want.depthMetres = odd(0, 100);
                want.distortion = odd(0, 1), want.scattering = odd(0, 1), want.surfaceBlend = odd(-1, 1), want.surfaceOffset = odd(-20, 20);
            }
            const float step = odd(0, 0.3);
            under = advancePrismaUnderwater(under, want, step);
            for (const float v : {under.blend, under.tintR, under.tintG, under.tintB, under.absorption, under.depthMetres, under.distortion, under.scattering, under.crossing, under.surfaceBlend, under.surfaceOffset}) SAME(v);
            add(under.wasSubmerged);
            const float a = odd(-5, 5), b = odd(-5, 5);
            add(double(prismaUnderwaterRayFraction(a, b)));
        }
    }
    for (int q = 0; q < 4; ++q) {
        const auto b = prismaUnderwaterBudget(PrismaQuality(q));
        add(double(b.distortion)), add(double(b.scattering)), add(double(b.crossing)), add(b.samples);
    }
    expect("water", taken(), WATER);
}

struct Scene {
    std::vector<PrismaEffect> effects;
    std::vector<const PrismaEffect*> active;
    std::vector<PrismaShockwave> waves;
    PrismaComposeInput in;
    float3 sun;
    float light;
};
static Scene scene() {
    Scene s;
    PrismaSettings all;
    for (int t = 0; t < int(PrismaType::Count); ++t) {
        if (chance(45)) continue;
        PrismaEffect e = defaultPrismaEffect(PrismaType(t));
        for (float& v : e.values)
            if (chance(60)) v = real(-3, chance(50) ? 1.5 : 40);
        all.effects.push_back(e);
    }
    sanitizePrismaSettings(all);
    s.effects = all.effects;
    const int waves = chance(50) ? int(below(8)) : 0;
    for (int i = 0; i < waves; ++i) {
        PrismaShockwave w;
        w.position = place(30), w.radius = real(0, 10), w.thickness = real(0, 3), w.strength = real(-0.2, 1.3);
        s.waves.push_back(w);
    }
    auto& in = s.in;
    in.width = 1 + int(below(2000)), in.height = 1 + int(below(1200));
    in.sceneWidth = chance(50) ? in.width : 1 + int(below(2000)), in.sceneHeight = 1 + int(below(1200)), in.outWidth = int(below(3000));
    in.orthographic = chance(20), in.depthZeroToOne = chance(50);
    in.camera = place(20);
    const float3 to = place(20);
    const mat4 look = mat4::lookAt(in.camera, to, {0, 1, 0});
    const float side = real(5, 40), fov = real(0.3, 2);
    in.viewProj = (in.orthographic ? mat4::ortho(-side, side, -side, side, 0.1f, 200, in.depthZeroToOne)
                                   : mat4::perspective(fov, float(in.width) / float(in.height), 0.1f, 200, in.depthZeroToOne)) * look;
    if (chance(2)) in.viewProj = {};
    in.inverse = in.viewProj.inverse();
    in.shafts = place(1);
    in.seconds = real(0, 100), in.seed = real(0, 10);
    if (chance(20)) in.jitterX = real(-0.01, 0.01), in.jitterY = real(-0.01, 0.01);
    in.bloomShare = real(0, 5);
    in.gain = chance(20) ? real(0.1, 8) : 1;
    in.quality = PrismaQuality(below(4));
    in.has = int(below(128)), in.tableSide = chance(50) ? 16 : 0;
    in.flipped = chance(50), in.hdr = chance(50), in.tone = chance(50), in.depthReadable = chance(70);
    if (chance(50)) {
        in.water.blend = real(0, 1), in.water.tintR = real(0, 1), in.water.tintG = real(0, 1), in.water.tintB = real(0, 1);
        in.water.absorption = real(0, 4), in.water.depthMetres = real(0, 50), in.water.distortion = real(0, 1), in.water.scattering = real(0, 1);
        in.water.crossing = real(0, 1), in.water.surfaceOffset = real(-5, 5);
    }
    if (chance(60)) in.lens.wetness = real(0, 1), in.lens.age = real(0, 5), in.lens.submerged = chance(30);
    s.sun = chance(2) ? float3{} : place(1);
    s.light = real(-0.1, 2);
    return s;
}

static void frames() {
    for (int i = 0; i < 20000; ++i) {
        Scene s = scene();
        for (const auto& e : s.effects) s.active.push_back(&e);
        s.in.effects = s.active;
        s.in.waves = s.waves;
        const PrismaComposeRows r = composePrisma(s.in);
        add(r.does), add(r.waterEffects);
        for (const auto& row : r.rows)
            for (const float v : row) SAME(v);
        const PrismaSunPlace p = prismaSunPlace(s.in.viewProj, s.in.inverse, s.in.camera, s.sun, s.light);
        SAME(p.x), SAME(p.y), SAME(p.strength);
    }
    expect("frame", taken(), FRAME);
}

static void add(const PrismaStep& s, const float (&numbers)[20]) {
    for (const int v : {s.program, s.to, s.width, s.height, s.a, s.b}) add(v);
    for (const float v : numbers) SAME(v);
}
static void chains() {
    for (int i = 0; i < 20000; ++i) {
        Scene s = scene();
        for (const auto& e : s.effects) s.active.push_back(&e);
        const int w = chance(10) ? 1 + int(below(40)) : 1 + int(below(4000)), h = chance(10) ? 1 + int(below(40)) : 1 + int(below(3000));
        const PrismaSunPlace sun = prismaSunPlace(s.in.viewProj, s.in.inverse, s.in.camera, s.sun, s.light);
        static PrismaPictureSteps p;
        prismaPictureSteps(p, s.active, w, h, s.in.quality, s.in.flipped, sun);
        add(p.stepCount);
        for (int k = 0; k < p.stepCount; ++k) add(p.steps[k], p.numbers[k]);
        int results[6] = {-2, -2, -2, -2, -2, -2};
        for (int k = 0; k < p.groupCount; ++k) results[p.groups[k].which] = p.groups[k].result;
        for (const int r : results) add(r);
        SAME(p.bloomShare), SAME(p.shafts.x), SAME(p.shafts.y), SAME(p.shafts.z);
    }
    expect("chain", taken(), CHAIN);
    for (int i = 0; i < 20000; ++i) {
        PrismaSettings one;
        one.effects.push_back(defaultPrismaEffect(PrismaType::AutoExposure));
        for (float& v : one.effects[0].values)
            if (chance(60)) v = real(-3, chance(50) ? 1.5 : 40);
        sanitizePrismaSettings(one);
        Prisma::ExposureMeterRegion r;
        r.enabled = chance(50), r.box = chance(50), r.centerX = real(0, 1), r.centerY = real(0, 1), r.radius = real(0, 1), r.feather = real(0, 1);
        r.outsideWeight = real(0, 1), r.halfWidth = real(0, 1), r.halfHeight = real(0, 1);
        const int w = chance(30) ? 1 + int(below(20)) : 1 + int(below(8000)), h = chance(30) ? 1 + int(below(20)) : 1 + int(below(8000));
        const bool flipped = chance(50), histogram = chance(50);
        static PrismaMeterSteps m;
        prismaMeterSteps(m, one.effects[0], w, h, flipped, r, histogram);
        const int all = m.count + (m.bins >= 0 ? 2 : 0);
        add(all);
        for (int k = 0; k < all; ++k) add(m.steps[k], m.numbers[k]);
    }
    expect("meter", taken(), METER);
}

static void speed() {
    std::vector<Scene> all;
    for (int i = 0; i < 64; ++i) all.push_back(scene());
    for (auto& s : all) {
        for (const auto& e : s.effects) s.active.push_back(&e);
        s.in.effects = s.active, s.in.waves = s.waves;
    }
    const auto from = std::chrono::steady_clock::now();
    float sum = 0;
    for (int i = 0; i < 200000; ++i) sum += composePrisma(all[size_t(i % 64)].in).rows[2][0];
    std::printf("the last pass: %.0f ns (%g)\n", std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / 200000, double(sum));
}

int main(int argc, char** argv) {
    scales();
    waters();
    frames();
    chains();
    if (argc > 1 && std::strcmp(argv[1], "speed") == 0) speed();
    return failed;
}
