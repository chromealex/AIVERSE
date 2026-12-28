#pragma once
// The ground of a map as the editor shows it. Written in Fledge (ground.fdg).
#include "engine/spatial/FloatVector.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// Heights in 1/16 metre: `corners` for each corner of a cell, else `fine` and the cliff `levels` for each cell.
struct GroundOfMap {
    int w, h;
    std::span<const int16_t> corners, fine;
    std::span<const int8_t> levels;
    float level;                     // metres in a cliff level
    int detailScale = 0;             // steps of `detail` to a cell, 0: none
    std::span<const int16_t> detail; // (w * detailScale + 1) * (h * detailScale + 1)
};

float groundCorner(const GroundOfMap& map, int x, int z);
// For all corners of a mesh: every `step`-th line of the grid and the last one, row by row.
std::vector<float> groundCorners(const GroundOfMap& map, int step);
float groundHeight(const GroundOfMap& map, float x, float z);
float drawnGroundHeight(const GroundOfMap& map, float x, float z); // of the mesh: at most 256 squares along a side

struct GroundHeights {
    float low, high; // 0 is always between them
};
GroundHeights groundHeights(const GroundOfMap& map);

struct GroundArea {
    int32_t x0, z0, x1, z1;
};
struct BorderSegment {
    render::float3 a, b;
    int32_t letter; // of the region
};
struct RegionBorders {
    std::vector<BorderSegment> segments;
    int stride; // each how many lines of the grid are drawn
};
// `regions`: a letter for each cell, '.' for none. A border belongs to the region `chosen` where it has a side there.
RegionBorders regionBorders(const GroundOfMap& map, std::span<const char> regions, GroundArea area, bool onGround, char chosen);

// The top of models on a grid of half metres, w by h points; -infinity: nothing there. `triangles`: nine numbers for each.
void coverTop(std::span<float> top, int w, int h, std::span<const float> triangles);
float topHeight(std::span<const float> top, int w, int h, float x, float z, float other);

} // namespace nemi::fledge
