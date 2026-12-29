#pragma once
#include "GpuQueryTypes.h"
#include <algorithm>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::spatial {

inline constexpr uint32_t kGridBlockSize=64;
struct alignas(16) GpuGridEntry {
    GpuBounds bounds{};
    std::array<uint32_t,4> info{}; // original input index, padding
};
struct alignas(16) GpuGridBlock {
    GpuBounds bounds{};
    std::array<uint32_t,4> info{}; // first, count, bypass coarse test, level
};
struct alignas(16) GpuGridParams {
    GpuQueryParams query{};
    std::array<uint32_t,4> grid{}; // block count, remaining reserved
};
static_assert(sizeof(GpuGridEntry)==48 && sizeof(GpuGridBlock)==48);
static_assert(offsetof(GpuGridEntry,info)==32 && offsetof(GpuGridBlock,info)==32);
static_assert(sizeof(GpuGridParams)==160 && offsetof(GpuGridParams,grid)==144);

struct GpuGridPacket {
    std::vector<GpuGridEntry> entries;
    std::vector<GpuGridBlock> blocks;
};
struct GpuGridConfig {
    double baseSize=64;
    uint32_t levels=16;
};

// CPU-cooked sparse grid snapshot. Assign each input once to a level and
// lower-corner cell. Use the actual union of bounds (not nominal cell bounds)
// so objects crossing cell edges remain visible. Large buckets are split.
GpuGridPacket buildGpuGrid(std::span<const GpuBounds> input,GpuGridConfig c={});

// Conservative coarse test: margin bounds the largest absolute term of ANY
// child, not just the support point of the block. Leaf predicate is unchanged.
bool gridBlockVisible(const GpuGridBlock& b,const GpuQueryParams& p);

} // namespace nemi::spatial
