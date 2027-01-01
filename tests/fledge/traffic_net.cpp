// The streets of cities with a network of roads (engine/fledge/traffic_net.fdg behind engine/game/TrafficRoads.cpp): networks at random with all kinds of
// roads, bends, bridges and decks between them. The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/Hash.h"
#include "traffic_city.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
namespace {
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
