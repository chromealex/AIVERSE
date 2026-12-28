// Splat chunks (stage G4): the cloud is drawn in a spatial order, 256 splats per chunk (Morton order of
// the centres), most important splats first inside each chunk (opacity times projected area of the
// largest axes). Each chunk keeps a bounding sphere that covers the 3-sigma extent of its splats.
// Per view, a chunk outside the frustum draws nothing and a small (distant) chunk draws only its
// first k splats (LOD by importance prefix, k ~ lodBias x pixel radius^2, at least kSplatLodMinCount).
// The per-view test runs inside
// the projection twin (SplatProject.h / GpuSplatProject.h), so it has no separate GPU kernel.
//
// The chunk order is built once per cloud when it is loaded or converted
// (rare, load-time code); the per-frame chunk test is part of the render.splat_project twin.
#pragma once

#include "SplatCloud.h"

#include <cstdint>
#include <vector>

namespace nemi::render::splat {

inline constexpr uint32_t kSplatChunkShift = 8;
inline constexpr uint32_t kSplatChunkSize = 1u << kSplatChunkShift;   // splats per chunk
inline constexpr uint32_t kSplatLodMinCount = 16;                      // splats a visible chunk always keeps

struct SplatChunk {
    float centre[3] = {0, 0, 0};
    float radius = 0;          // covers every splat centre plus 3 x its largest sigma
    uint32_t first = 0, count = 0;
};

struct SplatChunkOrder {
    std::vector<uint32_t> order;   // draw position -> source splat index
    std::vector<SplatChunk> chunks;
};

// The same cloud always has the same order (engine/fledge/splat_cloud.fdg).
SplatChunkOrder buildSplatChunkOrder(const SplatCloud& c);

} // namespace nemi::render::splat
