#include "RoadPaint.h"
#include "Call.h"
#include <array>

namespace nemi::fledge {
using namespace detail;

std::vector<uint8_t> roadTile(int material, int size) {
    if (size < 2 || size > 4096) return {};
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_road_tile(material, size));
}

std::vector<uint32_t> roadMarks(int cell) {
    if (cell < 1 || cell > 1024) return {};
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_road_marks(cell));
}

std::vector<uint32_t> roadVerges(int cell) {
    if (cell < 1 || cell > 1024) return {};
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_road_verges(cell));
}

std::vector<uint8_t> roadStrip(const RoadStrip& road, int variant) {
    const RoadLanes& lanes = road.lanes;
    if (lanes.forward.size() != lanes.forwardUse.size() || lanes.backward.size() != lanes.backwardUse.size()) return {};
    const std::array sizes{road.median, road.left, road.right};
    const std::array<int32_t, 4> look{road.surface, road.centre, road.laneLines, road.medianCurb};
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_road_strip(items(std::span(lanes.forward)), items(std::span(lanes.backward)),
        items(std::span(lanes.forwardUse)), items(std::span(lanes.backwardUse)), items(std::span(sizes)), items(std::span(look)), variant));
}

std::vector<float> roadShape(std::string_view name, float metre) {
    const ThreadMemory memory;
    return copiedAs<float>(nemi_fdg_road_shape(given(name), metre));
}

} // namespace nemi::fledge
