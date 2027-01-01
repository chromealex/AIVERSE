#pragma once
// The rectangles of a navigation mesh and the doors between them, for engine/nav/NavMesh.h. Written in Fledge
// (nav_rooms.fdg). `S` is Fixed or FloatReal.
#include <cstdint>
#include <span>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

// Can an agent cross from a span of a column to one of the next? x, z and the place of the span in the column, for both.
struct NavLink {
    bool (*ask)(void* context, int32_t x0, int32_t z0, int32_t i, int32_t x1, int32_t z1, int32_t j);
    void* context;
};

// Columns and the spans of each. Those of column z * w + x begin at first[z * w + x]; one more item says where the last end.
template <class S> struct NavColumns {
    int32_t w, d;
    std::span<const uint32_t> first;
    std::span<const S> y;
    std::span<uint32_t> owner; // the room of each span; ~0: none
    NavLink link;
};

struct NavRect {
    int32_t x0, z0, x1, z1; // columns, both ends included
    int32_t span;           // its first one
};

// Joins spans of one area to rooms and writes the owners. `flat`: only spans of the same height.
template <class S> std::vector<NavRect> findNavRooms(const NavColumns<S>& columns, std::span<const uint32_t> areas, bool flat);

template <class S> struct NavWay {
    S y;               // of the other room there
    int32_t room;      // the place of this room in `rooms`
    int32_t owner;     // the other room
    int32_t low, high; // columns along the border, both ends included
    int32_t marks;     // side 0 to 3, 4: a wall touches the low end, 8: the high one
    int32_t pushLow, pushHigh;
};

// The doors of each of `rooms`, side after side. Their owners are `own` and those that follow.
template <class S> std::vector<NavWay<S>> findNavWays(const NavColumns<S>& columns, std::span<const NavRect> rooms, uint32_t own);

} // namespace nemi::fledge
