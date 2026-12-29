// What PRISMA decides for a view before its scene is drawn (engine/render/PrismaFrame.h, post_view.fdg): the size, the memory, the shifts.
// The recorded results are those of the C++ before.
#include "engine/render/PrismaFrame.h"
#include <cstdio>
#include <cstring>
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

static uint32_t hash = 2166136261u;
static void add(uint64_t v) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((v >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float v) {
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    add(uint64_t(bits));
}
static void add(float2 v) { add(v.x), add(v.y); }

static constexpr uint32_t SIZES = 0xb7df0c94, SHIFTS = 0xdf28cfba;
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: 0x%08x, want 0x%08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}

int main() {
    int seen[5] = {};
    for (int i = 0; i < 40000; ++i) {
        PrismaEffect e = defaultPrismaEffect(PrismaType::TemporalResolve);
        for (float& v : e.values)
            if (chance(30)) v = real(-1, chance(50) ? 1.5 : 5000);
        e.enabled = chance(95), e.minQuality = PrismaQuality(chance(90) ? 3 : below(4));
        PrismaSizeAsk a;
        a.temporal = chance(97) ? &e : nullptr;
        a.width = 1 + int(below(chance(5) ? 80 : 4000)), a.height = 1 + int(below(chance(5) ? 80 : 4000));
        a.quality = chance(95) ? PrismaQuality::High : PrismaQuality(below(4));
        a.maxHistoryMiB = chance(50) ? 0 : chance(5) ? 0xfffffff0u : below(300);
        a.healthy = chance(95), a.hdr = chance(95), a.together = chance(95), a.jitter = chance(80), a.upscale = chance(80), a.adaptive = chance(60);
        const PrismaSizing s = prismaSizing(a);
        ++seen[s.mode];
        add(uint64_t(s.mode)), add(s.scale), add(uint64_t(s.adaptive)), add(s.memoryLimit);
        const auto size = prismaDrawnSize(64 + a.width, 64 + a.height, chance(20) ? s.scale : real(0.4, 1.01));
        add(uint64_t(size.first)), add(uint64_t(size.second));
        const uint64_t big = chance(10) ? ~0ull - below(9) : below(1u << 30u);
        const uint64_t other = below(20);
        add(prismaKnownBytes({big, other, 3}));
        const uint64_t sequence = below(3), read = below(30), done = below(30);
        add(uint64_t(prismaOwnTime(sequence, read, done)));
    }
    for (const int n : seen)
        if (n < 100) std::printf("FAIL: a mode hardly appears (%d)\n", n), failed = 1;
    expect("sizes", SIZES);
    for (int run = 0; run < 400; ++run) {
        PrismaShift s;
        Camera c;
        float pixels = 0.5f;
        const int w = 1 + int(below(4000)), h = 1 + int(below(4000));
        for (int i = 0; i < 100; ++i) {
            if (chance(3)) pixels = real(-0.1, 0.8);
            if (chance(4)) c.fovY += real(-0.004, 0.004);
            if (chance(2)) c.zNear += real(-0.0002, 0.0002);
            if (chance(2)) c.zFar += real(-0.02, 0.02);
            if (chance(1)) c.ortho = !c.ortho;
            if (chance(2)) s.jitterActive = false;
            const PrismaShifted out = prismaShift(s, c, pixels, w, h);
            add(out.jitter), add(uint64_t(out.cut)), add(uint64_t(out.restarted));
            add(s.jitterSequence), add(s.currentJitterUv), add(s.previousJitterUv), add(uint64_t(s.jitterActive)), add(s.lastJitterPixels);
            add(uint64_t(s.projectionKnown)), add(uint64_t(s.previousOrtho)), add(s.previousFovY), add(s.previousNear), add(s.previousFar);
            add(prismaPhase(s.jitterSequence + below(100)));
            s.previousJitterUv = s.currentJitterUv; // as the renderer after a frame
        }
    }
    expect("shifts", SHIFTS);
    return failed;
}
