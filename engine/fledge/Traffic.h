// Streets and their traffic in Fledge (traffic.fdg), for Fixed and for FloatReal.
#pragma once
#include <cstdint>
#include <span>
#include <type_traits>
#include <vector>

namespace nemi {
template <class S> struct BasicVec2;
}

namespace nemi::fledge {

// How many roads and junctions, then eight numbers for each road and nine for each junction.
template <class S> std::vector<int32_t> streets(int32_t wide, int32_t high, std::span<const uint8_t> road, S lane, int32_t parking, int32_t widest, std::span<int32_t> roadAt, std::span<int32_t> junctionAt);

// The line in the middle of a curved road and how far along it each point is.
template <class S> struct RoadLine {
    std::span<const BasicVec2<S>> line;
    std::span<const S> at;
    S size;
};
template <class S> BasicVec2<S> roadHeading(const RoadLine<S>& road, S along);
template <class S> BasicVec2<S> roadMiddle(const RoadLine<S>& road, S along);
template <class S> BasicVec2<S> roadPlace(const RoadLine<S>& road, S along, S across);
template <class S> BasicVec2<S> nearestOnRoad(const RoadLine<S>& road, BasicVec2<S> p); // along and across
template <class S> std::vector<BasicVec2<S>> laneLine(const RoadLine<S>& road, S across, S from, S to, int32_t way);

template <class S> struct DriverHow {
    S steer, throttle, brake, dead;
};
template <class S> struct DriverDoes {
    S steer, throttle, brake;
};
// True with the handbrake.
template <class S> bool driveTo(DriverDoes<S>& out, const DriverHow<S>& how, S yaw, S speed, BasicVec2<S> from, BasicVec2<S> to, S wanted);
template <class S> BasicVec2<S> pursue(BasicVec2<S> p, std::span<const BasicVec2<S>> points, S ahead);
template <class S> std::vector<BasicVec2<S>> roadBend(BasicVec2<S> a, BasicVec2<S> b, BasicVec2<S> c, int32_t steps);

void walkField(int32_t wide, int32_t high, std::span<const uint8_t> walk, int32_t start, std::span<int32_t> steps, std::span<int32_t> before, int32_t most);
// Empty if there is no way.
std::vector<int32_t> walkWay(int32_t wide, int32_t high, std::span<const uint8_t> walk, int32_t start, int32_t goal, std::span<int32_t> seen, int32_t stamp, std::span<int32_t> steps, std::span<int32_t> before, int32_t most);

// The exit of a junction towards a road over wide roads (traffic_ways.fdg).
struct DetourRoad {
    int32_t low, high; // the junctions at its ends, -1: none
    bool lanes, wide;
};
int32_t wideExit(std::span<const DetourRoad> roads, int32_t junctions, std::span<const int32_t> sides, int32_t here, int32_t entered, int32_t from, int32_t destination, int32_t usual);

// A short way around what blocks the road, empty if there is none.
template <class S> struct RoadAround {
    S step, near, leg;
    int32_t radius, looks;
};
template <class S> std::vector<BasicVec2<S>> roadAround(BasicVec2<S> start, BasicVec2<S> goal, const RoadAround<std::type_identity_t<S>>& how, bool (*clear)(void*, std::type_identity_t<S>, std::type_identity_t<S>), void* asked);

} // namespace nemi::fledge
