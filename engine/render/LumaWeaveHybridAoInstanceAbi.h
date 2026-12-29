#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>

namespace nemi::render::hybrid {
// Instance leaf occupies a regular 48-byte BVH node. links.y is the sentinel,
// links.x indexes this separate record and links.z is the object-local root.
inline constexpr uint32_t kHybridAoInstanceLeaf=UINT32_MAX;
struct alignas(16) HybridAoGpuInstanceRecord {
 float inverse[3][4]{}; // row-major affine: regional-local -> object-local
 float metrics[4]{};    // conservative inverse linear norm, valid marker
};
static_assert(sizeof(HybridAoGpuInstanceRecord)==64);

struct alignas(16) HybridAoGpuInstanceBuildRow {
 uint32_t addresses[4]{}; // TLAS leaf, BLAS root, instance record, reserved
 float forward[3][4]{};  // object-local -> regional-local
 HybridAoGpuInstanceRecord record{};
};
static_assert(sizeof(HybridAoGpuInstanceBuildRow)==128);

// Invert the EXACT rounded forward matrix used by the GPU bounds builder.
// Reject singular, excessively scaled or ill-conditioned transforms. Shear,
// nonuniform scale and mirrors are supported within these limits. The host
// certificate still covers residual float arithmetic/inverse/box errors.
// engine/fledge/ao_covers.fdg
std::optional<HybridAoGpuInstanceBuildRow> hybridAoPrepareInstance(
 const std::array<float,16>& world,const float (&origin)[3]);
}
