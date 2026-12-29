// Grains of MACRO for a view (engine/render/Macro.h). The recorded result is that of the C++ that the Fledge code took the place of: it must not
// change with the platform.
#include "by_order.h"
#include "engine/render/Macro.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi::render;
using namespace nemi::render::macro;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static uint32_t below(uint32_t most) { return uint32_t(next() % most); }
static float part(float from, float to) { return from + (to - from) * float(below(4097)) / 4096; }
static uint32_t hash = 2166136261u;
static void add(uint64_t v, int bytes = 8) {
    for (int i = 0; i < bytes; ++i) hash = (hash ^ uint8_t(v >> (i * 8))) * 16777619u;
}
template <class... T> static void all(T... v) { (add(uint64_t(v)), ...); }
static void add(float v) {
    uint32_t bits;
    v = v == 0 ? 0 : v;
    __builtin_memcpy(&bits, &v, 4);
    add(uint64_t(bits), 4);
}

static float3 rounded(float3 v) {
    const float n = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return {v.x / n, v.y / n, v.z / n};
}

static Patch patch() {
    Patch p;
    p.surfaceId = below(80) ? 1 + below(3) * 0x123456789abcull : 0;
    p.firstCellU = below(50) ? int64_t(next()) >> below(40) : std::numeric_limits<int64_t>::max() - below(4);
    p.firstCellV = int64_t(below(3)) - 1;
    p.sideCells = below(60) ? 1u << below(12) : below(2) ? 3 : 1u << (14 + below(18));
    if (below(2)) p.origin = {part(-2, 2), part(-1, 0), part(-2, 2)};
    if (below(2)) {
        const float3 a = rounded({part(-1, 1), part(-1, 1), part(.1f, 1)});
        const float3 b = rounded(below(40) ? float3{a.z, 0, -a.x} : a);
        p.axisU = a;
        p.axisV = b;
    }
    auto& g = p.profile;
    g.seed = below(2) ? next() : below(3);
    g.layoutVersion = uint8_t(1 + below(10));
    g.cellMetres = part(.0004f, .01f);
    g.maxDiameter = g.cellMetres * part(.2f, 1);
    g.minDiameter = g.maxDiameter * part(.1f, 1);
    g.maxHeight = g.cellMetres * part(0, 1);
    g.minAspect = g.layoutVersion == 5 || g.layoutVersion == 6 ? part(.02f, .25f) : g.layoutVersion == 8 || g.layoutVersion == 9 ? 1 : part(.1f, 1);
    if (!below(60)) g.maxDiameter *= 3;
    if (!below(3)) p.maxSurfaceDisplacementMetres = part(0, .01f);
    return p;
}

static ViewConfig view() {
    ViewConfig v;
    const float3 eye{part(-1, 1), part(.01f, 1), part(-1, 1)}, to{part(-1, 1), part(-1, 0), part(-1, 1)};
    v.cameraPosition = eye;
    v.cameraForward = rounded({to.x - eye.x, to.y - eye.y, to.z - eye.z});
    v.frustumCull = below(4);
    v.clipDepthZeroToOne = below(3);
    v.orthographic = !below(5);
    if (v.frustumCull) {
        mat4 m = mat4::lookAt(eye, to, {0, 1, 0});
        for (int i = 0; i < 4; ++i) { // a simple perspective
            const float z = m.at(2, i);
            m.at(0, i) *= 1.5f;
            m.at(1, i) *= 2;
            m.at(2, i) = -1.001f * z - (i == 3 ? .01f : 0);
            m.at(3, i) = -z;
        }
        v.worldToClip = m;
    }
    v.pixelScale = v.orthographic ? part(100, 4000) : part(100, 2000);
    v.nearDepth = part(.001f, .1f);
    if (!below(3)) v.maxVisitedNodes = 1 + below(300);
    if (!below(3)) v.maxRegions = 1 + below(200);
    if (!below(3)) v.maxExplicitGrains = below(20000);
    v.maxDetail = below(4) ? DetailLevel::Macro3 : DetailLevel(below(5));
    if (!below(80)) v.pointPixels = 3;
    return v;
}

template <class Plan> static void plan(const Plan& p) {
    for (const Region& r : p.regions) all(r.u, r.v, r.side, r.representation);
    all(p.virtualGrains, p.explicitGrains, p.aggregateGrains, p.culledGrains, p.visitedNodes, p.budgetLimited);
}
static void text(const std::string& s) {
    for (const char c : s) add(uint64_t(uint8_t(c)), 1);
}

int main(int argc, char**) {
    if (std::getenv("NEMI_TIME")) {
        std::vector<ScenePatch> patches(256);
        for (uint32_t i = 0; i < 256; ++i) {
            auto& p = patches[i].patch;
            p.surfaceId = 1;
            p.firstCellU = int64_t(i % 16) * 1024;
            p.firstCellV = int64_t(i / 16) * 1024;
            p.sideCells = 1024;
            p.origin = {float(i % 16) * .512f, 0, float(i / 16) * -.512f};
        }
        ViewConfig v;
        v.cameraPosition = {4, 1, 0};
        v.cameraForward = rounded({0, -.5f, -1});
        v.frustumCull = false;
        ScenePlan s;
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < 20; ++i) planScene(patches, v, s);
        const auto middle = std::chrono::steady_clock::now();
        Grain g;
        float sum = 0;
        for (uint32_t i = 0; i < 1000000; ++i) sampleGrain(patches[0].patch, i & 1023, i >> 10, g), sum += g.diameter;
        const std::chrono::duration<double, std::milli> scene = middle - start, grains = std::chrono::steady_clock::now() - middle;
        std::printf("%u nodes %.2f ms, a grain %.0f ns (%g)\n", s.visitedNodes, scene.count() / 20, grains.count(), double(sum));
        return 0;
    }
    int good = 0, refused = 0;
    for (int n = 0; n < 20000; ++n) {
        if (argc > 1) hash = 2166136261u;
        const Patch p = patch();
        const ViewConfig v = view();
        all(validatePatch(p));
        for (int k = 0; k < 4; ++k) {
            Grain g;
            all(sampleGrain(p, below(p.sideCells + 1), below(p.sideCells + 1), g), g.hash, g.cellU, g.cellV);
            for (const float f : {g.localCentre.x, g.localCentre.y, g.localCentre.z, g.diameter, g.aspect, g.rotationRadians, g.variation}) add(f);
        }
        ViewPlan one;
        std::string error;
        const bool made = planView(p, v, one, &error);
        ++(made ? good : refused);
        plan(one), text(error);
        if (n % 4 == 0) {
            std::vector<ScenePatch> patches(below(12));
            for (auto& s : patches) {
                do s.patch = patch();
                while (below(30) && !validatePatch(s.patch));
                s.maxDetail = below(3) ? DetailLevel::Macro3 : DetailLevel(below(4));
                s.ready = below(6);
            }
            if (patches.size() > 3) patches[1].patch = patches[2].patch;
            ScenePlan scene;
            planScene(patches, v, scene, &error);
            plan(scene), text(error);
            for (const auto& c : scene.patches)
                all(c.route, c.firstRegion, c.regionCount, c.explicitGrains, c.aggregateGrains, c.culledGrains, c.visitedNodes);
        }
        if (argc > 1) std::printf("%d %08x %d %zu %s\n", n, hash, made, one.regions.size(), error.c_str());
    }
    std::printf("macro_plan: %d made, %d refused, %08x\n", good, refused, hash);
    return argc > 1 || hash == BY_ORDER(0xb18db1ebu, 0x080be71fu) ? 0 : 1;
}
