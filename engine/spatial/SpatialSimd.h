#pragma once
// The flat scan of many bounds against one query on the CPU (engine/fledge/box_tests.fdg). GPU twin: GpuQuery.h.
#include "GpuQueryTypes.h"
#include <span>
#include <vector>

namespace nemi::spatial {
inline constexpr uint8_t kSpatialQueryVisible=1u,kSpatialQueryInvalid=2u;
inline bool spatialVisibleSimd(const GpuBounds& b,const GpuQueryParams& p){return gpuQueryVisible(b,p);}
// flags[i] = kSpatialQueryVisible | kSpatialQueryInvalid per bound (flags.size() >= bounds.size()).
void spatialQueryFlags(std::span<const GpuBounds> bounds,const GpuQueryParams& p,std::span<uint8_t> flags);
// Appends the indices of visible bounds (ascending) to `out`; returns the number of invalid bounds (fail open).
uint32_t spatialQueryCollect(std::span<const GpuBounds> bounds,const GpuQueryParams& p,std::vector<uint32_t>& out);
} // namespace nemi::spatial
