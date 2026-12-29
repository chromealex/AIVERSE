// The streets of cities with a network of roads (engine/fledge/traffic_net.fdg behind engine/game/TrafficRoads.cpp): networks at random with all kinds of
// roads, bends, bridges and decks between them. The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/Hash.h"
#include "engine/core/Random.h"
#include "engine/game/TrafficRoads.h"
#include <chrono>
#include <cstdio>
#include <string>

using namespace nemi;
namespace {
int below(Random& r, int n) { return int(r.below(uint32_t(n))); }
struct City {
    int w, h;
    std::vector<roads::RoadTypeDef> types = roads::loadRoadTypes({});
    roads::RoadNetwork net;
    std::vector<std::vector<Vec2>> decks;
    lib::mechanics::TrafficNetConfig cfg;
};
City cityOf(uint64_t seed, int across, int down) {
    Random r(seed);
    City c;
    c.w = across * 26 + 8;
    c.h = down * 24 + 8;
    std::string nodes, edges;
    std::vector<int> xs, zs;
    int id = 0;
    for (int j = 0; j < down; ++j)
        for (int i = 0; i < across; ++i) {
            xs.push_back((i * 26 + 14) * 4 + below(r, 33) - 16);
            zs.push_back((j * 24 + 12) * 4 + below(r, 33) - 16);
            const int high = below(r, 5) ? 0 : below(r, 9) - 3;
            ++id;
            nodes += (id > 1 ? "," : "") + std::string("{\"id\":") + std::to_string(id) + ",\"x\":" + std::to_string(xs.back() * 0.25) + ",\"z\":" + std::to_string(zs.back() * 0.25) +
                     ",\"y\":" + std::to_string(high) + "}";
        }
    int edge = 0;
    const auto join = [&](int a, int b) {
        ++edge;
        edges += (edge > 1 ? "," : "") + std::string("{\"id\":") + std::to_string(500 - edge) + ",\"a\":" + std::to_string(a + 1) + ",\"b\":" + std::to_string(b + 1);
        edges += ",\"type\":\"" + c.types[size_t(below(r, int(c.types.size())))].id + "\"";
        if (below(r, 3) == 0) {
            const auto between = [&](int k) {
                const int x = xs[size_t(a)] + (xs[size_t(b)] - xs[size_t(a)]) * k / 3 + below(r, 25) - 12, z = zs[size_t(a)] + (zs[size_t(b)] - zs[size_t(a)]) * k / 3 + below(r, 25) - 12;
                return "[" + std::to_string(x * 0.25) + "," + std::to_string(z * 0.25) + "]";
            };
            edges += ",\"c1\":" + between(1);
            edges += ",\"c2\":" + between(2);
        }
        edges += below(r, 4) ? "}" : ",\"reversed\":true}";
    };
    for (int j = 0; j < down; ++j)
        for (int i = 0; i < across; ++i) {
            const int a = j * across + i;
            if (i + 1 < across && below(r, 6)) join(a, a + 1);
            if (j + 1 < down && below(r, 6)) join(a, a + across);
            if (i + 1 < across && j + 1 < down && below(r, 4) == 0) join(a, a + across + 1);
        }
    c.net = roads::parseRoadNetwork(Json::parse("{\"nodes\":[" + nodes + "],\"edges\":[" + edges + "]}"), c.types);
    for (int k = 0; k < across; ++k) {
        const int a = below(r, across * down), b = below(r, across * down);
        const auto near = [&](int n) {
            const int x = xs[size_t(n)] + below(r, 41) - 20, z = zs[size_t(n)] + below(r, 41) - 20;
            return Vec2{Real::fromRatio(x, 4), Real::fromRatio(z, 4)};
        };
        const Vec2 from = k == 0 ? c.net.nodes[size_t(a)].p : near(a);
        const Vec2 mid = near(b);
        c.decks.push_back(k % 3 ? std::vector<Vec2>{from, mid} : std::vector<Vec2>{from, (from + mid) * Real::fromRatio(1, 2), mid});
    }
    c.cfg.parkingLanes = int(seed % 3);
    c.cfg.laneWidth = Real::fromRatio(int(seed % 2) + 2, 2);
    return c;
}
lib::mechanics::TrafficNet streets(const City& c, std::vector<uint8_t>& walk) {
    return game::buildTrafficNetFromRoads(c.w, c.h, c.net, c.types, c.cfg, walk, c.decks);
}
uint64_t digest(uint64_t seed) {
    Hasher all;
    for (int k = 0; k < 12; ++k) {
        const City c = cityOf(seed * 100 + uint64_t(k), 2 + k % 4, 1 + k % 5);
        std::vector<uint8_t> walk;
        const auto net = streets(c, walk);
        for (const auto& p : net.pieces) {
            for (const int x : {int(p.axis), p.along0, p.along1, p.across0, p.across1, p.lanes, p.junction[0], p.junction[1], int(p.side[0]), int(p.side[1]), int(p.dirLanes[0]), int(p.dirLanes[1])})
                all.i32(x);
            for (const Vec2 q : p.line) all.fx(q.x), all.fx(q.y);
            for (const Real s : p.at) all.fx(s);
            for (const Real s : {p.len, p.laneW, p.median}) all.fx(s);
        }
        for (const auto& j : net.junctions)
            for (const int x : {j.x0, j.z0, j.x1, j.z1, j.piece[0], j.piece[1], j.piece[2], j.piece[3], int(j.signal)}) all.i32(x);
        for (const int32_t x : net.pieceAt) all.i32(x);
        for (const int32_t x : net.junctionAt) all.i32(x);
        all.bytes(walk.data(), walk.size());
    }
    return all.value();
}
void times() {
    const City c = cityOf(5, 9, 9);
    std::vector<uint8_t> walk;
    double best = 1e9;
    for (int k = 0; k < 20; ++k) {
        const auto from = std::chrono::steady_clock::now();
        streets(c, walk);
        best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count());
    }
    std::printf("streets of %zu roads %8.2f ms\n", c.net.edges.size(), best);
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) return times(), 0;
    const uint64_t want[]{0x1635f537d2f0de89, 0x2befdbab5c12329e, 0x7d4b667b1520c9e6};
    int bad = 0;
    for (size_t i = 0; i < std::size(want); ++i)
        if (const uint64_t got = digest(i + 1); got != want[i]) ++bad, std::printf("%zu: %016llx, not %016llx\n", i, (unsigned long long)got, (unsigned long long)want[i]);
    if (!bad) std::puts("traffic net: ok");
    return bad;
}
