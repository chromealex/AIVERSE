#pragma once
#include "engine/mechanics/Namespace.h"
// city-traffic routes: choices for large / emergency vehicles on top of the traffic road network (Traffic.h).
//  - trafficCarriageway: driven width of a piece in cells (kerb to kerb minus one cell of kerbs);
//  - trafficWideExit: at a junction, the exit that leads to the destination piece over pieces at least
//    `minWidth` wide (fire engines, lorries, buses avoid narrow lanes when a wide route exists; the first and the
//    last piece are always allowed on the route, so stations and addresses on narrow streets stay reachable; the
//    exit taken at this junction must itself be wide unless it is the destination);
//  - trafficLocalDetour: a short bounded route around a local blockage (a jam, a wreck) on a small lattice
//    around the vehicle, simplified to straight legs that the caller's `clear` test accepts.
// The search is in Fledge (engine/fledge/traffic_ways.fdg). Integers / Fixed only and the immutable road net: the same inputs give the same choice everywhere.
#include "engine/mechanics/Traffic.h"
#include <vector>

namespace nemi::lib::mechanics {

inline Real trafficCarriageway(const TrafficNet& net, const TrafficPiece& p) {
    return trafficKerbAcross(net, p, 1) - trafficKerbAcross(net, p, -1) - Real::fromInt(1);
}

// junction: where the vehicle is; incoming: the side it entered by (never chosen); from / destination: piece
// indices; fallback: the side the ordinary router chose. Returns a side (kTrafficWest..kTrafficSouth).
inline int trafficWideExit(const TrafficNet& net, int junction, int incoming, int from, int destination, int fallback,
                           Real minWidth = Real::fromInt(4)) {
    if (junction < 0 || junction >= int(net.junctions.size())) return fallback;
    std::vector<fledge::DetourRoad> roads;
    roads.reserve(net.pieces.size());
    for (const auto& p : net.pieces) roads.push_back({p.junction[0], p.junction[1], p.lanes > 0, trafficCarriageway(net, p) >= minWidth});
    return fledge::wideExit(roads, int32_t(net.junctions.size()), net.junctions[std::size_t(junction)].piece, junction, incoming, from, destination, fallback);
}

struct TrafficDetourConfig {
    int radius = 24;                              // lattice half size in steps
    Real step = Real::fromRatio(1, 4);          // lattice step, cells
    Real goalTolerance = Real::fromRatio(3, 2); // the nearest reachable point must be this close to the goal
    Real maxLeg = Real::fromInt(2);             // longest straight leg after simplification
    int samplesPerCell = 8;                       // line-of-sight samples
};

// Route start -> (near) goal over points where clear(Vec2) is true, 8-connected without cutting corners.
// Empty: no route within the lattice. The first point is `start`.
template <class Clear>
std::vector<Vec2> trafficLocalDetour(Vec2 start, Vec2 goal, Clear clear, const TrafficDetourConfig& c = {}) {
    return fledge::roadAround(start, goal, {c.step, c.goalTolerance, c.maxLeg, c.radius, c.samplesPerCell},
                              [](void* asked, Real x, Real y) -> bool { return (*static_cast<Clear*>(asked))(Vec2{x, y}); }, &clear);
}

} // namespace nemi::lib::mechanics
