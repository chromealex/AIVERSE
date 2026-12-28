#pragma once
#include "engine/mechanics/Namespace.h"
// traffic: deterministic city-traffic kernels (road network from a cell mask, lanes, junction turns, signal phases,
// pedestrian "walk" windows, the bot driver's pedals and the sidewalk walker's paths). Fixed math and integers only,
// no engine state: the owner (engine/game/Traffic.cpp, or a game's native module) keeps the entities, steps the
// vehicles (VehicleControllers.h) and calls these functions.
//
// Coordinates are map cells: cell (x, z) covers [x, x + 1) x [z, z + 1); a point is Vec2{x, z} (Vec2::y is world z).
// Roads are axis-aligned bands of road cells (grid cities). A road cell is
//   - a junction cell when its horizontal and vertical runs are both longer than maxRoadWidth,
//   - a piece cell of an X road (runs along x) when only its horizontal run is longer, of a Z road likewise,
//   - a junction cell too when both runs are short (a square, a plaza, the bulb of a dead end).
// Connected junction cells form a junction box, connected piece cells of one axis a piece (its bounding box).
// Lanes: each piece has `lanes` lanes per direction next to its centre line (laneWidth apart, the outermost
// `parkingLanes` per side are left to parked cars), right-hand traffic unless leftHand.
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "engine/fledge/Traffic.h"
#include "engine/mechanics/VehicleControllers.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::lib::mechanics {

enum class TrafficAxis : uint8_t { X = 0, Z = 1 };
enum class TrafficLight : uint8_t { Green = 0, Yellow = 1, Red = 2 };

struct TrafficNetConfig {
    Real laneWidth = Real::fromInt(1);   // cells
    int parkingLanes = 0;                  // outer lanes per side left to parked cars
    int maxRoadWidth = 6;                  // cells: a run longer than this is "along" the road
    bool leftHand = false;
};

// sides of a junction box, by the direction pointing out of it
inline constexpr int kTrafficWest = 0, kTrafficEast = 1, kTrafficNorth = 2, kTrafficSouth = 3;   // -x, +x, -z, +z

struct TrafficPiece {
    TrafficAxis axis = TrafficAxis::X;
    int along0 = 0, along1 = 0;            // cells along the axis, inclusive
    int across0 = 0, across1 = 0;          // cells across, inclusive
    int lanes = 0;                         // driving lanes per direction (0: too narrow for traffic)
    std::array<int, 2> junction{-1, -1};   // junction at the low (along0 - 1) / high (along1 + 1) end, -1: none
    // Curved piece (a spline road, built by the owner from its own road graph): `line` is the centre line from
    // along 0 to along `len` (`at`: distance at each point); along runs over [0, len], across is the signed offset
    // from the centre line (positive: right of the +along direction), so centre() is 0. axis is the main direction
    // of its chord (signal phases of junctions use the arm's side instead). Grid pieces leave `line` empty.
    std::vector<Vec2> line;
    std::vector<Real> at;
    Real len{};
    Real laneW{}, median{};               // lane width (0: the net's), cells between the two directions
    std::array<int8_t, 2> side{-1, -1};    // the junction side at end 0 / 1 (kTrafficWest..)
    std::array<int8_t, 2> dirLanes{-1, -1};   // driving lanes going -along / +along (-1: `lanes` both ways)
    bool curved() const { return !line.empty(); }
    Real centre() const { return curved() ? Real{} : Real::fromRatio(across0 + across1 + 1, 2); }
    int width() const { return across1 - across0 + 1; }
    int length() const { return along1 - along0 + 1; }
};

struct TrafficJunction {
    int x0 = 0, z0 = 0, x1 = 0, z1 = 0;     // cells, inclusive
    std::array<int, 4> piece{-1, -1, -1, -1};   // attached piece by side (kTrafficWest..)
    bool signal = false;                   // three or more driven arms
    int arms() const { int n = 0; for (int p : piece) n += p >= 0; return n; }
    Vec2 centre() const { return {Real::fromRatio(x0 + x1 + 1, 2), Real::fromRatio(z0 + z1 + 1, 2)}; }
};

struct TrafficNet {
    int w = 0, h = 0;
    TrafficNetConfig cfg;
    std::vector<TrafficPiece> pieces;      // sorted by (axis, along0, across0) of discovery: row-major scan order
    std::vector<TrafficJunction> junctions;
    std::vector<int32_t> pieceAt, junctionAt;   // per cell: -1 or index
};

namespace trafficDetail {
inline Vec2 normalised(Vec2 v) { const Real l = v.length(); return l > Real{} ? v / l : Vec2{}; }
inline Real cross(Vec2 a, Vec2 b) { return a.x * b.y - a.y * b.x; }
// curved pieces: point and unit tangent at an along value
inline fledge::RoadLine<Real> line(const TrafficPiece& p) { return {p.line, p.at, p.len}; }
inline Vec2 curveTangent(const TrafficPiece& p, Real along) { return fledge::roadHeading(line(p), along); }
inline Vec2 curvePoint(const TrafficPiece& p, Real along) { return fledge::roadMiddle(line(p), along); }
inline Vec2 at(const TrafficPiece& p, Real along, Real across) {
    if (p.curved()) return fledge::roadPlace(line(p), along, across);
    return p.axis == TrafficAxis::X ? Vec2{along, across} : Vec2{across, along};
}
inline Vec2 axisDir(TrafficAxis a, int dir) { const Real s = Real::fromInt(dir); return a == TrafficAxis::X ? Vec2{s, {}} : Vec2{{}, s}; }
} // namespace trafficDetail

// Direction of travel `dir` (+1 / -1 along) on the piece at `along` (grid pieces: the axis).
inline Vec2 trafficDir(const TrafficPiece& p, Real along, int dir) {
    if (!p.curved()) return trafficDetail::axisDir(p.axis, dir);
    const Vec2 t = trafficDetail::curveTangent(p, along);
    return dir > 0 ? t : Vec2{-t.x, -t.y};
}
// Driving lanes going `dir` (+1 / -1 along).
inline int trafficLanes(const TrafficPiece& p, int dir) {
    const int8_t v = p.dirLanes[dir > 0 ? 1 : 0];
    return v >= 0 ? int(v) : p.lanes;
}

// Side of junction j that piece p (attached at its `end`: 0 low, 1 high) touches: the piece's low end touches the
// junction's high side and the other way round.
inline int trafficSideOf(const TrafficPiece& p, int end) {
    if (p.curved()) return p.side[size_t(end)];
    if (p.axis == TrafficAxis::X) return end == 0 ? kTrafficEast : kTrafficWest;
    return end == 0 ? kTrafficSouth : kTrafficNorth;
}
// Direction (+1 / -1 along the piece axis) of traffic leaving a junction through `side`.
inline int trafficExitDir(int side) { return (side == kTrafficEast || side == kTrafficSouth) ? 1 : -1; }
// Signal axis of traffic arriving at junction end `end` of the piece (grid: the piece axis; curved: the arm's side).
inline TrafficAxis trafficApproachAxis(const TrafficPiece& p, int end) {
    if (!p.curved()) return p.axis;
    return p.side[size_t(end)] >= 0 && p.side[size_t(end)] < 2 ? TrafficAxis::X : TrafficAxis::Z;
}

// Across coordinate of lane k (0 = next to the centre line) for traffic moving `dir` (+1 / -1) along the piece.
inline Real trafficLaneAcross(const TrafficNet& n, const TrafficPiece& p, int dir, int k) {
    if (p.curved()) {
        const Real lw = p.laneW > Real{} ? p.laneW : n.cfg.laneWidth;
        const Real off = p.median / 2 + lw * k + lw / 2;
        return n.cfg.leftHand ? -off * dir : off * dir;
    }
    const Real off = n.cfg.laneWidth * k + n.cfg.laneWidth / 2;
    int s = p.axis == TrafficAxis::X ? dir : -dir;   // right of +x is +z, right of +z is -x (z grows down the screen)
    if (n.cfg.leftHand) s = -s;
    return p.centre() + off * s;
}
// Point of lane (dir, k) at `along`.
inline Vec2 trafficLanePoint(const TrafficNet& n, const TrafficPiece& p, int dir, int k, Real along) {
    return trafficDetail::at(p, along, trafficLaneAcross(n, p, dir, k));
}
// Along coordinate where lane traffic moving `dir` enters the piece (start) / leaves it (end).
inline Real trafficPieceStart(const TrafficPiece& p, int dir) {
    if (p.curved()) return dir > 0 ? Real{} : p.len;
    return Real::fromInt(dir > 0 ? p.along0 : p.along1 + 1);
}
inline Real trafficPieceEnd(const TrafficPiece& p, int dir) {
    if (p.curved()) return dir > 0 ? p.len : Real{};
    return Real::fromInt(dir > 0 ? p.along1 + 1 : p.along0);
}
inline Real trafficAlongOf(const TrafficPiece& p, Vec2 q) {
    if (p.curved()) return fledge::nearestOnRoad(trafficDetail::line(p), q).x;
    return p.axis == TrafficAxis::X ? q.x : q.y;
}
inline Real trafficAcrossOf(const TrafficPiece& p, Vec2 q) {
    if (p.curved()) return fledge::nearestOnRoad(trafficDetail::line(p), q).y;
    return p.axis == TrafficAxis::X ? q.y : q.x;
}
// Points of lane (dir, k) strictly between along `from` and `to` (travelling dir), about one cell apart and at least
// half a cell from both ends; empty for grid pieces. For a route that stops part way along a curved piece.
inline std::vector<Vec2> trafficLaneBetween(const TrafficNet& n, const TrafficPiece& p, int dir, int k, Real from, Real to) {
    if (!p.curved()) return {};
    return fledge::laneLine(trafficDetail::line(p), trafficLaneAcross(n, p, dir, k), from, to, dir);
}
// The same from `from` to the end of the piece, for a route to follow the curve (the lanes of grid pieces are straight).
inline std::vector<Vec2> trafficLaneCurve(const TrafficNet& n, const TrafficPiece& p, int dir, int k, Real from) {
    return trafficLaneBetween(n, p, dir, k, from, dir > 0 ? p.len : Real{});
}
// Length of the piece in cells (grid: cells along, curved: the centre line).
inline Real trafficPieceLength(const TrafficPiece& p) { return p.curved() ? p.len : Real::fromInt(p.length()); }
// A point half a cell beyond the carriageway edge at `along`, on the high (`side` > 0, larger across) or low side:
// where a bin, a stop sign or a waiting pedestrian stands next to the road.
inline Real trafficKerbAcross(const TrafficNet& n, const TrafficPiece& p, int side) {
    if (!p.curved()) return side > 0 ? Real::fromInt(p.across1 + 1) + Real::fromRatio(1, 2) : Real::fromInt(p.across0) - Real::fromRatio(1, 2);
    const Real lw = p.laneW > Real{} ? p.laneW : n.cfg.laneWidth;
    // the lanes on this side are the ones moving +along (right-hand traffic) when side > 0
    const int dir = (side > 0) != n.cfg.leftHand ? 1 : -1;
    const Real edge = p.median / 2 + lw * trafficLanes(p, dir) + Real::fromRatio(1, 2);
    return side > 0 ? edge : -edge;
}
inline Vec2 trafficKerbPoint(const TrafficNet& n, const TrafficPiece& p, Real along, int side) {
    return trafficDetail::at(p, along, trafficKerbAcross(n, p, side));
}
// Direction leaving junction j through `side` along the piece attached there (+1 / -1 along it).
inline int trafficExitDirAt(const TrafficNet& n, int j, int side) {
    const int q = j >= 0 && size_t(j) < n.junctions.size() ? n.junctions[size_t(j)].piece[size_t(side)] : -1;
    if (q < 0 || !n.pieces[size_t(q)].curved()) return trafficExitDir(side);
    const TrafficPiece& p = n.pieces[size_t(q)];
    return p.junction[0] == j && p.side[0] == side ? 1 : -1;
}

// Builds the network. `road` has w * h cells (row-major, non-zero = road). Deterministic: row-major scans.
inline TrafficNet buildTrafficNet(int w, int h, const std::vector<uint8_t>& road, const TrafficNetConfig& cfg) {
    TrafficNet n;
    n.w = w; n.h = h; n.cfg = cfg;
    if (w <= 0 || h <= 0 || road.size() != size_t(w) * size_t(h)) return n;
    n.pieceAt.resize(road.size());
    n.junctionAt.resize(road.size());
    const auto rows = fledge::streets(w, h, road, cfg.laneWidth, cfg.parkingLanes, cfg.maxRoadWidth, n.pieceAt, n.junctionAt);
    const int32_t* v = rows.data() + 2;
    for (int32_t i = 0; i < rows[0]; ++i, v += 8) {
        TrafficPiece p;
        p.axis = TrafficAxis(v[0]);
        p.along0 = v[1]; p.along1 = v[2]; p.across0 = v[3]; p.across1 = v[4];
        p.lanes = v[5];
        p.junction = {v[6], v[7]};
        n.pieces.push_back(std::move(p));
    }
    for (int32_t i = 0; i < rows[1]; ++i, v += 9)
        n.junctions.push_back({v[0], v[1], v[2], v[3], {v[4], v[5], v[6], v[7]}, v[8] != 0});
    return n;
}

// ------------------------------------------------------------------ signals

struct TrafficSignalTiming {
    uint32_t green = 200, yellow = 60, allRed = 20;   // ticks, per axis
    uint32_t walk = 140;                              // ticks of "walk" at the start of a green (crossing the other axis)
    uint32_t cycle() const { return 2 * (green + yellow + allRed); }
};
// Phase time of `axis` in its own half-cycle: [0, green) green, then yellow, then red until its next green.
inline uint32_t trafficPhaseTime(const TrafficSignalTiming& t, uint32_t offset, uint32_t tick, TrafficAxis axis) {
    const uint32_t c = std::max<uint32_t>(t.cycle(), 1);
    uint32_t ph = uint32_t((uint64_t(tick) + offset) % c);
    if (axis == TrafficAxis::Z) ph = (ph + c - (t.green + t.yellow + t.allRed)) % c;
    return ph;
}
inline TrafficLight trafficLight(const TrafficSignalTiming& t, uint32_t offset, uint32_t tick, TrafficAxis axis) {
    const uint32_t ph = trafficPhaseTime(t, offset, tick, axis);
    return ph < t.green ? TrafficLight::Green : ph < t.green + t.yellow ? TrafficLight::Yellow : TrafficLight::Red;
}
// May a pedestrian start crossing a road of axis `roadAxis` at this junction now? (the traffic across it is green,
// its own traffic red, and at least `margin` ticks of the walk window of that green are left)
inline bool trafficWalk(const TrafficSignalTiming& t, uint32_t offset, uint32_t tick, TrafficAxis roadAxis, uint32_t margin = 0) {
    const TrafficAxis other = roadAxis == TrafficAxis::X ? TrafficAxis::Z : TrafficAxis::X;
    const uint32_t window = std::min(t.walk, t.green);
    return trafficPhaseTime(t, offset, tick, other) + margin < window;
}
// Ticks until `axis` turns green (0: green now).
inline uint32_t trafficUntilGreen(const TrafficSignalTiming& t, uint32_t offset, uint32_t tick, TrafficAxis axis) {
    const uint32_t ph = trafficPhaseTime(t, offset, tick, axis);
    return ph < t.green ? 0 : t.cycle() - ph;
}

// ------------------------------------------------------------------ the bot driver

struct TrafficDriverParams {
    Real steerGain = Real::fromInt(5);              // steer per turn of heading error
    Real throttleGain = Real::fromRatio(1, 2);      // throttle per m/s below the target
    Real brakeGain = Real::fromRatio(1, 3);         // brake per m/s above the target
    Real deadband = Real::fromRatio(3, 10);         // m/s
};
// Pedals and steering that bring the car (yaw in library turns, forward speed m/s, position in cells) toward the
// pursuit point `target` at `targetSpeed` m/s. Below 0.5 m/s it never touches the brake pedal (the wheeled automatic
// would select reverse): it holds the handbrake or pulls away.
inline VehicleInput trafficDriverInput(const TrafficDriverParams& prm, Real yaw, Real speed, Vec2 pos, Vec2 target, Real targetSpeed) {
    fledge::DriverDoes<Real> does;
    VehicleInput in;
    in.handbrake = fledge::driveTo(does, {prm.steerGain, prm.throttleGain, prm.brakeGain, prm.deadband}, yaw, speed, pos, target, targetSpeed);
    in.steer = does.steer; in.throttle = does.throttle; in.brake = does.brake;
    return in;
}
// Highest speed (m/s) from which the car still stops within `metres` at `decel` m/s^2.
inline Real trafficStopSpeed(Real metres, Real decel) { return metres <= Real{} ? Real{} : fxSqrt(metres * decel * 2); }

// Pure pursuit point: `pos` projected onto the polyline pts[0] -> pts[1] -> ... (pts[0] = the last point passed),
// then `ahead` cells further along it (the last point if the polyline is shorter). A car beside its lane is pulled
// back onto it within about `ahead` cells.
inline Vec2 trafficPursuit(Vec2 pos, const std::vector<Vec2>& pts, Real ahead) {
    return fledge::pursue(pos, std::span<const Vec2>(pts), ahead);
}

// Quadratic Bezier from a through b (control) to c, `steps` points without a (ending at c).
inline void trafficCurve(Vec2 a, Vec2 b, Vec2 c, int steps, std::vector<Vec2>& out) {
    const auto points = fledge::roadBend(a, b, c, steps);
    out.insert(out.end(), points.begin(), points.end());
}

// ------------------------------------------------------------------ pedestrians

// Breadth-first distances (steps, -1 unreachable) over walkable cells from `start`, 4 neighbours in the fixed
// order west, east, north, south; `parent` gets the previous cell on a shortest path.
inline void trafficWalkField(int w, int h, const std::vector<uint8_t>& walk, int start, std::vector<int32_t>& dist, std::vector<int32_t>& parent, int32_t maxSteps = INT32_MAX) {
    const size_t N = size_t(w) * size_t(h);
    dist.assign(N, -1); parent.assign(N, -1);
    if (walk.size() == N) fledge::walkField(w, h, walk, start, dist, parent, maxSteps);
}
// Cells from the start (excluded) to `goal` (included) through `parent`; empty when unreachable.
inline std::vector<int32_t> trafficWalkPath(const std::vector<int32_t>& parent, const std::vector<int32_t>& dist, int goal) {
    std::vector<int32_t> out;
    if (goal < 0 || size_t(goal) >= dist.size() || dist[size_t(goal)] <= 0) return out;
    for (int c = goal; c >= 0 && dist[size_t(c)] > 0; c = parent[size_t(c)]) out.push_back(c);
    std::reverse(out.begin(), out.end());
    return out;
}

// Shortest sidewalk route over the whole map (A*, 4 neighbours, Manhattan heuristic): the way round a river to its
// bridge. `search` keeps the work arrays between calls (a call touches only the cells it visits, whatever the size of
// the city). `out`: cells from the start (excluded) to the goal (included). False: no way, or more than `maxNodes`
// cells would have to be looked at. Deterministic: ties go to the lower cell index.
struct TrafficWalkSearch {
    std::vector<int32_t> seen, g, parent;
    int32_t stamp = 0;
};
inline bool trafficWalkRoute(int w, int h, const std::vector<uint8_t>& walk, int start, int goal, TrafficWalkSearch& s, std::vector<int32_t>& out, int maxNodes = 200000) {
    out.clear();
    const size_t N = size_t(w) * size_t(h);
    if (start < 0 || goal < 0 || size_t(start) >= N || size_t(goal) >= N || walk.size() != N || !walk[size_t(start)] || !walk[size_t(goal)]) return false;
    if (start == goal) return true;
    if (s.seen.size() != N || s.stamp == INT32_MAX) { s.seen.assign(N, 0); s.g.assign(N, 0); s.parent.assign(N, -1); s.stamp = 0; }
    out = fledge::walkWay(w, h, walk, start, goal, s.seen, ++s.stamp, s.g, s.parent, maxNodes);
    return !out.empty();
}

} // namespace nemi::lib::mechanics
