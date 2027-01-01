// What units see on a flat map (fog_sight.fdg) for engine/game/Vision.cpp. Heights are whole numbers in 1/64 of a unit; cells go x fastest.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SightMap {
    int32_t w = 0, h = 0;
    std::span<const int16_t> corner = {};     // of all cells, (w + 1) * (h + 1); without them the level of a cell counts
    std::span<const int8_t> level = {};
    int64_t step = 0;                         // height of a level
    std::span<const uint8_t> dig = {};        // marks undug rock, or nothing
    int64_t rock = 0;                         // how high that is
    std::span<const int64_t> stands = {};     // pairs: a cell inside of the map and how high something on it is
};
// Heights of the cells, and with what stands on them.
struct SightHeights {
    std::span<int64_t> ground, tops;
};
void sightBuild(const SightMap& map, SightHeights heights);
// Only what changed since a map from before; its lists become like the new ones, but for `stands`. With `sees` false only levels count. Gives the tiles of
// 16 by 16 cells where a unit may see something else, and marks them.
struct SightBefore {
    std::span<int16_t> corner;
    std::span<int8_t> level;
    std::span<uint8_t> dig;
    std::span<const int64_t> stands;
};
std::vector<int32_t> sightRenew(const SightMap& map, bool sees, SightBefore before, SightHeights heights, std::span<uint8_t> marks);

struct SightEye {
    int32_t x = 0, y = 0, r = 0;
    int64_t height = 0;
};
// The cells x * x + flat * y * y <= r * r around an eye that it sees, row by row; cells show `up` above their ground.
std::vector<int32_t> sightSeen(std::span<const int64_t> tops, std::span<const int64_t> ground, int32_t w, int32_t h, SightEye eye, int32_t flat, int64_t up);
// Who only cannot see up a cliff: cells that are not higher than the level eye.height.
std::vector<int32_t> sightBelow(std::span<const int8_t> level, int32_t w, int32_t h, SightEye eye, int32_t flat);
std::vector<uint8_t> sightSquare(std::span<const int32_t> cells, int32_t w, SightEye eye);   // as marks in the square around the eye

} // namespace nemi::fledge
