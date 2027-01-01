// CPU-side normalized visibility adapter for repeat/mirrored VT material UVs.
// Makes bounded half-open rectangles for VirtualTexturePrefetchPlanner.
// Shader page feedback is preferred when available; this is an optional
// CPU visibility projection helper for offline/impostor/low-end scenes.
#pragma once
#include "VirtualTexturePrefetch.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>
#include <vector>

namespace nemi::gfx {

// Safe transactional transformation. False means no partial output, including
// overflow, malformed regions or unsupported address modes. The caller then
// keeps previously resident GPU pages; it must NOT submit partial prefetch.
bool normalizeWrappedVirtualTextureRegions(
    const std::vector<VirtualTextureVisibleRegion>& input,
    SamplerAddressMode addressU,SamplerAddressMode addressV,
    std::vector<VirtualTextureVisibleRegion>& output,
    size_t maxOutputRegions=256);

} // namespace nemi::gfx
