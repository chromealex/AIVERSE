// Sparse volumes (engine/nav/SparseNavVolume.h) with the searches of engine/fledge/SpaceWays.h: bounds that start anywhere, free and
// filled backgrounds, links. Costs are compared with a plain Dijkstra over all voxels, ways are walked step by step.
#include "engine/nav/SparseNavVolume.h"
#include <chrono>
#include <cstdio>
#include <functional>
#include <queue>
#include <string>

using namespace nemi;
using namespace nemi::nav;
using fledge::SpaceSearch;

namespace {

int failures = 0;
void check(bool ok, const std::string& what) { if (!ok) { ++failures; if (failures < 40) std::printf("FAIL %s\n", what.c_str()); } }
struct Rng { uint64_t s; uint32_t operator()(uint32_t n) { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33) % n; } };

int64_t stepCost(const SparseNavVolume& v, NavVoxel p, int dx, int dy, int dz) {
    if (v.solid(p[0] + dx, p[1] + dy, p[2] + dz)) return -1;
    const int axes = (dx != 0) + (dy != 0) + (dz != 0);
    if (axes > 1 && ((dx && v.solid(p[0] + dx, p[1], p[2])) || (dy && v.solid(p[0], p[1] + dy, p[2])) || (dz && v.solid(p[0], p[1], p[2] + dz)))) return -1;
    return axes == 1 ? 10 : axes == 2 ? 14 : 17;
}

struct Scene {
    SparseNavVolume v;
    GridLinks table;
    SparseLinks links;
    std::string name;
    std::vector<fledge::SpaceCell> all;

    Scene(uint32_t seed, Rng& r) : name("scene " + std::to_string(seed)) {
        const bool filled = seed % 2;
        const NavVoxel lo = seed % 3 == 0 ? NavVoxel{0, 0, 0} : seed % 3 == 1 ? NavVoxel{-16, 8, -104} : NavVoxel{-37, 5, -100};
        const NavVoxel hi{lo[0] + 10 + int32_t(r(16)), lo[1] + 8 + int32_t(r(10)), lo[2] + 9 + int32_t(r(14))};
        spatial::SparseBrickVolume<uint8_t> bricks;
        const uint32_t walls = 5 + r(22);
        for (int32_t z = lo[2]; z < hi[2]; ++z) for (int32_t y = lo[1]; y < hi[1]; ++y) for (int32_t x = lo[0]; x < hi[0]; ++x) {
            const bool wall = r(100) < walls || (z == lo[2] + 5 && r(12));
            if (wall != filled) bricks.set({x, y, z}, wall);
            all.push_back({x - lo[0], y - lo[1], z - lo[2]});
        }
        v = *sparseNavFromBricks(bricks, [](uint8_t x) { return x != 0; }, filled, lo, hi);
        std::vector<GridLink> list;
        for (uint32_t k = 0; k < seed % 4; ++k) {
            const NavVoxel a = open(r), b = open(r);
            const auto known = [&](NavVoxel p) { return std::find(links.voxels.begin(), links.voxels.end(), p) != links.voxels.end(); };
            if (a == b || known(a) || known(b)) continue;
            GridLink l;
            l.from = uint32_t(links.voxels.size()); links.voxels.push_back(a);
            l.to = uint32_t(links.voxels.size()); links.voxels.push_back(b);
            l.cost = 10 + r(60); l.bidirectional = r(2); l.enabled = k != 2;
            list.push_back(l);
        }
        table = GridLinks(uint32_t(links.voxels.size()), list);
    }
    NavVoxel any(Rng& r) const {
        NavVoxel p;
        for (size_t a = 0; a < 3; ++a) p[a] = v.lo[a] + int32_t(r(uint32_t(v.hi[a] - v.lo[a])));
        return p;
    }
    NavVoxel open(Rng& r) const { for (;;) if (const NavVoxel p = any(r); !v.solid(p)) return p; }
    size_t index(NavVoxel p) const {
        const auto c = navCell(v, p);
        return size_t(c.x) + size_t(v.hi[0] - v.lo[0]) * (size_t(c.y) + size_t(v.hi[1] - v.lo[1]) * size_t(c.z));
    }
    // Costs from `from` to all voxels, or from all to it with `back`; -1 without a way.
    std::vector<int64_t> costs(NavVoxel from, bool back) const {
        std::vector<int64_t> d(all.size(), -1);
        using E = std::pair<int64_t, NavVoxel>;
        std::priority_queue<E, std::vector<E>, std::greater<>> q;
        const auto offer = [&](NavVoxel p, int64_t cost) {
            int64_t& have = d[index(p)];
            if (have < 0 || cost < have) { have = cost; q.push({cost, p}); }
        };
        offer(from, 0);
        while (!q.empty()) {
            const auto [cost, p] = q.top();
            q.pop();
            if (cost != d[index(p)]) continue;
            for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
                if (!dx && !dy && !dz) continue;
                const NavVoxel n{p[0] + dx, p[1] + dy, p[2] + dz};
                if (v.solid(n)) continue;
                const int64_t step = back ? stepCost(v, n, -dx, -dy, -dz) : stepCost(v, p, dx, dy, dz);
                if (step > 0) offer(n, cost + step);
            }
            for (const GridLink& l : table.links()) {
                if (!l.enabled) continue;
                const NavVoxel a = links.voxels[back ? l.to : l.from], b = links.voxels[back ? l.from : l.to];
                if (a == p) offer(b, cost + l.cost);
                if (l.bidirectional && b == p) offer(a, cost + l.cost);
            }
        }
        return d;
    }
    // The cost of a way that is legal at each step (over sight for ways that turn at any angle), else -1.
    int64_t walk(const fledge::SpaceWay& way, const fledge::SpaceCells& space, bool anyAngle) const {
        int64_t cost = 0;
        std::vector<fledge::SpaceEnds> legs;
        for (size_t i = 1; i < way.cells.size(); ++i) {
            const NavVoxel a = navVoxel(v, way.cells[i - 1]), b = navVoxel(v, way.cells[i]);
            if (way.joins[i] >= 0) {
                const GridLink& l = table.link(uint32_t(way.joins[i]));
                const bool there = links.voxels[l.from] == a && links.voxels[l.to] == b, home = links.voxels[l.from] == b && links.voxels[l.to] == a;
                if (!l.enabled || !(there || (home && l.bidirectional))) return -1;
                cost += l.cost;
                continue;
            }
            if (anyAngle) { legs.push_back({way.cells[i - 1], way.cells[i]}); continue; }
            const int dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
            const int64_t step = std::max({std::abs(dx), std::abs(dy), std::abs(dz)}) == 1 ? stepCost(v, a, dx, dy, dz) : -1;
            if (step < 0) return -1;
            cost += step;
        }
        if (!legs.empty()) for (uint8_t sees : fledge::spaceSight(space, legs)) if (!sees) return -1;
        return cost;
    }
};

double ms(std::chrono::steady_clock::time_point since) { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - since).count(); }

} // namespace

int main() {
    Rng r{77};
    size_t ways = 0, joins = 0, dearer = 0;
    for (uint32_t seed = 0; seed < 24; ++seed) {
        Scene s(seed, r);
        s.links.links = &s.table;
        const auto space = navSpace(s.v, s.links);
        for (int q = 0; q < 8; ++q) {
            const NavVoxel from = s.open(r), to = s.open(r);
            const auto want = s.costs(from, false);
            const int64_t best = want[s.index(to)];
            const std::string at = s.name + " way " + std::to_string(q);
            for (const auto search : {SpaceSearch::Cheapest, SpaceSearch::Free, SpaceSearch::Lazy, SpaceSearch::Regions, SpaceSearch::RegionsExact}) {
                const auto way = fledge::spaceWay(space, search, navCell(s.v, from), navCell(s.v, to));
                const std::string by = at + " search " + std::to_string(int(search));
                check(way.reached == (best >= 0), by + " finds a way when there is one");
                if (!way.reached) continue;
                const bool anyAngle = search == SpaceSearch::Free || search == SpaceSearch::Lazy;
                const int64_t cost = s.walk(way, space, anyAngle);
                check(cost >= 0 && way.cells.front() == navCell(s.v, from) && way.cells.back() == navCell(s.v, to), by + " is a legal way");
                if (search == SpaceSearch::Cheapest) check(way.cost == best && cost == best, by + " costs the least");
                if (!anyAngle) check(way.cost == cost && cost >= best, by + " says its cost");
                dearer += search == SpaceSearch::Regions && cost > best;
                ++ways;
                for (int32_t j : way.joins) joins += j >= 0;
            }
        }
        const std::vector<NavVoxel> goals{s.open(r), s.open(r)};
        std::vector<fledge::SpaceCell> to;
        std::vector<std::vector<int64_t>> want;
        for (const NavVoxel& g : goals) { to.push_back(navCell(s.v, g)); want.push_back(s.costs(g, true)); }
        const auto field = fledge::spaceField(space, to, {}, s.all);
        check(field.size() == s.all.size(), s.name + " field");
        for (size_t i = 0; i < field.size(); ++i) {
            const NavVoxel p = navVoxel(s.v, s.all[i]);
            const int64_t a = want[0][i], b = want[1][i], best = a < 0 ? b : b < 0 ? a : std::min(a, b);
            check(field[i].cost == best, s.name + " cost of a field");
            if (best <= 0) { check(field[i].next.x < 0, s.name + " no next at a goal"); continue; }
            const size_t n = s.index(navVoxel(s.v, field[i].next));
            const auto step = fledge::SpaceWay{0, true, 0, {s.all[i], field[i].next}, {-1, field[i].join}};
            check(!s.v.solid(p) && s.walk(step, space, false) == best - field[n].cost, s.name + " step of a field");
        }
    }
    check(joins > 0 && dearer > 0, "links and dearer ways are covered");

    // open air of 4096 voxels to each side with a few obstacles
    {
        SparseNavVolume v;
        v.lo = {-2048, -2048, -2048}; v.hi = {2048, 2048, 2048};
        std::array<uint32_t, kNavBrickMaskWords> wall{};
        for (uint32_t l = 0; l < kNavBrickVoxels; ++l) if ((l & 7u) == 3u && (l >> 6) != 7u) wall[l >> 5] |= 1u << (l & 31u);   // x = 3 with a gap
        for (int32_t k = -6; k < 7; k += 3) sparse_nav_detail::appendBrick(v, {k, 0, 0}, wall);
        const auto space = navSpace(v);
        const auto from = navCell(v, {-1900, 2, 3}), goal = navCell(v, {1900, 102, 3});
        auto t = std::chrono::steady_clock::now();
        const auto way = fledge::spaceWay(space, SpaceSearch::Regions, from, goal);
        check(way.reached && way.cost >= 38400 && way.cost < 39200, "4096^3 by regions");
        std::printf("4096^3 by regions: %.1f ms, %lld nodes, cost %lld\n", ms(t), (long long)way.looked, (long long)way.cost);
        t = std::chrono::steady_clock::now();
        const auto field = fledge::spaceField(space, {&goal, 1}, {-1, {from, goal}, 1}, {&from, 1});
        check(field.size() == 1 && field[0].cost == 38400, "4096^3 field in a corridor");
        std::printf("4096^3 field in a corridor: %.1f ms\n", ms(t));
        check(fledge::spaceField(space, {&goal, 1}, {-1, {}, 0, 2000}, {&from, 1}).empty(), "open air needs an area");
    }
    if (failures) { std::printf("nav sparse: %d failures\n", failures); return 1; }
    std::printf("nav sparse PASS (%zu ways, %zu steps over links, %zu ways by regions dearer than the cheapest)\n", ways, joins, dearer);
    return 0;
}
