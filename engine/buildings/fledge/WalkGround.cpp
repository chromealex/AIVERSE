// The C++ side of engine/fledge/building_ground.fdg.
#include "engine/buildings/BuildingNavSource.h"
#include "engine/fledge/Call.h"

namespace nemi::building {
using namespace fledge::detail;

template <class S>
std::vector<S> walkHeights(std::span<const S> building, std::span<const S> boxes, std::span<const int32_t> kinds, int32_t yaw, int32_t columns,
                           std::span<int32_t> ends) {
    const ThreadMemory memory;
    return copiedAs<S>(pick<S>(nemi_fdg_walk_heights, nemi_fdg_walk_heights_float)(items(building), items(boxes), items(kinds), yaw, columns, items(ends)));
}

template <class S>
std::vector<uint8_t> walkPasses(std::span<const S> building, std::span<const S> boxes, std::span<const int32_t> kinds, int32_t yaw, int32_t columns,
                                std::span<const S> heights, std::span<const int32_t> ends, std::span<int32_t> starts) {
    const ThreadMemory memory;
    return copiedAs<uint8_t>(pick<S>(nemi_fdg_walk_passes, nemi_fdg_walk_passes_float)(items(building), items(boxes), items(kinds), yaw, columns, items(heights),
                                                                                       items(ends), items(starts)));
}

template std::vector<Fixed> walkHeights(std::span<const Fixed>, std::span<const Fixed>, std::span<const int32_t>, int32_t, int32_t, std::span<int32_t>);
template std::vector<FloatReal> walkHeights(std::span<const FloatReal>, std::span<const FloatReal>, std::span<const int32_t>, int32_t, int32_t, std::span<int32_t>);
template std::vector<uint8_t> walkPasses(std::span<const Fixed>, std::span<const Fixed>, std::span<const int32_t>, int32_t, int32_t, std::span<const Fixed>,
                                         std::span<const int32_t>, std::span<int32_t>);
template std::vector<uint8_t> walkPasses(std::span<const FloatReal>, std::span<const FloatReal>, std::span<const int32_t>, int32_t, int32_t, std::span<const FloatReal>,
                                         std::span<const int32_t>, std::span<int32_t>);

} // namespace nemi::building
