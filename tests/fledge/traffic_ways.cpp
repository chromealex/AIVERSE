// Where people walk in a city and how cars turn (engine/fledge/traffic_walks.fdg, traffic_turns.fdg behind engine/game/Traffic.cpp): cities with a
// network of roads and cities of tiles with squares and islands, cars of all sizes. The digests are those of the C++ before. Prints times with
// an argument.
#include "by_order.h"
#include "engine/core/Hash.h"
#include "engine/game/Traffic.h"
#include "engine/game/fledge/TrafficWays.h"
#include "traffic_city.h"
#include <chrono>
#include <cstdio>
#include <iterator>
#include <string>

using namespace nemi;
namespace {
struct Streets {
    game::TrafficData data;
    std::vector<uint8_t> road, pavement;
    bool boxes = false;
};
Streets network(uint64_t seed, int across, int down) {
    const City c = cityOf(seed, across, down);
    Streets s;
    s.data.net = game::buildTrafficNetFromRoads(c.w, c.h, c.net, c.types, c.cfg, s.pavement, c.decks);
    s.road.resize(s.pavement.size());
    return s;
}
Streets tiles(uint64_t seed, int wide, int high) {
    Random r(seed);
    Streets s;
    s.boxes = true;
    s.road.assign(size_t(wide * high), 0);
    s.pavement.assign(s.road.size(), 0);
    const auto fill = [&](int x0, int y0, int x1, int y1, uint8_t v) {
        for (int y = std::max(y0, 0); y <= std::min(y1, high - 1); ++y)
            for (int x = std::max(x0, 0); x <= std::min(x1, wide - 1); ++x) s.road[size_t(y * wide + x)] = v;
    };
    for (int x = below(r, 12); x < wide; x += 10 + below(r, 9)) fill(x, below(r, 3) ? 0 : below(r, high), x + 1 + below(r, 3), high - 1, 1);
    for (int y = below(r, 12); y < high; y += 10 + below(r, 9)) fill(below(r, 3) ? 0 : below(r, wide), y, wide - 1, y + 1 + below(r, 3), 1);
    for (int k = 0; k < 6; ++k) {
        const int x = below(r, wide), y = below(r, high), n = 7 + below(r, 4);
        fill(x, y, x + n, y + n, 1);
        if (below(r, 4)) fill(x + 2 + below(r, 2), y + 2, x + n - 2, y + n - 2 - below(r, 2), 0);
    }
    for (int y = 0; y < high; ++y)
        for (int x = 0; x < wide; ++x) {
            bool near = false;
            for (int d = -1; d <= 1; ++d)
                for (int e = -1; e <= 1; ++e) {
                    const int a = x + d, b = y + e;
                    near = near || (a >= 0 && b >= 0 && a < wide && b < high && s.road[size_t(b * wide + a)]);
                }
            s.pavement[size_t(y * wide + x)] = near && !s.road[size_t(y * wide + x)] && below(r, 40);
        }
    lib::mechanics::TrafficNetConfig rules;
    rules.parkingLanes = int(seed % 2);
    s.data.net = lib::mechanics::buildTrafficNet(wide, high, s.road, rules);
    return s;
}
void known(Streets& s) {
    fledge::trafficCrossings(s.data, s.pavement);
    s.data.side = s.pavement;
    fledge::trafficKnown(s.data, s.road, s.boxes, 20);
}
void add(Hasher& all, const Streets& s) {
    const auto& t = s.data;
    for (const auto& c : t.strips) all.i32(c.piece), all.i32(c.junction), all.i32(c.axis);
    for (const int32_t x : t.stripAt) all.i32(x);
    all.bytes(t.walk.data(), t.walk.size());
    for (const int32_t x : t.island) all.i32(x);
    all.i32(t.mainIsland);
    all.bytes(t.deadEnd.data(), t.deadEnd.size());
    for (const uint32_t x : t.offset) all.i32(int32_t(x));
    for (const auto& r : t.ring) {
        all.i32(r.on);
        for (const Real x : {r.x0, r.z0, r.x1, r.z1}) all.fx(x);
    }
}
Real some(Random& r, int from, int to, int part) { return Real::fromRatio(from + below(r, to - from + 1), part); }
Vec2 place(Random& r) { return {some(r, -400, 400, 64), some(r, -400, 400, 64)}; }
fledge::CarAxles axles(Random& r) {
    std::vector<Real> along;
    for (int n = below(r, 7); n > 0; --n) along.push_back(some(r, -200, 200, 50));
    return fledge::carAxles(along, some(r, 0, 20, 4), some(r, 0, 40, 256), some(r, 0, 60, 4));
}
Vec2 heading(Random& r) {
    const Real t = some(r, 0, 64, 64);
    return {fxSinTurns(t), fxCosTurns(t)};
}
Vec2 anywhere(Random& r, const game::TrafficData& t) { return {some(r, -24, t.net.w * 8 + 24, 8), some(r, -24, t.net.h * 8 + 24, 8)}; }
// Stops, lines, doors and routes in a city whose crossings are known.
void drive(Hasher& all, Streets& s, uint64_t seed) {
    Random r(seed);
    auto& t = s.data;
    t.rules.buses.emplace_back();
    t.rules.maxBuses = 3;
    t.rules.autoStops = below(r, 8);
    t.rules.autoLines = below(r, 8);
    std::vector<Vec2> signs;
    for (int n = below(r, 40); n > 0; --n) signs.push_back(anywhere(r, t));
    if (below(r, 2))
        for (int n = 1 + below(r, 4); n > 0; --n) {
            t.rules.lineDefs.push_back({"line " + std::to_string(n), {}});
            for (int m = 2 + below(r, 4); m > 0; --m) t.rules.lineDefs.back().via.push_back(anywhere(r, t));
        }
    fledge::trafficStops(t, signs);
    fledge::trafficLines(t);
    for (const auto& b : t.stops) all.i32(b.piece), all.i32(b.dir), all.fx(b.along), all.fx(b.kerb.x), all.fx(b.kerb.y);
    for (const auto& l : t.lines) {
        all.bytes(l.id.data(), l.id.size());
        for (const int32_t v : l.via) all.i32(v);
        for (const auto& p : l.path) all.i32(p.piece), all.i32(p.dir), all.i32(p.leg);
        for (const int32_t v : l.stops) all.i32(v);
    }
    for (int k = 0; k < 300; ++k) {
        const Vec2 p = anywhere(r, t);
        const auto d = fledge::roadDoor(t, p, below(r, 12));
        all.i32(d.road);
        if (d.road >= 0) all.i32(d.way), all.fx(d.along);
        all.i32(fledge::pavementNear(t, p, below(r, 8), below(r, 2)));
        std::vector<game::TrafficWaypoint> route;
        fledge::RouteTail tail;
        fledge::RouteWish wish;
        if (below(r, 2)) wish.radius = some(r, 0, 80, 10);
        const int kind = below(r, 4);
        if (kind == 1) wish.to = below(r, int(t.net.pieces.size())), wish.byWide = below(r, 2);
        if (kind == 2 && !t.lines.empty()) wish.loop = t.lines[size_t(below(r, int(t.lines.size())))].via;
        if (below(r, 8) == 0) {
            tail.road = below(r, int(t.net.pieces.size()));
            tail.way = below(r, 2) ? 1 : -1;
            if (t.net.pieces[size_t(tail.road)].lanes <= 0) continue;
        } else all.i32(fledge::rejoinRoute(t, route, tail, p, heading(r)));
        for (int more = 0; more < 5; ++more) fledge::extendRoute(t, route, route.size() - std::min<size_t>(route.size(), size_t(below(r, 6))), tail, wish, r);
        for (const auto& q : route) all.fx(q.p.x), all.fx(q.p.y), all.i32(q.junction), all.i32(q.axis), all.i32(q.turn);
        for (const int v : {tail.road, tail.way, tail.lane, tail.next}) all.i32(v);
    }
    all.i32(int32_t(r.state()));
}
uint64_t digest(uint64_t seed) {
    Hasher all;
    for (int k = 0; k < 12; ++k) {
        Streets s = k % 2 ? network(seed * 100 + uint64_t(k), 2 + k % 4, 1 + k % 5) : tiles(seed * 100 + uint64_t(k), 60 + k * 5, 90 - k * 3);
        s.data.rules.offsetMode = uint8_t(k % 3);
        known(s);
        add(all, s);
        drive(all, s, seed * 1000 + uint64_t(k));
    }
    Random r(seed + 77);
    for (int k = 0; k < 4000; ++k) {
        const auto a = axles(r);
        for (const Real x : {a.rear, a.base, a.lock, a.eases, fledge::turnRadius(a, some(r, -20, 80, 4))}) all.fx(x);
        all.fx(fledge::steerTo(a, some(r, -300, 300, 100), some(r, 0, 80, 4), below(r, 20) ? place(r) : Vec2{}, Real::fromRatio(1, 3)));
    }
    return all.value();
}
template <class F> void time(const char* what, int many, F&& run) {
    double best = 1e18;
    for (int k = 0; k < 15; ++k) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < many; ++i) run(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / many);
    }
    std::printf("%-34s %10.3f us\n", what, best);
}
void times() {
    Streets curved = network(5, 9, 9), square = tiles(5, 256, 256);
    time("a city with a network of roads", 1, [&](int) { known(curved); });
    time("a city of 256x256 tiles", 1, [&](int) { known(square); });
    Random r(3);
    std::vector<Vec2> places;
    for (int k = 0; k < 256; ++k) places.push_back(place(r));
    const std::vector<Real> wheels{Real::fromInt(-2), Real::fromInt(2), Real::fromInt(-2), Real::fromInt(2)};
    const Real cell = Real::fromInt(4), lock = Real::fromRatio(1, 10), eases = Real::fromInt(20), speed = Real::fromInt(4);
    [[maybe_unused]] static volatile int64_t keep;
    time("the axles of a car", 1000, [&](int) { keep = fledge::carAxles(wheels, cell, lock, eases).base.toInt(); });
    const auto own = fledge::carAxles(wheels, cell, lock, eases);
    time("its radius", 1000, [&](int) { keep = fledge::turnRadius(own, speed).toInt(); });
    time("how to steer", 1000, [&](int i) { keep = fledge::steerTo(own, Real::fromRatio(i, 1000), speed, places[size_t(i & 255)], cell).toInt(); });
    for (Streets* city : {&curved, &square}) {
        const char* name = city == &curved ? "curved" : "square";
        auto& t = city->data;
        const auto at = [&](int i) { return Vec2{Real::fromInt(i * 37 % t.net.w), Real::fromInt(i * 91 % t.net.h)}; };
        t.rules.buses.emplace_back();
        t.rules.maxBuses = 3;
        t.rules.autoStops = 2;
        t.rules.autoLines = 5;
        time((std::string("stops, ") + name).c_str(), 1, [&](int) { fledge::trafficStops(t, {}); });
        time((std::string("lines, ") + name).c_str(), 1, [&](int) { fledge::trafficLines(t); });
        time((std::string("a door, ") + name).c_str(), 1000, [&](int i) { keep = fledge::roadDoor(t, at(i), 8).road; });
        time((std::string("a pavement near, ") + name).c_str(), 1000, [&](int i) { keep = fledge::pavementNear(t, at(i), 6, true); });
        std::vector<game::TrafficWaypoint> route;
        fledge::RouteTail tail;
        time((std::string("a new route, ") + name).c_str(), 1000, [&](int i) { keep = fledge::rejoinRoute(t, route, tail, at(i), {Real::fromInt(1), {}}); });
        for (const int kind : {0, 1, 2, 3}) {
            fledge::RouteWish wish;
            if (kind == 1) wish.radius = Real::fromInt(2);
            if (kind >= 2) wish.byWide = kind == 3;
            int i = 0;
            while (!fledge::rejoinRoute(t, route, tail, at(++i), {Real::fromInt(1), {}})) {}
            const char* names[]{"roams", "a long car", "to an address", "by wide roads"};
            time((std::string("  ") + names[kind]).c_str(), 1000, [&](int n) {
                if (kind >= 2) wish.to = int32_t(size_t(n) * 7 % t.net.pieces.size());
                if (route.size() > 60) route.erase(route.begin(), route.end() - 3);
                fledge::extendRoute(t, route, route.size() - std::min<size_t>(route.size(), 3), tail, wish, r);
            });
        }
    }
}
} // namespace

int main(int argc, char**) {
    if (argc > 1) return times(), 0;
    const uint64_t want[]{0x7cce51545361b5b0, BY_ORDER(0x7bb3a26e4f019005, 0x8db355e92bbe73c4), BY_ORDER(0xcf19f681b6d45cad, 0x7744f38dcf08c9a2)};
    int bad = 0;
    for (size_t i = 0; i < std::size(want); ++i)
        if (const uint64_t got = digest(i + 1); got != want[i]) ++bad, std::printf("%zu: %016llx, not %016llx\n", i, (unsigned long long)got, (unsigned long long)want[i]);
    if (!bad) std::puts("traffic ways: ok");
    return bad;
}
