// NEREID lite mobile program policy (engine/render/NereidMobileLite.h): mode parsing, packet eligibility at the
// shader's own branch thresholds, and order-preserving ripple packing. The image parity lives in
// tests/render/nereid_gles_parity.cpp --mobile-lite (GLES).
#include "engine/render/NereidMobileLite.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace aiverse::render;
namespace {
int failures = 0;
void check(bool ok, const char* what) { if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); ++failures; } }
}

int main() {
    using M = NereidMobileLiteMode;
    check(parseNereidMobileLiteMode("") == M::Auto && parseNereidMobileLiteMode("auto") == M::Auto, "auto");
    check(parseNereidMobileLiteMode("1") == M::ForceOn && parseNereidMobileLiteMode("on") == M::ForceOn, "on");
    check(parseNereidMobileLiteMode("0") == M::ForceOff && parseNereidMobileLiteMode("off") == M::ForceOff, "off");
    check(parseNereidMobileLiteMode("yes") == M::Invalid, "invalid");
    check(!nereidMobileLiteRequested(M::Auto, true, false) && nereidMobileLiteRequested(M::ForceOn, true, false), "opt-in on GLES (slower on Adreno 610)");
    check(!nereidMobileLiteRequested(M::ForceOff, true, false) && !nereidMobileLiteRequested(M::Invalid, true, false), "off / invalid fail closed");
    check(!nereidMobileLiteRequested(M::ForceOn, false, false) && !nereidMobileLiteRequested(M::ForceOn, true, true), "not Vulkan/Metal, not diagnostic");

    NereidMobileLitePacket ocean; ocean.markedWater = true; ocean.foamDepth = 0.6f;
    check(nereidMobileLiteEligible(ocean), "still ocean with contact foam");
    auto p = ocean; p.markedWater = false; check(!nereidMobileLiteEligible(p), "unmarked draw");
    p = ocean; p.cascade = true; check(!nereidMobileLiteEligible(p), "cascade");
    p = ocean; p.localFlowTexture = true; check(!nereidMobileLiteEligible(p), "local flow texture");
    p = ocean; p.debugView = true; check(!nereidMobileLiteEligible(p), "debug view");
    p = ocean; p.interiorVolumes = true; check(!nereidMobileLiteEligible(p), "interior volumes");
    p = ocean; p.rapidIntensity = 0.001f; check(nereidMobileLiteEligible(p), "whitewater threshold is exclusive");
    p = ocean; p.rapidIntensity = 0.0011f; check(!nereidMobileLiteEligible(p), "whitewater");
    p = ocean; p.rapidIntensity = std::numeric_limits<float>::quiet_NaN(); check(!nereidMobileLiteEligible(p), "NaN fails closed");
    p = ocean; p.currentX = 0.3f; check(!nereidMobileLiteEligible(p), "drifting water with contact foam probes wakes");
    p.foamDepth = 0.0f; check(nereidMobileLiteEligible(p), "drift without contact foam");
    p = ocean; p.currentX = 0.006f; p.currentZ = 0.006f; check(nereidMobileLiteEligible(p), "speed below the margin");
    p = ocean; p.currentX = 0.0095f; check(!nereidMobileLiteEligible(p), "speed inside the GPU margin");

    float rings[16 * 4] = {}, shapes[16 * 4] = {};
    for (int i : {3, 9, 15}) { rings[i * 4] = float(i); rings[i * 4 + 3] = 0.1f * float(i); shapes[i * 4 + 2] = float(i); }
    rings[5 * 4] = 7.0f;   // a zero-weight event with data: dropped
    check(nereidPackActiveRipples(rings, shapes) == 3, "three active");
    check(rings[0] == 3 && rings[4] == 9 && rings[8] == 15, "order kept");
    check(shapes[2] == 3 && shapes[6] == 9 && shapes[10] == 15, "shapes follow their rings");
    bool zeroTail = true;
    for (int i = 12; i < 64; ++i) zeroTail &= rings[i] == 0.0f && shapes[i] == 0.0f;
    check(zeroTail, "tail cleared");
    float none[64] = {}, noneShapes[64] = {};
    check(nereidPackActiveRipples(none, noneShapes) == 0, "no events");
    if (failures) return 1;
    std::puts("PASS nereid mobile lite policy");
    return 0;
}
