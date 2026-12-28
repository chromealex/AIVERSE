#include "Grid.h"
#include "Call.h"
#include <algorithm>
#include <memory>

namespace nemi::fledge {
using namespace detail;

namespace {

// Fledge reads a bool as 0 or 1.
struct Mask {
    std::unique_ptr<bool[]> cells;
    fl_arr_bool list;
    explicit Mask(GridMask from) : cells(new bool[from.size()]), list{cells.get(), int64_t(from.size())} {
        std::transform(from.begin(), from.end(), cells.get(), [](uint8_t v) { return v != 0; });
    }
};

std::optional<std::vector<int64_t>> squared(size_t width, size_t height, GridMask mask, bool bothSides) {
    if (!validGrid(width, height, mask.size())) return {};
    const ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_grid_squared(int32_t(width), int32_t(height), Mask(mask).list, bothSides));
}

} // namespace

std::optional<std::vector<int64_t>> gridSquaredDistance(size_t width, size_t height, GridMask mask) {
    return squared(width, height, mask, false);
}

std::optional<std::vector<int64_t>> gridSignedSquaredDistance(size_t width, size_t height, GridMask mask) {
    return squared(width, height, mask, true);
}

std::optional<std::vector<uint32_t>> gridPropagate(size_t width, size_t height, GridMask passable, std::span<const uint32_t> source,
                                                   uint32_t loss, size_t steps, GridConnectivity mode) {
    if (!validGrid(width, height, passable.size()) || source.size() != passable.size() || steps > 256) return {};
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_grid_spread(int32_t(width), int32_t(height), Mask(passable).list, items(source), loss,
                                                   int32_t(steps), mode == GridConnectivity::Eight));
}

std::optional<std::vector<int32_t>> gridComponents(size_t width, size_t height, GridMask mask, GridConnectivity mode) {
    if (!validGrid(width, height, mask.size())) return {};
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_grid_parts(int32_t(width), int32_t(height), Mask(mask).list, mode == GridConnectivity::Eight));
}

std::optional<std::vector<int32_t>> volumeComponents(GridVolume box, GridMask mask, VolumeConnectivity mode) {
    if (!box.valid(mask.size())) return {};
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_volume_parts(int32_t(box.width), int32_t(box.height), int32_t(box.depth), Mask(mask).list, int32_t(mode)));
}

std::optional<std::vector<int32_t>> volumeDistance(GridVolume box, GridMask mask, std::span<const size_t> seeds, VolumeConnectivity mode) {
    if (!box.valid(mask.size()) || std::any_of(seeds.begin(), seeds.end(), [&](size_t s) { return s >= mask.size(); })) return {};
    const std::vector<uint32_t> cells(seeds.begin(), seeds.end());
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_volume_distance(int32_t(box.width), int32_t(box.height), int32_t(box.depth), Mask(mask).list,
                                                      view(cells), int32_t(mode)));
}

std::optional<std::vector<size_t>> volumeFloodFill(GridVolume box, GridMask mask, size_t seed, VolumeConnectivity mode) {
    const auto steps = volumeDistance(box, mask, {&seed, 1}, mode);
    if (!steps) return {};
    std::vector<size_t> cells;
    for (size_t i = 0; i < steps->size(); ++i)
        if ((*steps)[i] >= 0) cells.push_back(i);
    return cells;
}

} // namespace nemi::fledge
