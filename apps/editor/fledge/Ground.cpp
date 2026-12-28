#include "Ground.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

// The functions for one height are called for each point of a mesh: their memory stays until the thread ends.
static void keepUntilThreadEnds() {
    thread_local const EditorMemory memory;
    (void)memory;
}

float groundCorner(const GroundOfMap& map, int x, int z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_corner(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level, x, z);
}

std::vector<float> groundCorners(const GroundOfMap& map, int step) {
    const EditorMemory memory;
    return copiedAs<float>(nemi_editor_fdg_ground_corners(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level, step));
}

float groundHeight(const GroundOfMap& map, float x, float z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_height(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                         map.detailScale, items(map.detail), x, z);
}

float drawnGroundHeight(const GroundOfMap& map, float x, float z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_drawn(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                        map.detailScale, items(map.detail), x, z);
}

GroundHeights groundHeights(const GroundOfMap& map) {
    keepUntilThreadEnds();
    const auto made = nemi_editor_fdg_ground_span(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level);
    return {made.low, made.high};
}

RegionBorders regionBorders(const GroundOfMap& map, std::span<const char> regions, GroundArea area, bool onGround, char chosen) {
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_ground_borders(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                                     items(regions), value(area), onGround, uint8_t(chosen));
    RegionBorders out{copiedAs<BorderSegment>(made), 1};
    out.stride = int(out.segments.back().region);
    out.segments.pop_back();
    return out;
}

void coverTop(std::span<float> top, int w, int h, std::span<const float> triangles) {
    const EditorMemory memory;
    nemi_editor_fdg_ground_cover(w, h, items(top), items(triangles));
}

float topHeight(std::span<const float> top, int w, int h, float x, float z, float other) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_top(w, h, items(top), x, z, other);
}

} // namespace nemi::fledge
