#include "WaterCells.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

WrittenWater writeWater(std::span<uint8_t> cells, std::span<uint8_t> tiles, std::span<const uint8_t> wet, std::span<const uint8_t> stone, uint8_t water, uint8_t cliff) {
    const EditorMemory memory;
    const auto out = nemi_editor_fdg_water_write(items(cells), items(tiles), items(wet), items(stone), water, cliff);
    return {out.ptr[0], out.ptr[1], std::vector<int32_t>(out.ptr + 2, out.ptr + out.len)};
}

void restoreWater(std::span<uint8_t> cells, std::span<uint8_t> tiles, std::span<const int32_t> changed) {
    const EditorMemory memory;
    nemi_editor_fdg_water_restore(items(cells), items(tiles), items(changed));
}

std::vector<uint8_t> roadCells(std::span<const float> roads, int wide, int tall, int around) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_water_roads(items(roads), wide, tall, around));
}

std::vector<int32_t> landParts(std::span<const uint8_t> cells, std::span<const uint8_t> roads, int wide) {
    const EditorMemory memory;
    return copiedAs<int32_t>(nemi_editor_fdg_water_land(items(cells), items(roads), wide));
}

} // namespace nemi::fledge
