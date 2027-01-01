// The maps of the sun's shadow and the times of drawing the models (engine/render/FrameNumbers.h, sun_fit.fdg, stage_times.fdg).
// The recorded results are those of the C++ before.
#include "engine/render/FrameNumbers.h"
#include <cstdint>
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
static float3 point(double reach) {
    const float x = real(-reach, reach), y = real(-reach / 8, reach / 8), z = real(-reach, reach);
    return {x, y, z};
}

static uint32_t hash = 2166136261u;
static void add(uint64_t v) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((v >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float v) {
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    add(uint64_t(bits));
}
static void add(double v) {
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    add(bits);
}
static void add(const SunMapFit& m) {
    for (float v : m.matrix.m) add(v);
    add(m.texel), add(m.size), add(m.depthRange);
}

static constexpr uint32_t MAPS = 0xa02ec8a3, TIMES = 0xfd390dfc;
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: 0x%08x, want 0x%08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}

int main() {
    int turned = 0;
    for (int i = 0; i < 40000; ++i) {
        // A camera with a pose of its own: its sines and cosines are not those of the C library, which differ between systems.
        Camera cam;
        const float3 at = point(200);
        const quat turn = quat{real(-1, 1), real(-1, 1), real(-1, 1), real(-1, 1)};
        cam.distance = real(1, 100);
        cam.setPose({at.x, at.y + real(0, 80), at.z}, turn);
        if (chance(3)) cam.target = {cam.position.x, 3, cam.position.z};
        cam.useFrustumTangents = true;
        SunNearAsk a;
        a.sun = chance(10) ? float3{0, real(0, 2), 0} : point(4) + float3{0, 1, 0};
        a.boxed = chance(30);
        a.low = point(50), a.high = a.low + float3{real(0, 40), real(0, 40), real(0, 40)};
        a.aside = real(0, 4), a.towards = real(1, 60), a.away = real(1, 60);
        a.size = int(below(4097)), a.zeroToOne = chance(50);
        add(sunNearMap(cam, real(0.5, 2.5), a));
        const float radius = real(10, 20000);
        add(sunFarMap(cam, a.sun, radius, 512 + int(below(7000)), a.zeroToOne));
        const float3 before = normalize(a.sun), now = a.sun + point(chance(50) ? 0.001 : 1);
        const bool moved = sunTurned(now, before);
        add(uint64_t(moved)), turned += moved;
    }
    expect("maps", MAPS);

    int spikes = 0, steady = 0;
    for (int i = 0; i < 4000; ++i) {
        std::array<StageRow, 120> ring{};
        const size_t count = chance(10) ? below(31) : 1 + below(120);
        const double large = chance(50) ? 0.2 : 2;
        StageRow usual, rare;
        for (double& v : usual) v = real(0, large);
        for (double& v : rare) v = chance(30) ? real(0, 8) : 0;
        for (size_t k = 0; k < count; ++k) {
            StageRow start, finish;
            for (size_t n = 0; n < 8; ++n) {
                start[n] = real(0, 100);
                finish[n] = start[n] + usual[n] * real(-0.01, 1.2) + (chance(8) ? rare[n] : 0);
            }
            keepStageTimes(ring, k, start, finish);
        }
        const StageTimesSummary s = stageTimes(ring, count);
        for (size_t n = 0; n < 8; ++n) add(s.mean[n]), add(s.middle[n]), add(s.slow[n]);
        add(uint64_t(s.spikes)), add(uint64_t(s.steady)), add(uint64_t(s.spiking)), add(uint64_t(s.lasting));
        add(uint64_t(s.worstSpike + 1)), add(uint64_t(s.worstSteady + 1)), add(s.excess), add(s.worstMiddle), add(s.share), add(uint64_t(s.known));
        spikes += s.spiking > 0, steady += s.lasting > 0;
    }
    expect("times", TIMES);

    if (turned < 1000 || turned > 39000 || spikes < 200 || steady < 200) std::printf("FAIL: the cases are too alike: %d %d %d\n", turned, spikes, steady), failed = 1;
    if (!failed) std::printf("ok\n");
    return failed;
}
