// Paths over a navigation mesh (engine/fledge/NavPath.h, engine/nav/NavMesh.h). The recorded results are those of the C++
// that it took the place of.
#include "engine/nav/NavMesh.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace nemi;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

struct Random {
    uint64_t state;
    uint32_t below(uint32_t n) {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return uint32_t(state >> 11) % n;
    }
};

// Two floors with walls. Areas 1 and 2 have their own price; 2 lies a little higher.
struct Board {
    int32_t w = 0, d = 0;
    std::vector<uint8_t> ground, upper, area;

    explicit Board(const std::vector<std::string>& rows) : w(int32_t(rows[0].size())), d(int32_t(rows.size())) {
        for (const auto& row : rows)
            for (char c : row) {
                ground.push_back(c != '#');
                upper.push_back(0);
                area.push_back(c == '1' || c == '2' ? uint8_t(c - '0') : 0);
            }
    }
    Board(int32_t width, int32_t depth, Random& random) : w(width), d(depth) {
        const size_t cells = size_t(w) * size_t(d);
        ground.assign(cells, 1);
        upper.assign(cells, 0);
        area.assign(cells, 0);
        for (size_t k = 0; k < cells / 40; ++k) {
            const int32_t x = int32_t(random.below(uint32_t(w))), z = int32_t(random.below(uint32_t(d)));
            const int32_t length = 1 + int32_t(random.below(12));
            for (int32_t t = 0; t < length; ++t) set(ground, k % 2 ? x + t : x, k % 2 ? z : z + t, 0);
        }
        for (uint32_t k = 1; k <= 4; ++k) {
            const int32_t x = int32_t(random.below(uint32_t(w))), z = int32_t(random.below(uint32_t(d)));
            for (int32_t i = 0; i < 80; ++i) set(area, x + i % 10, z + i / 10, uint8_t(k % 2 + 1));
        }
        for (int32_t i = 0; i < 130; ++i) set(upper, 5 + i % 13, 5 + i / 13, 1);
    }
    void set(std::vector<uint8_t>& layer, int32_t x, int32_t z, uint8_t value) {
        if (x < w && z < d) layer[at(x, z)] = value;
    }
    size_t at(int32_t x, int32_t z) const { return size_t(z) * size_t(w) + size_t(x); }

    void spans(int32_t x, int32_t z, std::vector<nav::Span>& out) const {
        const size_t i = at(x, z);
        if (ground[i]) out.push_back({area[i] == 2 ? Real::fromRatio(1, 3) : Real{}, area[i]});
        if (upper[i]) out.push_back({4_fx, 0});
    }
    bool link(int32_t x0, int32_t z0, uint32_t i, int32_t x1, int32_t z1, uint32_t j) const {
        return (ground[at(x0, z0)] ? i : 1) == (ground[at(x1, z1)] ? j : 1);
    }
};

struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(uint64_t v) { value = (value ^ v) * 1099511628211ull; }
    void add(const std::vector<Vec3>& points) {
        for (const Vec3& p : points)
            for (Real v : {p.x, p.y, p.z}) add(v.bits());
    }
    void add(const std::vector<uint32_t>& list) {
        for (uint32_t v : list) add(v);
    }
};

static nav::Config size(const Board& board) {
    nav::Config config;
    config.width = board.w;
    config.depth = board.d;
    config.tile = 16;
    return config;
}

static Vec3 middle(int32_t x, int32_t z) { return {Real::fromRatio(2 * x + 1, 2), Real{}, Real::fromRatio(2 * z + 1, 2)}; }

static void aroundAWall() {
    const Board board({
        "..........",
        "..........",
        "....#.....",
        "....#.....",
        "....#.....",
        "....#.....",
        "....######",
    });
    nav::Mesh mesh;
    check(mesh.build(board, size(board)), "the mesh is built");
    for (bool best : {false, true}) {
        nav::Query query;
        query.bestCorridor = best;
        std::vector<Vec3> points;
        std::vector<uint32_t> corridor, via;
        check(mesh.findPath(middle(1, 5), middle(8, 5), query, points, &corridor, &via), "there is a way around the wall");
        check(points.size() == 4 && points.front() == middle(1, 5) && points.back() == middle(8, 5), "it bends at both corners");
        for (size_t i = 1; i + 1 < points.size(); ++i)
            check(points[i].z <= Real::fromRatio(3, 2), "it keeps the margin to the end of the wall");
        check(corridor.size() == via.size() && corridor.size() > 1 && via[0] == nav::Mesh::kNone, "the rooms and the doors belong together");
        std::vector<Vec3> again;
        mesh.corridorPoints(middle(1, 5), middle(8, 5), corridor.data(), via.data(), corridor.size(), query.margin, again);
        check(again == points, "the same row of rooms gives the same points");
        query.maxVisits = 0;
        check(!mesh.findPath(middle(1, 5), middle(8, 5), query, points) && points.empty(), "a search may give up");
    }
    nav::Query query;
    std::vector<Vec3> points;
    check(!mesh.findPath(middle(4, 3), middle(1, 1), query, points), "no way starts in a wall");
    check(mesh.findPath(middle(1, 1), middle(1, 1), query, points) && points.size() == 2, "a way to the same place");
}

static void overALink() {
    const Board board({
        "...#...",
        "...#...",
        "...#...",
    });
    nav::Mesh mesh;
    check(mesh.build(board, size(board)), "the mesh is built");
    nav::Query query;
    nav::Route route;
    check(!mesh.findRoute(middle(0, 0), middle(6, 0), query, route) && route.legs.empty(), "no way through the wall");
    mesh.setLinks({{middle(0, 2), middle(6, 2), 9_fx, false, true, 0, 0}, {middle(4, 1), middle(2, 1), 1_fx, true, true, 0, 0}});
    check(mesh.findRoute(middle(0, 0), middle(6, 0), query, route) && route.legs.size() == 3, "a walk, a jump and a walk");
    if (route.legs.size() == 3) {
        const auto& jump = route.legs[1];
        check(jump.link == 1 && jump.reverse && jump.points == std::vector<Vec3>{middle(2, 1), middle(4, 1)}, "the cheap link backwards");
        check(route.via.size() == 2 && route.via[1] == (nav::kRouteViaLink | 1u << 30 | 1u), "the way into the room is the link");
        check(!route.legs[0].isLink() && route.legs[0].points.front() == middle(0, 0) && route.legs[2].points.back() == middle(6, 0), "both walks");
    }
    mesh.setLinkEnabled(1, false);
    check(mesh.findRoute(middle(0, 0), middle(6, 0), query, route) && route.legs.size() == 3 && route.legs[1].link == 0, "the other link");
}

static void recorded() {
    Digest paths, routes;
    for (uint64_t seed = 1; seed <= 12; ++seed) {
        Random random{seed * 0x9e3779b97f4a7c15ull};
        const int32_t width = 30 + int32_t(random.below(70)), depth = 30 + int32_t(random.below(70));
        const Board board(width, depth, random);
        nav::Config config = size(board);
        config.originX = Real::fromRatio(int64_t(seed) * 7, 3);
        config.cell = seed % 2 ? 1_fx : Real::fromRatio(3, 7);
        config.flat = seed % 4 != 0;
        nav::Mesh mesh;
        check(mesh.build(board, config), "the mesh is built");
        const std::vector<Real> prices{1_fx, Real::fromRatio(5, 2), Real::fromRatio(1, 2)};
        const auto place = [&] {
            const Real x = config.cell * Real::fromRatio(random.below(uint32_t(width) * 16), 16);
            const Real y = random.below(8) ? Real{} : 4_fx;
            return Vec3{config.originX + x, y, config.cell * Real::fromRatio(random.below(uint32_t(depth) * 16), 16)};
        };
        for (uint32_t k = 0; k < 100; ++k) {
            nav::Query query;
            query.bestCorridor = k % 3 == 0;
            query.maxVisits = k % 9 ? 8192 : 5 + k;
            query.areaCost = k % 4 ? &prices : nullptr;
            query.margin = config.cell * Real::fromRatio(k % 5, 4);
            if (k % 7 == 0) query.areaMask = ~2ull;
            const Vec3 from = place(), to = place();
            std::vector<Vec3> points;
            std::vector<uint32_t> corridor, via;
            paths.add(mesh.findPath(from, to, query, points, &corridor, &via));
            paths.add(points);
            paths.add(corridor);
            paths.add(via);
            if (k % 20 == 0) {
                std::vector<nav::MeshLink> links;
                for (uint32_t i = random.below(12); i > 0; --i) {
                    nav::MeshLink link;
                    link.from = place();
                    link.to = place();
                    link.cost = i % 2 ? Real{} : Real::fromRatio(random.below(90), 7);
                    link.bidirectional = i % 3 == 0;
                    links.push_back(link);
                }
                mesh.setLinks(links);
            }
            nav::Route route;
            routes.add(mesh.findRoute(from, to, query, route));
            routes.add(route.cost.bits());
            routes.add(route.corridor);
            routes.add(route.via);
            for (const auto& leg : route.legs) {
                routes.add(leg.points);
                routes.add(leg.link);
                routes.add(leg.reverse);
            }
        }
    }
    if (!kDeterministicSimulation) return;
    if (paths.value != 0x56d32fe7080ee0a4ull || routes.value != 0xc6d84263b8c297eaull)
        std::fprintf(stderr, "paths 0x%llx, routes 0x%llx\n", (unsigned long long)paths.value, (unsigned long long)routes.value);
    check(paths.value == 0x56d32fe7080ee0a4ull, "the recorded paths");
    check(routes.value == 0xc6d84263b8c297eaull, "the recorded routes");
}

// The search for the other number of the simulation finds the same way.
template <class S> static std::vector<BasicVec3<double>> throughThreeRooms(bool byDoors) {
    const auto n = [](int64_t v) { return S::fromInt(v); };
    // The first room lies left of the second, the third above it.
    const std::vector<fledge::NavRoom> rooms{{0, 0, 3, 3, 0, 0}, {4, 0, 7, 3, 0, 1}, {4, 4, 7, 7, 0, 3}, {0, 0, 0, 0, 0, 4}};
    const std::vector<fledge::NavDoor<S>> doors{{n(4), n(0), n(4), n(0), 0, 1, 1 | 8, 0, 1},
                                                {n(4), n(0), n(4), n(0), 1, 0, 0 | 8, 0, -1},
                                                {n(4), n(4), n(8), n(0), 1, 2, 3 | 4, 1, 0},
                                                {n(4), n(4), n(8), n(0), 2, 1, 2 | 4, -1, 0}};
    const fledge::NavNet<S> net{rooms, doors, n(0), n(0), n(1), S::fromRatio(1, 2), {}, ~0ull};
    fledge::NavSearch<S> search;
    const BasicVec3<S> from{n(1), n(0), n(3)}, to{n(5), n(0), n(7)};
    const auto answer = fledge::findNavPath<S>(net, from, to, 0, 2, {}, 100, byDoors, search);
    check(answer.rooms == 3 && search.row[1] == 1 && search.ways[1] == 0 && search.ways[2] == 1, "a way through three rooms");
    std::vector<BasicVec3<double>> out;
    for (const auto& stop : search.stops) out.push_back({stop.at.x.toDouble(), stop.at.y.toDouble(), stop.at.z.toDouble()});
    return out;
}

static void bothNumbers() {
    for (bool byDoors : {false, true}) {
        const auto fixed = throughThreeRooms<Fixed>(byDoors), floating = throughThreeRooms<FloatReal>(byDoors);
        check(fixed.size() == floating.size() && fixed.size() > 2, "as many points in both");
        for (size_t i = 0; i < std::min(fixed.size(), floating.size()); ++i)
            check(std::abs(fixed[i].x - floating[i].x) + std::abs(fixed[i].z - floating[i].z) < 1e-4, "the same points in both");
    }
}

int main() {
    aroundAWall();
    overALink();
    recorded();
    bothNumbers();
    if (failures) return 1;
    std::puts("nav path tests OK");
}
