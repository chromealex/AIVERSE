// Splat projection, CPU reference (stage G2), in engine/fledge/splat_view.fdg. For every splat: object -> view transform, 3D
// covariance from scale + rotation, EWA projection to a 2D conic (Zwicker et al., as in the
// reference 3DGS rasteriser), view-dependent SH colour, screen radius and a 16-bit back-to-front
// depth key. The GPU version is engine/render/splat/GpuSplatProject.h (catalog id
// render.splat_project, checked by tolerance; presentation only, float in both numeric modes).
//
// Sorting: pairs (key, index) sorted stably by key give the back-to-front draw order. Culled splats
// carry key kSplatCulledKey and sort last; the renderer draws them as empty quads (radius 0).
#pragma once

#include "SplatChunks.h"
#include "SplatCloud.h"

#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render::splat {

inline constexpr uint32_t kSplatKeyBits = 16;
inline constexpr uint32_t kSplatCulledKey = 0xffffu;
inline constexpr uint32_t kSplatMaxVisibleKey = 0xfffeu;
inline constexpr float kSplatDilation = 0.3f;        // px^2 added to the 2D covariance (low-pass filter)
inline constexpr float kSplatMinAlpha = 1.0f / 255.0f;
inline constexpr float kSplatFovGuard = 1.3f;        // clamp of x/z, y/z for the Jacobian (reference value)

// GPU input record, 64 bytes (std430 / Metal float4 x 4).
struct SplatGpuRecord {
    float posOpacity[4];   // xyz position (object space), w opacity
    float scale[4];        // xyz linear sigma, w unused
    float rotation[4];     // quaternion x y z w
    float dc[4];           // raw SH DC rgb, w unused
};
static_assert(sizeof(SplatGpuRecord) == 64);

// Uniform block (std140 / Metal constant), 128 bytes.
struct SplatViewParams {
    float view[4][4] = {};    // object -> view columns (engine mat4 storage: column-major)
    float camera[4] = {};     // camera position in object space (xyz)
    float focal[4] = {};      // fx, fy (pixels), viewport width, height (pixels)
    float depth[4] = {};      // near cull distance, key near distance, 1 / key depth range, LOD bias (<= 0: off)
    uint32_t info[4] = {};    // splat count, SH degree, SH floats per splat, flags (bit 0: antialiased, bit 1: chunked)
};
static_assert(sizeof(SplatViewParams) == 128);

// Output per splat, 32 bytes: a = (centre x, centre y, conic a, conic b), b = (conic c, view depth,
// radius in pixels, colour as RGBA8 bits). Pixel coordinates have the origin at the lower-left
// corner of the viewport and +y up. Culled splats have radius 0.
struct SplatProjected { float a[4]; float b[4]; };
struct SplatSortKey { uint32_t key, index; };
static_assert(sizeof(SplatProjected) == 32 && sizeof(SplatSortKey) == 8);

std::vector<SplatGpuRecord> packSplatRecords(const SplatCloud& c);
// Chunked layout (stage G4, SplatChunks.h): splat records in draw order, then one record per chunk:
// rotation = bounding sphere (centre xyz, radius), scale.x = splat count of the chunk (float).
std::vector<SplatGpuRecord> packSplatRecordsChunked(const SplatCloud& c, const SplatChunkOrder& o);
std::vector<float> packSplatShChunked(const SplatCloud& c, const SplatChunkOrder& o);
// Marks view params for a chunked record buffer and sets the LOD bias (<= 0 disables LOD).
inline void setSplatChunked(SplatViewParams& p, float lodBias) { p.info[3] |= 2u; p.depth[3] = lodBias; }

// Rest SH coefficients as stored in the cloud (coefficient-major, RGB inner); at least one float so
// the GPU buffer is never empty.
std::vector<float> packSplatSh(const SplatCloud& c);

// Fills the view block. `view` is object -> view (camera view matrix times the entity transform),
// `cameraObject` the camera position in object space. The key depth range is taken from the object
// bounds so keys use all 16 bits for the visible cloud.
SplatViewParams makeSplatViewParams(const float view[16], const float cameraObject[3], float fx, float fy,
                                    float width, float height, float nearCull, const SplatBounds& b,
                                    uint32_t count, uint32_t shDegree, uint32_t restPerSplat, bool antialiased);
SplatViewParams makeSplatViewParams(const float view[16], const float cameraObject[3], float fx, float fy,
                                    float width, float height, float nearCull, const SplatCloud& c);

struct SplatCpuProjection {
    std::vector<SplatProjected> projected;
    std::vector<SplatSortKey> order;   // sorted back to front; culled at the end
    uint32_t visible = 0;
};

// Whole-cloud CPU reference: project, then stable sort by key (the GPU radix sort's exact order).
void projectAndSortSplatsCpu(std::span<const SplatGpuRecord> records, std::span<const float> sh,
                             const SplatViewParams& p, SplatCpuProjection& out);

} // namespace nemi::render::splat
