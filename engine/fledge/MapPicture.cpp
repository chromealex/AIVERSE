#include "MapPicture.h"
#include "Call.h"

namespace nemi::fledge {
using detail::items;
using detail::ThreadMemory;
static detail::Items flat(std::span<const MapDisc> list) { return {const_cast<MapDisc*>(list.data()), list.size() * 3, sizeof(float)}; }
#define PART items(std::span(part.at)), items(std::span(part.size))

void mapGround(const MapPart& part, std::span<const uint8_t> cells, std::span<const uint8_t> painted, int width, int height, std::span<uint32_t> out) {
    const ThreadMemory memory;
    const std::array sizes{int32_t(width), int32_t(height)};
    nemi_fdg_minimap_ground(PART, items(cells), items(painted), items(std::span(sizes)), items(out));
}
void mapFog(const MapPart& part, std::span<const uint8_t> seen, std::span<uint32_t> pixels) {
    const ThreadMemory memory;
    nemi_fdg_minimap_fog(PART, items(seen), items(pixels));
}
void mapDots(const MapPart& part, std::span<const MapDisc> squares, std::span<const uint32_t> colours, std::span<uint32_t> pixels) {
    const ThreadMemory memory;
    nemi_fdg_minimap_dots(PART, flat(squares), items(colours), items(pixels));
}
void mapMarks(const MapPart& part, std::span<const MapDisc> discs, std::span<const uint32_t> colours, std::span<const uint8_t> rings, std::span<uint32_t> pixels) {
    const ThreadMemory memory;
    nemi_fdg_minimap_marks(PART, flat(discs), items(colours), items(rings), items(pixels));
}
void mapFrame(const MapPart& part, const std::array<float, 8>& places, bool rectangle, std::span<uint32_t> pixels) {
    const ThreadMemory memory;
    nemi_fdg_minimap_frame(PART, items(std::span(places)), rectangle, items(pixels));
}
} // namespace nemi::fledge
