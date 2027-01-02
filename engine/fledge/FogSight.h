// What units see on a flat map (fog_sight.fdg) for the native line-of-sight viewer. Heights are whole numbers in 1/64 of a unit; cells go x fastest.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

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
