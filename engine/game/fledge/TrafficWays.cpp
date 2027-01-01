// Calls of traffic_walks.fdg, traffic_turns.fdg, traffic_routes.fdg and traffic_stops.fdg.
#include "TrafficWays.h"
#include "engine/fledge/Call.h"
#include "engine/game/Traffic.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

namespace {
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)
detail::Items all(const auto& list) { return items(std::span(list)); }
detail::Items places(std::span<const Vec2> list) { return {const_cast<Vec2*>(list.data()), list.size() * 2, sizeof(Real)}; }
#define STREETS(T) \
    T.net.w, T.net.h, value(T.net.cfg.laneWidth), T.net.cfg.leftHand, all(T.rows.roads), all(T.rows.junctions), all(T.rows.points), all(T.rows.at), all(T.rows.shape), all(T.rows.ends), \
        all(T.net.pieceAt), all(T.net.junctionAt), all(T.rows.links)

StreetRows rowsOf(const lib::mechanics::TrafficNet& net) {
    StreetRows out;
    for (const auto& p : net.pieces) {
        for (const int v : {int(p.axis) + (p.curved() ? 2 : 0), p.along0, p.along1, p.across0, p.across1, p.lanes, p.junction[0], p.junction[1]}) out.roads.push_back(v);
        for (const int v : {int(out.at.size()), int(p.side[0]), int(p.side[1]), int(p.dirLanes[0]), int(p.dirLanes[1])}) out.ends.push_back(v);
        for (const Vec2& q : p.line) out.points.push_back(q.x), out.points.push_back(q.y);
        out.at.insert(out.at.end(), p.at.begin(), p.at.end());
        for (const Real v : {p.len, p.laneW, p.median}) out.shape.push_back(v);
    }
    for (const auto& j : net.junctions)
        for (const int v : {j.x0, j.z0, j.x1, j.z1, j.piece[0], j.piece[1], j.piece[2], j.piece[3], int(j.signal)}) out.junctions.push_back(v);
    const ThreadMemory memory;
    out.links = copiedAs<int32_t>(nemi_fdg_traffic_links(all(out.roads), all(out.junctions)));
    out.rings.assign(net.junctions.size() * 4, 0);
    return out;
}
void addSteps(std::vector<game::TrafficWaypoint>& route, const auto& list, int32_t many) {
    const auto* rows = reinterpret_cast<const Real*>(list.ptr);
    for (int64_t i = 0; i < many; i += 5) route.push_back({{rows[i], rows[i + 1]}, int32_t(rows[i + 2].toInt()), uint8_t(rows[i + 3].toInt()), uint8_t(rows[i + 4].toInt())});
}
} // namespace

void trafficCrossings(game::TrafficData& T, std::span<const uint8_t> pavement) {
    T.rows = rowsOf(T.net);
    T.walk.assign(pavement.begin(), pavement.end());
    T.stripAt.assign(pavement.size(), -1);
    const ThreadMemory memory;
    const auto rows = copiedAs<int32_t>(CALL(traffic_crossings)(STREETS(T), items(pavement), all(T.stripAt), all(T.walk)));
    T.strips.clear();
    for (size_t i = 0; i < rows.size(); i += 3) T.strips.push_back({rows[i], rows[i + 1], uint8_t(rows[i + 2])});
}

void trafficKnown(game::TrafficData& T, std::span<const uint8_t> road, bool boxes, uint32_t ticksASecond) {
    const auto &roads = T.rows.roads, &junctions = T.rows.junctions;
    const size_t many = T.net.junctions.size();
    T.island.resize(T.walk.size());
    T.deadEnd.resize(T.net.pieces.size() * 2);
    T.offset.resize(many);
    const ThreadMemory memory;
    nemi_fdg_traffic_dead_ends(all(roads), all(junctions), all(T.deadEnd));
    nemi_fdg_traffic_light_offsets(all(junctions), T.rules.offsetMode, std::max<uint32_t>(T.rules.timing.cycle(), 1), ticksASecond, all(T.offset));
    if (boxes) nemi_fdg_traffic_rings(T.net.w, items(road), all(junctions), all(T.rows.rings));
    T.mainIsland = nemi_fdg_traffic_parts(T.net.w, T.net.h, all(T.walk), all(T.island));
    T.ring.assign(many, {});
    for (size_t i = 0; i < many; ++i) {
        const int32_t* r = T.rows.rings.data() + i * 4;
        const auto half = [](int32_t v) { return Real::fromRatio(v, 2); };
        if (r[2] > r[0]) T.ring[i] = {true, half(r[0]), half(r[1]), half(r[2]), half(r[3])};
    }
}

CarAxles carAxles(std::span<const Real> along, Real cell, Real lock, Real eases) {
    const SmallMemory memory;
    return std::bit_cast<CarAxles>(CALL(traffic_axles)(items(along), value(cell), value(lock), value(eases)));
}
Real turnRadius(const CarAxles& a, Real speed) {
    const SmallMemory memory;
    return std::bit_cast<Real>(CALL(traffic_radius)(value(a.rear), value(a.base), value(a.lock), value(a.eases), value(speed)));
}
Real steerTo(const CarAxles& a, Real yaw, Real speed, Vec2 to, Real otherwise) {
    const SmallMemory memory;
    return std::bit_cast<Real>(CALL(traffic_steer)(value(a.rear), value(a.base), value(a.lock), value(a.eases), value(yaw), value(speed), value(to), value(otherwise)));
}

void extendRoute(const game::TrafficData& T, std::vector<game::TrafficWaypoint>& route, size_t next, RouteTail& tail, const RouteWish& wish, Random& chances) {
    const size_t have = route.size() - std::min(next, route.size());
    if (have >= 6) return;
    int32_t end[5] = {tail.road, tail.way, tail.lane, tail.next};
    int64_t stream[2] = {int64_t(chances.state()), int64_t(chances.inc())};
    const SmallMemory memory;
    const std::span<const Vec2> last = route.empty() ? std::span<const Vec2>{} : std::span<const Vec2>{&route.back().p, 1};
    const auto points = CALL(traffic_extend)(STREETS(T), all(T.rows.rings), all(end), int32_t(have), places(last), wish.to, wish.byWide, items(wish.loop), T.rules.straight, T.rules.turn, all(T.deadEnd),
                                             all(stream), value(wish.radius));
    addSteps(route, points, end[4]);
    chances.restore(uint64_t(stream[0]), uint64_t(stream[1]));
    tail = {end[0], end[1], end[2], end[3]};
}
bool rejoinRoute(const game::TrafficData& T, std::vector<game::TrafficWaypoint>& route, RouteTail& tail, Vec2 p, Vec2 ahead) {
    int32_t end[4] = {tail.road, tail.way, tail.lane};
    route.clear();
    const SmallMemory memory;
    const auto points = CALL(traffic_rejoin)(STREETS(T), value(p), value(ahead), all(end));
    addSteps(route, points, end[3]);
    tail.road = end[0], tail.way = end[1], tail.lane = end[2];
    return !route.empty();
}

RoadDoor roadDoor(const game::TrafficData& T, Vec2 p, int32_t most) {
    const SmallMemory memory;
    const auto d = CALL(traffic_door)(STREETS(T), value(p), most);
    return {std::bit_cast<Real>(d.along), d.road, d.way};
}
int32_t pavementNear(const game::TrafficData& T, Vec2 p, int32_t most, bool largest) {
    const SmallMemory memory;
    return nemi_fdg_traffic_walk_near(T.net.w, T.net.h, all(T.side), all(T.island), largest ? T.mainIsland : -1, int32_t(p.x.floorInt()), int32_t(p.y.floorInt()), most);
}
void trafficStops(game::TrafficData& T, std::span<const Vec2> signs) {
    const ThreadMemory memory;
    const auto rows = copiedAs<Real>(CALL(traffic_stops)(STREETS(T), places(signs), T.rules.autoStops));
    T.stops.clear();
    for (size_t i = 0; i < rows.size(); i += 5) T.stops.push_back({int32_t(rows[i + 3].toInt()), int8_t(rows[i + 4].toInt()), rows[i], {rows[i + 1], rows[i + 2]}});
}
void trafficLines(game::TrafficData& T) {
    std::vector<Vec2> through;
    std::vector<int32_t> counts, road, way;
    for (const auto& d : T.rules.lineDefs) {
        counts.push_back(int32_t(d.via.size()));
        through.insert(through.end(), d.via.begin(), d.via.end());
    }
    for (const auto& s : T.stops) road.push_back(s.piece), way.push_back(s.dir);
    const ThreadMemory memory;
    const auto rows = copiedAs<int32_t>(CALL(traffic_lines)(STREETS(T), places(through), all(counts), T.rules.autoLines, all(road), all(way)));
    T.lines.clear();
    for (size_t at = 0; at < rows.size();) {
        const auto list = [&] {
            const auto from = rows.begin() + int64_t(at) + 1;
            at += size_t(rows[at]) + 1;
            return std::vector<int32_t>(from, rows.begin() + int64_t(at));
        };
        game::TrafficBusLine line;
        const int32_t number = rows[at++];
        line.id = counts.empty() ? std::to_string(number + 1) : T.rules.lineDefs[size_t(number)].id;
        line.via = list();
        const auto loop = list();
        for (size_t k = 0; k < loop.size(); k += 3) line.path.push_back({loop[k], int8_t(loop[k + 1]), uint16_t(loop[k + 2])});
        line.stops = list();
        T.lines.push_back(std::move(line));
    }
}

} // namespace nemi::fledge
