#pragma once
// Rectangles of the ground, on the plane and on planets, and the drift of water between cells: region_places.fdg. `S` is Fixed or
// FloatReal. A frame is up, east and south, three numbers each.
#include <cstdint>
#include <span>

namespace nemi::fledge {

struct LandArea {
    int64_t x = 0, z = 0, halfX = 0, halfZ = 0; // the middle and half of the sides, centimetres
};
bool soundArea(const LandArea& area);
// The number of the observer (x and z in cells) that is nearest to a rectangle (least x and z, most x and z) and the cell of it nearest to
// them; -1 for input that is not sound.
int32_t nearestObserver(std::span<const int64_t, 4> box, std::span<const int32_t> observers, int64_t cell, std::span<int32_t, 2> at);

template <class S> void groundOffset(std::span<const S, 9> frame, std::span<const S, 3> up, S radius, std::span<S, 2> out);
template <class S> bool insideArea(S x, S z, const LandArea& area);
template <class S> bool groundWay(std::span<const S, 9> frame, S radius, S x, S z, std::span<S, 3> out);
// Which cell the water carries things to, or -1. `ways`: the way to each cell, three numbers.
template <class S> int32_t waterDrift(std::span<const S, 3> up, std::span<const S, 3> flow, std::span<const int32_t> cells, std::span<const S> ways, int64_t& speed);

} // namespace nemi::fledge
