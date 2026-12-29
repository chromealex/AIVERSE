// Networks of roads at random, with all kinds of roads, bends, bridges and decks between them, for the tests of streets.
#pragma once
#include "engine/core/Random.h"
#include "engine/game/TrafficRoads.h"
#include <string>

namespace {
using namespace nemi;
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
} // namespace
