// What units see on planets (planet_sight.fdg) for engine/game/Vision.cpp. Cells are those of the map, x fastest; points and directions lie as x, y, z one
// after another.
#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SightGlobe {
    int32_t w = 0, base = 0, side = 0;        // width of the map; the first row of the planet, whose six faces have side * side cells
    std::span<const Real> edges;              // of the cells of a face
    std::span<const int16_t> corner;          // heights of the corners of the planet in 1/16
    Real middle, radius, size;                // x of the middle, y and z are 0; mean size of a cell
    std::span<const Real> ways;               // from the middle to the cells of the map
    std::span<Real> places, squares;          // of the cells, found when needed: all 0 at first
    std::span<const Real> walls;              // how high what stands on cells is
};
// The cells that a unit sees not farther than `sight`; with `hides` past the ground, from `eye` to `up` over the cells. Cells that are 2 in `lit` do not
// count. The first number is how many cells follow; with `tiles` the tiles of 16 by 16 cells on the way come after them.
std::vector<int32_t> planetSeen(const SightGlobe& globe, Vec3 at, Vec3 eye, Real sight, Real up, bool hides, std::span<const uint8_t> lit, bool tiles);

struct SightWalls {
    std::span<const int32_t> cells;
    std::span<const Real> highs;
};
// What stands on cells anew: undug rock, or nothing, and `now`. `before` is from the last time and `wasDig` becomes like `dig`. Gives the tiles where a unit
// may see something else, and marks them.
std::vector<int32_t> planetSightRenew(int32_t w, std::span<const uint8_t> dig, std::span<uint8_t> wasDig, Real rock, SightWalls now, SightWalls before,
                                      std::span<Real> walls, std::span<Real> squares, std::span<uint8_t> marks);

} // namespace nemi::fledge
