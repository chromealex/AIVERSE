// RHI ray tracing: contract + CPU helpers shared by the backends, the render layer and tests.
// The types themselves (AccelerationStructureHandle, AccelTriangleGeometry, AccelInstance, ...)
// and the opt-in Device calls live in Gfx.h.
//
// Contract (every backend):
//   * Opt-in. A device without ray tracing reports DeviceInfo::rayTracing=false and every call is
//     refused (invalid handle / false) without side effects. GL/GLES/D3D/CPU never support it, and
//     nothing changes for a renderer that never calls these functions (Vulkan only adds
//     device-address usage to geometry buffers when the device enabled ray tracing).
//   * Builds are ENCODED into the current graphics frame, outside render passes and compute
//     encoders: Metal on its own MTLAccelerationStructureCommandEncoder (in-order with the frame
//     command buffer, hazard-tracked resources), Vulkan with vkCmdBuildAccelerationStructuresKHR
//     in the frame command buffer and explicit barriers
//       transfer/host writes -> BLAS build -> TLAS build -> compute/fragment shader read,
//       previous shader reads -> TLAS rebuild (write-after-read on the refit TLAS).
//     True means "encoded", never "completed".
//   * Geometry is read from Vertex/Index/Storage buffers already on the GPU (no CPU copy). For a
//     Dynamic buffer (GlobalGeometryPool pages) the build reads the version current in this frame.
//     The BLAS copies the triangles: after the build it does not need the geometry buffers, and
//     later buffer writes are NOT seen: build a new BLAS, or refitBottomLevelAccel a BLAS created
//     with kAccelAllowUpdate (same shape; skinning/morph streams). Updatable BLAS are not compacted.
//   * destroyAccel is deferred by the backend until GPU frames that may reference the structure
//     completed; the render layer additionally retires through its fence queue (RtScene).
//   * TLAS instance: row-major 3x4 object->world, 24-bit user id, 8-bit mask, flags.
//     Vulkan: VkAccelerationStructureInstanceKHR.instanceCustomIndex = userId, .mask = mask.
//     Metal:  MTLAccelerationStructureUserIDInstanceDescriptor.userID = userId, .mask = mask.
//     GLSL reads rayQueryGetIntersectionInstanceCustomIndexEXT, MSL intersection_result
//     ::user_instance_id; rayQueryGetIntersectionInstanceIdEXT / ::instance_id is the position
//     in the instance array passed to buildTopLevelAccel.
#pragma once
#include "engine/gfx/Gfx.h"
#include <cmath>
#include <cstdint>
#include <cstring>

namespace aiverse::gfx {

// Vulkan VkAccelerationStructureInstanceKHR layout (64 bytes), filled on the CPU.
struct PackedVkAccelInstance {
    float transform[12];
    uint32_t customIndexAndMask;      // customIndex:24 | mask:8 << 24
    uint32_t sbtOffsetAndFlags;       // sbt offset:24 | VkGeometryInstanceFlagsKHR:8 << 24
    uint64_t blasAddress;
};
static_assert(sizeof(PackedVkAccelInstance) == 64);

// Metal MTLAccelerationStructureUserIDInstanceDescriptor layout (68 bytes):
// MTLPackedFloat4x3 transformationMatrix (4 columns of packed float3, column-major),
// options, mask, intersectionFunctionTableOffset, accelerationStructureIndex, userID.
struct PackedMetalAccelInstance {
    float columns[4][3];
    uint32_t options;
    uint32_t mask;
    uint32_t intersectionFunctionTableOffset;
    uint32_t accelerationStructureIndex;
    uint32_t userID;
};
static_assert(sizeof(PackedMetalAccelInstance) == 68);

// VkGeometryInstanceFlagBitsKHR values (no Vulkan header needed here).
constexpr uint32_t kVkInstanceCullDisable = 0x1, kVkInstanceFlipFacing = 0x2,
                   kVkInstanceForceOpaque = 0x4, kVkInstanceForceNoOpaque = 0x8;
// MTLAccelerationStructureInstanceOptions values.
constexpr uint32_t kMtlInstanceDisableTriangleCulling = 1u << 0,
                   kMtlInstanceTriangleFrontFacingWindingCCW = 1u << 1,
                   kMtlInstanceOpaque = 1u << 2, kMtlInstanceNonOpaque = 1u << 3;

inline bool finiteTransform(const float (&t)[12]) {
    for (float v : t) if (!std::isfinite(v)) return false;
    return true;
}

// Structural validation of one instance (BLAS liveness is checked by the backend).
inline bool validateAccelInstance(const AccelInstance& in) {
    return in.blas.valid() && in.userId <= kAccelMaxUserId && finiteTransform(in.transform) &&
           !((in.flags & kAccelInstanceForceOpaque) && (in.flags & kAccelInstanceForceNoOpaque));
}

inline bool validateAccelTriangleGeometry(const AccelTriangleGeometry& g) {
    const uint64_t indexSize = g.indexType == IndexType::UInt16 ? 2 : g.indexType == IndexType::UInt32 ? 4 : 0;
    return g.vertexBuffer.valid() && g.indexBuffer.valid() && indexSize &&
           g.positionFormat == VertexFormat::Float3 && g.vertexStride >= 12 && (g.vertexStride & 3u) == 0 &&
           (g.vertexOffset & 3u) == 0 && g.vertexCount > 0 && g.indexCount >= 3 && g.indexCount % 3 == 0 &&
           g.indexOffset % indexSize == 0;
}

// Budget envelopes are requested bytes, not allocator/driver VRAM metrics.
inline bool accelInitialBuildFits(uint64_t limit,uint64_t storage,uint64_t scratch,uint64_t instances=0){
    return storage&&storage<=limit&&scratch<=limit-storage&&instances<=limit-storage-scratch;
}
inline uint64_t accelRoundedBytes(uint64_t need,uint64_t floor){
    if(!floor||(floor&(floor-1)))return 0;
    while(floor<need){if(floor>UINT64_MAX/2)return 0;floor*=2;}
    return floor;
}
inline bool validateBottomLevelAccelDesc(const BottomLevelAccelDesc& d) {
    if (!d.geometries || !d.geometryCount || d.geometryCount > 4096) return false;
    if(d.initialBuildByteLimit&&(d.flags&(kAccelAllowUpdate|kAccelAllowCompaction)))return false;
    if ((d.flags & kAccelPreferFastTrace) && (d.flags & kAccelPreferFastBuild)) return false;
    for (uint32_t i = 0; i < d.geometryCount; ++i)
        if (!validateAccelTriangleGeometry(d.geometries[i])) return false;
    return true;
}

inline uint32_t vulkanInstanceFlags(uint8_t flags) {
    uint32_t f = 0;
    if (flags & kAccelInstanceCullDisable) f |= kVkInstanceCullDisable;
    if (flags & kAccelInstanceFlipFacing) f |= kVkInstanceFlipFacing;
    if (flags & kAccelInstanceForceOpaque) f |= kVkInstanceForceOpaque;
    if (flags & kAccelInstanceForceNoOpaque) f |= kVkInstanceForceNoOpaque;
    return f;
}

inline PackedVkAccelInstance packVulkanInstance(const AccelInstance& in, uint64_t blasAddress) {
    PackedVkAccelInstance out{};
    std::memcpy(out.transform, in.transform, sizeof out.transform);
    out.customIndexAndMask = (in.userId & kAccelMaxUserId) | (uint32_t(in.mask) << 24);
    out.sbtOffsetAndFlags = vulkanInstanceFlags(in.flags) << 24;
    out.blasAddress = blasAddress;
    return out;
}

// Metal winding: the engine's front faces are counter-clockwise (GL convention). Metal's default
// front face for ray intersection is clockwise, so CCW is requested explicitly; FlipFacing (mirror)
// turns it back to clockwise. The RT reflection kernels do not rely on these bits (nor on Vulkan's facing):
// they take the front face from the triangle's winding (rtrFrontFace), because on Apple M3 this option
// gave flipped facing at hits (docs/handoffs/rt-fixes-m3-2026-11-30.md). Culling is never requested.
inline uint32_t metalInstanceOptions(uint8_t flags) {
    uint32_t o = 0;
    if (flags & kAccelInstanceCullDisable) o |= kMtlInstanceDisableTriangleCulling;
    if (!(flags & kAccelInstanceFlipFacing)) o |= kMtlInstanceTriangleFrontFacingWindingCCW;
    if (flags & kAccelInstanceForceOpaque) o |= kMtlInstanceOpaque;
    if (flags & kAccelInstanceForceNoOpaque) o |= kMtlInstanceNonOpaque;
    return o;
}

inline PackedMetalAccelInstance packMetalInstance(const AccelInstance& in, uint32_t blasIndex) {
    PackedMetalAccelInstance out{};
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 3; ++r) out.columns[c][r] = in.transform[r * 4 + c];
    out.options = metalInstanceOptions(in.flags);
    out.mask = in.mask;
    out.intersectionFunctionTableOffset = 0;
    out.accelerationStructureIndex = blasIndex;
    out.userID = in.userId & kAccelMaxUserId;
    return out;
}

// Row-major 3x4 from a column-major 4x4 (engine mat4 m[col*4+row]).
inline void accelTransformFromColumnMajor(const float* m16, float (&out)[12]) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) out[r * 4 + c] = m16[c * 4 + r];
}

inline float accelTransformDeterminant(const float (&t)[12]) {
    return t[0] * (t[5] * t[10] - t[6] * t[9]) - t[1] * (t[4] * t[10] - t[6] * t[8]) +
           t[2] * (t[4] * t[9] - t[5] * t[8]);
}

} // namespace aiverse::gfx
