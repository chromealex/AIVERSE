#include "Relief.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

Touched sculptCorners(std::span<int16_t> corners, int w, int h, Brush brush, const Dab& dab) {
    const BriefEditorMemory memory;
    const auto made = nemi_editor_fdg_relief_sculpt(items(corners), w, h, int32_t(brush), value(dab));
    return {made.x0, made.y0, made.x1, made.y1};
}

std::vector<uint8_t> heightRows(std::span<const int16_t> heights, int w, int h, float scale, float low) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_relief_rows(items(heights), w, h, scale, low));
}

std::vector<int16_t> heightsOf(std::span<const uint16_t> px, int fromW, int fromH, int w, int h, float scale, float low) {
    const EditorMemory memory;
    return copiedAs<int16_t>(nemi_editor_fdg_relief_heights(items(px), fromW, fromH, w, h, scale, low));
}

std::vector<float> strewnThings(const StrewGround& ground, const std::array<float, 10>& rules, uint32_t seed, bool turned, std::span<const float> there) {
    const EditorMemory memory;
    return copiedAs<float>(nemi_editor_fdg_map_strewn(ground.w, ground.h, ground.fine, items(ground.detail), items(ground.corners), items(ground.levels),
                                                      ground.level, items(std::span<const float>(rules)), int32_t(seed), turned, items(there)));
}

void followDetail(std::span<int16_t> corners, int w, int h, int fine, std::span<const int16_t> detail, const Touched& area) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_map_follow(items(corners), w, h, fine, items(detail), area.x0, area.y0, area.x1, area.y1);
}

std::vector<uint8_t> firstWeights(std::span<const char> cells, std::string_view painted, int w, int h, int fine, const std::array<int32_t, 7>& layers) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_map_weights(items(cells), items(std::span<const char>(painted)), w, h, fine, items(std::span<const int32_t>(layers))));
}

void followCorners(const Globe& globe, std::span<const int16_t> before) {
    const BriefEditorMemory memory;
    nemi_editor_fdg_globe_follow(globe.cells, globe.scale, items(globe.fine), items(globe.corners), items(before));
}

int sculptGlobe(const Globe& globe, std::span<const float> ways, std::span<const int32_t> first, Brush brush, const GlobeSpot& spot) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_globe_sculpt(globe.cells, globe.scale, items(globe.fine), items(globe.corners), items(ways), items(first),
                                        int32_t(brush), value(spot));
}

int sculptPlanet(std::span<int16_t> corners, int cells, std::span<const float> ways, std::span<const int32_t> first, Brush brush,
                 const GlobeSpot& spot) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_planet_sculpt(items(corners), cells, items(ways), items(first), int32_t(brush), value(spot));
}

Way faceWay(int face, float a, float b, int cells) {
    const BriefEditorMemory memory;
    const auto way = nemi_editor_fdg_planet_way(face, a, b, cells);
    return {way.x, way.y, way.z};
}

std::vector<int32_t> cellsUnder(int cells, const Way& to, float radius) {
    const EditorMemory memory;
    return copiedAs<int32_t>(nemi_editor_fdg_planet_covered(cells, to.x, to.y, to.z, radius));
}

} // namespace nemi::fledge
