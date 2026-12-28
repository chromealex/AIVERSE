#pragma once
#include "nav_gpu_cells_fixture.h"
#include "engine/nav/GpuSphereNavigation.h"
#include "engine/spatial/GpuCubeSphere.h"
#include "tests/NumericCheck.h"

// Ways over a sphere on the GPU against engine/fledge/SphereWays.h: ways, fields, straight walks and coarser spheres are the same bit
// for bit, with and without links. Places on round routes to 0.001; walks along them may differ where they cut a corner.
namespace nemi::nav::test {

namespace sphere_fixture {
using cells_detail::Run;
using cells_detail::heapFor;
using cells_detail::search;
using Words = std::vector<uint32_t>;
using Row = std::array<uint32_t, 4>;

struct Counts {
    size_t ways = 0, partial = 0, fields = 0, walks = 0, clear = 0, levels = 0, far = 0, routes = 0, turns = 0;
    ::nemi::test::TwinTally places, along;
};

struct Kernels {
    GpuCellSearch search;
    GpuSphereLines lines;
    GpuSphereLevels levels;
    GpuSphereRoutes routes;
    spatial::GpuGeodesicSphere cells;
};

inline Words wide(const std::vector<uint8_t>& from) { return {from.begin(), from.end()}; }
inline uint32_t heap(const Words& steps) { return uint32_t(steps.size()) + 64; }

struct Scene {
    gfx::Device& d;
    Kernels& k;
    const spatial::GeodesicSphere& sphere;
    fledge::SphereCosts costs;
    Rng& r;
    Counts& n;
    std::string name;
    uint32_t size() const { return uint32_t(costs.cost.size()); }

    Scene(gfx::Device& device, Kernels& kernels, const spatial::GeodesicSphere& s, uint32_t blocked, int links, Rng& random, Counts& counts)
        : d(device), k(kernels), sphere(s), r(random), n(counts), name("sphere, " + std::to_string(blocked) + " % blocked: ") {
        costs.frequency = s.frequency();
        for (int c = 0; c < s.cellCount(); ++c) {
            const uint32_t x = r.next() % 100;
            costs.cost.push_back(x < blocked ? 0 : uint8_t(1 + (x % 5 == 0 ? r.next() % 4 : 0)));
        }
        for (int i = 0; i < links; ++i) {
            fledge::GridJoin j;
            j.from = open(); do j.to = open(); while (j.to == j.from);
            j.cost = 50 + r.next() % 60000; j.bothWays = i % 2 == 0; j.open = i % 7 != 3;
            costs.joins.push_back(j);
        }
    }
    int32_t open() { for (;;) { const uint32_t c = r.next() % size(); if (costs.cost[c]) return int32_t(c); } }
    fledge::GridEnds ends() { const int32_t a = open(); return {a, open()}; }
    void expect(bool ok, const std::string& what) { require(ok, name + what, d); }

    void same(const Run& run, size_t i, const fledge::SphereWay& way, const std::string& what) {
        expect(run.res[i][0] == uint32_t(way.reached), what + " reached");
        expect(run.cells(i) == std::vector<int>(way.cells.begin(), way.cells.end()), what + " cells");
        expect(run.g(i, uint32_t(way.cells.back())) == way.cost, what + " cost");
    }

    void ways() {
        const Words steps = fledge::sphereSteps(costs, fledge::SphereSteps::All);
        GpuCellData data{steps};
        std::vector<GpuCellQuery> queries;
        std::vector<fledge::SphereWay> want;
        for (int i = 0; i < 20; ++i) {
            const fledge::GridEnds e = ends();
            const uint32_t most = i % 5 == 2 ? 10 + r.next() % 80 : uint32_t(INT32_MAX);
            queries.push_back(gpuSphereWayQuery(data, size(), fledge::sphereBounds(costs, {&e.goal, 1}), e.start, e.goal, most));
            want.push_back(fledge::sphereWays(costs, {&e, 1}, false, int32_t(most))[0]);
        }
        const Run run = search(d, k.search, data, queries, heap(steps));
        for (size_t i = 0; i < want.size(); ++i) {
            same(run, i, want[i], "way " + std::to_string(i));
            expect(run.res[i][1] == want[i].looked, "looked at " + std::to_string(i));
            ++n.ways; n.partial += !want[i].reached;
        }
    }

    void fields() {
        const Words steps = fledge::sphereSteps(costs, fledge::SphereSteps::All), back = fledge::sphereSteps(costs, fledge::SphereSteps::Back);
        for (size_t many : {1u, 3u, 5u}) {
            std::vector<int32_t> goals;
            while (goals.size() < many) { const int32_t c = open(); if (std::find(goals.begin(), goals.end(), c) == goals.end()) goals.push_back(c); }
            const fledge::GridField want = fledge::sphereField(costs, goals);
            GpuCellData data{back};
            const auto query = gpuSphereFieldQuery(data, size(), goals);
            const Run run = search(d, k.search, data, {query}, heap(back));
            Words values;
            for (uint32_t c = 0; c < size(); ++c) {
                values.push_back(run.g(0, c));
                expect(values[c] == (want.cost[c] < 0 ? UINT32_MAX : uint32_t(want.cost[c])), "field, cell " + std::to_string(c));
            }
            Buffers b(d);
            const auto tb = b.upload(steps), vb = b.upload(values), ob = b.make(size_t(size()) * 4);
            GpuCellParams p; p.info = {size(), 0, 0, 0};
            submit(d, [&] { return k.search.encodeDescent(d, tb, vb, ob, p); });
            const Words next = b.read<uint32_t>(ob, size());
            for (uint32_t c = 0; c < size(); ++c)
                expect((next[c] == UINT32_MAX ? -1 : int32_t(steps[steps[0] + 2 * next[c]])) == want.next[c], "next of cell " + std::to_string(c));
            ++n.fields;
        }
    }

    GpuSphereBuffers buffers(Buffers& b, const fledge::SphereCosts& of) {
        const auto p = spatial::packGpuGeodesicSphere(sphere);
        return {b.upload(p.centres), b.upload(p.faces), b.upload(p.first), b.upload(p.adj), b.upload(fledge::sphereSteps(of, fledge::SphereSteps::Ground))};
    }

    void walks() {
        std::vector<fledge::GridEnds> pairs;
        for (int i = 0; i < 200; ++i) pairs.push_back(ends());
        for (const auto& way : fledge::sphereWays(costs, std::vector(pairs.begin(), pairs.begin() + 6)))
            for (size_t i = 2; way.reached && i < way.cells.size(); ++i) pairs.push_back({way.cells[i - 2], way.cells[i]});
        std::vector<Row> lines;
        for (const auto& e : pairs) lines.push_back({uint32_t(e.start), uint32_t(e.goal), 0, 0});
        Buffers b(d);
        const auto s = buffers(b, costs);
        const auto lb = b.upload(lines), ob = b.make(lines.size() * 16);
        submit(d, [&] { return k.lines.encode(d, s, lb, ob, GpuSphereLines::params(sphere, uint32_t(lines.size()))); });
        const auto got = b.read<Row>(ob, lines.size());
        const auto want = fledge::sphereWalks(costs, pairs);
        for (size_t i = 0; i < want.size(); ++i) {
            const auto& w = want[i];
            expect(got[i] == Row{uint32_t(w.clear), uint32_t(w.stop), uint32_t(w.cost), uint32_t(w.entered)}, "walk " + std::to_string(i));
            n.clear += w.clear;
        }
        n.walks += want.size();
    }

    // The levels, then a way that is searched on a coarser sphere first, all on the GPU.
    void levels() {
        const auto want = fledge::sphereLevels(costs);
        expect(want.size() == 3, "three levels");
        std::vector<spatial::GeodesicSphere> spheres;
        for (const auto& l : want) spheres.emplace_back(l.costs.frequency);
        Words above(size());
        for (uint32_t c = 0; c < size(); ++c) above[c] = c;
        for (size_t l = 0; l < want.size(); ++l) {
            const spatial::GeodesicSphere& lower = l ? spheres[l - 1] : sphere;
            const uint32_t many = uint32_t(want[l].costs.cost.size()), below = uint32_t(lower.cellCount());
            std::vector<Row> directions;
            for (const auto& c : lower.centres())
                for (const Row& half : spatial::packGpuCubeSphereDir({fromQ16(c[0]), fromQ16(c[1]), fromQ16(c[2])})) directions.push_back(half);
            const auto p = spatial::packGpuGeodesicSphere(spheres[l]);
            Buffers b(d);
            const auto db = b.upload(directions), cb = b.upload(p.centres), fb = b.upload(p.faces), firstb = b.upload(p.first), ab = b.upload(p.adj);
            const auto ob = b.make(size_t(below) * 4);
            spatial::GpuGeodesicSphereParams params{}; params.info = {below, many, 0, 0};
            submit(d, [&] { return k.cells.cellFromDir(d, db, cb, fb, firstb, ab, ob, params); });
            const Words up = b.read<uint32_t>(ob, below);
            for (uint32_t& a : above) a = up[a];
            expect(above == want[l].above, "cells above, level " + std::to_string(l + 1));
            const auto mb = b.upload(packGpuSphereMembers(want[l])), eb = b.upload(wide(costs.cost)), xb = b.make(size_t(many) * 4);
            submit(d, [&] { return k.levels.encodeCosts(d, mb, eb, xb, many); });
            expect(b.read<uint32_t>(xb, many) == wide(want[l].costs.cost), "costs of level " + std::to_string(l + 1));
            ++n.levels;
        }
        const auto shortest = gpuSphereShortest(sphere);
        for (int i = 0; i < 12; ++i) {
            const fledge::GridEnds e = ends();
            const int64_t apart = spatial::sphereCentreChord(sphere.cellCentre(e.start), sphere.cellCentre(e.goal)) / shortest;
            if (apart >= 32) far(want[0], spheres[0], e);
        }
    }

    void far(const fledge::SphereLevel& level, const spatial::GeodesicSphere& coarse, fledge::GridEnds e) {
        const uint32_t many = uint32_t(level.costs.cost.size());
        const int32_t goal = int32_t(level.above[size_t(e.goal)]);
        const Words rough = fledge::sphereSteps(costs, fledge::SphereSteps::All, 1);
        GpuCellData data{rough};
        const auto query = gpuSphereWayQuery(data, many, fledge::sphereBounds(costs, {&goal, 1}, 1), int32_t(level.above[size_t(e.start)]), goal);
        const Run way = search(d, k.search, data, {query}, heap(rough));
        if (!way.res[0][0]) return;
        Words marked(many);
        for (int c : way.cells(0)) marked[size_t(c)] = 1;
        const Words steps = fledge::sphereSteps(costs, fledge::SphereSteps::All);
        Buffers b(d);
        const auto nb = b.upload(packGpuSphereLists(coarse.neighbourFirst(), coarse.neighbourList())), mb = b.upload(marked), wb = b.make(size_t(many) * 4);
        const auto sb = b.upload(steps), ab = b.upload(level.above), ob = b.make(steps.size() * 4);
        submit(d, [&] { return k.levels.encodeWider(d, nb, mb, wb, many); });
        submit(d, [&] { return k.levels.encodeInside(d, sb, ab, wb, ob, size()); });
        GpuCellData fine{b.read<uint32_t>(ob, steps.size())};
        const auto q = gpuSphereWayQuery(fine, size(), fledge::sphereBounds(costs, {&e.goal, 1}), e.start, e.goal);
        const Run run = search(d, k.search, fine, {q}, heap(steps));
        if (!run.res[0][0]) return;
        same(run, 0, fledge::sphereWays(costs, {&e, 1}, true)[0], "coarse first");
        ++n.far;
    }

    // What `sphereWalks` would say of a walk through these cells.
    static Row along(const fledge::SphereCosts& of, const Words& steps, const std::vector<int32_t>& cells) {
        Row out{1, uint32_t(cells[0]), 0, 0};
        for (size_t i = 1; i < cells.size(); ++i) {
            if (!of.cost[size_t(cells[i])]) { out[0] = 0; return out; }
            for (uint32_t s = steps[out[1]]; s < steps[out[1] + 1]; s += 2)
                if (steps[s] == uint32_t(cells[i])) { out[2] += steps[s + 1]; break; }
            out[1] = uint32_t(cells[i]);
            ++out[3];
        }
        return out;
    }

    void routes() {
        for (int i = 0; i < 10; ++i) {
            const fledge::GridEnds e = ends();
            const auto way = fledge::sphereWays(costs, {&e, 1})[0];
            if (!way.reached || way.cells.size() < 3) continue;
            const auto pulled = fledge::spherePull(costs, way, 32);
            std::vector<double> distances;
            for (int j = -2; j <= 98; ++j) distances.push_back(j / 24.0);
            const auto route = fledge::sphereRoute(costs, pulled, gpuSphereShortest(sphere) / 65536.0 * (2 + i % 4), distances);
            if (route.pieces.empty()) continue;
            for (double x : route.radii) n.turns += x > 0;
            places(route, distances);
            if (std::all_of(pulled.joins.begin(), pulled.joins.end(), [](int32_t j) { return j < 0; })) steps(route);
            ++n.routes;
        }
    }

    void places(const fledge::SphereRoute& route, const std::vector<double>& distances) {
        std::vector<Row> rows;
        for (double x : distances) { const auto w = packGpuSphereNumber(x); rows.push_back({w[0], w[1], 0, 0}); }
        Buffers b(d);
        const auto rb = b.upload(packGpuSphereRoute(route)), db = b.upload(rows), ob = b.make(rows.size() * 64);
        submit(d, [&] { return k.routes.encodePlaces(d, rb, db, ob, GpuSphereRoutes::placesParams(route, uint32_t(rows.size()))); });
        const auto got = b.read<std::array<uint32_t, 16>>(ob, rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            const fledge::SpherePlace& want = route.places[i];
            bool same = (got[i][13] & 1u) == uint32_t(want.end);
            for (size_t x = 0; x < 6; ++x) {
                const double v = double(int64_t(uint64_t(got[i][x * 2]) | uint64_t(got[i][x * 2 + 1]) << 32)) / 65536.0;
                same = same && std::abs(v - (x < 3 ? want.place[x] : want.heading[x - 3])) < 1e-3;
            }
            n.places.add(same);
        }
    }

    // The whole route, as it is and with some of its cells blocked.
    void steps(const fledge::SphereRoute& route) {
        for (int pass = 0; pass < 4; ++pass) {
            fledge::SphereCosts now = costs;
            if (pass) now.cost[size_t(route.cells[1 + r.next() % (route.cells.size() - 1)])] = 0;
            Words words = packGpuSphereRoute(route);
            const GpuSpherePieces all{0, uint32_t(route.pieces.size()), uint32_t(route.cells.front()), uint32_t(route.cells.back())};
            const auto p = GpuSphereRoutes::walksParams(sphere, words, {&all, 1});
            Buffers b(d);
            const auto s = buffers(b, now);
            const auto rb = b.upload(words), ob = b.make(16);
            submit(d, [&] { return k.routes.encodeWalks(d, s, rb, ob, p); });
            n.along.add(b.read<Row>(ob, 1)[0] == along(now, fledge::sphereSteps(now, fledge::SphereSteps::Ground), route.cells));
        }
    }
};
} // namespace sphere_fixture

inline void runSphere(gfx::Device& d) {
    using namespace sphere_fixture;
    if (!GpuCellSearch::supported(d) || !GpuSphereLines::supported(d) || !spatial::GpuGeodesicSphere::supported(d)) {
        std::cout << "NAV GPU sphere SKIP\n";
        return;
    }
    Kernels k;
    require(k.search.initialize(d) && k.lines.initialize(d) && k.levels.initialize(d) && k.routes.initialize(d) && k.cells.initialize(d),
            "compile sphere kernels", d);
    Counts n;
    Rng r(9500);
    const spatial::GeodesicSphere small(14), large(28);
    for (int links : {0, 16}) {
        Scene s(d, k, small, links ? 25 : 12, links, r, n);
        s.ways(); s.fields(); s.walks(); s.routes();
        Scene(d, k, large, links ? 25 : 12, links, r, n).levels();
    }
    k.search.shutdown(d); k.lines.shutdown(d); k.levels.shutdown(d); k.routes.shutdown(d); k.cells.shutdown(d);
    std::cout << "NAV GPU sphere: " << n.places.differ << "/" << n.places.compared << " places and " << n.along.differ << "/" << n.along.compared
              << " walks along routes differ\n";
    require(n.places.ok() && n.along.ok(0.1), "routes over a sphere", d);
    require(n.partial && n.clear && n.far && n.turns, "sphere fixture covers all cases", d);
    std::cout << "NAV GPU sphere PASS: " << n.ways << " ways, " << n.fields << " fields, " << n.walks << " walks (" << n.clear << " clear), "
              << n.levels << " coarser spheres, " << n.far << " ways with a coarse search first, " << n.routes << " round routes\n";
}

} // namespace nemi::nav::test
