// Squares of ground around the eye (engine/render/GeometryClipmap*.h). The recorded results are those of the C++ before.
#include "engine/render/GeometryClipmapOccluderTriangles.h"
#include "engine/render/ConservativeClipAabb.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(const std::string& s) {
    if (dump) std::fprintf(dump, "%s\n", s.c_str());
    for (char c : s) hash = (hash ^ uint32_t(c)) * 16777619u;
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0, refused = 0, done = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}
template <class F> static void run(F&& f) {
    try {
        f();
        ++done;
    } catch (const std::out_of_range&) {
        ++refused;
        add("out of range");
    } catch (const std::invalid_argument&) {
        ++refused;
        add("invalid");
    } catch (const std::exception& e) {
        ++refused;
        add(std::string(e.what()));
    }
}

static uint32_t shape = 0; // of the ground
static int32_t height(int64_t x, int64_t z) {
    if (shape == 0) return 25;
    if (shape == 1) return int32_t((x + 2 * z) / 400);
    if (shape == 2) return int32_t((x / 100 * 37 % 91 + z / 100 * 53 % 77 + 200) % 300);
    if (shape == 3 && x == 1600 && z % 1600 == 0) throw std::runtime_error("no ground here");
    return int32_t((x / 100) * (z / 100) % 700);
}

static GeometryClipmapSettings settings(uint32_t most) {
    GeometryClipmapSettings s;
    s.quarterCells = 4u << below(most);
    s.levels = 1 + below(5);
    s.baseSpacingCm = 25u << below(3);
    return s;
}
static int64_t place(int64_t most) { return int64_t(below(uint32_t(2 * most))) - most; }

static void rings() {
    for (int i = 0; i < 400; ++i)
        run([&] {
            GeometryClipmapSettings s = settings(5);
            if (chance(10)) s.quarterCells = below(80);
            if (chance(10)) s.levels = below(20);
            if (chance(10)) s.baseSpacingCm = below(2000000);
            const int64_t x = chance(5) ? place(1100000000) : place(3000000), z = place(3000000);
            validateGeometryClipmapSettings(s);
            GeometryClipmapPlan p = planGeometryClipmap(s, x, z);
            for (const auto& l : p.active()) add(double(l.originXcm)), add(double(l.originZcm)), add(double(l.spacingCm)), add(double(l.extentCm)), add(int(l.topology));
            add(double(geometryClipmapTriangleCount(p)));
            if (chance(15)) p.levels[below(p.count)].originXcm += p.levels[0].spacingCm * int64_t(below(3));
            if (chance(5)) p.levels[below(p.count)].topology = GeometryClipmapTopology(below(5));
            std::array<float, 16> m{};
            for (float& v : m) v = float(int(below(4001)) - 2000) / 1000.f;
            const int64_t oy = place(10000);
            const GeometryClipmapRenderOriginCm o{x + place(100000), oy, z};
            const float cells = float(below(9)) / 2.f;
            const int64_t span = chance(50) ? 0 : 1600 << below(4);
            for (uint32_t k = 0; k < p.count; ++k) {
                const auto u = makeGeometryClipmapDrawUniforms(p, k, m, o, cells, {0.1f, 0.2f, 0.3f}, span);
                for (int j = 0; j < 4; ++j) add(u.level[j]), add(u.atlas[j]), add(u.parent[j]), add(u.options[j]), add(u.mask[j]);
            }
            const uint32_t side = below(40), vx = below(40), vz = below(40);
            add(geometryClipmapMorphWeight(vx, vz, side, cells));
        });
    expect("squares", taken("squares"), 0x1f773564u);
    for (uint32_t q = 4; q <= 64; q *= 2) {
        const GeometryClipmapTemplates t(q);
        const GeometryClipmapBlockTemplates b(q);
        for (auto v : t.vertices()) add(v.x + 1000 * v.z);
        for (int k = 0; k < 5; ++k) {
            const auto topology = GeometryClipmapTopology(k);
            for (uint32_t i : t.indices(topology)) add(i);
            for (uint32_t i : b.indices(topology)) add(i);
            for (const auto& c : b.blocks(topology))
                add(c.firstIndex), add(c.indexCount), add(c.area2), add(c.minX), add(c.minZ), add(c.maxX), add(c.maxZ);
        }
    }
    expect("blocks", taken("blocks"), 0xab9667c6u);
}

static void seen() {
    const GeometryClipmapBlockTemplates mesh(8);
    int yes = 0;
    for (int i = 0; i < 20000; ++i) {
        const float f = 0.5f + float(below(100)) / 50.f, t = float(below(400)) / 100.f - 2.f, y = float(below(100));
        const float c = (1 - t * t) / (1 + t * t), s = 2 * t / (1 + t * t);
        // Turned about y, seen from a height.
        std::array<float, 16> m{f * c, 0, s * 1.0002f, s, 0, f, 0, 0, -f * s, 0, c * 1.0002f, c, 0, -f * y, -0.2f, 0};
        if (chance(2)) m[below(16)] = INFINITY;
        const auto p = planGeometryClipmap({8, 4, 100}, place(100000), 0);
        const uint32_t level = below(4);
        const auto blocks = mesh.blocks(p.levels[level].topology);
        GeometryClipmapBlockDraw d{level, below(uint32_t(blocks.size())), 0, 0};
        d.minHeightCm = int32_t(place(5000));
        d.maxHeightCm = d.minHeightCm + int32_t(below(3000)) - 20;
        const int64_t ox = place(100000), oz = place(3000);
        const bool half = chance(50);
        const bool v = geometryClipmapBlockVisible(p.levels[level], blocks[d.block], d, m, {ox, 0, oz}, half);
        yes += v;
        add(v);
        double xs[2], ys[2], zs[2];
        for (double* n : {xs, ys, zs}) {
            n[0] = double(place(100000)) / 1000.0;
            n[1] = n[0] + double(below(20000)) / 1000.0 - 0.1;
        }
        add(conservativeClipAabbVisible(xs, ys, zs, m.data(), half));
    }
    if (std::getenv("NEMI_TIME") || dump) std::printf("seen %d of 20000\n", yes);
    expect("what is seen", taken("what is seen"), 0x4d6e0eb8u);
}

static void batches() {
    const uint64_t before = state;
    const GeometryClipmapBlockTemplates mesh(8);
    for (int i = 0; i < 2000; ++i) {
        const auto p = planGeometryClipmap({8, 4, 100}, place(100000), 0);
        const GeometryClipmapRenderOriginCm o{place(100000), 0, place(3000)};
        const float t = float(below(400)) / 100.f - 2.f, c = (1 - t * t) / (1 + t * t), s = 2 * t / (1 + t * t);
        const std::array<float, 16> m{c, 0, s, s, 0, 1, 0, 0, -s, 0, c, c, 0, -20, -0.2f, 0};
        const auto all = makeGeometryClipmapLevelUniforms(p, m, o, 1.5f, {0.5f, 0.25f, 1}, 1600);
        for (uint32_t k = 0; k < p.count; ++k) {
            const auto one = makeGeometryClipmapDrawUniforms(p, k, m, o, 1.5f, {0.5f, 0.25f, 1}, 1600);
            if (std::memcmp(&one, &all[k], sizeof one) != 0) std::printf("FAIL square %u\n", k), failed = 1;
        }
        const uint32_t level = below(4);
        const auto blocks = mesh.blocks(p.levels[level].topology);
        std::vector<GeometryClipmapBlockDraw> draws;
        for (uint32_t b = below(8); b < blocks.size(); b += 1 + below(8)) draws.push_back({level, b, int32_t(place(2000)), int32_t(2000 + below(500))});
        const size_t begin = draws.size() / 4, end = draws.size() - 1;
        size_t first = end, last = end;
        for (size_t k = begin; k < end; ++k) {
            auto d = draws[k];
            d.minHeightCm = std::min(d.minHeightCm - 7, -300), d.maxHeightCm = std::max(d.maxHeightCm + 7, 2100);
            if (!geometryClipmapBlockVisible(p.levels[level], blocks[d.block], d, m, o, true)) continue;
            if (first == end) first = k;
            last = k;
        }
        if (geometryClipmapVisibleBlocks(p.levels[level], blocks, draws, begin, end, 7, -300, 2100, m, o, true) != std::pair{first, last})
            std::printf("FAIL range\n"), failed = 1;
    }
    state = before;
}

static void addBatch(const std::optional<GeometryClipmapHeightBatch>& b) {
    add(b.has_value());
    if (!b) return;
    for (const auto& u : b->uploads) add(u.layer), add(u.x), add(u.z), add(u.width), add(u.height), add(double(u.firstTexel));
    for (float v : b->metres) add(v);
}

static void heights() {
    size_t asked = 0;
    for (int i = 0; i < 30; ++i) {
        shape = below(3);
        const uint32_t rooms[] = {1, 3, 16, 100, 4096};
        const uint32_t room = rooms[below(5)];
        GeometryClipmapHeightPages pages([&](int64_t x, int64_t z) { return ++asked, height(x, z); }, room);
        GeometryClipmapHeightStamp stamp{1, 1};
        pages.advance(stamp);
        const GeometryClipmapSettings s = settings(3);
        int64_t x = place(2000000), z = place(2000000);
        std::optional<GeometryClipmapHeightWindow> window;
        for (int step = 0; step < 8; ++step)
            run([&] {
                x += place(3000);
                z += chance(50) ? 0 : place(300);
                if (chance(40)) {
                    std::vector<GeometryClipmapHeightRect> dirty(below(4));
                    for (auto& r : dirty) {
                        r.minX = x + place(4000);
                        r.minZ = z + place(4000);
                        r.maxX = r.minX + int64_t(below(2000));
                        r.maxZ = r.minZ + int64_t(below(2000)) - 10;
                    }
                    const GeometryClipmapHeightDelta delta{stamp, dirty};
                    GeometryClipmapHeightStamp next{stamp.epoch, stamp.revision + 1};
                    if (chance(10)) ++next.epoch;
                    pages.advance(next, chance(80) ? &delta : nullptr);
                    stamp = next;
                }
                const auto plan = planGeometryClipmap(s, x, z);
                if (chance(20)) {
                    // What such a call leaves in the pages is not the same as before.
                    GeometryClipmapHeightPages other(height, 8);
                    other.advance(stamp);
                    addBatch(prepareGeometryClipmapHeights(other, plan, window, below(20000)));
                }
                auto batch = prepareGeometryClipmapHeights(pages, plan, window);
                addBatch(batch);
                add(double(pages.residentPages()));
                const int64_t spacing = plan.levels[0].spacingCm;
                const int64_t ax = place(3000) * spacing, az = place(3000) * spacing + (chance(5) ? 1 : 0);
                add(pages.sampleCm(spacing, ax, az));
                if (!batch) return;
                if (chance(5) && !batch->uploads.empty()) ++batch->uploads[below(uint32_t(batch->uploads.size()))].width;
                const bool fails = chance(5);
                add(publishGeometryClipmapHeights(pages, *batch, window, [&](const GeometryClipmapHeightUpload& u, std::span<const float> v) {
                    add(double(u.firstTexel)), add(double(v.size()));
                    return !fails;
                }));
                add(window.has_value());
            });
        add(double(asked));
    }
    expect("heights", taken("heights"), 0x7ebfea44u);
}

struct Scene {
    std::vector<std::vector<GeometryClipmapBoundaryPoint>> edges;
    std::vector<GeometryClipmapCoverageTile> tiles;
};

// Tiles under and around the squares, most of them with the edges that the squares have.
static Scene scene(const GeometryClipmapPlan& p, GeometryClipmapHeightStamp stamp, int64_t span, uint32_t wild) {
    Scene out;
    const auto& o = p.levels[p.count - 1];
    const auto down = [&](int64_t v) { return v / span - (v % span < 0 ? 1 : 0); };
    const int64_t x0 = down(o.originXcm) - 1, x1 = down(o.originXcm + o.extentCm - 1) + 1;
    const int64_t z0 = down(o.originZcm) - 1, z1 = down(o.originZcm + o.extentCm - 1) + 1;
    const size_t count = size_t((x1 - x0 + 1) * (z1 - z0 + 1));
    out.edges.reserve(count * 4);
    for (int64_t x = x0; x <= x1; ++x)
        for (int64_t z = z0; z <= z1; ++z) {
            if (below(1000) < wild) continue;
            GeometryClipmapCoverageTile t;
            t.key = {int32_t(x), int32_t(z)};
            const bool inside = x > x0 && x < x1 && z > z0 && z < z1;
            t.kind = below(100) >= wild ? inside ? GeometryClipmapSurfaceKind::Heightfield : GeometryClipmapSurfaceKind::AuthoredMesh
                                        : GeometryClipmapSurfaceKind(below(7));
            t.stamp = stamp;
            t.ready = below(300) >= wild;
            t.triangles = 32u << (2 * below(4));
            t.drawCalls = 1 + below(2);
            for (int side = 0; side < 4; ++side) {
                const int64_t from = (side < 2 ? z : x) * span, fixed = ((side < 2 ? x : z) + (side & 1)) * span;
                // The step of the square that is there.
                int64_t step = p.levels[p.count - 1].spacingCm;
                for (uint32_t l = p.count; l-- > 0;) {
                    const auto& r = p.levels[l];
                    const int64_t ax = side < 2 ? fixed : from, az = side < 2 ? from : fixed;
                    if (ax >= r.originXcm && ax < r.originXcm + r.extentCm && az >= r.originZcm && az < r.originZcm + r.extentCm) step = r.spacingCm;
                }
                if (side == 0 ? x == x1 : side == 1 ? x == x0 : side == 2 ? z == z1 : z == z0) step *= 2;
                if (below(200) < wild) step = std::max<int64_t>(step / 2, 1);
                std::vector<GeometryClipmapBoundaryPoint> e;
                for (int64_t at = 0; at < span; at += step) e.push_back({from + at, height(side < 2 ? fixed : from + at, side < 2 ? from + at : fixed)});
                e.push_back({from + span, height(side < 2 ? fixed : from + span, side < 2 ? from + span : fixed)});
                if (below(100) < wild) e[below(uint32_t(e.size()))].heightCm += int32_t(below(80));
                if (below(100) < wild && e.size() > 2) e.erase(e.begin() + 1 + below(uint32_t(e.size() - 2)));
                out.edges.push_back(std::move(e));
                t.edges[size_t(side)] = out.edges.back();
            }
            out.tiles.push_back(t);
        }
    return out;
}

static void cover() {
    std::array<int, 11> reasons{}, masked{};
    int triangles = 0, sets = 0, baked = 0;
    size_t moved = 0;
    for (int i = 0; i < 500; ++i) {
        const GeometryClipmapSettings s{4u << below(3), 1 + below(4), 100};
        const GeometryClipmapBlockTemplates mesh(s.quarterCells);
        shape = 0;
        const uint32_t kind = below(10);
        const int64_t span = int64_t(s.baseSpacingCm) << (2 + below(4));
        const int64_t x = below(40) * span - 20 * span, z = below(40) * span - 20 * span;
        const GeometryClipmapHeightStamp stamp{1, 7};
        const GeometryClipmapHeightWindow window{planGeometryClipmap(s, x, z), stamp};
        shape = kind < 3 ? 0 : kind < 6 ? 1 : 2;
        Scene d = scene(window.plan, stamp, span, chance(30) ? 0 : 1 + below(20));
        if (chance(2) && !d.tiles.empty()) d.tiles.push_back(d.tiles[0]);
        if (kind == 9) shape = 3;
        GeometryClipmapMaskedSettings m;
        m.route.mode = chance(70) ? GeometryClipmapRouteMode::PreferClipmap : GeometryClipmapRouteMode(below(3));
        if (chance(5)) m.route.maxTiles = below(100);
        if (chance(3)) m.maxBlocks = below(400);
        m.transition.enabled = chance(70);
        m.transition.morphCells = float(below(4));
        m.transition.maxHeightDeltaCm = int32_t(below(300));
        if (chance(10)) m.transition.maxTransitionTriangles = below(300);
        const GeometryClipmapHeightStamp now{1, chance(2) ? 8u : 7u};
        const auto sample = [](int64_t a, int64_t b) { return height(a, b); };
        run([&] {
            const auto r = planGeometryClipmapCoverage(window, now, 3, span, d.tiles, sample, m.route);
            ++reasons[size_t(r.reason)];
            add(int(r.reason));
            for (const auto& k : r.suppressed) add(k.x), add(k.z);
            add(double(r.fallbackTriangles)), add(double(r.fallbackDrawCalls)), add(double(r.clipmapTriangles)), add(double(r.clipmapDrawCalls));
        });
        run([&] {
            const auto r = planGeometryClipmapMaskedCoverage(mesh, window, now, 3, span, d.tiles, sample, m);
            ++masked[size_t(r.reason)];
            add(int(r.reason)), add(r.morphCells);
            for (const auto& k : r.suppressed) add(k.x), add(k.z);
            for (const auto& b : r.blocks) add(b.level), add(b.block), add(b.minHeightCm), add(b.maxHeightCm);
            for (const auto& v : r.transition.vertices) add(v.xHigh), add(v.zHigh), add(v.xLow), add(v.zLow), add(v.heightMetres);
            add(double(r.transition.indices.size()));
            moved += r.transition.indices.size() / 3;
            if (!r.selected()) return;
            add(double(r.transitionBlocks)), add(double(r.fallbackTriangles)), add(double(r.fallbackDrawCalls)), add(double(r.clipmapTriangles)), add(double(r.clipmapDrawCalls));
            GeometryClipmapHeightPages pages(height, 64);
            pages.advance(stamp);
            GeometryClipmapMaskedPlan mask = r;
            if (chance(20)) mask.morphCells = 0;
            if (chance(3) && !mask.blocks.empty()) mask.blocks.pop_back();
            if (chance(3) && !mask.transition.empty()) mask.transition.vertices[below(uint32_t(mask.transition.vertices.size()))].xLow += float(below(3)) / 2.f;
            const size_t n = 4 * s.quarterCells + 1;
            std::vector<float> lift;
            GeometryClipmapBakedMorphLease lease;
            if (mask.transition.empty() && chance(30)) {
                lift.resize(n * n * s.levels);
                for (float& v : lift) v = float(below(100)) / 100.f;
            } else if (mask.transition.empty() && chance(50)) {
                auto batch = prepareGeometryClipmapHeights(pages, window.plan);
                lease = bakeGeometryClipmapMorph(pages, *batch, {mask.morphCells, span});
                add(lease != nullptr);
                if (lease) {
                    ++baked;
                    add(lease->minHeightCm), add(lease->maxHeightCm);
                    for (float v : lease->metres) add(v);
                }
            }
            const int64_t oy = place(1000), ox = x + place(5000);
            const auto t = extractGeometryClipmapMaskedOccluders(pages, mesh, window, mask, {ox, oy, z}, 65536, lift, lease.get());
            add(t.has_value());
            if (!t) return;
            ++sets;
            triangles += int(t->size());
            for (const auto& a : *t)
                for (const auto& v : a.vertices)
                    for (float f : v) add(f);
        });
    }
    if (std::getenv("NEMI_TIME") || dump) {
        std::printf("whole:");
        for (int v : reasons) std::printf(" %d", v);
        std::printf("\nmasked:");
        for (int v : masked) std::printf(" %d", v);
        std::printf("\n%zu triangles at moved edges, %d sets of %d triangles for the light, %d baked\n", moved, sets, triangles, baked);
    }
    expect("tiles", taken("tiles"), 0x7c8a2f10u);
}

template <class F> static void time(const char* what, F&& f) {
    double best = 1e9;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        int n = 0;
        double us = 0;
        while (us < 20000) f(), ++n, us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count();
        best = std::min(best, us / n);
    }
    std::printf("%-28s %10.3f us\n", what, best);
}

static void times() {
    volatile double keep = 0;
    shape = 1;
    const GeometryClipmapSettings s{16, 8, 100};
    int64_t x = 0;
    time("plan of 8 squares", [&] { keep = keep + double(planGeometryClipmap(s, x += 137, 0).levels[3].originXcm); });
    const auto p = planGeometryClipmap(s, 0, 0);
    std::array<float, 16> m{1, 0, 0.5f, 0.5f, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, -0.1f, 0};
    time("numbers of 8 squares", [&] {
        for (uint32_t i = 0; i < 8; ++i) keep = keep + makeGeometryClipmapDrawUniforms(p, i, m, {}).atlas[0];
    });
    time("the same at once", [&] {
        keep = keep + makeGeometryClipmapLevelUniforms(p, m, {})[0].atlas[0];
    });
    time("templates of blocks", [&] { keep = keep + double(GeometryClipmapBlockTemplates(16).indices(GeometryClipmapTopology::Centre).size()); });
    const GeometryClipmapBlockTemplates mesh(16);
    time("1000 blocks seen", [&] {
        const auto blocks = mesh.blocks(GeometryClipmapTopology::Centre);
        for (uint32_t i = 0; i < 1000; ++i) keep = keep + geometryClipmapBlockVisible(p.levels[0], blocks[i], {0, i, 0, 100}, m, {0, 200, 0}, true);
    });
    {
        time("heights, all new", [&] {
            GeometryClipmapHeightPages pages(height);
            pages.advance({1, 1});
            keep = keep + double(prepareGeometryClipmapHeights(pages, p)->metres.size());
        });
        GeometryClipmapHeightPages pages(height);
        pages.advance({1, 1});
        time("heights, all kept", [&] { keep = keep + double(prepareGeometryClipmapHeights(pages, p)->metres.size()); });
        std::optional<GeometryClipmapHeightWindow> window{{p, {1, 1}}};
        time("heights, 2 m further", [&] { keep = keep + double(prepareGeometryClipmapHeights(pages, planGeometryClipmap(s, 200, 0), window)->metres.size()); });
        time("1000 single heights", [&] {
            for (int i = 0; i < 1000; ++i) keep = keep + pages.sampleCm(100, (i * 37 % 64) * 100, (i * 11 % 64) * 100);
        });
        time("baked change", [&] {
            auto batch = prepareGeometryClipmapHeights(pages, p);
            keep = keep + double(bakeGeometryClipmapMorph(pages, *batch, {2.f, 1600})->minHeightCm);
        });
    }
    const GeometryClipmapSettings few{16, 4, 100};
    const GeometryClipmapHeightWindow w{planGeometryClipmap(few, 0, 0), {1, 1}};
    const Scene d = scene(w.plan, {1, 1}, 1600, 0);
    const auto sample = [](int64_t a, int64_t b) { return height(a, b); };
    GeometryClipmapMaskedSettings ms;
    ms.route.mode = GeometryClipmapRouteMode::PreferClipmap;
    ms.transition.enabled = true;
    ms.transition.morphCells = 2;
    time("whole cover", [&] { keep = keep + int(planGeometryClipmapCoverage(w, {1, 1}, 1, 1600, d.tiles, sample, ms.route).reason); });
    time("masked cover", [&] { keep = keep + double(planGeometryClipmapMaskedCoverage(mesh, w, {1, 1}, 1, 1600, d.tiles, sample, ms).blocks.size()); });
    ms.transition.morphCells = 0;
    const auto mask = planGeometryClipmapMaskedCoverage(mesh, w, {1, 1}, 1, 1600, d.tiles, sample, ms);
    GeometryClipmapHeightPages pages(height);
    pages.advance({1, 1});
    std::printf("%zu tiles, %zu blocks\n", d.tiles.size(), mask.blocks.size());
    time("triangles for the light", [&] { keep = keep + double(extractGeometryClipmapMaskedOccluders(pages, mesh, w, mask, {}, 65536)->size()); });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    rings();
    seen();
    batches();
    heights();
    cover();
    std::printf("%d done, %d refused\n", done, refused);
    if (std::getenv("NEMI_TIME")) times();
    return failed;
}
