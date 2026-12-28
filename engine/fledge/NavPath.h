#pragma once
// Paths over the rectangles of a navigation mesh, here called rooms: the search and the string pulled through the doors
// between them. Written in Fledge (nav_path.fdg); engine/nav/NavMesh.h is what other code uses. For both numbers of the
// simulation, `S` is Fixed or FloatReal.
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

struct NavRoom {
    int32_t x0, z0, x1, z1; // columns, both ends included
    int32_t area;
    int32_t first; // its first door; one more room says where the doors of the last one end
};

template <class S> struct NavDoor {
    S line, low, high, y;
    int32_t owner, to;
    int32_t marks; // side 0 to 3, 4: a wall touches the low end, 8: the high one
    int32_t pushLow, pushHigh;
};

template <class S> struct NavHop {
    BasicVec3<S> from, to;
    S cost;
    int32_t room, land;
};

template <class S> struct NavStop {
    BasicVec3<S> at;
    int32_t part; // of the path: walks have the even numbers, hops the odd ones
};

template <class S> struct NavNet {
    std::span<const NavRoom> rooms;
    std::span<const NavDoor<S>> doors;
    S x, z, cell; // the corner of the first column, the size of one
    S margin;
    std::span<const S> prices; // of each area
    uint64_t areas;            // which may be entered
};

// What a search writes on, kept for the next one. `row` and `ways` then have the rooms of the path and how it enters them:
// by a door, counted in the room before it, or by a hop with kNavHop.
inline constexpr uint32_t kNavHop = 0x80000000u;
template <class S> struct NavSearch {
    struct Mark {
        S cost;
        BasicVec2<S> at;
        int32_t from, by;
    };
    std::vector<Mark> marks;
    std::vector<int32_t> state;
    int32_t turn = 0;
    std::vector<uint32_t> row, ways;
    std::vector<NavStop<S>> stops;
};

template <class S> struct NavAnswer {
    S cost;
    int32_t rooms;  // on the way; 0: no path
    int32_t visits; // how many rooms, or points of doors, the search left
};

// `byDoors` finds the best row of rooms and takes longer; it knows no hops.
template <class S>
NavAnswer<S> findNavPath(const NavNet<S>& net, const BasicVec3<S>& from, const BasicVec3<S>& to, uint32_t start, uint32_t end,
                         std::span<const NavHop<S>> hops, size_t mostVisits, bool byDoors, NavSearch<S>& search);

// The points of the string through `doors`, which join the rooms of `row`.
template <class S>
std::vector<BasicVec3<S>> pullNavString(const NavNet<S>& net, const BasicVec3<S>& from, const BasicVec3<S>& to,
                                        std::span<const uint32_t> doors, std::span<const uint32_t> row);

template <class S> struct NavGate {
    BasicVec2<S> left, right;
};

// The gates where the string bends, each doubled, with 1 more for a bend at the right end.
template <class S> std::vector<uint32_t> navStringBends(std::span<const NavGate<S>> gates);

} // namespace nemi::fledge
