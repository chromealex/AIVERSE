// How the trees of a forest are drawn and how far wind bends them (engine/fledge/forest_draw.fdg, wind_sway.fdg behind
// engine/render/TerraWeaveForestAdapter.h, TerraWeaveVertexWind.h and WindRigShader.h). The digests are those of the C++ before. Prints times with an
// argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/render/TerraWeaveForestAdapter.h"
#include <chrono>
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
int failed = 0;
constexpr uint64_t kStart = 1469598103934665603ull;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
void add(uint64_t& h, float v) { v += 0.0f, h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); } // -0 is 0
void add(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void add(uint64_t& h, const render::float4& v) { add(h, v.x), add(h, v.y), add(h, v.z), add(h, v.w); }
void add(uint64_t& h, const render::mat4& m) {
    for (float v : m.m) add(h, v);
}
template <class F> void tried(uint64_t& h, F f) {
    try { f(); } catch (const std::exception& e) { add(h, std::string(e.what())); }
}
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
int64_t between(Random& r, int64_t from, int64_t to) { return from + int64_t(r.below(uint32_t(to - from + 1))); }
float real(Random& r, float from, float to) { return from + (to - from) * float(r.below(1u << 20)) / float(1u << 20); }

ForestWindState wind(Random& r) {
    ForestWindState w{int32_t(between(r, -3500, 3500)), int32_t(between(r, -3500, 3500)), r.below(1001), 8 + r.below(4089), r.below(3001), r.below(1001)};
    if (r.below(4) == 0) w.xCmPerSec = w.zCmPerSec = 0;
    if (r.below(8) == 0) w.maxLeanMilliDegrees = 0;
    if (r.below(8) == 0) w.branchFlexPermille = 0;
    return w;
}
std::shared_ptr<const ForestWindField> field(Random& r) {
    auto f = std::make_shared<ForestWindField>();
    f->columns = 2 + r.below(4), f->rows = 2 + r.below(4), f->spacingCm = int32_t(between(r, 1000, 9000));
    f->originXcm = between(r, -20000, 0), f->originZcm = between(r, -20000, 0);
    for (uint32_t k = 0; k < f->columns * f->rows; ++k) f->samples.push_back({int32_t(between(r, -3500, 3500)), int32_t(between(r, -3500, 3500)), r.below(1001)});
    return f;
}

uint64_t sways(int rounds) {
    Random r(3);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const auto w = wind(r);
        const uint64_t tick = r.next() >> (r.below(2) ? 40 : 4);
        const float yaw = real(r, -7, 7), share = real(r, -0.2f, 1.3f);
        add(h, canopyWindVertexParameters(w, tick, yaw, share)), add(h, horizonExactFieldVertexParameters(w, tick));
        render::wind::SceneWind s;
        s.x = r.below(9) ? real(r, -30, 30) : 0, s.z = r.below(9) ? real(r, -30, 30) : 0, s.seconds = real(r, 0, r.below(2) ? 100.f : 1e6f), s.gust = real(r, -0.5f, 1.5f);
        if (r.below(40) == 0) s.x = std::numeric_limits<float>::infinity();
        const float size = r.below(40) ? real(r, 0.01f, 3) : 0;
        const auto m = render::mat4::rotateZ(real(r, -1, 1)) * render::mat4::rotateY(yaw) * render::mat4::scale({size, size, size});
        const auto p = render::wind::windRigParamsForDraw(s, m);
        add(h, render::wind::windRigVertexParameters(p)), add(h, render::wind::windRigMaxOffsetMetres(p));
    }
    return h;
}

FoliageInstance tree(Random& r, uint32_t species) {
    FoliageInstance p;
    p.key = r.below(3) ? r.next() : r.below(9), p.speciesId = species, p.xCm = between(r, -40000, 40000), p.zCm = between(r, -40000, 40000);
    p.heightCm = int32_t(between(r, -3000, 3000)), p.yawMilliDegrees = r.below(360000), p.scalePermille = 1 + r.below(3000), p.foliagePermille = r.below(6) ? r.below(1300) : 0;
    return p;
}
TreeProfile kind(uint32_t id) {
    TreeProfile t;
    t.speciesId = id, t.primaryBranches = 4;
    return t;
}
uint64_t draws(int rounds, bool parts) {
    Random r(parts ? 7 : 8);
    uint64_t h = kStart;
    ArborForestAdapter a;
    if (parts) a.enableHierarchicalWind();
    for (uint32_t id = 5; id < 7; ++id) a.addPrototype(kind(id), id, {4, true});
    for (int i = 0; i < rounds; ++i) {
        a.setWind(wind(r));
        if (r.below(3) == 0) a.setWindField(r.below(2) ? field(r) : nullptr);
        if (r.below(3) == 0) {
            CanopyPhenology s;
            if (r.below(2)) s = {r.below(3) ? r.below(1001) : 0, r.below(1001), r.below(2001), r.below(2001), r.below(2001)};
            a.setPhenology(s);
        }
        if (r.below(9) == 0) {
            const int32_t from = int32_t(r.below(20000));
            a.setWindTransitionRange(from, from + 1 + int32_t(r.below(20000)));
        }
        if (r.below(9) == 0) a.setBranchPoseBudgetBytes(r.below(2) ? r.below(40000) : 1u << 20);
        a.setPresentationTick(r.next() >> (r.below(2) ? 44 : 2));
        std::vector<FloraBatch> all(r.below(4));
        for (auto& b : all) {
            b.speciesId = r.below(60) ? 5 + r.below(2) : 9, b.lod = TreeLOD(r.below(4));
            for (uint32_t n = r.below(8); n > 0; --n) b.instances.push_back(tree(r, b.speciesId));
            if (r.below(40) || b.instances.empty()) continue;
            auto& bad = b.instances[r.below(uint32_t(b.instances.size()))];
            switch (r.below(4)) {
            case 0: bad.speciesId = 8; break;
            case 1: bad.scalePermille = r.below(2) ? 0 : 10001; break;
            case 2: bad.yawMilliDegrees = 360000; break;
            default: bad.zCm = 1000000001;
            }
        }
        ForestRenderOriginCm origin{between(r, -50000, 50000), between(r, -900, 900), between(r, -50000, 50000)};
        if (r.below(60) == 0) origin.y = 1000000001;
        std::optional<ForestCameraCm> eye;
        if (r.below(3)) eye = ForestCameraCm{between(r, -40000, 40000), between(r, -40000, 40000)};
        if (eye && r.below(60) == 0) eye->x = -1000000001;
        const bool shadows = r.below(2) != 0;
        tried(h, [&] {
            a.forEachDraw(
                all, origin,
                [&](const render::ModelDraw& d) {
                    add(h, uint8_t(d.model == a.prototype(5)) + uint8_t(d.model == a.prototype(6)) * 2 + uint8_t(d.model == a.billboardPrototype(5)) * 4);
                    add(h, d.world), add(h, d.tint), add(h, d.persistentId), add(h, d.primitiveMaterialFilter), add(h, d.flags), add(h, d.lodLevel);
                    add(h, uint8_t(d.useVertexParameters)), add(h, d.vertexParameters), add(h, d.maxVertexOffsetMetres), add(h, uint8_t(d.nodeWorld != nullptr));
                    if (d.nodeWorld)
                        for (const auto& m : *d.nodeWorld) add(h, m);
                    if (d.materials)
                        for (const auto& m : *d.materials) add(h, m.baseColor), add(h, m.uvOffset.x), add(h, uint8_t(m.alpha)), add(h, uint8_t(m.castShadow));
                },
                eye, shadows);
        });
        render::wind::SceneWind s;
        s.x = real(r, -30, 30), s.z = real(r, -30, 30), s.metresPerMps = real(r, -0.1f, 0.1f);
        if (r.below(20) == 0) s.metresPerMps = 1.5f;
        if (r.below(20) == 0) s.gust = std::numeric_limits<float>::quiet_NaN();
        const auto most = a.sunVsmFiniteWorldWind(s);
        add(h, most.value_or(-1.0));
    }
    return h;
}

uint64_t shadows(int rounds) {
    Random r(11);
    uint64_t h = kStart;
    int fine = 0;
    for (int i = 0; i < rounds; ++i) {
        ForestSunVsmCoverage c;
        c.publication = r.below(40) ? 1 : 2;
        std::vector<FloraBatch> all(1 + r.below(3));
        for (size_t k = 0; k < all.size(); ++k) all[k].speciesId = r.below(200) ? 1 + uint32_t(k) : 0;
        uint64_t key = 1;
        for (uint32_t n = r.below(9); n > 0; --n) {
            ForestSunVsmChunkOccupancy o;
            o.chunkId = r.below(200) ? 100 - n : r.below(2) * 99;
            o.bounds = {{float(n), 0, 0}, {float(n) + 1, r.below(200) ? 1.f : -1.f, 1}};
            const bool here = r.below(2) != 0;
            for (uint32_t t = r.below(60) ? 1 + r.below(r.below(30) ? 20 : 400) : 0; t > 0; --t) {
                const uint32_t g = r.below(uint32_t(all.size()));
                o.placements.emplace_back(g + 1, r.below(3000) ? key++ : key);
                if (!here && r.below(2000)) continue;
                FoliageInstance p;
                p.key = r.below(3000) ? o.placements.back().second : 1, p.speciesId = r.below(3000) ? g + 1 : 2;
                all[g].instances.push_back(p);
                if (r.below(3000) == 0) all[g].instances.pop_back();
            }
            if (here) c.residentChunks.push_back(o.chunkId);
            c.occupied.push_back(std::move(o));
        }
        if (r.below(60) == 0) c.residentChunks.push_back(r.below(100));
        const uint64_t now = r.below(60) ? 1 : 0;
        const auto out = forestSunVsmOmittedBounds(c, now, {0, 0, r.below(60) ? 0 : 1}, all);
        fine += out.has_value(), add(h, uint8_t(out.has_value()));
        if (out)
            for (const auto& b : *out) add(h, b.lo.x), add(h, b.hi.x);
    }
    std::printf("%d of %d forests fit\n", fine, rounds);
    return h;
}

template <class F> void timed(const char* what, int n, F f) {
    f();
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) f();
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
}
void times() {
    Random r(1);
    uint64_t n = 0;
    for (bool parts : {false, true}) {
        ArborForestAdapter a;
        if (parts) a.enableHierarchicalWind();
        a.addPrototype(kind(5), 5, {4, true});
        a.setWind({1200, 500, 300, 120, 1500, 600});
        std::vector<FloraBatch> all(1);
        all[0].speciesId = 5;
        for (int k = 0; k < 2000; ++k) all[0].instances.push_back(tree(r, 5));
        for (auto lod : {TreeLOD::High, TreeLOD::Impostor}) {
            all[0].lod = lod;
            const auto draw = [&] { a.forEachDraw(all, {}, [&](const render::ModelDraw& d) { n += d.persistentId; }, ForestCameraCm{100, 100}); };
            const std::string what = std::string("2000 ") + (lod == TreeLOD::High ? "trees" : "cards") + (parts ? ", parts bent by the card" : "");
            timed(what.c_str(), 50, draw);
        }
    }
    const auto w = wind(r);
    timed("wind of a crown", 200000, [&] { n += uint64_t(canopyWindVertexParameters(w, n & 1023, 1, 1).z); });
    std::printf("%llu\n", (unsigned long long)n);
}
} // namespace

int main(int n, char**) {
    same("sway", sways(60000), 0xac795643c7144eb4);
    same("draws", draws(3000, false), 0xac766c336f3cb90c);
    same("draws bent by the card", draws(3000, true), 0x70fa3ed9f741d576);
    same("shadows", shadows(4000), 0x7b21b64c5fe5f35f);
    if (n > 1) times();
    return failed;
}
