// Pictures and simple shapes for roads: road_paint.fdg, road_shapes.fdg.
#pragma once
#include <cstdint>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// RGBA of a square tile for a material (RoadView::Mat). Empty: the material has one colour, or `size` is not 2 to 4096.
std::vector<uint8_t> roadTile(int material, int size);
// The marks on roads, 4 x 4 cells of `cell` pixels, and the strips over edges and seams, 10 cells side by side; red in the
// low byte. Empty: `cell` is not 1 to 1024.
std::vector<uint32_t> roadMarks(int cell);
std::vector<uint32_t> roadVerges(int cell);

struct RoadLanes {
    std::vector<float> forward, backward;          // widths in cells of the map, from the centre outwards
    std::vector<int32_t> forwardUse, backwardUse;  // RoadLaneUse
};

struct RoadStrip {
    RoadLanes lanes;
    float median = 0, left = 0, right = 0;         // left and right: from the centre line to the edges
    int surface = 0, centre = 0;                   // RoadSurface, RoadMarking
    bool laneLines = false, medianCurb = false;
};

// RGBA of a carriageway across, 256 pixels long. Empty: there is no lane.
std::vector<uint8_t> roadStrip(const RoadStrip& road, int variant);

// A thing along the road as triangles of ten numbers: the material and three corners. Empty for an unknown name.
std::vector<float> roadShape(std::string_view name, float metre);

} // namespace nemi::fledge
