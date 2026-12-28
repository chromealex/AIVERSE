#pragma once
// Brushes for the heights of a map or a planet, and heights as 16-bit pixels. Written in Fledge (relief.fdg).
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

enum class Brush : int32_t { Raise, Lower, Smooth, Flatten, Noise, Level, Other }; // the order of relief.fdg

struct Dab {
    float x, z, radius; // in cells
    float strength;     // metres, or from 0 to 1 for Smooth and Flatten
    uint32_t seed;
};
struct Touched {
    int32_t x0, y0, x1, y1; // up to and with x1, y1
};
// `corners`: (w + 1) * (h + 1) heights in 1/16 metre.
Touched sculptCorners(std::span<int16_t> corners, int w, int h, Brush brush, const Dab& dab);

// Rows of a PNG with 16 bits a pixel, each after its filter byte 0. A pixel of 0 is `low` metres, 65535 is `scale` metres more.
std::vector<uint8_t> heightRows(std::span<const int16_t> heights, int w, int h, float scale, float low);
std::vector<int16_t> heightsOf(std::span<const uint16_t> px, int fromW, int fromH, int w, int h, float scale, float low);

// Six faces of `cells` by `cells` cells; `fine`: heights in 1/256 metre, `scale` steps to a cell; `corners` in 1/16 metre.
struct Globe {
    int cells, scale;
    std::span<int16_t> fine, corners;
};
void followCorners(const Globe& globe, std::span<const int16_t> before); // the fine heights move as far as the corners did

struct GlobeSpot {
    float x, y, z; // direction, length 1
    float radius;  // in cells
    float strength, hardness;
    uint32_t seed;
};
// `ways`: three numbers of the direction of each fine height; `first`: the one that stands for all copies of its point. Returns how
// many heights changed, -1 when none is under the brush; the corners follow.
int sculptGlobe(const Globe& globe, std::span<const float> ways, std::span<const int32_t> first, Brush brush, const GlobeSpot& spot);

// The same brush on a planet without fine heights: `corners` in 1/16 metre, with the directions of the corners.
int sculptPlanet(std::span<int16_t> corners, int cells, std::span<const float> ways, std::span<const int32_t> first, Brush brush,
                 const GlobeSpot& spot);

struct Way {
    float x, y, z;
};
// The direction of a place on a face (0 to 5), in cells from its corner.
Way faceWay(int face, float a, float b, int cells);
// The cells with their middle under a brush: (face * cells + y) * cells + x, rising. `to` has length 1, `radius` counts cells.
std::vector<int32_t> cellsUnder(int cells, const Way& to, float radius);

} // namespace nemi::fledge
