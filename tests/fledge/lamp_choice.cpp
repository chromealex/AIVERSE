// Which lamps get shadow maps (engine/render/VirtualShadowLightRegistry.h) and what a surface knows of them (VirtualShadowSurfaceLights.h): the same as
// in the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/VirtualShadowLightRegistry.h"
#include "engine/render/VirtualShadowSurfaceLights.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void put(uint32_t v) {
    for (int i = 0; i < 4; ++i, v >>= 8) gHash = (gHash ^ (v & 255)) * 16777619u;
}
static void put(float v) {
    if (v == 0) v = 0;
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    put(std::isnan(v) ? 0x7fc00000u : bits);
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
static volatile size_t gKeep;
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}

static void put(const void* p, size_t bytes) {
    for (size_t i = 0; i < bytes; i += 4) {
        float v;
        std::memcpy(&v, static_cast<const char*>(p) + i, 4);
        put(v);
    }
}
static float3 place(float size) {
    float3 v;
    v.x = some(-size, size), v.y = some(-size, size), v.z = some(-size, size);
    return v;
}
static PointLight lamp(bool wild) {
    PointLight l;
    l.pos = place(40), l.radius = some(.5f, 30), l.intensity = some(.1f, 4), l.priority = chance(200) ? some(-2, 3) : 0;
    l.color.x = some(0, 1), l.color.y = some(0, 1), l.color.z = some(0, 1);
    l.key = uint32_t(upTo(40)), l.virtualShadowLifetime = uint64_t(upTo(4)), l.rank = chance(300) ? some(0, 3) : -1;
    l.shadowMode = chance(700) ? ShadowVisibilityMode::Auto : ShadowVisibilityMode(upTo(5));
    if (chance(600)) {
        const float3 way = place(1);
        const float angle = some(5, 200);
        l.makeSpot(way, angle);
    }
    if (chance(30)) l.dir = {0, 1, 0};
    if (wild) {
        if (chance(40)) l.radius = chance(500) ? 0.f : 40000.f;
        if (chance(40)) l.pos.y = NAN;
        if (chance(40)) l.color.z = -9;
        if (chance(40)) l.intensity = INFINITY;
        if (chance(40)) l.sourceRadius = 1;
        if (chance(40)) l.dir = {};
        if (chance(40)) l.cosOuter = .3f;
        if (chance(20)) l.shadowMode = ShadowVisibilityMode(9);
        if (chance(40)) l.priority = NAN;
    }
    return l;
}
static void told(const VirtualShadowLightRegistry& r) {
    const auto& s = r.stats();
    for (const size_t v : {s.submitted, s.eligible, s.selectedLights, s.selectedFaces, s.duplicateKeys, s.invalid, s.budgetDeclined, s.retainedFaces}) put(uint32_t(v));
    const auto& set = r.projections();
    for (size_t i = 0; i < set.frame.maps.size(); ++i) {
        const auto& m = set.frame.maps[i];
        put(uint32_t(m.light)), put(uint32_t(m.lifetime)), put(uint32_t(m.projectionRevision)), put(uint32_t(m.kind)), put(uint32_t(m.face)), put(uint32_t(m.owner));
        const auto& p = set.projections[i];
        put(&p.position, 12), put(&p.forward, 12), put(&p.up, 12), put(&p.right, 12), put(p.nearPlane), put(p.farPlane), put(p.halfTangent);
    }
}
static LocalShadowRasterBank::Binding binding(const LocalShadowProjectionSet& set) {
    LocalShadowRasterBank::Binding b;
    b.atlas = {1}, b.table = {2}, b.frame = set.frame, b.frameFence = 31, b.layout = VirtualShadowAtlasLayout::make(8);
    return b;
}
static void choices() {
    gState = 41;
    int good = 0;
    for (int round = 0; round < 1500; ++round) {
        const bool wild = round % 3 == 0;
        std::vector<PointLight> list;
        for (int i = upTo(round % 5 ? 12 : 60); i > 0; --i) list.push_back(lamp(wild));
        VirtualShadowLightRegistry r;
        for (int frame = 0; frame < 6; ++frame) {
            if (chance(400) && !list.empty()) list[size_t(upTo(int(list.size())))] = lamp(wild);
            if (chance(300))
                for (auto& l : list) if (chance(200)) l.pos.x += .5f;
            const float3 eye = place(20);
            const uint64_t epoch = chance(50) ? uint64_t(upTo(3)) : 1;
            const size_t most = chance(800) ? 16 : size_t(upTo(20));
            const bool fine = chance(300) ? [&] {
                std::vector<VirtualShadowLightSource> all;
                for (const auto& l : list) {
                    const auto owner = ShadowSourceOwner(upTo(20) ? upTo(2) : 2);
                    const auto kind = VirtualShadowLightKind(upTo(20) ? l.spot() ? 1 : 2 : upTo(4));
                    all.push_back({{owner, l.key, l.virtualShadowLifetime}, kind, l.pos, l.dir, l.color, l.radius, l.intensity, l.rank, l.priority, l.cosOuter});
                }
                return r.prepareSources(all, eye, epoch, most);
            }() : r.prepare(list, eye, epoch, most);
            put(uint32_t(fine)), told(r);
            const auto& set = r.projections();
            for (const auto& l : list) {
                LocalShadowSampleUniforms u;
                put(uint32_t(localShadowPackSampling(binding(set), set, l.key, l.virtualShadowLifetime, 31, u, ShadowSourceOwner(upTo(2)))));
                put(&u, sizeof u);
            }
            std::vector<PointLight> few(list.begin(), list.begin() + std::min<long>(long(list.size()), 1 + upTo(9)));
            if (chance(200) && !few.empty()) few[0].pos.x += 1;
            LocalVsmSurfacePacket p;
            const int spot = upTo(4) - 1;
            const bool packed = packLocalVsmSurfaceLights(few, binding(set), set, 31, spot, mat4{}, 512, chance(500), frame % 2 == 0, {3}, p);
            good += packed, put(uint32_t(packed)), put(&p.uniforms, sizeof p.uniforms), put(p.atlas.id);
        }
    }
    if (good < 200) ++gFailed, std::puts("FAIL too few");
    expect("choices", 0x4e7bf8f8u);
}
static void times() {
    gState = 6;
    std::vector<PointLight> list;
    for (int i = 0; i < 200; ++i) list.push_back(lamp(false)), list.back().key = uint32_t(i + 1), list.back().virtualShadowLifetime = 1;
    VirtualShadowLightRegistry r;
    timed("choice of 200 lamps", 200, [&](int) { gKeep = r.prepare(list, {}, 1); });
    list.resize(8);
    timed("choice of 8 lamps", 2000, [&](int) { gKeep = r.prepare(list, {}, 1); });
    const auto set = r.projections();
    const auto b = binding(set);
    for (auto& l : list) l.sourceRadius = 0;
    LocalVsmSurfacePacket p;
    timed("8 lamps on a surface", 2000, [&](int) { gKeep = packLocalVsmSurfaceLights(list, b, set, 31, 0, mat4{}, 512, true, true, {3}, p); });
    LocalShadowSampleUniforms u;
    timed("the maps of one lamp", 2000, [&](int i) { gKeep = localShadowPackSampling(b, set, list[size_t(i % 8)].key, 1, 31, u); });
}
int main() {
    choices(), times();
    std::puts(gFailed ? "FAILED" : "ok");
    return gFailed != 0;
}
