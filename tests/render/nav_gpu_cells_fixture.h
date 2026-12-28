#pragma once
#include "nav_gpu_paths_fixture.h"
#include "engine/core/FixedMath.h"
#include "engine/nav/GpuCellSearch.h"
#if NEMI_NAV_GPU_MAP_GRID   // runners that link the map grid (Linux Vulkan / GLES, Metal)
#include "engine/nav/MapGrid.h"
#endif

// The kernels of GpuCellSearch must give what the searches over the cells of a map give (engine/fledge/MapWays.h), bit for
// bit: ways with limits and to the nearest cell, costs between the doors of tiles, routes over tiles, fields as a whole
// and by tiles, the way down. On a flat map with levels, ramps, room and cells to avoid, and on one that closes around in x.
namespace nemi::nav::test {

namespace cells_detail {
struct Scene {
    int w = 0, h = 0;
    std::vector<uint8_t> open, ramp, room, taken, steps;
    std::vector<int8_t> level;
    std::vector<int32_t> beside;   // of the closed map
    std::vector<Real> middles;
    fledge::MapTiles tiles;
    Real scale{};
    size_t cells() const { return open.size(); }
    fledge::MapLand land() const { return {w, h, steps, open, beside, 0, 0, {}, middles}; }
    fledge::MapAim aim(int goal) const {
        if (beside.empty()) return {goal % w, goal / w, {}};
        const Real* m = middles.data() + size_t(goal) * 3;
        return {0, 0, {m[0], m[1], m[2], scale}};
    }
    uint32_t guess(int cell, int goal) const {
        Real sum{};
        for (size_t k = 0; k < 3; ++k) { const Real gap = middles[size_t(cell) * 3 + k] - middles[size_t(goal) * 3 + k]; sum += gap * gap; }
        return uint32_t((fxSqrt(sum) * scale).floorInt());
    }
};
inline Scene makeScene(int w, int h, uint32_t seed, bool around) {
    Rng r(seed);
    Scene s; s.w = w; s.h = h;
    const size_t n = size_t(w * h);
    s.open.assign(n, 1); s.ramp.assign(n, 0); s.level.assign(n, 0); s.steps.assign(n, 0);
    for (int k = 0; k < w * h / 90; ++k) {
        const int x0 = int(r.next() % uint32_t(w)), y0 = int(r.next() % uint32_t(h)), rw = 3 + int(r.next() % 9), rh = 3 + int(r.next() % 9);
        const int8_t lv = int8_t(r.next() % 3);
        for (int y = y0; y < std::min(h, y0 + rh); ++y) for (int x = x0; x < std::min(w, x0 + rw); ++x) s.level[size_t(y * w + x)] = lv;
    }
    for (size_t c = 0; c < n; ++c) {
        if (r.next() % 100 < 9) s.open[c] = 0;
        s.ramp[c] = r.next() % 3 == 0;
        s.room.push_back(uint8_t(r.next() % 4));
        s.taken.push_back(r.next() % 100 < 6);
    }
    fledge::MapGround ground{w, h, {}, s.open, s.ramp, s.level, true};
    if (!around) {
        fledge::mapSteps(ground, {0, 0, w - 1, h - 1}, s.steps);
        s.tiles = fledge::MapTiles::flat(w, h);
        return s;
    }
    const int k = fledge::kMapTile;
    s.tiles.of.assign(n, -1);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            for (int d = 0; d < 8; ++d) {
                const int nx = (x + fledge::kMapRight[d] + w) % w, ny = y + fledge::kMapDown[d];
                s.beside.push_back(ny >= 0 && ny < h ? ny * w + nx : -1);
            }
            const Real turn = Real::fromRatio(x, w);
            s.middles.insert(s.middles.end(), {fxCosTurns(turn), Real::fromRatio(6 * y, w), fxSinTurns(turn)});
        }
    int count = 0;
    for (int y0 = 0; y0 < h; y0 += k)
        for (int x0 = 0; x0 < w; x0 += k, ++count) {
            const int cw = std::min(k, w - x0), ch = std::min(k, h - y0);
            for (int y = y0; y < y0 + ch; ++y) for (int x = x0; x < x0 + cw; ++x) s.tiles.of[size_t(y * w + x)] = count;
            s.tiles.parts.insert(s.tiles.parts.end(), {x0, y0, cw, ch});
        }
    s.tiles.first = {0, count};
    s.scale = Real::fromInt(w * 10) / 7;
    ground.beside = s.beside;
    fledge::mapRoundSteps(ground, {}, s.steps);
    return s;
}
inline int openCellOf(Rng& r, const Scene& s) { for (;;) { const int c = int(r.next() % uint32_t(s.cells())); if (s.open[size_t(c)]) return c; } }

struct Run {
    std::vector<std::array<uint32_t, 4>> res;
    std::vector<uint32_t> scratch, path;
    uint32_t stride = 0, pathCap = 0;
    uint32_t g(size_t q, uint32_t node) const { return scratch[q * stride + node]; }
    std::vector<int> cells(size_t q) const {
        std::vector<int> c;
        for (uint32_t k = 0; k < res[q][2]; ++k) c.push_back(int(path[q * pathCap + k]));
        return c;
    }
};
inline Run search(gfx::Device& d, GpuCellSearch& gs, const GpuCellData& data, const std::vector<GpuCellQuery>& qs, uint32_t heapCap) {
    Run out;
    uint32_t maxN = 1;
    for (const auto& q : qs) maxN = std::max(maxN, q.nodes);
    out.stride = 2 * maxN; out.pathCap = maxN + 1;
    Buffers b(d);
    const auto db = b.upload(data.words), qb = b.upload(gpuCellQueryWords(qs));
    const auto sb = b.make(size_t(out.stride) * qs.size() * 4), hb = b.make(size_t(heapCap) * qs.size() * 16);
    const auto rb = b.make(qs.size() * 16), pb = b.make(size_t(out.pathCap) * qs.size() * 4);
    GpuCellParams p;
    p.info = {uint32_t(qs.size()), out.stride, heapCap, out.pathCap};
    submit(d, [&] { return gs.encodeSearch(d, db, qb, sb, hb, rb, pb, p); });
    out.res = b.read<std::array<uint32_t, 4>>(rb, qs.size());
    out.scratch = b.read<uint32_t>(sb, size_t(out.stride) * qs.size());
    out.path = b.read<uint32_t>(pb, size_t(out.pathCap) * qs.size());
    for (size_t i = 0; i < qs.size(); ++i) require(!(out.res[i][3] & 6u), "cell search overflow " + std::to_string(i), d);
    return out;
}
inline uint32_t heapFor(const fledge::MapTable& t) { return uint32_t(t.steps.size()) + t.nodes() + 64; }

inline std::vector<uint32_t> costsOf(const Run& run, size_t q, uint32_t nodes) {
    const auto first = run.scratch.begin() + int64_t(q * run.stride);
    return {first, first + nodes};
}
inline uint32_t placeIn(const Scene& s, int tile, int cell) {
    const auto [x, y, cw, ch] = s.tiles.part(s.w, s.h, tile);
    return uint32_t((cell / s.w - y) * cw + (cell % s.w - x));
}
// A query from seeds of a tile, or of the whole map for -1.
inline GpuCellQuery seeded(const Scene& s, GpuCellData& data, const fledge::MapTable& table, int tile, const fledge::MapSeeds& seeds) {
    GpuCellQuery q;
    q.first = data.add(table); q.nodes = table.nodes();
    std::vector<std::array<uint32_t, 2>> words;
    for (int64_t seed : seeds) words.push_back({tile < 0 ? uint32_t(seed >> 32) : placeIn(s, tile, int(seed >> 32)), uint32_t(seed)});
    q.seedCount = uint32_t(words.size()); q.seeds = data.add(words);
    return q;
}

struct Counts { size_t ways = 0, nearest = 0, between = 0, routes = 0, costs = 0, doors = 0, down = 0; };

inline void checkWays(gfx::Device& d, GpuCellSearch& gs, const Scene& s, Rng& r, int size, const std::string& at, Counts& n) {
    struct Ask { int from, to, most; };
    std::vector<Ask> asks;
    GpuCellData data;
    std::vector<GpuCellQuery> queries;
    uint32_t heap = 64;
    const auto body = [&](const Ask& a) { return fledge::MapBody{size, a.from, a.to, s.room, s.taken}; };
    for (int k = 0; k < 24; ++k) {
        const int from = openCellOf(r, s), to = openCellOf(r, s);
        asks.push_back({from, to, k % 6 == 1 ? 20 + int(r.next() % 60) : 40000});
        const fledge::MapTable table = fledge::mapCellTable(s.land(), body(asks.back()));
        heap = std::max(heap, heapFor(table));
        GpuCellQuery q;
        q.first = data.add(table); q.nodes = table.nodes(); q.start = uint32_t(from); q.goal = uint32_t(to); q.maxSettled = uint32_t(asks.back().most);
        if (s.beside.empty()) { q.heuristic = uint32_t(GpuCellHeuristic::Octile); q.heurArg = uint32_t(s.w); }
        else {
            std::vector<uint32_t> guess;
            for (int c = 0; c < int(s.cells()); ++c) guess.push_back(s.guess(c, to));
            q.heuristic = uint32_t(GpuCellHeuristic::Table); q.heurArg = data.add(guess);
        }
        queries.push_back(q);
    }
    const Run run = search(d, gs, data, queries, heap);
    fledge::MapRows rows;
    for (size_t i = 0; i < asks.size(); ++i) {
        std::vector<int> cells;
        const bool found = fledge::mapWay(rows, s.land(), body(asks[i]), s.aim(asks[i].to), asks[i].from, asks[i].to, asks[i].most, cells);
        require(run.res[i][0] == (found ? 1u : 0u), at + " way found " + std::to_string(i), d);
        require(run.cells(i) == cells, at + " way " + std::to_string(i), d);
        ++n.ways; n.nearest += !found;
    }
}

inline void checkDoors(gfx::Device& d, GpuCellSearch& gs, const Scene& s, const fledge::MapDoors& doors, Rng& r, const std::string& at, Counts& n) {
    GpuCellData data;
    std::vector<GpuCellQuery> queries;
    std::vector<std::array<int, 2>> who;
    uint32_t heap = 64;
    for (int tile = 0; tile < s.tiles.count(); ++tile) {
        if (!doors.count(tile)) continue;
        const fledge::MapTable table = fledge::mapTileTable(s.land(), s.tiles, tile);
        heap = std::max(heap, heapFor(table));
        const uint32_t first = data.add(table);
        for (int i = 0; i < doors.count(tile); ++i) {
            GpuCellQuery q;
            q.first = first; q.nodes = table.nodes(); q.start = placeIn(s, tile, doors.cell(tile, i));
            queries.push_back(q); who.push_back({tile, i});
        }
    }
    const Run run = search(d, gs, data, queries, heap);
    for (size_t q = 0; q < who.size(); ++q) {
        const auto [tile, i] = who[q];
        for (int j = 0; j < doors.count(tile); ++j, ++n.between)
            require(int(run.g(q, placeIn(s, tile, doors.cell(tile, j)))) == doors.between(tile, i, j), at + " cost between doors", d);
    }
    for (int k = 0; k < 16; ++k) {
        const int from = openCellOf(r, s), to = openCellOf(r, s);
        if (s.tiles.tileOf(s.w, from) == s.tiles.tileOf(s.w, to)) continue;
        const std::vector<int> want = fledge::mapRoute(s.land(), s.tiles, doors, s.aim(to), 0, from, to);
        const fledge::MapRouteTable route = fledge::mapRouteTable(s.land(), s.tiles, doors, s.aim(to), 0, from, to);
        GpuCellData words;
        GpuCellQuery q;
        q.first = words.add(route.table); q.nodes = route.table.nodes(); q.start = q.nodes - 2; q.goal = q.nodes - 1;
        q.heuristic = uint32_t(GpuCellHeuristic::Table); q.heurArg = words.add(route.guess);
        const Run way = search(d, gs, words, {q}, heapFor(route.table));
        require(way.res[0][0] == (want.empty() ? 0u : 1u), at + " route found", d);
        std::vector<int> got;
        if (!want.empty()) for (int id : way.cells(0)) got.push_back(route.cells[size_t(id)]);
        require(got == want, at + " route", d);
        ++n.routes;
    }
}

inline void checkField(gfx::Device& d, GpuCellSearch& gs, const Scene& s, const fledge::MapDoors& doors, Rng& r, int size, const std::string& at, Counts& n) {
    std::vector<int32_t> goals{openCellOf(r, s)};
    for (int k = 0; k < 8; ++k) {
        const int x = goals[0] % s.w + fledge::kMapRight[k], y = goals[0] / s.w + fledge::kMapDown[k];
        if (x >= 0 && y >= 0 && x < s.w && y < s.h && s.open[size_t(y * s.w + x)]) goals.push_back(y * s.w + x);
    }
    fledge::MapSeeds seeds;
    for (int32_t goal : goals) seeds.push_back(int64_t(goal) << 32);
    const std::vector<uint32_t> value = fledge::mapCosts(s.land(), s.tiles, -1, seeds, size, s.room);
    {
        GpuCellData data;
        const fledge::MapTable table = fledge::mapBackTable(s.land(), s.tiles, -1, size, s.room);
        const Run run = search(d, gs, data, {seeded(s, data, table, -1, seeds)}, heapFor(table));
        require(costsOf(run, 0, table.nodes()) == value, at + " field", d);
        n.costs += value.size();
    }
    {
        const fledge::MapTable table = fledge::mapCellTable(s.land(), {size, -1, -1, s.room, {}});
        GpuCellData data; data.add(table);
        Buffers b(d);
        const auto steps = b.upload(data.words), values = b.upload(value), out = b.make(s.cells() * 4);
        GpuCellParams p; p.info = {uint32_t(s.cells()), 0, 0, 0};
        submit(d, [&] { return gs.encodeDescent(d, steps, values, out, p); });
        const auto got = b.read<uint32_t>(out, s.cells());
        for (size_t c = 0; c < s.cells(); ++c) {
            std::array<uint32_t, 8> around{};
            std::array<uint32_t, 8> place{};
            uint32_t e = table.first[c];
            for (size_t k = 0; k < 8; ++k)
                if (s.steps[c] >> k & 1) { place[k] = e; around[k] = value[table.steps[e++][0]]; }
            const int way = fledge::mapDown(s.land(), int(c), value[c], around, size, s.room);
            require(got[c] == (way < 0 ? kGpuCellNone : place[size_t(way)]), at + " way down", d);
            n.down += way >= 0;
        }
    }
    fledge::MapField field;
    field.start(s.land(), s.tiles, doors, goals);
    std::vector<std::array<uint32_t, 2>> near;
    for (size_t id = 0; id < field.cost.size(); ++id) if (field.cost[id] != fledge::kMapNever) near.push_back({uint32_t(id), field.cost[id]});
    GpuCellData data;
    std::vector<GpuCellQuery> queries;
    std::vector<std::vector<uint32_t>> want;
    uint32_t heap = 64;
    for (int tile = 0; tile < s.tiles.count(); ++tile) {
        const fledge::MapSeeds from = field.seeds(s.land(), s.tiles, doors, tile);
        if (from.empty()) continue;
        const fledge::MapTable table = fledge::mapBackTable(s.land(), s.tiles, tile);
        heap = std::max(heap, heapFor(table) + uint32_t(from.size()));
        want.push_back(fledge::mapCosts(s.land(), s.tiles, tile, from));
        queries.push_back(seeded(s, data, table, tile, from));
    }
    const Run run = search(d, gs, data, queries, heap);
    for (size_t q = 0; q < want.size(); ++q) {
        require(costsOf(run, q, queries[q].nodes) == want[q], at + " field of a tile", d);
        n.costs += want[q].size();
    }
    if (near.empty()) return;
    const fledge::MapTable table = fledge::mapDoorTable(s.land(), s.tiles, doors);
    GpuCellData words;
    GpuCellQuery q;
    q.first = words.add(table); q.nodes = table.nodes(); q.seedCount = uint32_t(near.size()); q.seeds = words.add(near);
    require(costsOf(search(d, gs, words, {q}, heapFor(table)), 0, table.nodes()) == field.cost, at + " costs of the doors", d);
    n.doors += table.nodes();
}
} // namespace cells_detail

inline void runCells(gfx::Device& d) {
    using namespace cells_detail;
    if (!GpuCellSearch::supported(d)) { std::cout << "NAV GPU cells SKIP\n"; return; }
    GpuCellSearch gs;
    require(gs.initialize(d), "compile cell search kernels", d);
    Counts n;
    for (uint32_t k = 0; k < 6; ++k) {
        const bool around = k % 2;
        const int size = int(k / 2);
        const Scene s = makeScene(40 + size * 13, 33 + size * 9, 9100 + k, around);
        Rng r(9200 + k);
        const std::string at = std::string(around ? "closed" : "flat") + " map " + std::to_string(size);
        fledge::MapDoors doors(s.tiles.count());
        doors.refresh(s.land(), s.tiles);
        checkWays(d, gs, s, r, size + 1, at, n);
        checkDoors(d, gs, s, doors, r, at, n);
        checkField(d, gs, s, doors, r, size, at, n);
    }
    // ---- the map grid's asynchronous requests with the A* stage as a GPU batch: begin on the CPU, search on the GPU
    //      over the grid's own step table, finish (string pulling) on the CPU; must equal findPath bit for bit
    size_t gridGpu = 0, gridWhole = 0;
#if NEMI_NAV_GPU_MAP_GRID
    constexpr uint8_t kGround = 1;   // the map grid's walking layer
    for (int big = 0; big < 2; ++big) {
        game::MapGrid g;
        const int W = big ? 260 : 72, H = big ? 70 : 56;
        g.init(W, H);
        Rng r(9300 + uint32_t(big));
        for (int k = 0; k < W * H / 12; ++k) g.flags[size_t(g.index(int(r.next() % uint32_t(W)), int(r.next() % uint32_t(H))))] = game::kCellWater;
        for (int x = 3; x < W - 3; ++x) if (x % 29) g.flags[size_t(g.index(x, H / 2))] = game::kCellWater;
        std::vector<game::MapPathJob> jobs;
        std::vector<fledge::MapTable> tables;
        GpuCellData data;
        std::vector<GpuCellQuery> gq;
        std::vector<std::vector<Vec3>> want;
        std::vector<bool> wantFound;
        for (int k = 0; k < 40; ++k) {
            const Vec3 a = g.cellCenter(int(r.next() % uint32_t(W)), int(r.next() % uint32_t(H))), b = g.cellCenter(int(r.next() % uint32_t(W)), int(r.next() % uint32_t(H)));
            game::MapPathJob j;
            j.from = a; j.to = b; j.layer = kGround; j.maxNodes = k % 7 == 3 ? 60 : 40000; j.clear = k % 3; j.soft = false;
            std::vector<Vec3> ref;
            const bool rf = g.findPath(a, b, kGround, ref, j.maxNodes, j.clear, false);
            if (g.beginPath(j)) { ++gridWhole; require(j.found == rf && j.out == ref, "map grid whole request", d); continue; }
            tables.push_back(g.pathStepTable(j));
            GpuCellQuery q;
            q.first = data.add(tables.back()); q.nodes = uint32_t(W * H); q.start = uint32_t(g.index(j.sx, j.sy)); q.goal = uint32_t(g.index(j.gx, j.gy));
            q.maxSettled = uint32_t(j.maxNodes); q.heuristic = uint32_t(GpuCellHeuristic::Octile); q.heurArg = uint32_t(W);
            gq.push_back(q); jobs.push_back(std::move(j)); want.push_back(ref); wantFound.push_back(rf);
        }
        if (gq.empty()) continue;
        uint32_t heap = 64;
        for (auto& t : tables) heap = std::max(heap, heapFor(t));
        const Run run = search(d, gs, data, gq, heap);
        for (size_t i = 0; i < jobs.size(); ++i) {
            g.finishPathCells(jobs[i], run.cells(i), run.res[i][0] != 0);
            require(jobs[i].found == wantFound[i] && jobs[i].out == want[i], "map grid GPU request " + std::to_string(i), d);
            ++gridGpu;
        }
    }
#endif
    gs.shutdown(d);
    std::cout << "NAV GPU cell searches parity PASS (" << n.ways << " ways, " << n.nearest << " to the nearest cell; " << n.between << " costs between doors; "
              << n.routes << " routes over tiles; " << n.costs << " field costs, " << n.doors << " doors, " << n.down << " steps down; map grid requests: " << gridGpu
              << " searches on the GPU, " << gridWhole << " answered before)\n";
}

} // namespace nemi::nav::test
