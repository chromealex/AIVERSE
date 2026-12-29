// Triangles with holes, grains and relief that cast shadows: what is valid, where rays meet them and the words that go to the card. The recorded
// results are those of the C++ before.
#include "engine/render/GiCpuAlphaVisibility.h"
#include "engine/render/LumaGpuAlphaPacket.h"
#include "engine/render/MacroUploadedRelief.h"
#ifdef CAST_PACK
#include "engine/render/LumaGpuReliefPacket.h"
#endif
#include <chrono>
#include <cstdio>
#include <cstdlib>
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
static void add(uint32_t bits) {
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float v) {
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    add(v != v ? 1u : bits);
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

static std::shared_ptr<const GiCpuAlphaImage> picture() {
    GiCpuAlphaImage im;
    im.filter = GiCpuAlphaFilter(below(3));
    im.repeatU = chance(50);
    im.repeatV = chance(50);
    uint32_t w = 1 + below(16), h = 1 + below(16);
    const uint32_t most = im.filter == GiCpuAlphaFilter::Trilinear ? 1 + below(5) : 1;
    for (uint32_t i = 0; i < most; ++i) {
        GiCpuAlphaLevel l{w, h, {}};
        for (uint32_t j = 0; j < w * h; ++j) l.alpha.push_back(chance(30) ? uint8_t(0) : chance(40) ? uint8_t(255) : uint8_t(below(256)));
        im.levels.push_back(std::move(l));
        if (w == 1 && h == 1) break;
        w = std::max(1u, w / 2), h = std::max(1u, h / 2);
    }
    return std::make_shared<const GiCpuAlphaImage>(std::move(im));
}

struct Ground {
    std::shared_ptr<UploadedMacroHeightGeneration> sent;
    macro::RayReliefSource source;
};
static Ground ground() {
    Ground g;
    auto sent = std::make_shared<UploadedMacroHeightGeneration>();
    auto& p = g.source.material;
    p.mode = macro::MaterialMode::NormalHeight;
    const bool wide = chance(50);
    if (wide) p.mode = macro::MaterialMode::Normal;
    p.maxDetail = 3;
    p.tileMetresU = real(.05, .3);
    p.tileMetresV = real(.05, .3);
    p.maxDisplacementMetres = real(.001, .01);
    p.density = 0;
    if (chance(40)) {
        g.source.mode = macro::RayReliefMode::Composite;
        p.density = real(.2, 1);
        p.grain.seed = below(1u << 30u);
        p.grain.cellMetres = real(.004, .02);
        p.grain.maxDiameter = p.grain.cellMetres * .9f;
        p.grain.minDiameter = p.grain.cellMetres * .4f;
        p.grain.maxHeight = std::min(p.grain.cellMetres * .4f, p.maxDisplacementMetres);
    }
    sent->width = 2 + below(12);
    sent->height = 2 + below(12);
    sent->encoding = wide ? UploadedMacroHeightEncoding::SignedRG16 : UploadedMacroHeightEncoding::RedUNorm8;
    sent->repeat = true;
    sent->nearest = wide;
    if (wide) {
        auto from = std::make_shared<MacroNormalReliefSource>();
        from->tileMetresU = p.tileMetresU;
        from->tileMetresV = p.tileMetresV;
        from->maxDisplacementMetres = p.maxDisplacementMetres;
        sent->derivation = from;
    }
    for (uint32_t i = 0; i < sent->width * sent->height * (wide ? 2u : 1u); ++i) sent->channels.push_back(uint8_t(below(256)));
    g.source.tile = macro::decodeUploadedMacroHeight(*sent, p);
    if (g.source.tile)
        for (const float h : g.source.tile->heights) add(h);
    else add(77u);
    g.sent = std::move(sent);
    return g;
}

struct Scene {
    std::vector<GiGpuBvhTri> triangles;
    std::vector<GiCpuAlphaTriangle> coverage;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images;
    std::vector<macro::RayReliefSource> reliefs;
    std::vector<Ground> grounds;
};

static Scene scene(uint32_t count) {
    Scene s;
    const uint32_t pictures = below(4);
    for (uint32_t i = 0; i < pictures; ++i) s.images.push_back(picture());
    if (chance(60)) {
        const uint32_t n = 1 + below(3);
        for (uint32_t i = 0; i < n; ++i) {
            Ground g = ground();
            if (!g.source.tile) continue;
            s.reliefs.push_back(g.source);
            s.grounds.push_back(std::move(g));
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        float3 u{real(-1, 1), real(-1, 1), real(-.3, .3)};
        u = normalize(u);
        float3 v = normalize(cross(float3{real(-.2, .2), real(-.2, .2), 1}, u));
        const float w = real(.1, 1), h = real(.1, 1);
        const float3 a{real(-2, 2), real(-2, 2), real(0, 3)}, b = a + u * w, c = a + v * h;
        GiGpuBvhTri t{{a.x, a.y, a.z, 0}, {b.x, b.y, b.z, 0}, {c.x, c.y, c.z, 0}, {real(0, 1), real(0, 1), real(0, 1), 0}};
        GiCpuAlphaTriangle cov;
        const float2 at{real(-3, 3), real(-3, 3)};
        const uint32_t kind = below(4);
        if (kind == 1 && !s.images.empty()) {
            cov.image = below(uint32_t(s.images.size()));
            for (auto& uv : cov.uv) uv.x = real(-3, 3), uv.y = real(-3, 3);
            for (auto& one : cov.vertexAlpha) one = chance(50) ? 1.f : real(0, 1);
            cov.baseAlpha = real(.5, 1);
            cov.cutoff = real(0, .8);
        } else if (kind == 2) {
            cov.image = GiCpuAlphaTriangle::Grain;
            auto& g = cov.grain.grain;
            g.seed = uint64_t(below(1u << 30u)) << 20u;
            g.cellMetres = real(.005, .05);
            g.maxDiameter = g.cellMetres * real(.6, 1);
            g.minDiameter = g.maxDiameter * real(.3, 1);
            g.maxHeight = g.cellMetres * real(.1, .5);
            g.minAspect = real(.3, 1);
            cov.grain.density = real(.1, 1);
            cov.uv = {float2{at.x, at.y}, float2{at.x + w, at.y}, float2{at.x, at.y + h}};
        } else if (kind == 3 && !s.reliefs.empty()) {
            cov.image = GiCpuAlphaTriangle::Relief;
            cov.reliefSource = below(uint32_t(s.reliefs.size()));
            const auto& p = s.reliefs[cov.reliefSource].material;
            cov.uv = {float2{at.x / p.tileMetresU, at.y / p.tileMetresV}, float2{(at.x + w) / p.tileMetresU, at.y / p.tileMetresV},
                      float2{at.x / p.tileMetresU, (at.y + h) / p.tileMetresV}};
        }
        s.triangles.push_back(t);
        s.coverage.push_back(cov);
    }
    return s;
}

static void spoil(Scene& s) {
    const float wrong[] = {NAN, INFINITY, -1.f, 1e9f, 0.f, 2.f, 20000.f};
    const float bad = wrong[below(7)];
    auto& c = s.coverage[below(uint32_t(s.coverage.size()))];
    auto& t = s.triangles[below(uint32_t(s.triangles.size()))];
    switch (below(14)) {
    case 0: c.uv[below(3)].x = bad; break;
    case 1: c.baseAlpha = bad; break;
    case 2: c.cutoff = bad; break;
    case 3: c.vertexAlpha[below(3)] = bad; break;
    case 4: t.a.x = bad; break;
    case 5: t.albedo.y = bad; break;
    case 6: c.image = below(5); break;
    case 7: c.reliefSource = below(5); break;
    case 8: c.grain.grain.cellMetres = bad; break;
    case 9: c.grain.grain.layoutVersion = uint8_t(below(12)); break;
    case 10: c.grain.density = bad; break;
    case 11: s.coverage.pop_back(); break;
    case 12: c.image = chance(50) ? GiCpuAlphaTriangle::Relief : GiCpuAlphaTriangle::Grain; break;
    default:
        if (!s.images.empty()) {
            GiCpuAlphaImage im = *s.images[0];
            switch (below(6)) {
            case 0: im.filter = GiCpuAlphaFilter(3); break;
            case 1: im.levels[0].width += 1; break;
            case 2: im.levels.clear(); break;
            case 3: im.levels[0].alpha.pop_back(); break;
            case 4: im.levels.push_back({1, 1, {7}}); break;
            default: im.levels[0].height = 0; break;
            }
            s.images[0] = chance(20) ? nullptr : std::make_shared<const GiCpuAlphaImage>(std::move(im));
        }
    }
}

static void words(const LumaGpuAlphaPacket& p) {
    const size_t n = (p.physicalNodes() - p.logicalNodes()) * 4;
    add(uint32_t(n));
    for (size_t i = 0; i < n; ++i) add(p.payloadWord(i));
}
static void nodes(std::span<const GiGpuBvhNode> list) {
    for (const auto& n : list) {
        add(n.lo.x), add(n.lo.y), add(n.hi.z);
        for (size_t i = 0; i < 4; ++i) add(uint32_t(n.meta[i]));
    }
}

int main() {
    uint32_t good = 0, met = 0, refused = 0;
    for (int round = 0; round < 1500; ++round) {
        Scene s = scene(1 + below(40));
        if (chance(35)) spoil(s);
        const auto v = GiCpuAlphaVisibility::buildShared(s.triangles, s.coverage, s.images, s.reliefs);
        add(v ? 1u : 0u);
        if (s.coverage.size() == s.triangles.size()) {
            const size_t total = s.coverage.size() + below(20);
            const auto fixed = LumaGpuAlphaPacket::buildFixed(s.coverage, s.images, total, s.triangles);
            add(fixed ? 1u : 0u);
            if (fixed) {
                nodes(fixed->nodes());
                add(uint32_t(fixed->matchesPrefix(s.triangles)));
                auto moved = s.triangles;
                moved[0].a.x += 1;
                add(uint32_t(fixed->matchesPrefix(moved)));
            }
            add(uint32_t(bool(LumaGpuAlphaPacket::buildFixed(s.coverage, s.images, total))));
#ifdef CAST_PACK
            std::vector<macro::CheckedUploadedMacroRelief> receipts(s.grounds.size());
            std::vector<LumaGpuReliefBinding> bindings(s.grounds.size());
            for (size_t i = 0; i < s.grounds.size(); ++i) {
                receipts[i].generation = s.grounds[i].sent;
                receipts[i].source = s.reliefs[i];
                bindings[i].receipt = &receipts[i];
            }
            std::vector<GiCpuAlphaTriangle> all(s.coverage);
            all.resize(total);
            const auto tail = LumaGpuReliefPacket::pack(*reinterpret_cast<const gfx::Device*>(&s), all, s.images, s.reliefs, s.triangles, bindings);
            add(tail ? uint32_t(tail->heightBytes) : 0u);
            if (tail) nodes(tail->nodes), ++met;
#endif
        }
        if (!v) {
            ++refused;
            continue;
        }
        ++good;
        add(uint32_t(v->alphaBytes())), add(uint32_t(v->grainTriangleCount())), add(uint32_t(v->reliefTriangleCount())), add(uint32_t(v->reliefBytes()));
        add(v->maxGrainRayPadding()), add(v->maxRayPadding());
        if (const auto p = LumaGpuAlphaPacket::build(*v)) words(*p);
        for (int i = 0; i < 60; ++i) {
            const float3 from{real(-2, 2), real(-2, 2), real(-2, 5)};
            const auto& t = s.triangles[below(uint32_t(s.triangles.size()))];
            const float b = real(0, .5), c = real(0, .5);
            const float3 a{t.a.x, t.a.y, t.a.z}, e{t.b.x - t.a.x, t.b.y - t.a.y, t.b.z - t.a.z}, f{t.c.x - t.a.x, t.c.y - t.a.y, t.c.z - t.a.z};
            float3 way = a + e * b + f * c - from;
            if (!chance(3)) way = normalize(way);
            const float limit = chance(2) ? 0.f : real(.5, 9), lod = real(-1, 5);
            const float2 cone{chance(50) ? 0.f : real(0, .01), real(-.0001, .01)};
            const auto hit = v->traceWithCone(from, way, limit, lod, cone);
            add(hit ? 1u : 0u);
            if (!hit) continue;
            if (hit->distance < limit) ++met;
            add(hit->distance), add(hit->normal.x), add(hit->normal.y), add(hit->albedo.x), add(hit->trianglesVisited), add(hit->nodesVisited);
        }
    }
    if (good < 400 || refused < 100 || met < 5000) std::printf("FAIL: too little is tested: %u %u %u\n", good, refused, met), failed = 1;
#ifdef CAST_PACK
    std::printf("%08x %u %u %u\n", hash, good, refused, met);
#else
    expect("casters", 0xa27cb580);
#endif
    if (std::getenv("NEMI_TIME")) {
        for (const int kind : {0, 1, 2, 3}) {
            state = 99;
            Scene s;
            while (s.reliefs.empty() || s.images.empty()) s = scene(4000);
            for (size_t i = 0; i < s.coverage.size(); ++i) {
                const auto k = s.coverage[i].image;
                const int is = k == GiCpuAlphaTriangle::Opaque ? 0 : k == GiCpuAlphaTriangle::Grain ? 2 : k == GiCpuAlphaTriangle::Relief ? 3 : 1;
                if (is != kind) s.coverage[i] = {};
            }
            double build = 1e9, pack = 1e9, trace = 1e9;
            float sum = 0;
            for (int turn = 0; turn < 7; ++turn) {
                const double a = now();
                const auto v = GiCpuAlphaVisibility::buildShared(s.triangles, s.coverage, s.images, s.reliefs);
                const double b = now();
                const auto p = LumaGpuAlphaPacket::buildFixed(s.coverage, s.images, s.coverage.size(), s.triangles);
                const double c = now();
                state = 7;
                for (int i = 0; i < 2000; ++i) {
                    const float3 from{real(-2, 2), real(-2, 2), 5};
                    const float3 way = normalize(float3{real(-.4, .4), real(-.4, .4), -1});
                    sum += v->trace(from, way, 9, 1)->distance;
                }
                const double d = now();
                sum += float(bool(p));
                build = std::min(build, b - a), pack = std::min(pack, c - b), trace = std::min(trace, d - c);
            }
            const char* names[] = {"plain", "holes", "grains", "relief"};
            std::printf("%s: build %.0f us, words %.0f us, a ray %.0f ns (%g)\n", names[kind], build * 1e6, pack * 1e6, trace / 2000 * 1e9, sum);
        }
    }
    if (!failed) std::puts("ok");
    return failed;
}
