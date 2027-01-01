// Lamps of LumaWeave: how much work a view may be, what lamps give a place, rows for the card, lamps that move. The recorded results are those of
// the C++ before.
#include "engine/render/LumaLightChoreography.h"
#include "engine/render/LumaWeaveAdaptiveBudget.h"
#include "engine/render/LumaWeaveDirectReference.h"
#include "engine/render/LumaWeaveMobileFallback.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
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
static float3 real3(double lo, double hi) {
    const float x = real(lo, hi), y = real(lo, hi), z = real(lo, hi);
    return {x, y, z};
}
static float3 unit(float3 v) { return normalize(v); }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(float4 v) { add(v.x), add(v.y), add(v.z), add(v.w); }
static void add(const std::vector<uint32_t>& v) {
    add(double(v.size()));
    for (uint32_t i : v) add(i);
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}
template <class F> static void refused(F&& f) {
    try {
        f();
        add(0);
    } catch (const std::exception& e) {
        for (const char* c = e.what(); *c; ++c) add(*c);
    }
}

static void views() {
    for (int k = 0; k < 40000; ++k) {
        const auto quality = LumaWeaveQuality(below(6));
        auto limits = LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality(chance(50) ? int(quality) : int(below(6))));
        if (chance(30)) limits.maxPixels = below(100000), limits.maxSamples = below(6), limits.maxCandidateEvaluations = below(200000000);
        if (k < 6) limits = LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality(k));
        for (double v : {double(limits.maxPixels), double(limits.maxSamples), double(limits.maxCandidateEvaluations), double(limits.maxHistoryWeight), double(limits.exact)}) add(v);
        const uint32_t size = chance(20) ? 40 : chance(5) ? 20000 : 4000;
        const uint32_t w = below(size), h = below(size);
        const size_t lamps = below(chance(50) ? 100 : 4200), near = chance(20) ? SIZE_MAX : below(600), casters = chance(20) ? SIZE_MAX : below(100);
        const auto d = LumaWeaveQualityPolicy::choose(quality, w, h, lamps, limits, near, casters);
        for (double v : {double(d.admitted), double(d.width), double(d.height), double(d.samples), double(d.downsample), double(d.worstCandidateEvaluations), double(d.maximumShadowRays), double(d.outputBytes)})
            add(v);
    }
    for (int k = 0; k < 400; ++k) {
        LumaAdaptiveSettings s;
        s.targetGpuFrameMs = real(chance(5) ? 0 : 3, 30), s.degradeRatio = real(chance(5) ? .9 : 1.01, 1.5), s.upgradeRatio = real(.3, chance(5) ? 1.1 : .99);
        s.consecutiveSlowFrames = below(12), s.consecutiveFastFrames = below(12), s.cooldownFrames = below(12);
        if (chance(3)) s.cooldownFrames = 100001;
        s.minimum = LumaWeaveQuality(below(4)), s.maximum = LumaWeaveQuality(1 + below(5));
        const auto first = LumaWeaveQuality(below(6));
        refused([&] {
            LumaWeaveAdaptiveBudget b(s, first);
            float ms = real(1, 40);
            for (int i = 0; i < 300; ++i) {
                if (chance(4)) ms = real(1, 40);
                if (chance(1)) refused([&] { b.setQuality(LumaWeaveQuality(i % 6)); });
                if (chance(1)) b.reset();
                const float now = chance(2) ? NAN : chance(2) ? -1 : ms;
                add(b.observe(now, !chance(3))), add(double(b.quality())), add(b.estimatedGpuFrameMs()), add(double(b.observations())), add(double(b.qualityChanges()));
            }
        });
    }
    expect("views", 0x0d0e4947);
}

static LumaLight lamp(uint64_t key) {
    LumaLight l;
    l.key = key;
    l.kind = LumaLightKind(below(4));
    l.position = real3(-12, 12), l.direction = unit(real3(-1, 1)), l.color = real3(0, 2);
    if (chance(5)) l.color = {0, 0, 0};
    l.radius = real(1, 14), l.intensity = chance(10) ? 0 : real(0, 30);
    l.cosOuter = real(-.4, .8), l.cosInner = chance(10) ? l.cosOuter : std::min(1.f, l.cosOuter + real(0, .3));
    l.sourceRadius = real(0, .9), l.halfLength = real(.1, 3), l.importanceBias = chance(50) ? 1 : real(.1, 64);
    l.castsShadows = !chance(20), l.contributesToGi = chance(30);
    l.shadowMode = ShadowVisibilityMode(chance(50) ? 0 : below(5));
    if (chance(40)) l.virtualShadowLifetime = 1 + below(9);
    return l;
}

struct Maps final : ShadowVisibilityProvider {
    ShadowVisibilityResult sample(const ShadowVisibilityQuery& q) const override {
        if (q.source.key % 3 == 0) return {};
        return {float(q.source.key % 5) * .25f, q.source.key % 7 ? ShadowVisibilityPath::VirtualMap : ShadowVisibilityPath::Ray};
    }
};

static void look(const LumaDirectResult& r) {
    add(r.direct), add(r.complete());
    for (size_t v : {r.stats.sourcesVisited, r.stats.candidates, r.stats.samples, r.stats.shadowRays, size_t(r.stats.fullScan), r.stats.virtualMapHits, r.stats.virtualMapMisses, r.stats.unavailableShadows})
        add(double(v));
}

static void places() {
    const Maps maps;
    for (int k = 0; k < 120; ++k) {
        LumaWeaveRegistry registry;
        std::vector<LumaLight> lamps;
        const uint32_t many = below(chance(20) ? 900 : 60);
        for (uint32_t i = 0; i < many; ++i) lamps.push_back(lamp((i + 1) * (chance(5) ? 5000000000ull : 1ull) + i * 5000000001ull * (k % 3 == 0)));
        refused([&] { registry.publish(lamps); });
        LumaWeaveClusters clusters;
        LumaClusterConfig grid;
        const float side = real(1, 6);
        grid.origin = real3(-20, -10), grid.cellSize = {side, side, side}, grid.nx = grid.ny = grid.nz = 6, grid.maxFastPerCell = 1 + below(40), grid.bounded = chance(50);
        clusters.rebuild(registry, grid);
        std::vector<GiGpuBvhTri> walls;
        for (int i = 0; i < 60; ++i) {
            const float3 a = real3(-12, 12), b = a + real3(-3, 3), c = a + real3(-3, 3);
            walls.push_back({{a.x, a.y, a.z, 0}, {b.x, b.y, b.z, 0}, {c.x, c.y, c.z, 0}, {}});
        }
        const auto solid = GiGpuBvh::fromPackedTriangles(walls);
        for (int i = 0; i < 60; ++i) {
            LumaDirectQuery q;
            q.position = !lamps.empty() && chance(10) ? lamps[0].position : real3(-14, 14);
            q.normal = chance(5) ? float3{0, 0, 0} : real3(-2, 2);
            q.randomSeed = below(1u << 30u);
            if (chance(80)) q.shadowStamp = {1, 2, chance(90) ? registry.revision() : 77, 3};
            const GiGpuBvh* b = chance(70) ? &solid : nullptr;
            const LumaWeaveClusters* c = chance(60) ? &clusters : nullptr;
            const Maps* m = chance(60) ? &maps : nullptr;
            refused([&] { look(LumaWeaveDirectReference::exact(registry, q, b, c, m)); });
            const uint32_t samples = below(chance(5) ? 70 : 20);
            refused([&] { look(LumaWeaveDirectReference::estimate(registry, q, samples, b, c, m)); });
        }
        const auto p = packLumaSources(registry, clusters);
        for (const auto& l : p.lights) {
            add(l.positionRadius), add(l.colorIntensity), add(l.directionCone), add(l.settings);
            for (uint32_t v : l.identity) add(v);
        }
        for (const auto& c : p.cells) add(c.first), add(c.count), add(c.total), add(c.flags);
        add(p.candidateIndices), add(p.uniforms.origin), add(p.uniforms.cellSize), add(double(p.totalBytes())), add(double(p.clusterGeneration));
        for (const auto& s : p.shadowSources) add(double(s.key)), add(double(s.lifetime)), add(double(s.mode));
        for (int i = 0; i < 20; ++i) {
            const float3 focus = real3(-15, 15);
            const float reach = real(chance(5) ? -1 : .1, 12);
            const size_t most = below(chance(50) ? 1025 : 20);
            refused([&] {
                const auto plan = LumaWeaveMobileFallback::plan(registry, focus, reach, most);
                for (double v : {double(plan.totalRegistered), double(plan.candidates), double(plan.dropped), plan.consideredWeight, plan.selectedWeight, double(plan.retainedImportanceFraction), double(plan.lossy)}) add(v);
                for (const auto& l : plan.selected) {
                    add(l.pos), add(l.color), add(l.dir), add(l.key);
                    for (float v : {l.radius, l.intensity, l.priority, l.halo, l.haloAlpha, l.cosOuter, l.cosInner, l.groundY, l.beam, l.rank, l.sourceRadius, l.halfLength}) add(v);
                    add(double(l.virtualShadowLifetime)), add(double(l.shadowMode));
                }
            });
        }
    }
    expect("places", 0x4a3c42c9);
}

static std::string number(double lo, double hi) {
    char out[32];
    std::snprintf(out, sizeof(out), "%.5g", double(real(lo, hi)));
    return chance(1) ? "null" : chance(1) ? "\"x\"" : out;
}
static std::string three(double lo, double hi) {
    const std::string x = number(lo, hi), y = number(lo, hi), z = number(lo, hi);
    return "[" + x + "," + y + (chance(1) ? "" : "," + z) + "]";
}
static std::string group() {
    static constexpr const char* types[] = {"lane", "orbit", "pulse", "tube", "ring"};
    const uint32_t type = chance(2) ? 4 : below(4);
    std::string g = chance(5) ? "{\"note\":1" : std::string("{\"type\":\"") + types[type] + "\"";
    if (type != 3 || chance(10)) {
        g += ",\"count\":" + std::to_string(below(chance(3) ? 5000 : 40));
        if (chance(1)) g += ".5";
    }
    if (!chance(10)) g += ",\"from\":" + three(-9, 9);
    if (!chance(10)) g += ",\"to\":" + three(-9, 9);
    if (chance(40)) g += ",\"side\":" + three(-1, 1);
    if (chance(50)) g += ",\"center\":" + three(-9, 9);
    if (chance(30)) {
        const std::string aside = number(-1, 1), up = number(-1, 1);
        g += ",\"wobble\":[" + aside + "," + up + "]";
    }
    static constexpr struct { const char* name; double lo, hi; } fields[] = {{"speed", -9, 9}, {"fade", 0, 3}, {"wobbleHz", 0, 3}, {"orbitRadius", 0, 5}, {"ringRadius", 0, 5}, {"angularSpeed", -3, 3},
        {"bob", 0, 2}, {"bobHz", 0, 3}, {"wavelength", .2, 9}, {"waveSpeed", -9, 9}, {"sharpness", .5, 9}, {"floor", 0, 1}, {"radius", .5, 5}, {"intensity", 0, 9}, {"sourceRadius", 0, .5}, {"halo", 0, 2}};
    for (const auto& f : fields)
        if (chance(45)) g += std::string(",\"") + f.name + "\":" + number(chance(1) ? -200 : f.lo, f.hi);
    if (chance(40)) g += ",\"shadows\":true";
    if (chance(50)) {
        g += ",\"colors\":[";
        for (uint32_t i = 0, n = below(6); i < n; ++i) g += (i ? "," : "") + three(0, 2);
        g += "]";
    }
    return g + "}";
}

static void shows() {
    for (int k = 0; k < 3000; ++k) {
        std::string s = "{\"namespace\":" + std::to_string(below(chance(3) ? 1 : 4000000000u));
        if (chance(30)) s += ",\"switch\":\"hall\",\"cell\":\"a \\u00e4\"";
        if (chance(30)) {
            const std::string low = three(-9, 1), high = three(0, 9);
            s += ",\"region\":{\"min\":" + low + ",\"max\":" + high + "}";
        }
        s += ",\"groups\":[";
        for (uint32_t i = 0, n = below(6); i < n; ++i) s += (i ? "," : "") + group();
        s += "]}";
        if (chance(1)) s = "null";
        refused([&] {
            const auto c = LumaLightChoreography::parse(Json::parse(s));
            add(double(c.count())), add(c.sourceNamespace), add(c.hasRegion), add(c.regionMin), add(c.regionMax), add(double(c.switchId.size())), add(double(c.cellId.size()));
            std::vector<LumaLight> lamps;
            std::vector<LumaLightChoreography::Halo> halos;
            for (int i = 0; i < 6; ++i) {
                const double t = i * i * 7.31 * real(0, 1);
                const float level = chance(20) ? 1.f : chance(3) ? NAN : real(-.1, 1.1);
                refused([&] { c.evaluate(t, level, lamps, chance(70) ? &halos : nullptr); });
            }
            for (const auto& l : lamps) {
                add(double(l.key)), add(l.position), add(l.direction), add(l.color), add(double(l.kind)), add(l.castsShadows);
                for (float v : {l.radius, l.intensity, l.cosInner, l.cosOuter, l.sourceRadius, l.halfLength, l.importanceBias}) add(v);
            }
            for (const auto& h : halos) add(h.position), add(h.color), add(h.size), add(h.alpha);
        });
    }
    expect("shows", 0x3d3f1700);
}

template <class F> static void time(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / times);
    }
    std::printf("%-40s %14.0f\n", what, best);
}

static void times() {
    std::vector<LumaLight> lamps;
    for (int i = 0; i < 1000; ++i) lamps.push_back(lamp(uint64_t(i + 1))), lamps.back().shadowMode = ShadowVisibilityMode::Auto, lamps.back().virtualShadowLifetime = 0;
    LumaWeaveRegistry registry;
    registry.publish(lamps);
    LumaWeaveClusters clusters;
    clusters.rebuild(registry, lumaFitClusterConfig(registry, 2));
    LumaWeaveClusters few;
    LumaWeaveRegistry room;
    room.publish({lamps.begin(), lamps.begin() + 30});
    few.rebuild(room, lumaFitClusterConfig(room, 1));
    double sum = 0;
    const auto limits = LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality::High);
    time("choose for a view", 100000, [&](int i) { sum += double(LumaWeaveQualityPolicy::choose(LumaWeaveQuality::High, 1920, uint32_t(1000 + i % 64), 300, limits).width); });
    LumaWeaveAdaptiveBudget pace;
    time("a frame of the pace", 100000, [&](int i) { sum += pace.observe(float(10 + i % 9), true); });
    LumaDirectQuery q;
    time("a place, 30 lamps", 20000, [&](int i) { q.position = {float(i % 9), 0, 1}, sum += double(LumaWeaveDirectReference::exact(room, q, nullptr, &few).direct.x); });
    time("the same, 4 tries", 20000, [&](int i) { q.position = {float(i % 9), 0, 1}, q.randomSeed = uint64_t(i), sum += double(LumaWeaveDirectReference::estimate(room, q, 4, nullptr, &few).direct.x); });
    time("a place, 1000 lamps", 2000, [&](int i) { q.position = {float(i % 9), 0, 1}, sum += double(LumaWeaveDirectReference::exact(registry, q).direct.x); });
    time("rows of 1000 lamps", 1000, [&](int) { sum += double(packLumaSources(registry, clusters).lights.size()); });
    time("rows of 30 lamps", 5000, [&](int) { sum += double(packLumaSources(room, few).lights.size()); });
    time("one row", 100000, [&](int i) { sum += double(packLumaGpuLight(lamps[size_t(i % 1000)]).settings.w); });
    time("keep 64 of 1000", 2000, [&](int i) { sum += LumaWeaveMobileFallback::plan(registry, {float(i % 5), 0, 0}, 9, 64).selectedWeight; });
    const auto json = Json::parse(R"({"namespace":7,"groups":[{"type":"lane","from":[0,1,0],"to":[10,1,0],"count":100,"speed":3,"radius":1.2,"wobble":[0.1,0.2],"halo":0.2},
        {"type":"orbit","center":[5,1,1],"orbitRadius":0.6,"count":50,"bob":0.3},{"type":"pulse","from":[0,3,0],"to":[10,3,0],"count":50,"wavelength":4}]})");
    const auto show = LumaLightChoreography::parse(json);
    time("read a set", 2000, [&](int) { sum += double(LumaLightChoreography::parse(json).count()); });
    std::vector<LumaLight> out;
    std::vector<LumaLightChoreography::Halo> halos;
    time("200 lamps at a time", 2000, [&](int i) { out.clear(), halos.clear(), show.evaluate(i * .016, 1, out, &halos), sum += double(out[3].intensity); });
    if (sum == 1) std::printf("\n");
}

int main() {
    if (const char* name = std::getenv("NEMI_DUMP")) dump = std::fopen(name, "wb");
    views(), places(), shows();
    if (dump) std::fclose(dump);
    if (std::getenv("NEMI_TIME")) times();
    if (!failed) std::printf("luma lights: ok\n");
    return failed;
}
