#include "engine/spatial/fledge/PlanetMap.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

void systemMap(std::span<uint32_t> pixels, std::span<const SkyBody> bodies, int focus) {
    const ThreadMemory memory;
    if (pixels.size() == size_t(kPlanetMapPixels)) nemi_fdg_map_system(view(pixels), items(bodies), focus);
}

int systemMapAt(std::span<const SkyBody> bodies, float u, float v) {
    const ThreadMemory memory;
    return nemi_fdg_map_system_at(items(bodies), u, v);
}

std::vector<uint32_t> mapGround(std::span<const float> heights, std::span<const uint8_t> flags, float low, float high, float sea, bool moon) {
    const ThreadMemory memory;
    return copied(nemi_fdg_map_ground(view(heights), items(flags), low, high, sea, moon));
}

void mapGlobe(std::span<int32_t> cells, std::span<float> shades, const MapGlobe& globe, render::float3 sun, MapCellAt cellAt) {
    const ThreadMemory memory;
    if (cells.size() != size_t(kPlanetMapPixels) || shades.size() != cells.size()) return;
    nemi_fdg_map_globe(items(cells), items(shades), value(globe), value(sun), {cellAt.ask, cellAt.context});
}

void planetMap(std::span<uint32_t> pixels, std::span<const uint32_t> colors, std::span<const int32_t> cells, std::span<const float> shades,
               std::span<const uint8_t> seen, const MapGlobe& globe, std::span<const MapDot> dots, float frame) {
    const ThreadMemory memory;
    if (pixels.size() != size_t(kPlanetMapPixels) || cells.size() != pixels.size() || shades.size() != pixels.size()) return;
    nemi_fdg_map_planet(view(pixels), view(colors), items(cells), view(shades), items(seen), value(globe), items(dots), frame);
}

bool planetMapAt(const MapGlobe& globe, float u, float v, render::float3& way) {
    const ThreadMemory memory;
    const auto at = nemi_fdg_map_planet_at(value(globe), u, v);
    way = {at.x, at.y, at.z};
    return at.x != 0 || at.y != 0 || at.z != 0;
}

} // namespace nemi::fledge
