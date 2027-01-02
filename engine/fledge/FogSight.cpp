// Calls of fog_sight.fdg.
#include "FogSight.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::copiedAs;
using detail::items;

std::vector<int32_t> sightSeen(std::span<const int64_t> tops, std::span<const int64_t> ground, int32_t w, int32_t h, SightEye e, int32_t flat, int64_t up) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_sight_seen(items(tops), items(ground), w, h, e.x, e.y, e.r, flat, e.height, up));
}
std::vector<int32_t> sightBelow(std::span<const int8_t> level, int32_t w, int32_t h, SightEye e, int32_t flat) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_sight_below(items(level), w, h, e.x, e.y, e.r, flat, int32_t(e.height)));
}
std::vector<uint8_t> sightSquare(std::span<const int32_t> cells, int32_t w, SightEye e) {
    const SmallMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_sight_square(items(cells), w, e.x, e.y, e.r));
}

} // namespace nemi::fledge
