// Walks and turns of traffic in Fledge (traffic_walks.fdg, traffic_turns.fdg), for Traffic.cpp.
#pragma once
#include "engine/core/Random.h"
#include "engine/core/FixedMath.h"
#include <span>
#include <vector>

namespace nemi::game {
struct TrafficData;
struct TrafficWaypoint;
}

namespace nemi::fledge {

// The net as traffic_map.fdg reads it.
struct StreetRows {
    std::vector<int32_t> roads, junctions, links, ends, rings;
    std::vector<Real> points, at, shape;
};

// From the net: `rows`, `strips`, `stripAt` and `walk`, which is `pavement` with them.
void trafficCrossings(game::TrafficData& traffic, std::span<const uint8_t> pavement);
// From the net and `walk`: `island`, `mainIsland`, `deadEnd` and `offset`, and `ring` if `boxes` (junctions are boxes of cells).
void trafficKnown(game::TrafficData& traffic, std::span<const uint8_t> road, bool boxes, uint32_t ticksASecond);

// Of a car on wheels, in cells; `base` is 0 without wheels.
struct CarAxles {
    Real rear{}, base{}, lock{}, eases{};
};
CarAxles carAxles(std::span<const Real> along, Real cell, Real lock, Real eases);
Real turnRadius(const CarAxles& axles, Real speed);
// How far to steer to come with the rear axle to a place `to` away from it; `otherwise` if it cannot.
Real steerTo(const CarAxles& axles, Real yaw, Real speed, Vec2 to, Real otherwise);

// Where a route ends, and the next road of `loop`.
struct RouteTail {
    int32_t road = -1, way = 1, lane = 0, next = 0;
};
struct RouteWish {
    int32_t to = -1; // the road of an address, over wide roads or any
    bool byWide = false;
    std::span<const int32_t> loop; // else the roads of a line
    Real radius{};                 // of the tightest turn that the car can take, 0 for any
};
// Goes on until there are six points from the one at `next` on, for at most four roads.
void extendRoute(const game::TrafficData& traffic, std::vector<game::TrafficWaypoint>& route, size_t next, RouteTail& tail, const RouteWish& wish, Random& chances);
// A new route from the road or the junction near p. False without one, and then the route is empty.
bool rejoinRoute(const game::TrafficData& traffic, std::vector<game::TrafficWaypoint>& route, RouteTail& tail, Vec2 p, Vec2 ahead);

// The road for a place at most `most` cells away (-1: none), where on it, and which way the cars go on the side of the place.
struct RoadDoor {
    Real along{};
    int32_t road = -1, way = 1;
};
RoadDoor roadDoor(const game::TrafficData& traffic, Vec2 p, int32_t most);
// The cell of a pavement nearest to a place, of the largest part of all pavements if it is so near and `largest`.
int32_t pavementNear(const game::TrafficData& traffic, Vec2 p, int32_t most, bool largest);
// `stops` for the places of shelters and signs and those the rules ask for by themselves; then `lines`.
void trafficStops(game::TrafficData& traffic, std::span<const Vec2> signs);
void trafficLines(game::TrafficData& traffic);

} // namespace nemi::fledge
