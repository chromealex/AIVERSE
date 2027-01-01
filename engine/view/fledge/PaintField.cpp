// Calls of paint_field.fdg.
#include "PaintField.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::items;

static std::span<const uint8_t> all(const std::vector<uint8_t>* list) { return list ? std::span(*list) : std::span<const uint8_t>{}; }

void paintCells(std::span<const uint8_t> numbers, std::span<const uint8_t> palette, int across, int down, int fine, std::span<uint8_t> out) {
    const SmallMemory memory;
    nemi_fdg_paint_cells(items(numbers), items(palette), across, down, fine, items(out));
}
uint64_t paintShoreMark(std::span<const uint8_t> picture, int sea) {
    const SmallMemory memory;
    return nemi_fdg_paint_shore_mark(items(picture), sea);
}
void paintShore(std::span<const uint8_t> picture, int sea, int w, int h, std::span<uint8_t> out) {
    const ThreadMemory memory;
    nemi_fdg_paint_shore(items(picture), sea, w, h, items(out));
}
bool paintKnown(std::span<uint8_t> known, std::span<const uint8_t> owners, const std::vector<uint8_t>* sight) {
    const SmallMemory memory;
    return nemi_fdg_paint_known(items(known), items(owners), items(all(sight)), !sight);
}
void paintLand(std::span<const uint8_t> known, int w, int h, int owner, std::span<float> target) {
    const SmallMemory memory;
    nemi_fdg_paint_land(items(known), w, h, owner, items(target));
}
ViewArea paintFade(std::span<float> value, std::span<const float> target, float most, int w, int h, std::span<uint8_t> picture) {
    const SmallMemory memory;
    const auto r = nemi_fdg_paint_fade(items(value), items(target), most, w, h, items(picture));
    return {r.x, r.y, r.z, r.w};
}
uint64_t paintGroundMark(std::span<const uint8_t> kinds, const std::vector<uint8_t>* sight) {
    const SmallMemory memory;
    return nemi_fdg_paint_ground_mark(items(kinds), items(all(sight)), !sight);
}

} // namespace nemi::fledge
