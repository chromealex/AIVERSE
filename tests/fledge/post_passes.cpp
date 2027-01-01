// The numbers of the passes of PRISMA that look at depth, movement or the frame before (engine/render/PrismaFrame.h, post_passes.fdg).
// The recorded results are those of the C++ before.
#include "engine/render/PrismaFrame.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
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
    if (chance(6)) return strange[below(6)];
    return real(lo, hi);
}

static uint32_t hash = 2166136261u;
static void add(float v) {
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    if (v != v) bits = 1;
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
template <size_t N> static void add(const float (&rows)[N][4]) {
    for (const auto& row : rows)
        for (const float v : row) add(v);
}

static constexpr uint32_t WANT[] = {0x5eedee67, 0xea2e3e08, 0x6bdc1f8c, 0x1e308ab2, 0xb7c35b04,
                                    0xa1d31b2a, 0xef15ef45, 0xe5994ec1, 0x05f89762, 0x518e8c60};
static const char* const NAMES[] = {"corners", "mirrors", "traced, together", "traced", "movement", "shutter", "focus", "together", "adapt", "screen"};
static int failed = 0;

static mat4 matrix() {
    mat4 m;
    for (float& v : m.m) v = real(-3, 3);
    return m;
}
static PrismaEffect effect(PrismaType type) {
    PrismaEffect e = defaultPrismaEffect(type);
    for (float& v : e.values)
        if (chance(60)) v = odd(-1, chance(50) ? 1.5 : 40);
    return e;
}
static PrismaPassView view() {
    PrismaPassView v;
    v.viewProj = matrix(), v.inverse = matrix(), v.camera.x = real(-99, 99), v.camera.y = real(-99, 99), v.camera.z = real(-99, 99);
    v.depthNear = odd(-1, 3), v.depthFar = chance(10) ? v.depthNear : odd(0, 2000), v.seed = real(0, 11);
    v.width = 1 + int(below(chance(10) ? 4 : 4000)), v.height = 1 + int(below(chance(10) ? 4 : 4000));
    v.quality = PrismaQuality(below(4)), v.flipped = chance(50), v.orthographic = chance(30), v.depthZeroToOne = chance(50);
    return v;
}

static void one(int which) {
    PrismaSpaceRows rows;
    const PrismaPassView s = view();
    if (which == 0) {
        PrismaSpaceRows two[2];
        prismaCornerRows(two, effect(PrismaType::AmbientOcclusion), s);
        add(two[0]), add(two[1]);
    } else if (which == 1) {
        const PrismaEffect e = effect(PrismaType::ScreenSpaceReflections);
        const int turn = int(below(64));
        const bool plain = chance(50), models = chance(50);
        prismaMirrorRows(rows, e, s, turn, plain, models);
        add(rows);
    } else if (which == 2) {
        const mat4 before = matrix();
        const int w = 1 + int(below(3000)), h = 1 + int(below(3000));
        prismaTracedTogetherRows(rows, s, before, w, h, chance(50));
        add(rows);
    } else if (which == 3) {
        PrismaTraced t;
        t.intensity = odd(-1, 2), t.maxRoughness = real(0, 1), t.fogDensity = real(0, 1), t.width = 1 + int(below(3000)), t.height = 1 + int(below(3000));
        t.denoised = chance(50), t.debugInstances = chance(50);
        prismaTracedRows(rows, s, t);
        add(rows);
    } else if (which == 4) {
        float out[11][4];
        const mat4 before = matrix();
        prismaMovementRows(out, s, before, chance(50));
        add(out);
    } else if (which == 5) {
        float out[5][4];
        const PrismaEffect e = effect(PrismaType::MotionBlur);
        prismaShutterRows(out, e, s, chance(50));
        add(out);
    } else if (which == 6) {
        float out[4][4];
        const PrismaEffect e = effect(PrismaType::DepthOfField);
        Prisma::DepthOfFieldOverride lens;
        lens.focusDistance = real(0, 50), lens.focusRangeMeters = real(0, 9), lens.maxBlur = real(0, 20);
        const PrismaFocused f = prismaFocusRows(out, e, s, chance(50) ? &lens : nullptr);
        add(out), add(float(f.metricAsked)), add(float(f.metricUsed));
    } else if (which == 7) {
        float out[13][4];
        const PrismaEffect e = effect(PrismaType::TemporalResolve);
        const mat4 before = matrix();
        PrismaTogether t;
        t.jitter.x = real(-1, 1), t.jitter.y = real(-1, 1), t.jitterBefore.x = real(-1, 1), t.jitterBefore.y = real(-1, 1);
        t.width = 1 + int(below(4000)), t.height = 1 + int(below(4000)), t.history = chance(50), t.reactive = chance(50);
        t.local = chance(50), t.phases = chance(50), t.drawn = chance(50), t.mapped = chance(50);
        prismaTogetherRows(out, e, s, before, t);
        add(out);
    } else if (which == 8) {
        float out[3][4];
        const PrismaEffect e = effect(PrismaType::AutoExposure);
        const float seconds = real(0, 0.1);
        prismaAdaptRows(out, e, s.flipped, seconds, chance(50));
        add(out);
    } else {
        const auto pass = PrismaScreenPass(below(8));
        const bool edges = pass == PrismaScreenPass::SmaaEdges || pass == PrismaScreenPass::SmaaWeights;
        const PrismaEffect e = effect(edges ? PrismaType::Smaa : pass == PrismaScreenPass::Fxaa ? PrismaType::Fxaa : PrismaType::Fsr);
        const int fromWidth = 1 + int(below(4000)), fromHeight = 1 + int(below(4000)), each = 1 + int(below(4));
        prismaScreenRows(rows, pass, {&e, s.width, s.height, fromWidth, fromHeight, each, s.quality, s.flipped});
        for (int i = 0; i < 8; ++i) // exp2 differs in its last bits from system to system
            add(pass == PrismaScreenPass::FsrCrisp && i == 4 ? std::round(rows[1][0] * 65536.f) : rows[i / 4][i % 4]);
    }
}

int main(int argc, char** argv) {
    const bool speed = argc > 1 && std::strcmp(argv[1], "speed") == 0;
    for (int which = 0; which < 10; ++which) {
        state = 1 + uint64_t(which), hash = 2166136261u;
        for (int i = 0; i < 20000; ++i) one(which);
        if (hash != WANT[which]) std::printf("FAIL %s: 0x%08x, want 0x%08x\n", NAMES[which], hash, WANT[which]), failed = 1;
    }
    if (speed) {
        const PrismaEffect e = effect(PrismaType::TemporalResolve);
        const PrismaPassView s = view();
        const mat4 before = matrix();
        float out[13][4], sum = 0;
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < 200000; ++i) prismaTogetherRows(out, e, s, before, {}), sum += out[0][0];
        std::printf("frames together: %.0f ns (%g)\n", std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / 200000, double(sum));
    }
    return failed;
}
