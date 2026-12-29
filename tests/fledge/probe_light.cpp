// Light probes that are worked out while the game runs, and the trees of boxes that the card reads for them (engine/render/GiUpdateScheduler.h,
// GiDynamicProbeReference.h, GiChunkedGeometry.h, GiGpuBvh.h, GiGpuPagedBvhArena.h). The recorded results are those of the C++ before.
#include "engine/render/GiAttention.h"
#include "engine/render/GiCpuTraceBudget.h"
#include "engine/render/GiDynamicSampling.h"
#include "engine/render/GiGpuCasterRefitTopology.h"
#include "engine/render/GiGpuPagedBvhArena.h"
#include "engine/render/GiGpuResidencyPlanner.h"
#include "engine/render/GiLightingComposition.h"
#include "engine/render/GiWorldDirtyAccumulator.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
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

static void look(const GiUpdateScheduler& s) {
    add(double(s.pending())), add(double(s.inFlight())), add(s.origin());
    for (int i = 0; i < 3; ++i) add(s.ring(i));
}
static void look(const std::vector<GiProbeTicket>& t) {
    add(double(t.size()));
    for (const auto& x : t) add(x.index), add(double(x.revision)), add(x.reasons), add(x.position);
}

static GiBounds box(float reach) {
    const float3 at = real3(-reach, reach), size = real3(0, chance(20) ? reach : 3);
    return {at, at + size};
}
static GiDirtyReason reason() { return GiDirtyReason(1u << below(4)); }

static void lattices() {
    refused([] { GiUpdateScheduler().configure({0, 0, 0}, .1f, 1, 1, 1); });
    refused([] { GiUpdateScheduler().configure({0, 0, 0}, 1, 256, 256, 1); });
    refused([] { GiUpdateScheduler().configure({0, NAN, 0}, 1, 2, 2, 2); });
    for (int k = 0; k < 60; ++k) {
        GiUpdateScheduler s;
        GiWorldDirtyAccumulator changes;
        const int nx = 1 + int(below(12)), ny = 1 + int(below(8)), nz = 1 + int(below(12));
        const float3 from = real3(-20, 10);
        s.configure(from, real(.3, 3), nx, ny, nz);
        std::vector<GiProbeTicket> out;
        for (int step = 0; step < 60; ++step) {
            std::vector<uint32_t> ids;
            switch (below(9)) {
                case 0: {
                    const GiBounds b = box(25);
                    const float more = chance(50) ? 0 : real(0, 8);
                    const GiDirtyReason why = reason();
                    add(double(s.invalidate(b, why, more, &ids)));
                    break;
                }
                case 1: {
                    const int x = int(below(5)) - 2, y = int(below(3)) - 1, z = chance(5) ? 40 : int(below(5)) - 2;
                    ids = s.scroll(x, y, z, reason());
                    break;
                }
                case 2: {
                    const int many = chance(10) ? 300 : 1 + int(below(20));
                    for (int i = 0; i < many; ++i) {
                        GiWorldChange c;
                        c.reason = reason();
                        c.current = box(many > 200 ? 900 : 20);
                        c.hasPrevious = chance(30);
                        if (c.hasPrevious) c.previous = box(20);
                        c.transportRadius = chance(50) ? 0 : real(0, 2);
                        changes.submit(c);
                        add(double(changes.regionCount())), add(changes.saturated());
                    }
                    const auto f = changes.flush(s, &ids);
                    add(double(f.events)), add(double(f.regions)), add(double(f.probeMarks)), add(f.fullVolume);
                    break;
                }
                case 3:
                    if (chance(20)) s.resetClean();
                    if (chance(20)) s.invalidateAll(reason());
                    break;
                case 4: {
                    GiAttentionParams p;
                    p.cameraFocus = real3(-20, 20), p.cameraRadius = real(0, 20), p.hasCursor = chance(50), p.cursor.position = real3(-20, 20);
                    std::vector<GiAttentionSource> units;
                    for (uint32_t i = below(6); i-- > 0;) {
                        GiAttentionSource u;
                        u.position = real3(-20, 20), u.radius = real(0, 5), u.importance = real(-1, 3);
                        units.push_back(u);
                    }
                    const auto weight = makeGiAttentionWeight(p, units);
                    add(weight(real3(-20, 20)));
                    const uint32_t budget = below(50);
                    const auto t = s.claim(budget, real3(-20, 20), weight);
                    look(t), out.insert(out.end(), t.begin(), t.end());
                    break;
                }
                case 5: {
                    const uint32_t budget = below(20);
                    const auto t = s.claim(budget, real3(-20, 20), [](float3 p) { return p.x > 0 ? std::floor(p.y) : NAN; });
                    look(t), out.insert(out.end(), t.begin(), t.end());
                    break;
                }
                case 6: {
                    const uint32_t budget = chance(20) ? 100000 : below(20);
                    const auto t = s.claim(budget, real3(-20, 20));
                    look(t), out.insert(out.end(), t.begin(), t.end());
                    break;
                }
                default:
                    while (!out.empty() && !chance(3)) {
                        const auto t = out.back();
                        if (!chance(5)) out.pop_back();
                        add(chance(85) ? s.complete(t) : s.abort(t));
                    }
            }
            add(ids), look(s);
        }
        for (uint32_t i = 0; i < s.size(); ++i) add(s.position(i));
        refused([&] { (void)s.position(uint32_t(s.size())); });
        refused([&] { s.invalidate({{1, 0, 0}, {0, 0, 0}}, GiDirtyReason::Lighting); });
        refused([&] { (void)s.claim(1, {NAN, 0, 0}); });
        refused([&] { changes.submit({GiDirtyReason::Lighting, {{0, 0, 0}, {3e38f, 0, 0}}, {}, false, 3e38f}); });
    }
    GiCpuTraceBudget b;
    for (int i = 0; i < 2000; ++i) {
        if (chance(5)) {
            const double ms = real(.1, 5);
            b.configure(ms, 1 + below(64));
        }
        const uint32_t waiting = below(100);
        add(double(b.choose(waiting)));
        const uint32_t many = below(8);
        b.observe(many, chance(5) ? NAN : real(-.1, 4));
        add(b.estimatedProbeMs());
    }
    expect("lattices", 0x2786f950);
}

static std::vector<StaticShadowGeometry::Triangle> heap(int many, float3 at, float reach, uint32_t colors) {
    std::vector<StaticShadowGeometry::Triangle> out;
    for (int i = 0; i < many; ++i) {
        const float3 a = at + real3(-reach, reach);
        const float3 b = a + real3(-1, 1), c = a + real3(-1, 1);
        out.push_back({a, b, c, below(colors)});
    }
    return out;
}
static std::vector<float3> colors(uint32_t many) {
    std::vector<float3> out;
    for (uint32_t i = 0; i < many; ++i) out.push_back(real3(0, 1));
    return out;
}
static GiMovingLight lamp(uint64_t key) {
    GiMovingLight l;
    l.key = key;
    l.position = real3(-6, 6), l.color = real3(0, 2), l.radius = real(1, 12), l.intensity = chance(10) ? 0 : real(0, 40);
    if (chance(40)) l.direction = unit(real3(-1, 1)), l.cosOuter = real(-.5, .8), l.cosInner = std::min(1.f, l.cosOuter + real(0, .3));
    return l;
}
static void look(const GiDynamicProbeReference& gi, const GiDynamicProbeReference::Stats& s) {
    add(double(s.claimed)), add(double(s.published)), add(double(s.stale)), add(double(s.primaryRays)), add(double(s.visibilityRays));
    look(gi.scheduler());
}

static void bounces() {
    for (int k = 0; k < 24; ++k) {
        StaticShadowGeometry solid;
        solid.triangles = heap(60, {0, 0, 0}, 5, 5), solid.albedos = colors(4), solid.build();
        GiChunkedGeometryBuilder builder;
        for (int i = 0; i < 12; ++i) {
            const float3 at = real3(-5, 5);
            const auto tris = heap(1 + int(below(30)), at, 2, 3);
            const auto paint = colors(3);
            builder.replace(1 + below(1000), tris, paint);
        }
        const auto pieces = builder.publish();
        GiDynamicProbeReference gi;
        const int nx = 2 + int(below(5)), ny = 2 + int(below(3)), nz = 2 + int(below(5));
        const float3 from = real3(-6, -3);
        const float spacing = real(1, 2);
        const int rays = 8 + int(below(40));
        gi.configure(from, spacing, nx, ny, nz, rays, real(2, 12));
        if (k & 1) gi.setGeometry(&solid, 1);
        else gi.setTraceGeometry(pieces.traceView(), 1);
        std::vector<GiMovingLight> lamps;
        for (int step = 0; step < 14; ++step) {
            std::vector<uint32_t> cleared, done;
            const uint32_t what = below(5);
            if (what < 2) {
                if (chance(40) || lamps.empty()) {
                    const uint64_t far = chance(10) ? ~0ull - 9 : 0, key = below(6) + far;
                    lamps.push_back(lamp(key));
                }
                else if (chance(30)) lamps.erase(lamps.begin());
                else lamps[below(uint32_t(lamps.size()))].position = real3(-6, 6);
                refused([&] { gi.setLights(lamps, &cleared); });
                if (chance(10)) lamps.clear();
            } else if (what == 2) {
                GiEnvironmentLight sky;
                sky.sunDirection = unit(real3(-1, 1)), sky.sunColor = real3(0, 1), sky.skyColor = real3(0, 1);
                if (chance(70)) sky.sunIntensity = real(0, 4);
                if (chance(70)) sky.skyIntensity = real(0, 2);
                if (chance(10)) sky.sunDirection.x += 1;
                refused([&] { add(gi.setEnvironment(sky, &cleared)); });
            } else if (what == 3 && !(k & 1)) {
                const GiBounds b = box(6);
                add(double(gi.setTraceGeometryRegion(pieces.traceView(), uint64_t(step + 2), b, chance(50) ? 0 : 1, &cleared)));
            }
            const uint32_t budget = below(40);
            look(gi, gi.update(budget, real3(-5, 5), &done));
            add(cleared), add(done);
        }
        for (const auto& c : gi.coefficients())
            for (const auto& row : c.irradiance) add(row);
        for (int i = 0; i < 100; ++i) {
            const float3 at = real3(-8, 8);
            add(sampleDynamicGi(gi, from, spacing, nx, ny, nz, at, unit(real3(-1, 1))));
        }
    }
    expect("light that comes back", 0x056bfd0a);
}

static void look(const GiGpuBvh& b) {
    add(double(b.nodes.size())), add(double(b.triangles.size()));
    for (const auto& n : b.nodes) {
        add(n.lo), add(n.hi);
        if (n.meta[3]) add(n.meta[2]), add(n.meta[3]);
        else add(n.meta[0]), add(n.meta[1]);
    }
    for (const auto& t : b.triangles) add(t.a), add(t.b), add(t.c), add(t.albedo);
}
static void look(const GiGpuBvhValidation& v) {
    add(v.valid), add(double(v.reachableNodes)), add(double(v.referencedTriangles)), add(double(v.maxDepth));
    for (const char* c = v.error ? v.error : ""; *c; ++c) add(*c);
}
static std::vector<GiGpuBvhTri> packed(int many, bool flat) {
    std::vector<GiGpuBvhTri> out;
    for (int i = 0; i < many; ++i) {
        float3 a = real3(-9, 9), b = a + real3(-1, 1), c = a + real3(-1, 1);
        if (flat) a = {float(below(9)), float(below(9)), 0}, b = a + float3{1, 0, 0}, c = a + float3{0, 1, 0};
        const float3 color = real3(0, 1);
        out.push_back({{a.x, a.y, a.z, 0}, {b.x, b.y, b.z, 0}, {c.x, c.y, c.z, 0}, {color.x, color.y, color.z, 0}});
    }
    return out;
}

static void trees() {
    for (int k = 0; k < 160; ++k) {
        const int many = k < 20 ? k : int(below(k % 20 ? 300 : 5000));
        const auto tris = packed(many, chance(30));
        std::vector<uint32_t> order;
        GiGpuBvh b = chance(50) ? GiGpuBvh::fromPackedTriangles(tris) : GiGpuBvh::fromPackedTrianglesWithSourceOrder(tris, order);
        look(b), add(order), look(giValidateGpuBvh(b));
        for (int i = 0; i < 200; ++i) {
            const float3 from = real3(-12, 12), way = chance(10) ? float3{0, 0, 1} : unit(real3(-1, 1));
            const float limit = real(0, 30);
            const auto h = b.trace(from, way, limit);
            add(h.distance), add(h.normal), add(h.albedo), add(h.trianglesVisited), add(h.nodesVisited);
            const float lift = real(0, 1);
            const auto g = b.traceAdjusted(from, way, limit, lift, [&](uint32_t at, float u, float v, float hit) { return (at + int(u * 8)) % 3 ? hit - lift * v : limit; });
            add(g.distance), add(g.normal), add(g.trianglesVisited);
        }
        GiGpuBvh made;
        add(refitGiGpuCasterCpuReference(tris, made)), look(made);
        for (int i = 0; i < 12 && !b.nodes.empty(); ++i) {
            GiGpuBvh bad = b;
            auto& n = bad.nodes[below(uint32_t(bad.nodes.size()))];
            auto& t = bad.triangles[below(uint32_t(bad.triangles.size()))];
            switch (below(9)) {
                case 0: n.meta[below(2)] = below(uint32_t(bad.nodes.size() + 2)); break;
                case 1: n.meta[2] += below(4); break;
                case 2: n.meta[3] = below(6); break;
                case 3: n.lo.x = NAN; break;
                case 4: n.hi.y = std::nextafter(n.hi.y, -100.f); break;
                case 5: n.hi.z = std::nextafter(std::nextafter(n.hi.z, -100.f), -100.f); break;
                case 6: t.b.y = real(-20, 20); break;
                case 7: t.albedo.x = -1; break;
                default: n.meta[1] = UINT32_MAX;
            }
            look(giValidateGpuBvh(bad, 8192));
        }
    }
    for (size_t many : {size_t(0), size_t(1), size_t(4), size_t(5), size_t(777), size_t(65536), size_t(65537)}) {
        GiGpuCasterRefitTopology t;
        add(makeGiGpuCasterRefitTopology(many, t)), add(t.triangleCount);
        for (const auto& l : t.levels) add(l.first), add(l.count);
        for (const auto& n : t.nodes)
            for (uint32_t m : n.meta) add(m);
    }
    expect("trees for the card", 0xaba61bbb);
}

static void worlds() {
    for (int k = 0; k < 30; ++k) {
        GiChunkedGeometryBuilder builder;
        GiGpuChunkBvhCache cache;
        const bool small = chance(50);
        GiGpuPagedBvhArena arena(small ? 512 : 8192, small ? 4096 + 700 : 2 * 8192 + 4096);
        for (int step = 0; step < 16; ++step) {
            for (uint32_t i = 1 + below(5); i-- > 0;) {
                const uint64_t far = chance(5) ? ~0ull - 30 : 0, id = below(20) + far;
                if (chance(25)) add(builder.remove(id));
                else {
                    const float3 at = real3(-30, 30);
                    auto tris = heap(1 + int(below(small ? 40 : 200)), at, 3, 3);
                    if (chance(3)) tris[0].b.y = NAN;
                    auto shades = colors(chance(5) ? 2 : 3);
                    refused([&] { builder.replace(id, tris, shades); });
                }
            }
            const auto world = builder.publish();
            add(double(world.chunkCount())), add(double(world.triangleCount()));
            for (int i = 0; i < 60; ++i) {
                const float3 from = real3(-40, 40), way = unit(real3(-1, 1));
                float3 n, a;
                GiChunkedGeometrySnapshot::QueryStats q;
                add(world.distance(from, way, real(1, 80), &n, &a, &q)), add(n), add(a), add(q.nodes);
            }
            refused([&] {
                const float3 from = real3(-40, 40);
                const float spacing = real(-.1, 3), way = real(-.2, 10), light = real(-.2, 20);
                const auto p = GiGpuResidencyPlanner::plan(world, from, spacing, 3, 4, 5, way, light, 1 + below(2000));
                for (size_t v : {p.sourceChunks, p.sourceTriangles, p.relevantChunks, p.relevantTriangles, p.excludedRemoteChunks, p.excludedRemoteTriangles}) add(double(v));
                add(p.admitted), add(p.exceededBudget);
                if (p.selected) p.selected->forEachChunk([](uint64_t id, GiBounds b, const StaticShadowGeometry&) { add(double(id)), add(b.min); });
            });
            const auto r = cache.refresh(world);
            add(double(r.chunks)), add(double(r.reused)), add(double(r.rebuilt)), add(double(r.removed));
            look(cache.pack());
            look(giValidateGpuBvh(cache.pack()));
            refused([&] {
                auto plan = arena.plan(world, cache);
                const auto& s = plan.stats;
                for (size_t v : {s.reused, s.rewritten, s.relocated, s.added, s.removed, s.relevantTriangles, s.physicalTriangles, s.physicalNodes, s.tlasNodes, s.suballocatedPages,
                                 s.freeTriangleSlots, s.freeNodeSlots, size_t(s.compacted)})
                    add(double(v));
                look(plan.packet);
                if (chance(80)) arena.commit(std::move(plan));
            });
            for (uint64_t id = 0; id < 20; ++id)
                if (const auto* p = arena.findPage(id)) add(p->triangles.first), add(p->nodes.first), add(p->triangleCount), add(p->nodeCount), add(p->bounds.min);
        }
    }
    for (int k = 0; k < 2000; ++k) {
        GiIndirectLayers l;
        l.baseSource = GiBaseSource(below(chance(5) ? 5 : 4));
        l.hemisphere = real3(0, 1), l.bakedLightmap = real3(0, 1), l.bakedProbes = real3(chance(5) ? -.1 : 0, 1), l.scalableProbes = real3(0, 1);
        l.dynamicBounce = real3(0, 1), l.screenBounce = real3(0, 1), l.indirectOcclusion = real(chance(5) ? -.5 : 0, 1);
        refused([&] {
            const auto m = composeIndirectGi(l);
            add(double(m.owner)), add(m.incident), add(m.unoccluded);
        });
    }
    for (int k = 0; k < 3000; ++k) {
        std::vector<GiGpuBvhNode> old(below(60)), now;
        for (auto& n : old) n.meta[1] = below(3);
        now = old;
        now.resize(below(60));
        for (uint32_t i = below(12); i-- > 0 && !now.empty();) now[below(uint32_t(now.size()))].meta[below(4)] = below(3);
        const bool fresh = chance(10);
        const auto p = giGpuPlanSparsePatch(old, now, fresh, 1 + below(8));
        add(p.full), add(double(p.changed)), add(double(p.elements));
        for (const auto& r : p.ranges) add(double(r.first)), add(double(r.count));
        const uint32_t most = 1 + below(10000), have = below(most + 1), need = below(most + 9);
        refused([&] { add(double(giGpuGrowCapacity(have, need, most))); });
    }
    expect("pieces of a world", 0xbcc5587a);
}

template <class F> static void timed(const char* what, int n, F&& f) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%-40s %14.0f\n", what, best);
}
static void speeds() {
    double sink = 0;
    GiUpdateScheduler s;
    s.configure({0, 0, 0}, 1, 32, 16, 32);
    timed("take 32 of 16384 probes", 20, [&] { for (int i = 0; i < 20; ++i) { auto t = s.claim(32, {16, 8, float(i)}); for (auto& x : t) s.abort(x); sink += t[0].index; } });
    const auto weight = makeGiAttentionWeight({}, {{{3, 3, 3}, 4, 2}, {{9, 3, 3}, 4, 2}});
    timed("take 32 by what matters", 5, [&] { for (int i = 0; i < 5; ++i) { auto t = s.claim(32, {16, 8, float(i)}, weight); for (auto& x : t) s.abort(x); sink += t[0].index; } });
    timed("one ticket done", 1000, [&] { for (int i = 0; i < 1000; ++i) sink += s.complete({uint32_t(i), 0, 0, {}}); });
    timed("mark a box of 8x8x8", 1000, [&] { for (int i = 0; i < 1000; ++i) sink += double(s.invalidate({{4, 4, 4}, {12, 12, 12}}, GiDirtyReason::Geometry)); });
    timed("scroll by a cell", 100, [&] { for (int i = 0; i < 100; ++i) sink += double(s.scroll(i & 1 ? 1 : -1, 0, 0, GiDirtyReason::Geometry).size()); });
    timed("count what waits", 1000, [&] { for (int i = 0; i < 1000; ++i) sink += double(s.pending()); });
    GiWorldDirtyAccumulator changes;
    timed("60 changes of the world", 60, [&] {
        for (int i = 0; i < 60; ++i) {
            const float x = float(i * 37 % 60) * 1.5f;
            changes.submit({GiDirtyReason::Geometry, {{x, 0, 0}, {x + 1, 1, 1}}, {}, false, 0});
        }
        sink += double(changes.flush(s).regions);
    });
    GiChunkedGeometryBuilder builder;
    for (int i = 0; i < 64; ++i) builder.replace(uint64_t(i), heap(200, {float(i % 8) * 6 - 24, 0, float(i / 8) * 6 - 24}, 3, 3), colors(3));
    const auto world = builder.publish();
    const auto part = heap(200, {0, 0, 0}, 3, 3);
    const auto shades = colors(3);
    timed("replace a piece of 200 triangles", 20, [&] { for (int i = 0; i < 20; ++i) builder.replace(7, part, shades); });
    timed("publish 64 pieces", 50, [&] { for (int i = 0; i < 50; ++i) sink += double(builder.publish().chunkCount()); });
    std::vector<float3> ways;
    for (int i = 0; i < 1000; ++i) ways.push_back(unit(real3(-1, 1)));
    timed("a ray through 64 pieces", 1000, [&] { for (auto w : ways) sink += world.distance({0, 1, 0}, w, 40); });
    GiDynamicProbeReference gi;
    gi.configure({-8, -2, -8}, 2, 8, 2, 8, 32, 12);
    gi.setTraceGeometry(world.traceView(), 1);
    gi.setLights({lamp(1), lamp(2), lamp(3)});
    timed("a probe in 64 pieces, 3 lamps", 32, [&] { gi.scheduler().invalidateAll(GiDirtyReason::Lighting); sink += double(gi.update(32, {0, 0, 0}).visibilityRays); });
    StaticShadowGeometry solid;
    solid.triangles = heap(4000, {0, 0, 0}, 20, 3), solid.albedos = colors(3), solid.build();
    gi.setGeometry(&solid, 2);
    timed("a probe in one tree, 3 lamps", 32, [&] { gi.scheduler().invalidateAll(GiDirtyReason::Lighting); sink += double(gi.update(32, {0, 0, 0}).visibilityRays); });
    timed("the light at a point", 1000, [&] { for (int i = 0; i < 1000; ++i) sink += sampleDynamicGi(gi, {-8, -2, -8}, 2, 8, 2, 8, {float(i % 10) - 5, 0, 1}, {0, 1, 0}).x; });
    for (int many : {200, 8000}) {
        const auto tris = packed(many, false);
        timed(many == 200 ? "tree of 200 triangles" : "tree of 8000 triangles", 2, [&] { for (int i = 0; i < 2; ++i) sink += double(GiGpuBvh::fromPackedTriangles(tris).nodes.size()); });
        const auto b = GiGpuBvh::fromPackedTriangles(tris);
        timed("a ray through it", 1000, [&] { for (auto w : ways) sink += b.trace({0, 1, 0}, w, 40).distance; });
        timed("the same with holes", 1000, [&] { for (auto w : ways) sink += b.traceAccepting({0, 1, 0}, w, 40, [](uint32_t i, float, float, float) { return i % 3 != 0; }).distance; });
        timed("check it", 5, [&] { for (int i = 0; i < 5; ++i) sink += double(giValidateGpuBvh(b).maxDepth); });
        GiGpuBvh out;
        timed("boxes level by level", 2, [&] { for (int i = 0; i < 2; ++i) sink += refitGiGpuCasterCpuReference(tris, out); });
        auto now = b.triangles;
        now[7].a.x += 1;
        timed("what differs", 5, [&] { for (int i = 0; i < 5; ++i) sink += double(giGpuPlanSparsePatch(b.triangles, now).elements); });
    }
    GiGpuChunkBvhCache cache;
    cache.refresh(world, 65536);
    GiGpuPagedBvhArena arena(65536, 2 * 65536 + 4096);
    timed("place 64 pieces", 2, [&] { for (int i = 0; i < 2; ++i) sink += double(arena.plan(world, cache).stats.added); });
    arena.commit(arena.plan(world, cache));
    timed("place them when nothing changed", 2, [&] { for (int i = 0; i < 2; ++i) sink += double(arena.plan(world, cache).stats.reused); });
    if (sink == 1) std::printf(" ");
}

int main() {
    if (std::getenv("NEMI_TIME")) return speeds(), 0;
    if (const char* file = std::getenv("NEMI_DUMP")) dump = std::fopen(file, "w");
    lattices();
    bounces();
    trees();
    worlds();
    if (dump) std::fclose(dump);
    if (!failed) std::printf("probe light: ok\n");
    return failed;
}
