// Relief, grains, colours, points of a grain and points of a picture (engine/render/MacroSurface.h, MacroAppearance.h, MacroVirtualPoints.h,
// MacroScreen.h). The recorded result is that of the C++ that the Fledge code took the place of: it must not change with the platform.
#include "by_order.h"
#include "engine/render/MacroAnalytic.h"
#include "engine/render/MacroAppearance.h"
#include "engine/render/MacroScreen.h"
#include "engine/render/MacroSurface.h"
#include "engine/render/MacroVirtualPoints.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
static double fine(double from, double to) { return from + (to - from) * double(next() >> 34) / 1073741824.0; }
static uint32_t hash = 2166136261u;
static void add(uint64_t v, int bytes = 8) {
    for (int i = 0; i < bytes; ++i) hash = (hash ^ uint8_t(v >> (i * 8))) * 16777619u;
}
static void one(float v) {
    uint32_t bits;
    v = v == 0 ? 0 : v;
    std::memcpy(&bits, &v, 4);
    add(uint64_t(bits), 4);
}
// The sine and the cosine of the system may differ in the last bits.
static void one(double v) { one(float(v)); }
static void one(float2 v) { one(v.x), one(v.y); }
static void one(float3 v) { one(v.x), one(v.y), one(v.z); }
static void one(PointD3 v) { one(v.x), one(v.y), one(v.z); }
template <class T>
    requires std::is_integral_v<T> || std::is_enum_v<T>
static void one(T v) {
    add(uint64_t(v));
}
static void one(const Grain& g) {
    one(g.hash), one(g.cellU), one(g.cellV), one(g.localCentre);
    for (const float v : {g.diameter, g.aspect, g.rotationRadians, g.variation}) one(v);
}
template <class... T> static void all(const T&... v) { (one(v), ...); }
static void text(const std::string& s) {
    for (const char c : s) add(uint64_t(uint8_t(c)), 1);
}

static float3 rounded(float3 v) {
    const float n = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return {v.x / n, v.y / n, v.z / n};
}

static MaterialProfile material() {
    static const MicrostructurePreset names[]{MicrostructurePreset::Sand,  MicrostructurePreset::Stone,        MicrostructurePreset::Wood,
                                              MicrostructurePreset::Rust,  MicrostructurePreset::BrushedMetal, MicrostructurePreset::Snowflakes,
                                              MicrostructurePreset::Soil,  MicrostructurePreset::FineSand,     MicrostructurePreset::Fabric,
                                              MicrostructurePreset::Glass, MicrostructurePreset::PorousStone};
    MaterialProfile p = microstructurePreset(names[below(std::size(names))]);
    if (!below(6)) p.mode = MaterialMode(below(4));
    if (p.mode == MaterialMode::NormalHeight) p.heightTex = 0;
    if (!below(3)) p.maxDetail = uint8_t(1 + below(3));
    p.tileMetresU = part(.002f, .3f), p.tileMetresV = below(2) ? p.tileMetresU : part(.002f, .3f);
    p.density = below(3) ? p.density : part(0, 1);
    p.grain.seed = below(3) ? next() : 0;
    auto& a = p.appearance;
    if (below(3)) a.strength = part(0, 1);
    if (below(2)) a.chroma = part(0, 1);
    if (!below(4)) a.pattern = AppearancePattern(below(7));
    if (!below(4)) a.maxOctaves = uint8_t(1 + below(24));
    if (!below(4)) a.minScaleMetres = a.firstScaleMetres * part(.0001f, 1);
    if (!below(5)) a.persistence = part(0, 1);
    if (below(2)) a.grainMix = part(0, 1), a.grainTint = below(3) ? part(0, 1) : 1;
    if (!below(40)) a.strength = 2;
    return p;
}

static NormalHeightTile tile(bool given) {
    NormalHeightTile t;
    t.width = 2 + below(15), t.height = 2 + below(15);
    t.explicitHeight = given;
    const float bound = part(0, .0004f);
    for (uint32_t i = 0; i < t.width * t.height; ++i) {
        t.heights.push_back(part(-bound, bound));
        t.normals.push_back(rounded({part(-1, 1), part(-1, 1), part(.2f, 1)}));
    }
    if (!below(40)) t.heights.pop_back();
    if (!below(40)) t.normals[below(uint32_t(t.normals.size()))].z = -4;
    return t;
}

static void surface() {
    const MaterialProfile m = material();
    const NormalHeightTile t = tile(below(20) ? m.mode == MaterialMode::NormalHeight : below(2));
    Patch p;
    p.surfaceId = below(50);
    p.firstCellU = int64_t(next()) >> (1 + below(50));
    p.sideCells = 1u << below(6);
    p.origin = {part(-3, 3), part(-3, 3), part(-3, 3)};
    if (below(3)) p.maxSurfaceDisplacementMetres = part(0, .005f);
    const bool grains = m.mode == MaterialMode::Granular;
    all(reliefCellMetres(m, t), configureReliefPatch(m, t, p));
    all(configureGranularPatch(m, p));
    if (!below(20)) p.profile.maxHeight += 1e-5f;
    SurfaceUv uv;
    uv.originU = below(30) ? fine(0, 1) : 1, uv.originV = fine(0, 1);
    const double turn = below(3) ? 0 : fine(0, 6);
    const double c = below(3) ? 1 : 0.6, s = c == 1 ? 0 : turn > 3 ? .8 : -.8;
    uv.uPerU = c / m.tileMetresU, uv.vPerU = s / m.tileMetresV;
    uv.uPerV = -s / m.tileMetresU, uv.vPerV = c / m.tileMetresV;
    if (!below(20)) uv.uPerV *= 1.1;
    all(validateSurfaceUv(m, uv));
    all(p.profile.cellMetres, p.profile.minDiameter, p.profile.layoutVersion, p.profile.maxHeight, p.maxSurfaceDisplacementMetres);
    Region r;
    r.side = below(12) ? 1u << below(6) : below(20);
    if (below(20)) r.side = std::min(r.side, p.sideCells);
    r.u = r.side ? below(p.sideCells / r.side + 1) * r.side : 0;
    r.v = r.side && r.side <= p.sideCells ? below(p.sideCells / r.side) * r.side : below(4);
    if (r.u == p.sideCells && below(10)) r.u = 0;
    r.representation = below(12) ? Representation(1 + below(m.maxDetail)) : Representation(below(5));
    SurfaceBudget budget;
    if (!below(8)) budget.maxGrainCandidates = budget.maxReliefCells = below(300);
    std::string error;
    std::vector<ReliefCell> cells;
    all(buildReliefCells(p, m, t, uv, r, budget, cells, &error));
    text(error);
    for (const auto& k : cells) all(k.u, k.v, k.heights[0], k.heights[1], k.heights[2], k.heights[3], k.textureNormal, k.uvCentre);
    std::vector<SurfaceGrain> made;
    all(buildGranularRegion(p, m, t, uv, r, budget, made, &error));
    text(error);
    for (const auto& k : made) all(k.grain, k.textureNormal, k.uv);
    if (grains) {
        MaterialGrainSample one;
        all(sampleMaterialGrain(m, p, below(p.sideCells + 1), below(p.sideCells), t, {part(-3, 3), part(-3, 3)}, one), one.grain, one.tangentNormal);
    }
    all(surfaceToWorld(p, {part(-1, 1), part(-1, 1), part(-1, 1)}));
}

static void colour() {
    const MaterialProfile m = material();
    for (int i = 0; i < 4; ++i) {
        AppearanceSample s;
        s.baseLinear = {part(0, 1), part(0, 1), below(60) ? part(0, 1) : 1.5f};
        s.domainKey = below(3) ? next() : below(3);
        const double wide = below(20) ? .5 : 1e9;
        s.uMetres = fine(-wide, wide), s.vMetres = fine(-wide, wide);
        s.footprintMetres = m.appearance.firstScaleMetres * std::ldexp(fine(.5, 1), int(below(24)) - 20) * (below(30) ? 1 : 0);
        s.mask = below(3) ? 1 : part(0, 1);
        s.detail = below(3) ? DetailLevel::Macro3 : DetailLevel(below(5));
        AppearanceResult r;
        all(evaluateAppearance(m, s, r), r.baseLinear, r.evaluatedBands, r.precisionLimited);
        AnalyticHit hit;
        hit.hit = below(10);
        hit.cellU = int32_t(next()), hit.cellV = int32_t(below(9)) - 4;
        hit.localMetres = {part(-.001f, .001f), part(-.001f, .001f)};
        hit.localFootprintMetres = below(30) ? float(s.footprintMetres) : -1;
        hit.visibility = below(3) ? 1 : part(0, 1);
        all(evaluateGrainAppearance(m, s, hit, r), r.baseLinear, r.evaluatedBands, r.precisionLimited);
    }
}

static void points() {
    PointShape s{part(.0001f, .001f), part(.0001f, .001f), part(.0001f, .001f), below(3) ? 0 : fine(-7, 7)};
    if (!below(50)) s.radiusU = 0;
    PointCell c{below(7), below(26), 0, 0};
    c.u = below(1u << std::min(c.level, 24u)) + (below(30) ? 0 : 99999999), c.v = below(1u << std::min(c.level, 24u));
    VirtualPoint at;
    all(sampleVirtualPoint(s, c, at), at.offset, at.normal, virtualPointCount(c.level));
    PointView v;
    v.eye = {fine(-.0004, .0004), fine(-.0004, .0004), fine(.0004, .003)};
    if (below(2)) { // from another side
        std::swap(v.eye.x, v.eye.z);
        v.forward = {-1, 0, 0}, v.right = {0, 0, -1};
    }
    v.orthographic = !below(4);
    v.halfX = v.orthographic ? fine(.0002, .002) : fine(.1, 1), v.halfY = v.halfX * fine(.3, 1);
    v.viewportWidth = 16 + below(500), v.viewportHeight = 16 + below(500);
    v.targetPixels = fine(1, 40);
    if (!below(3)) v.maxDepth = below(9);
    if (!below(3)) v.maxPoints = 6 + below(500);
    if (!below(3)) v.maxVisitedNodes = 6 + below(2000);
    if (!below(4)) v.minSpacingMetres = fine(1e-6, 1e-4);
    if (!below(40)) v.up = {0, 1, 1};
    VirtualPointPlan p;
    std::string error;
    all(planVirtualPoints(s, v, p, &error));
    text(error);
    for (const auto& k : p.frontier) all(k.face, k.level, k.u, k.v);
    all(p.logicalPointsAtMaxDepth, p.visitedNodes, p.culledNodes, p.budgetLimited, p.scaleLimited);
}

static void picture() {
    ScreenConfig c;
    c.width = 1 + below(200), c.height = 1 + below(200);
    if (!below(60)) c.width = 16385 * below(2);
    c.detail = DetailLevel(below(16) ? 1 + below(3) : below(5));
    if (!below(3)) c.samplesPerAxis = below(6);
    if (!below(3)) c.sampleBudget = below(60000);
    c.clipDepthZeroToOne = below(3);
    ScreenGrid g;
    all(makeScreenGrid(c, g), g.width, g.height, g.columns, g.rows, g.stridePixels, g.samplesPerAxis, g.detail, g.sampleCount, g.budgetLimited,
        g.clipDepthZeroToOne);
    if (!below(50)) ++g.columns;
    ScreenSurfaceVertex v[3];
    const float side = below(2) ? 1 : -1;
    const float grid = float(1 + below(64));
    for (auto& k : v) {
        k.position = {part(-3, 3), part(-3, 3), part(-3, 3)};
        k.normal = rounded({part(-1, 1), part(-1, 1), part(.1f, 1)});
        k.tangent = {part(.2f, 1), part(-1, 1), part(-1, 1), side};
        k.uv = {part(-3, 3), part(-3, 3)};
        const float w = below(2) ? 1 : part(.1f, 3);
        k.clip = {std::round(part(-2, 2) * grid) / grid * w, std::round(part(-2, 2) * grid) / grid * w, part(-.1f, 1) * w, w};
    }
    if (!below(50)) v[1].tangent.w = 0;
    if (!below(50)) v[2].clip.w = 0;
    for (int i = 0; i < 6; ++i) {
        ScreenLocation p;
        all(screenLocation(g, g.sampleCount ? next() % (g.sampleCount + below(30) / 29) : 0, p), p.x, p.y, p.halfWidth, p.halfHeight);
        VisibleSurfaceSample s;
        const bool there = sampleProjectedTriangle(g, p, v, s);
        all(there, s.position, s.normal, s.tangent, s.bitangent, s.uv, s.dPositionDx, s.dPositionDy, s.depth01);
        ScreenPoint q;
        const float3 n = rounded({part(-1, 1), part(-1, 1), part(below(20) ? .1f : -1, 1)});
        all(makeScreenPoint(g, p, s, n, part(-.1f, .1f), q), q.position, q.normal, q.uv, q.halfAxisX, q.halfAxisY, q.detail);
    }
}

template <class F> static void timed(const char* name, int count, F f) {
    double best = 1e9;
    for (int k = 0; k < 5; ++k) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        const std::chrono::duration<double, std::nano> d = std::chrono::steady_clock::now() - start;
        best = std::min(best, d.count() / count);
    }
    std::printf("%s %.0f ns\n", name, best);
}

int main(int argc, char**) {
    if (std::getenv("NEMI_TIME")) {
        const MaterialProfile sand = microstructurePreset(MicrostructurePreset::Sand);
        NormalHeightTile t = tile(false);
        while (t.heights.size() != size_t(t.width) * t.height || t.normals.size() != t.heights.size()) t = tile(false);
        for (auto& n : t.normals) n = {0, 0, 1};
        for (auto& h : t.heights) h *= .1f;
        Patch p;
        p.surfaceId = 1, p.sideCells = 64;
        configureGranularPatch(sand, p);
        SurfaceUv uv;
        uv.uPerU = 1 / double(sand.tileMetresU), uv.vPerV = 1 / double(sand.tileMetresV);
        std::vector<SurfaceGrain> grains;
        timed("64 x 64 grains", 50, [&](int) { buildGranularRegion(p, sand, t, uv, {0, 0, 64, Representation::Analytic}, {}, grains); });
        MaterialProfile relief = sand;
        relief.mode = MaterialMode::Normal;
        Patch q = p;
        configureReliefPatch(relief, t, q);
        std::vector<ReliefCell> cells;
        timed("64 x 64 cells", 50, [&](int) { buildReliefCells(q, relief, t, uv, {0, 0, 64, Representation::Analytic}, {}, cells); });
        AppearanceSample s;
        s.footprintMetres = 1e-5;
        AppearanceResult r;
        float sum = 0;
        timed("a colour", 20000, [&](int i) { s.uMetres = i * 1e-5, evaluateAppearance(sand, s, r), sum += r.baseLinear.x; });
        AnalyticHit hit;
        hit.hit = true, hit.visibility = 1, hit.localFootprintMetres = 1e-5f;
        timed("a grain's colour", 20000, [&](int i) { hit.cellU = i, evaluateGrainAppearance(sand, s, hit, r), sum += r.baseLinear.x; });
        PointView v;
        v.eye = {0, 0, .002};
        VirtualPointPlan plan;
        timed("points of a grain", 20, [&](int) { planVirtualPoints({}, v, plan); });
        ScreenGrid g;
        makeScreenGrid({}, g);
        ScreenSurfaceVertex w[3];
        w[0].clip = {-1, -1, .5f, 1}, w[1].clip = {3, -1, .5f, 1}, w[2].clip = {-1, 3, .5f, 1};
        VisibleSurfaceSample f;
        ScreenPoint o;
        timed("a point of a picture", 20000, [&](int i) {
            ScreenLocation l;
            screenLocation(g, uint64_t(i) * 7, l), sampleProjectedTriangle(g, l, w, f), makeScreenPoint(g, l, f, {0, 0, 1}, 0, o);
            sum += o.uv.x;
        });
        std::printf("%zu grains, %zu cells, %zu points %g\n", grains.size(), cells.size(), plan.frontier.size(), double(sum));
        return 0;
    }
    void (*const parts[])(){surface, colour, points, picture};
    for (int n = 0; n < 20000; ++n) {
        if (argc > 1) hash = 2166136261u;
        for (int k = 0; k < 4; ++k) {
            if (k == 2 && n % 8) continue;
            parts[k]();
            if (argc > 1) std::printf("%d.%d %08x\n", n, k, hash);
        }
    }
    std::printf("macro_detail: %08x\n", hash);
    return argc > 1 || hash == BY_ORDER(0xcfd76df6u, 0x9d2b9699u) ? 0 : 1;
}
