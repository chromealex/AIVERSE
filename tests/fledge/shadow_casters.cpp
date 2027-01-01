// What throws shadows: the casters of a frame and what changed among them, the leaves of STRATA models that a page draws
// (engine/render/SunShadowCasterPages.h, SunShadowStrataLeaves.h, VirtualShadowLocalCasterPages.h). The recorded results are those of the
// C++ before.
#include "engine/render/VirtualShadowLocalCasterPages.h"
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
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}


static constexpr float kBad = std::numeric_limits<float>::quiet_NaN();
static uint32_t odd(uint32_t v) { return chance(50) ? v + 1 + below(3) : below(2) ? 0u : 0xfffffff0u + below(16); }
static float3 place(double r) { const float x = real(-r, r), y = real(-r, r), z = real(-r, r); return {x, y, z}; }
static SunVsmWorldBounds box(double r, double s) {
    const float3 a = place(r);
    const float x = real(0, s), y = real(0, s), z = real(0, s);
    return {a, a + float3{x, y, z}};
}
static mat4 way(bool moved) {
    const float turn = real(-3, 3), size = chance(20) ? real(.1, 4) : 1.f;
    mat4 m = mat4::translate(moved ? place(40) : float3{}) * (mat4::rotateY(turn) * mat4::scale({size, size, size}));
    if (chance(2)) {
        const uint32_t at = below(16);
        m.m[at] = chance(50) ? kBad : 2.f;
    }
    return m;
}
static SunVsmProjection sun(uint64_t revision) {
    SunVsmProjectionTracker t;
    float3 d = place(1);
    d.y = std::abs(d.y) + .1f;
    t.update(d, {{-200, -200, -200}, {200, 200, 200}}, revision);
    return t.projection();
}
static LocalShadowProjection lamp(uint64_t light, int side) {
    LocalShadowProjection p;
    const bool point = side >= 0;
    VirtualShadowMapIdentity id{light, 1, 1, point ? VirtualShadowLightKind::Point : VirtualShadowLightKind::Spot, uint8_t(point ? side : 0)};
    const float3 at = place(20);
    const float3 to = place(1);
    const float reach = real(5, 60);
    if (point) localShadowPointProjection(id, at, .05f, reach, p);
    else localShadowSpotProjection(id, at, to, .6f, .05f, reach, p);
    return p;
}
static LocalShadowProjectionSet lampSet() {
    LocalShadowProjectionSet s;
    size_t n = 0;
    for (uint32_t k = 1 + below(4); k > 0; --k) {
        if (chance(40) && n + 6 <= s.projections.size()) {
            const uint64_t before = state;
            for (int side = 0; side < 6; ++side) state = before, s.projections[n++] = lamp(k, side);
        } else if (n < s.projections.size()) s.projections[n++] = lamp(k, -1);
    }
    for (size_t i = 0; i < n; ++i) s.frame.maps[i] = s.projections[i].map;
    return s;
}
static void add(const SunVsmBounds& b) { add(b.minX), add(b.minY), add(b.maxX), add(b.maxY); }
static void add(const std::vector<SunVsmStrataPageRange>& v) {
    add(double(v.size()));
    for (const auto& r : v) add(r.firstIndex), add(r.indexCount);
}

// ---- leaves

struct Cooked {
    strata::Asset asset;
    std::vector<uint32_t> model;
    std::vector<ModelVertex> vertices;
};

static Cooked cooked(uint32_t groups) {
    Cooked c;
    const uint32_t count = 3 + below(60);
    c.vertices.resize(count);
    for (auto& v : c.vertices) v.pos = place(8);
    auto& a = c.asset;
    a.nodes.resize(1 + groups);
    a.bounds.resize(1 + groups);
    a.roots = {0};
    const auto fill = [&](size_t n, uint32_t triangles) {
        auto& node = a.nodes[n];
        node.firstIndex = uint32_t(a.indices.size());
        node.indexCount = triangles * 3;
        node.resident = true;
        float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
        for (uint32_t i = 0; i < triangles * 3; ++i) {
            const uint32_t v = below(count);
            a.indices.push_back(v);
            lo = min3(lo, c.vertices[v].pos), hi = max3(hi, c.vertices[v].pos);
        }
        a.bounds[n] = {{lo.x, lo.y, lo.z}, {hi.x, hi.y, hi.z}};
    };
    for (size_t n = 1; n <= groups; ++n) fill(n, 1 + below(9));
    if (chance(20) && a.indices.size() >= 6) std::copy_n(a.indices.begin(), 3, a.indices.end() - 3), a.bounds.back() = {{-8, -8, -8}, {8, 8, 8}};
    std::vector<uint32_t> order(a.indices.size() / 3);
    for (uint32_t i = 0; i < order.size(); ++i) order[i] = i;
    for (size_t i = order.size(); i > 1; --i) std::swap(order[i - 1], order[below(uint32_t(i))]);
    for (const uint32_t t : order) {
        const uint32_t r = below(3);
        for (uint32_t k = 0; k < 3; ++k) c.model.push_back(a.indices[3 * t + (k + r) % 3]);
    }
    a.nodes[0].firstChild = 1;
    a.nodes[0].childCount = groups;
    const size_t leaves = a.indices.size();
    fill(0, 1 + below(9));
    if (chance(80)) for (size_t i = leaves; i < a.indices.size(); ++i) a.indices[i] = c.model[below(uint32_t(c.model.size()))];
    if (chance(80)) a.bounds[0] = {{-8, -8, -8}, {8, 8, 8}};
    return c;
}

static void spoil(Cooked& c) {
    auto& a = c.asset;
    const size_t n = below(uint32_t(a.nodes.size()));
    const uint32_t i = below(uint32_t(a.indices.size()));
    const uint32_t m = below(uint32_t(c.model.size()));
    switch (below(13)) {
    case 0: std::swap(c.model[m / 3 * 3], c.model[m / 3 * 3 + 1]); break;
    case 1: a.indices[i] = below(uint32_t(c.vertices.size()) + 2); break;
    case 2: a.bounds[n].max[below(3)] -= .5f; break;
    case 3: a.bounds[n].min[below(3)] = kBad; break;
    case 4: a.nodes[n].resident = false; break;
    case 5: a.nodes[n].firstIndex = odd(a.nodes[n].firstIndex); break;
    case 6: a.nodes[n].indexCount = odd(a.nodes[n].indexCount); break;
    case 7: c.model.resize(c.model.size() - 3); break;
    case 8: c.model[m] = below(uint32_t(c.vertices.size()) + 2); break;
    case 9: c.vertices[below(uint32_t(c.vertices.size()))].pos.y = kBad; break;
    case 10: a.bounds.pop_back(); break;
    case 11: a.roots.push_back(below(3)); break;
    default: c.model.insert(c.model.end(), {0, 1, 2}); break;
    }
}

static void proofs() {
    int good = 0, fitting = 0;
    for (int i = 0; i < 20000; ++i) {
        Cooked c = cooked(1 + below(chance(5) ? 200 : 12));
        if (chance(40)) spoil(c);
        std::vector<SunVsmStrataLeaf> leaves(3);
        const bool ok = sunVsmBuildStrataLeaves(c.asset, c.model, c.vertices, leaves);
        good += ok;
        add(ok), add(double(leaves.size()));
        for (const auto& l : leaves) add(l.firstIndex), add(l.indexCount), add(l.node), add(l.local.lo), add(l.local.hi);
        if (!ok) continue; // only then the parents are looked at
        size_t budget = chance(10) ? below(30) : 1000;
        const bool fits = sunVsmStrataParentsFit(c.asset, c.model, c.vertices, budget);
        fitting += fits;
        add(fits), add(double(budget));
    }
    add(good), add(fitting);
    expect("the leaves of a tree", taken("proofs"), 0xcc1f6aea);
}

static std::vector<SunVsmStrataLeaf> leaves(uint32_t count) {
    std::vector<SunVsmStrataLeaf> out;
    uint32_t first = below(4) * 3;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t n = 3 * (1 + below(40));
        const auto b = box(30, chance(10) ? 20 : 2);
        out.push_back({first, n, b, below(1000)});
        first += n + (chance(20) ? 3 * below(5) : 0);
    }
    if (count && chance(6)) {
        auto& l = out[below(count)];
        switch (below(5)) {
        case 0: l.indexCount = odd(l.indexCount); break;
        case 1: l.firstIndex = odd(l.firstIndex); break;
        case 2: l.local.lo.x = kBad; break;
        case 3: l.local.hi.z = -9000; break;
        default: l.node = strata::invalidNode; break;
        }
    }
    return out;
}

static void sunLeaves() {
    int filled = 0;
    for (int i = 0; i < 6000; ++i) {
        const auto list = leaves(chance(10) ? 100 + below(600) : below(30));
        const mat4 m = way(true);
        const auto p = sun(1);
        std::vector<SunVsmBounds> where(2);
        const bool ok = sunVsmProjectStrataLeaves(list, m, p, where);
        add(ok), add(double(where.size()));
        for (const auto& b : where) add(b);
        if (!ok) where.assign(list.size(), {0, 0, 1, 1});
        if (!where.empty() && chance(4)) where[below(uint32_t(where.size()))].maxX = chance(50) ? -1e9 : std::numeric_limits<double>::infinity();
        const float3 eye = place(30);
        const auto f = p.frameAt(eye);
        SunVsmStrataPageTree tree;
        add(tree.build(list, where)), add(tree.valid());
        std::vector<SunVsmRequest> pages;
        for (int k = 0; k < 12; ++k) {
            const float3 at = where.empty() || chance(20) ? place(60) : float3{};
            SunVsmPage page = f.pageAt(at.x, at.y, int(below(8)));
            if (!where.empty() && at.x == 0) {
                const auto& b = where[below(uint32_t(where.size()))];
                page = f.pageAt(b.minX, b.minY, int(below(8)));
            }
            if (page.valid()) pages.push_back({page, 1});
            std::vector<SunVsmStrataPageRange> out(1);
            add(sunVsmSelectStrataPageRanges(list, where, page, out));
            filled += !out.empty();
            add(out);
            size_t visits = 9;
            const size_t most = chance(20) ? below(40) : 9000;
            add(tree.select(list, where, page, out, visits, most)), add(double(visits));
            add(out);
        }
        for (uint32_t k = below(40); k > 0; --k) if (!pages.empty()) pages.push_back(pages[below(uint32_t(pages.size()))]);
        if (chance(10)) pages.push_back({{3, 100000, 1}, 2}), std::swap(pages.back(), pages.front());
        size_t left = chance(20) ? below(300) : 100000;
        const size_t most = chance(20) ? below(9) : 1000;
        std::vector<SunVsmStrataDemandHit> hits(1);
        add(sunVsmCollectStrataDemandHits(list, where, pages, f, left, most, hits)), add(double(left)), add(double(hits.size()));
        for (const auto& h : hits) add(h.node), add(h.priority);
    }
    add(filled);
    expect("leaves in pages of the sun", taken("sunLeaves"), 0x00480a21);
}

static int coverage(const LocalVsmStrataProjection::Leaf& l) {
    return int(l.coverage());
}

static void lampLeaves() {
    for (int i = 0; i < 12000; ++i) {
        const auto list = leaves(chance(10) ? 100 + below(200) : below(30));
        const mat4 m = way(false);
        const auto p = lamp(1, chance(50) ? int(below(6)) : -1);
        LocalVsmStrataProjection where;
        const bool ok = localVsmProjectStrataLeaves(list, m, p, where);
        add(ok), add(double(where.leaves.size()));
        for (const auto& l : where.leaves) add(coverage(l)), add(l.bounds.minX), add(l.bounds.minY), add(l.bounds.maxX), add(l.bounds.maxY);
        size_t left = chance(20) ? below(200) : 10000;
        LocalShadowFrame f;
        f.maps[2] = p.map;
        for (int k = 0; k < 6; ++k) {
            const float u = real(-.02, 1.02), v = real(0, 1);
            LocalShadowPage page = f.pageAt(2, u, v);
            if (chance(3)) page.map.projectionRevision++;
            std::vector<SunVsmStrataPageRange> out(1);
            add(localVsmSelectStrataPageRanges(list, where, page, left, out)), add(double(left)), add(out);
        }
    }
    expect("leaves in pages of lamps", taken("lampLeaves"), 0x6c819e9c);
}

static void ranges() {
    int good = 0;
    for (int i = 0; i < 60000; ++i) {
        auto list = std::make_shared<std::vector<SunVsmStrataLeaf>>(leaves(1 + below(20)));
        SunVsmStrataBinding b;
        b.index = {chance(3) ? 0u : 4u};
        b.firstIndex = chance(5) ? 0xfffffff0u : below(1000) * 3;
        b.leaves = list;
        const auto epoch = std::make_shared<const uint8_t>(uint8_t(0));
        if (chance(60)) {
            auto held = std::make_shared<std::vector<SunVsmStrataPageRange>>();
            uint32_t at = below(100) * 3;
            for (const auto& l : *list) {
                held->push_back({at, chance(4) ? 0 : l.indexCount});
                at = chance(30) ? below(5000) * 3 : at + l.indexCount;
            }
            if (chance(3)) held->pop_back();
            b.residentRanges = held;
            if (chance(97)) b.residencyEpoch = epoch;
        }
        std::vector<SunVsmStrataPageRange> asked;
        for (size_t k = 0; k < list->size(); ++k) {
            if (chance(40)) continue;
            uint32_t n = (*list)[k].indexCount;
            const uint32_t first = (*list)[k].firstIndex;
            while (k + 1 < list->size() && chance(50) && (*list)[k + 1].firstIndex == first + n) n += (*list)[++k].indexCount;
            asked.push_back({chance(1) ? first + 3 : first, chance(1) ? n - 3 : n});
        }
        std::vector<SunVsmStrataPageRange> out(1);
        const bool ok = chance(20) ? sunVsmResolveStrataRanges(b, asked, out, 1 + below(4)) : sunVsmResolveStrataRanges(b, asked, out);
        good += ok;
        add(ok), add(out);
    }
    add(good);
    expect("ranges of the graphics card", taken("ranges"), 0x4198096a);
}

// ---- casters

static std::shared_ptr<SunVsmAnimationPacket> packet(int kind) {
    auto p = std::make_shared<SunVsmAnimationPacket>();
    if (kind == 0 || kind == 5) {
        p->skin = true;
        for (int i = 0; i < 24; ++i) p->joints[size_t(i)] = real(-2, 2);
    }
    if (kind == 1 || kind == 5) {
        p->morph = true;
        p->morphTexture = {1 + below(3)};
        const uint32_t shapes = 1 + below(64);
        uint32_t used = 0;
        for (uint32_t s = 0; s < shapes; ++s) if (chance(30) || (!used && s + 1 == shapes)) {
            p->weights[used] = real(.1, 1);
            p->weights[kMaxMorphTargets + used] = float(s);
            ++used;
        }
        p->weights[128] = float(below(1000)), p->weights[129] = float(below(100)), p->weights[130] = float(1 + below(5000));
        p->weights[131] = float(shapes), p->weights[132] = float(1 + below(100)), p->weights[133] = float(used);
    }
    if (kind == 2) {
        p->baked = true;
        p->bakedTexture = {1 + below(2)};
        p->bakedJoints = 1 + below(2), p->bakedRows = 8, p->bakedPaletteCount = 1 + below(2);
        p->bakedPalette[1] = p->bakedPaletteCount > 1 && p->bakedJoints > 1 ? float(below(2)) : 0.f;
        const float a = float(below(8)), b = float(below(8)), mix = real(0, 1);
        p->bakedSample = {a, b, mix, 0};
    }
    if (kind == 3) {
        p->windRig = true;
        const uint32_t a = 1 + below(2), b = 1 + below(2);
        p->windTextures = {gfx::TextureHandle{a}, gfx::TextureHandle{b}};
        p->windHeights = {int(1 + below(2)), 2};
    }
    if (kind == 4) p->canopyWind = true, p->canopyVariant = uint8_t(below(3));
    if (kind == 3 || kind == 4) {
        const float x = real(-1, 1), z = real(-1, 1), phase = real(0, 6), gust = real(0, 1);
        p->windParameters = {x, z, phase, gust};
    }
    return p;
}

static void spoil(SunVsmAnimationPacket& p) {
    const float v = chance(30) ? kBad : chance(50) ? real(-3, 3) : float(below(20));
    const uint32_t two = below(2);
    switch (below(20)) {
    case 0: p.skin = !p.skin; break;
    case 1: p.morph = !p.morph; break;
    case 2: p.baked = !p.baked; break;
    case 3: p.windRig = !p.windRig; break;
    case 4: p.canopyWind = !p.canopyWind; break;
    case 5: p.canopyVariant = uint8_t(below(5)); break;
    case 6: p.morphTexture = {below(2)}; break;
    case 7: p.bakedTexture = {below(2)}; break;
    case 8: p.windTextures[two] = {below(2)}; break;
    case 9: p.windHeights[two] = int(below(5000)) - 10; break;
    case 10: p.windParameters[below(4)] = v; break;
    case 11: p.bakedJoints = below(800); break;
    case 12: p.bakedRows = odd(p.bakedRows); break;
    case 13: p.bakedPaletteCount = below(100); break;
    case 14: p.bakedSample[below(4)] = v; break;
    case 15: p.bakedPalette[below(80)] = v; break;
    case 16: p.joints[below(960)] = v; break;
    case 17: p.weights[below(136)] = v; break;
    case 18: p.weights[132 + two] = chance(50) ? v : real(0, 2e7); break;
    default: p.weights[130 + two] = float(1 + below(70)); break;
    }
}

static SunVsmCasterDraw caster(uint64_t instance) {
    SunVsmCasterDraw d;
    d.vertex = {1 + below(3)}, d.index = {1 + below(2)};
    d.firstIndex = below(3) * 30, d.indexCount = 3 * (1 + below(3));
    d.geometryRevision = 1 + below(2), d.materialRevision = 1, d.instance = instance;
    const uint32_t kind = below(10);
    const auto b = box(3, 2);
    const float3 at = place(60);
    const mat4 m = mat4::translate(at) * mat4::rotateY(chance(50) ? 0.f : 1.f);
    if (kind < 3) d.staticCaster = chance(70), d.doubleSided = chance(20), d.baseVertex = below(3);
    if (kind == 3) {
        d.layout = SunVsmCasterLayout::Terrain;
        d.staticCaster = d.terrainFixedBase = chance(50);
        d.sourceGeneration = 1 + below(3), d.terrainFence = 5, d.terrainVertexCount = 9, d.firstIndex = 0;
        const float3 e = place(20);
        d.terrainMorph = {e.x, e.y, e.z, 10, 20};
        if (d.terrainFixedBase) d.terrainMorph = {0, 0, 0, 1e9f, 2e9f};
    }
    if (kind > 3) {
        d.layout = SunVsmCasterLayout::Model;
        d.sourceGeneration = 1 + below(2), d.node = below(3), d.primitive = below(2);
    }
    if (kind > 5) {
        const int move = kind > 7 ? 2 + int(below(2)) : int(below(6));
        d.animation = packet(move);
        d.animationRevision = 1, d.animationPipeline = {3};
        if (move != 4 && chance(80)) d.animationInstancedPipeline = {4};
        if (move == 0 && chance(30)) d.vertexStreamRevision = 2, d.vertexStreamCount = 8, d.animationInstancedPipeline = {};
        if (move == 4) d.alphaEpoch = 1;
    } else if (kind == 5) d.vertexStreamRevision = 1 + below(3), d.vertexStreamCount = 8;
    if (kind > 3 && chance(15)) d.alphaEpoch = 1 + below(2);
    if (d.alphaEpoch) {
        d.alphaBase = {1 + below(2)}, d.alphaCoverage = {below(2)}, d.alphaPipeline = {3};
        d.alphaU2[0] = 1, d.alphaU2[12] = float(below(3)) * .25f;
    }
    if (kind == 3) sunVsmSetCasterTransform(d, mat4{}, b.lo, b.hi);
    else sunVsmSetCasterTransform(d, m, b.lo, b.hi);
    return d;
}

static void spoil(SunVsmCasterDraw& d) {
    const uint32_t at = below(80);
    switch (below(34)) {
    case 0: d.vertex = {}; break;
    case 1: d.index = {}; break;
    case 2: d.indexCount = odd(d.indexCount); break;
    case 3: d.firstIndex = odd(d.firstIndex); break;
    case 4: d.baseVertex = odd(d.baseVertex); break;
    case 5: d.geometryRevision = 0; break;
    case 6: d.materialRevision = 0; break;
    case 7: d.sourceGeneration = 0; break;
    case 8: d.vertexStreamRevision = below(2); break;
    case 9: d.vertexStreamCount = below(2); break;
    case 10: d.animationRevision = below(2); break;
    case 11: d.animation = chance(50) ? nullptr : packet(int(below(6))); break;
    case 12: d.animationPipeline = {below(4)}; break;
    case 13: d.animationInstancedPipeline = {below(2)}; break;
    case 14: d.layout = SunVsmCasterLayout(below(3)); break;
    case 15: d.staticCaster = !d.staticCaster; break;
    case 16: d.terrainVertexCount = below(2); break;
    case 17: d.terrainFence = below(2); break;
    case 18: d.terrainMorph[at % 5] = chance(30) ? kBad : real(-9, 30); break;
    case 19: d.terrainFixedBase = !d.terrainFixedBase; break;
    case 20: d.alphaEpoch = below(3); break;
    case 21: d.alphaBase = {below(2)}; break;
    case 22: d.alphaCoverage = {below(3)}; break;
    case 23: d.alphaPipeline = {below(4)}; break;
    case 24: d.alphaU2[at % 40] = chance(30) ? kBad : real(0, 1); break;
    case 25: d.world[at % 16] = chance(30) ? kBad : real(-2, 2); break;
    case 26: d.worldBox[at % 6] = chance(30) ? kBad : real(-200, 200); break;
    case 27: d.strataLeaves.index = {1}, d.strataLeaves.leaves = std::make_shared<std::vector<SunVsmStrataLeaf>>(2); break;
    case 28: d.instance += 1; break;
    case 29: d.node += 1; break;
    case 30: d.primitive += 1; break;
    case 31: d.doubleSided = !d.doubleSided; break;
    default:
        if (d.animation) {
            auto p = std::make_shared<SunVsmAnimationPacket>(*d.animation);
            spoil(*p);
            d.animation = p;
        }
    }
}

static void records() {
    int good = 0, pairs = 0, batches = 0;
    for (int i = 0; i < 60000; ++i) {
        SunVsmCasterDraw a = caster(below(3));
        const auto wide = box(9000, 9000);
        SunVsmWorldBounds inner = box(100, 100);
        if (chance(50)) inner = {wide.lo + float3{1, 1, 1}, wide.hi};
        if (chance(5)) inner.lo.y = kBad;
        add(sunVsmContainsBounds(wide, inner));
        SunVsmCasterDraw b = chance(30) ? caster(below(3)) : a;
        for (uint32_t k = chance(20) ? 0 : 1 + below(2); k > 0; --k) spoil(b);
        const bool x = a.valid(), y = b.valid();
        good += y;
        add(x), add(y), add(sunVsmBatchableAnimation(b));
        if (x && y) {
            const bool less = a < b, more = b < a, both = sunVsmCompatibleAnimationBatch(a, b);
            pairs += less || more, batches += both;
            add(less), add(more), add(both);
        }
        if (b.animation) add(b.animation->valid());
        const mat4 m = way(true);
        const auto l = chance(5) ? inner : box(5, 5);
        add(sunVsmSetCasterTransform(b, m, l.lo, l.hi));
        for (float v : b.worldBox) add(v);
    }
    add(good), add(pairs), add(batches);
    expect("casters", taken("records"), 0x0be1e288);
}

static void add(const SunVsmCasterDraw& d) {
    add(double(d.vertex.id)), add(double(d.index.id)), add(double(d.firstIndex)), add(double(d.indexCount)), add(double(d.instance)), add(double(int(d.layout)));
    for (float v : d.worldBox) add(v);
    add(double(d.alphaEpoch)), add(d.alphaU2[12]);
    if (d.animation) add(d.animation->joints[0]), add(d.animation->bakedSample[2]), add(d.animation->windParameters[0]);
}

template <class Change> static void add(std::span<const Change> list) {
    add(double(list.size()));
    for (const auto& c : list) add(c.oldBounds.minX), add(c.oldBounds.minY), add(c.newBounds.maxX), add(c.newBounds.maxY);
}

struct Drawn {
    std::span<const SunVsmCasterDraw> draws;
    int refuse = -1;
    size_t singles = 0;
    SunVsmSingleDraw single = [this](const SunVsmCasterDraw& d, const mat4&) {
        add(1), add(double(&d - draws.data()));
        return int(singles++) != refuse;
    };
    SunVsmInstanceDraw many = [this](std::span<const SunVsmCasterDraw* const> list, const mat4&) {
        add(double(list.size()));
        for (const auto* d : list) add(double(d - draws.data()));
        return int(singles++) != refuse;
    };
};

static void drawn(const SunVsmInstanceBatchStats& s) { add(double(s.draws)), add(double(s.members)), add(double(s.savedDraws)); }

static size_t draw(SunVsmPageAnimationBatch& batch, std::span<const SunVsmCasterDraw> draws, std::span<const SunVsmPageCast> list) {
    for (size_t k = 0; k < list.size(); ++k) {
        std::vector<const SunVsmCasterDraw*> together;
        for (int m = 0; m < list[k].many; ++m) together.push_back(&draws[size_t(list[k + size_t(m)].at)]);
        if (!batch.draw(together, mat4{})) return 0;
    }
    return 1 + list.size();
}

static std::vector<SunVsmCasterDraw> scene(uint32_t count) {
    std::vector<SunVsmCasterDraw> out;
    for (uint32_t i = 0; i < count; ++i) {
        if (i && chance(40)) { // many of one model
            auto d = out[below(i)];
            const float3 to = place(4);
            for (int k = 0; k < 6; ++k) d.worldBox[size_t(k)] += k % 3 == 0 ? to.x : to.z;
            if (d.layout != SunVsmCasterLayout::Terrain) d.world[12] += to.x;
            d.instance = below(4);
            if (d.animation && chance(70)) {
                auto p = std::make_shared<SunVsmAnimationPacket>(*d.animation);
                if (p->baked) p->bakedSample[2] = real(0, 1);
                if (p->windRig) p->windParameters[2] = real(0, 6);
                d.animation = p;
            }
            out.push_back(d);
        } else out.push_back(caster(below(9)));
    }
    return out;
}

static void change(std::vector<SunVsmCasterDraw>& s) {
    for (uint32_t k = below(5); k > 0; --k) {
        const uint32_t i = s.empty() ? 0 : below(uint32_t(s.size()));
        const uint32_t what = below(5);
        if (s.empty() || what == 0) s.push_back(caster(below(9)));
        else if (what == 1) s.erase(s.begin() + i);
        else if (what == 2) std::swap(s[i], s[below(uint32_t(s.size()))]);
        else {
            auto d = s[i];
            spoil(d);
            if (d.valid()) s[i] = d;
        }
    }
    if (chance(3)) for (int k = 0; k < 300; ++k) {
        auto d = caster(uint64_t(k) + 10);
        s.push_back(d);
    } else if (s.size() > 100) s.resize(20);
    for (auto& d : s) if (d.layout == SunVsmCasterLayout::Terrain && chance(50)) ++d.terrainFence;
}

static void rosters() {
    size_t same = 0, batches = 0;
    for (int i = 0; i < 400; ++i) {
        SunVsmCasterRoster r;
        std::vector<SunVsmCasterDraw> s = scene(below(60));
        auto p = sun(1);
        const SunVsmWorldBounds envelope{{-150, -150, -150}, {150, 150, 150}};
        SunVsmCasterCohort cohort;
        for (int frame = 0; frame < 25; ++frame) {
            change(s);
            if (chance(4)) p = sun(uint64_t(frame) + 2);
            r.begin();
            for (const auto& d : s) r.add(d);
            if (chance(3)) {
                auto d = caster(1);
                spoil(d);
                add(r.add(d));
            }
            std::vector<SunVsmWorldBounds> without;
            for (uint32_t k = chance(30) ? below(5) : 0; k > 0; --k) without.push_back(box(100, chance(5) ? 100 : 10));
            for (const auto& b : without) add(r.exclude(b));
            if (cohort.valid()) { // before the order is known
                add(int(cohort.compare(r, 7)));
                add(cohort.hasFixedTerrain());
            }
            const bool ok = r.seal(p, envelope, !chance(3));
            const auto& t = r.stats();
            add(ok), add(t.complete), add(int(t.refusal));
            if (ok) {
                add(double(t.casters)), add(double(t.staticCasters)), add(double(t.dynamicCasters)), add(double(t.excludedSources)), add(double(t.added));
                add(double(t.removed)), add(double(t.unchanged)), add(double(t.dirtyRegions)), add(double(t.staticDirtyRegions));
                add(double(t.dynamicDirtyRegions)), add(t.fullInvalidation), add(t.staticFullInvalidation), add(t.dynamicFullInvalidation);
                same += t.unchanged;
                for (const auto& d : r.draws()) add(d);
                for (const auto& b : r.lightBounds()) add(b);
                for (const auto& b : r.excludedLightBounds()) add(b);
                add(r.changes()), add(r.staticChanges()), add(r.dynamicChanges());
                const auto f = p.frameAt(place(50));
                for (int k = 0; k < 4 && !r.draws().empty(); ++k) {
                    const auto& b = r.lightBounds()[below(uint32_t(r.draws().size()))];
                    const auto page = f.pageAt(b.minX, b.minY, 3 + int(below(5)));
                    const int domain = int(below(3)) - 1;
                    const size_t limit = chance(20) ? below(4) : 200;
                    SunVsmInstanceBatchStats stats;
                    Drawn to{r.draws()};
                    if (chance(5)) to.refuse = int(below(5));
                    if (chance(10)) to.many = {};
                    SunVsmPageAnimationBatch batch(to.single, to.many, limit, stats);
                    size_t tested = 0;
                    std::vector<SunVsmPageCast> list;
                    tested = r.cast(page, domain, batch.limit(), list);
                    add(double(tested)), add(double(list.size()));
                    if (to.refuse < 0) add(double(draw(batch, r.draws(), list)));
                    else draw(batch, r.draws(), list);
                    drawn(stats);
                    batches += stats.draws;
                }
                if (chance(80)) r.accept(p.spaceRevision);
                if (chance(50)) add(cohort.capture(r, chance(5) ? 0 : 7)), add(double(cohort.drawCount())), add(double(cohort.exclusionCount()));
            }
            if (chance(3)) r.suspend();
            if (chance(3)) r.forgetHistory();
        }
    }
    add(double(same)), add(double(batches));
    expect("casters of the sun", taken("rosters"), 0x7bdb5448);
}

static void cohorts() {
    std::array<int, 9> how{};
    for (int i = 0; i < 6000; ++i) {
        auto s = scene(1 + below(20));
        for (auto& d : s) if (d.layout == SunVsmCasterLayout::Terrain) {
            d.terrainFixedBase = d.staticCaster = true, d.terrainMorph = {0, 0, 0, 1e9f, 2e9f};
        }
        const auto p = sun(1);
        std::vector<SunVsmWorldBounds> without;
        for (uint32_t k = below(4); k > 0; --k) without.push_back(box(50, 5));
        SunVsmCasterRoster a, b;
        const auto fill = [&](SunVsmCasterRoster& r) {
            r.begin();
            for (const auto& d : s) r.add(d);
            for (const auto& w : without) r.exclude(w);
        };
        fill(a);
        a.seal(p, {{-150, -150, -150}, {150, 150, 150}}, true);
        SunVsmCasterCohort c;
        add(c.capture(a, 5));
        for (size_t k = s.size(); k > 1 && chance(70); --k) std::swap(s[k - 1], s[below(uint32_t(k))]);
        if (without.size() > 1 && chance(50)) std::swap(without[0], without[1]);
        if (chance(30)) spoil(s[below(uint32_t(s.size()))]);
        if (!without.empty() && chance(20)) without[0].hi.x += 1;
        if (chance(5)) without.push_back(box(5, 5));
        fill(b);
        const auto r = c.compare(b, chance(5) ? 6 : 5);
        ++how[size_t(r)];
        add(int(r));
    }
    for (const int n : how) add(n);
    expect("the same casters", taken("cohorts"), 0x9c8e656c);
}

static void lampRosters() {
    size_t many = 0;
    for (int i = 0; i < 300; ++i) {
        LocalVsmCasterRoster r;
        std::vector<SunVsmCasterDraw> s = scene(below(30));
        auto set = lampSet();
        const SunVsmWorldBounds envelope{{-150, -150, -150}, {150, 150, 150}};
        for (int frame = 0; frame < 12; ++frame) {
            change(s);
            const bool known = frame && !chance(5);
            if (!known) set = lampSet();
            std::vector<SunVsmWorldBounds> without;
            for (uint32_t k = chance(30) ? below(5) : 0; k > 0; --k) without.push_back(box(100, chance(2) ? 100 : 10));
            auto list = s;
            if (!list.empty() && chance(2)) spoil(list[below(uint32_t(list.size()))]);
            bool full = false;
            size_t changed = 0;
            std::vector<LocalVsmCasterRoster::Change> changes;
            std::vector<LocalShadowBounds> excluded;
            const bool ok = r.update(set, list, without, envelope, known, full, changed, changes, excluded);
            add(ok);
            if (!ok) continue;
            add(full), add(known ? double(changed) : 0.), add(std::span<const LocalVsmCasterRoster::Change>(changes));
            for (const auto& c : changes) add(double(c.oldBounds.map.light)), add(c.oldBounds.map.face);
            for (const auto& b : excluded) add(b.minX), add(b.maxY), add(b.map.face);
            std::vector<LocalShadowWorldBounds> boxes;
            for (const auto& d : list) boxes.push_back({d.bounds().lo, d.bounds().hi});
            std::vector<LocalShadowCoveredBox> covered;
            if (!localShadowProjectBoxes(set, boxes, covered)) failed = 1;
            for (int k = 0; k < 6 && !covered.empty(); ++k) {
                const auto& c = covered[below(uint32_t(covered.size()))];
                const float u = float(c.minX) * .5f + float(c.maxX) * .5f, v = float(c.minY);
                const auto page = set.frame.pageAt(c.layer, u, v);
                SunVsmInstanceBatchStats stats;
                Drawn to{list};
                SunVsmPageAnimationBatch batch(to.single, to.many, 200, stats);
                size_t tested = 0;
                std::vector<int> plain;
                std::vector<SunVsmPageCast> cast;
                tested = r.cast(covered, page, batch.limit(), cast);
                if (localShadowTouching(covered, page, plain) != tested) failed = 1;
                add(double(tested));
                for (const int n : plain) add(n);
                add(double(draw(batch, list, cast)));
                drawn(stats);
                many += stats.draws;
            }
            if (chance(90)) r.accept();
            else r.forget();
        }
    }
    add(double(many));
    expect("casters of lamps", taken("lampRosters"), 0x676120d4);
}

static void shares() {
    for (int i = 0; i < 20000; ++i) {
        const size_t total = below(40), a = chance(50) ? 0 : below(9), b = chance(50) ? 0 : below(9);
        const bool history = chance(80), x = chance(30), y = chance(30);
        add(double(sunVsmSplitStaticBudget(total, history, a, b, x, y))), add(double(sunVsmRemainingPageBudget(total, a + b)));
        add(double(virtualShadowDirectionalQuota(total, history, x, a)));
    }
    expect("shares of pages", taken("shares"), 0x17b6c57b);
}

// ---- speed

static double sink;
template <class F> static void timed(const char* what, int count, F&& f) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / count);
    }
    std::printf("%-44s %10.1f ns\n", what, best);
}

static void times() {
    Cooked c;
    c.asset.nodes.resize(65), c.asset.bounds.resize(65), c.asset.roots = {0};
    for (uint32_t i = 0; i < 3000; ++i) c.vertices.emplace_back().pos = place(8);
    for (uint32_t n = 0; n < 65; ++n) {
        c.asset.nodes[n].firstIndex = n * 384, c.asset.nodes[n].indexCount = 384, c.asset.nodes[n].resident = true;
        c.asset.bounds[n] = {{-8, -8, -8}, {8, 8, 8}};
        for (int i = 0; i < 384; ++i) c.asset.indices.push_back(below(3000));
    }
    c.asset.nodes[0].firstChild = 1, c.asset.nodes[0].childCount = 64;
    c.model.assign(c.asset.indices.begin() + 384, c.asset.indices.end());
    std::vector<SunVsmStrataLeaf> list;
    timed("the leaves of a model of 8192 triangles", 20, [&](int) { sink += sunVsmBuildStrataLeaves(c.asset, c.model, c.vertices, list); });
    list.clear();
    for (uint32_t i = 0; i < 512; ++i) {
        const auto b = box(30, 2);
        list.push_back({i * 3, 3, b, i});
    }
    const auto p = sun(1);
    const auto f = p.frameAt({0, 0, 0});
    std::vector<SunVsmBounds> where;
    timed("512 leaves in the map of the sun", 100, [&](int) { sink += sunVsmProjectStrataLeaves(list, mat4{}, p, where); });
    SunVsmStrataPageTree tree;
    timed("a tree over them", 100, [&](int) { sink += tree.build(list, where); });
    std::vector<SunVsmStrataPageRange> out, there;
    size_t visits = 0;
    timed("what a page draws of them, by the tree", 5000, [&](int i) {
        const auto& b = where[size_t(i % 512)];
        sink += tree.select(list, where, f.pageAt(b.minX, b.minY, 4), out, visits) + double(out.size());
    });
    timed("the same one by one", 2000, [&](int i) {
        const auto& b = where[size_t(i % 512)];
        sink += sunVsmSelectStrataPageRanges(list, where, f.pageAt(b.minX, b.minY, 4), out) + double(out.size());
    });
    SunVsmStrataBinding binding;
    binding.index = {1};
    binding.leaves = std::make_shared<const std::vector<SunVsmStrataLeaf>>(list);
    timed("where that lies on the graphics card", 20000, [&](int) { sink += sunVsmResolveStrataRanges(binding, out, there); });
    const auto l = lamp(1, 2);
    LocalVsmStrataProjection lampWhere;
    timed("512 leaves in the map of a lamp", 100, [&](int) { sink += localVsmProjectStrataLeaves(list, mat4{}, l, lampWhere); });
    LocalShadowFrame lf;
    lf.maps[0] = l.map;
    timed("what a page of it draws", 2000, [&](int i) {
        size_t left = 1000;
        sink += localVsmSelectStrataPageRanges(list, lampWhere, lf.pageAt(0, float(i % 100) * .01f, .5f), left, out);
    });
    std::vector<SunVsmRequest> pages;
    for (int i = 0; i < 32; ++i) pages.push_back({f.pageAt(where[size_t(i * 3)].minX, where[size_t(i * 3)].minY, 2), 1});
    std::vector<SunVsmStrataDemandHit> hits;
    timed("which leaves 32 pages would like", 200, [&](int) {
        size_t left = 100000;
        sink += sunVsmCollectStrataDemandHits(list, where, pages, f, left, 100, hits);
    });
    std::vector<SunVsmCasterDraw> s;
    for (int i = 0; i < 1000; ++i) s.push_back(caster(uint64_t(i)));
    SunVsmCasterDraw rigid, moving;
    for (const auto& d : s) {
        if (!d.animation && d.layout == SunVsmCasterLayout::Mesh) rigid = d;
        if (d.animation && d.animation->baked) moving = d;
    }
    timed("whether a rigid caster is valid", 20000, [&](int) { sink += rigid.valid(); });
    timed("whether a moving caster is valid", 5000, [&](int) { sink += moving.valid(); });
    timed("the place of a caster", 20000, [&](int i) { sink += sunVsmSetCasterTransform(rigid, mat4::translate({float(i % 9), 0, 0}), {0, 0, 0}, {1, 1, 1}); });
    for (const bool all : {true, false}) {
        std::vector<SunVsmCasterDraw> now;
        for (const auto& d : s) if (all || !d.animation) now.push_back(d);
        SunVsmCasterRoster r;
        const SunVsmWorldBounds envelope{{-150, -150, -150}, {150, 150, 150}};
        timed(all ? "a frame of 1000 casters, 400 move" : "a frame of 600 rigid casters", 10, [&](int) {
            r.begin();
            for (const auto& d : now) r.add(d);
            sink += r.seal(p, envelope, true);
            r.accept(p.spaceRevision);
        });
        SunVsmInstanceBatchStats stats;
        const SunVsmSingleDraw one = [](const SunVsmCasterDraw&, const mat4&) { return true; };
        const SunVsmInstanceDraw many = [](std::span<const SunVsmCasterDraw* const>, const mat4&) { return true; };
        timed(all ? "what a page draws of 1000" : "what a page draws of 600", 200, [&](int i) {
            SunVsmPageAnimationBatch batch(one, many, 200, stats);
            const auto& b = r.lightBounds()[size_t(i) % now.size()];
            const auto page = f.pageAt(b.minX, b.minY, 7);
            static std::vector<SunVsmPageCast> cast;
            static std::vector<const SunVsmCasterDraw*> together;
            r.cast(page, -1, batch.limit(), cast);
            for (size_t k = 0; k < cast.size(); ++k) {
                together.clear();
                for (int m = 0; m < cast[k].many; ++m) together.push_back(&r.draws()[size_t(cast[k + size_t(m)].at)]);
                sink += batch.draw(together, mat4{});
            }
        });
    }
    const auto set = lampSet();
    LocalVsmCasterRoster r;
    timed("the same casters for lamps", 10, [&](int i) {
        bool full = false;
        size_t changed = 0;
        std::vector<LocalVsmCasterRoster::Change> changes;
        std::vector<LocalShadowBounds> excluded;
        sink += r.update(set, s, {}, {{-150, -150, -150}, {150, 150, 150}}, i > 0, full, changed, changes, excluded);
        r.accept();
    });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    proofs();
    sunLeaves();
    lampLeaves();
    ranges();
    records();
    rosters();
    cohorts();
    lampRosters();
    shares();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
