// How snow on the ground looks, in Fledge: snow_cover.fdg. engine/render/TerraWeaveSnowVisualPolicy.h.
#include "engine/render/TerraWeaveSnowVisualPolicy.h"
#include "engine/fledge/Call.h"

namespace nemi::terraweave {
using fledge::detail::items;

uint8_t snowTriangleBucket(uint16_t a, uint16_t b, uint16_t c) noexcept { return uint8_t(nemi_fdg_snow_cover_bucket(a, b, c)); }

bool snowTerrainBuckets(std::span<const uint16_t> depth, uint32_t resolution, std::vector<uint8_t>& out) {
    if (resolution < 2 || resolution > 129) return false;
    std::vector<uint8_t> next(size_t(resolution - 1) * (resolution - 1) * 2);
    if (!nemi_fdg_snow_cover_buckets(items(depth), int32_t(resolution), items(std::span(next)))) return false;
    out = std::move(next);
    return true;
}

bool snowBuriesGrass(float maximumVerticalMetres, int32_t depthCm, bool windSway) noexcept {
    return nemi_fdg_snow_cover_buries(maximumVerticalMetres, depthCm, windSway);
}
} // namespace nemi::terraweave
