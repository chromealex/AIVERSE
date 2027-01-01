#pragma once
// Distances, parts and spreading values on grids of cells in two and three dimensions: package grid of Fledge. A cell is
// (z * height + y) * width + x. In a mask every value but 0 counts. std::nullopt means a wrong size or cell.
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

inline constexpr int64_t kGridNoDistance = std::numeric_limits<int64_t>::max();

enum class GridConnectivity { Four, Eight };
enum class VolumeConnectivity { Six, Eighteen, TwentySix };

constexpr bool validGrid(size_t width, size_t height, size_t cells) {
    return width && height && width <= 4096 && height <= 4096 && width * height <= 262144 && cells == width * height;
}

struct GridVolume {
    size_t width, height, depth;
    constexpr bool valid(size_t cells) const {
        return width && height && depth && width <= 4096 && height <= 4096 && depth <= 4096 && width * height <= 1048576 &&
               depth <= 1048576 / (width * height) && cells == width * height * depth;
    }
};

using GridMask = std::span<const uint8_t>;

// Squared distance to the nearest cell of the mask, kGridNoDistance if it has none. Signed: to the nearest cell of the
// other kind, negative inside the mask.
std::optional<std::vector<int64_t>> gridSquaredDistance(size_t width, size_t height, GridMask mask);
std::optional<std::vector<int64_t>> gridSignedSquaredDistance(size_t width, size_t height, GridMask mask);
// The largest value that arrives through passable cells, less `loss` for each step.
std::optional<std::vector<uint32_t>> gridPropagate(size_t width, size_t height, GridMask passable, std::span<const uint32_t> source,
                                                   uint32_t loss, size_t steps, GridConnectivity mode = GridConnectivity::Four);
// The smallest cell of each cell's part, -1 outside the mask.
std::optional<std::vector<int32_t>> gridComponents(size_t width, size_t height, GridMask mask, GridConnectivity mode = GridConnectivity::Four);

std::optional<std::vector<int32_t>> volumeComponents(GridVolume box, GridMask mask, VolumeConnectivity mode = VolumeConnectivity::Six);
// Steps to the nearest seed, -1 where there is no way.
std::optional<std::vector<int32_t>> volumeDistance(GridVolume box, GridMask mask, std::span<const size_t> seeds,
                                                   VolumeConnectivity mode = VolumeConnectivity::Six);
// The cells connected to the seed, in ascending order.
std::optional<std::vector<size_t>> volumeFloodFill(GridVolume box, GridMask mask, size_t seed, VolumeConnectivity mode = VolumeConnectivity::Six);

} // namespace nemi::fledge
