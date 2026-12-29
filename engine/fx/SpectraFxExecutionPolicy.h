// SpectraFX presentation backend selection policy.
// This is an explicit, conservative opt-in gate, not automatic migration
// of existing CPU particle effects to a partial GPU implementation.
#pragma once

#include <cstdint>
#include "../gfx/Gfx.h"
#include "FxEffect.h"

namespace nemi::fx {

enum class SpectraFxExecutionBackend : uint8_t { Cpu, Gpu };
enum class SpectraFxExecutionPreference : uint8_t { Cpu, Auto, Gpu };

enum class SpectraFxFeature : uint32_t {
    None = 0,
    Billboard = 1u << 0,
    Additive = 1u << 1,
    Alpha = 1u << 2,
    Collision = 1u << 3,
    Trails = 1u << 4,
    Mesh = 1u << 5,
    SubEmitters = 1u << 6,
    Lights = 1u << 7,
    Sorting = 1u << 8,
    LocalSpace = 1u << 9,
    Flipbook = 1u << 10,
    Ribbons = 1u << 11,
    PerParticleEvents = 1u << 12,
    GroundPlaneCollision = 1u << 13, // GPU-supported world Y plane only
    GpuImpactFeedback = 1u << 14, // optional Metal async ground-hit events
    GpuDepthSort = 1u << 15 // Metal bitonic back-to-front sorted index map
};
inline constexpr SpectraFxFeature operator|(SpectraFxFeature a,SpectraFxFeature b) {
    return SpectraFxFeature(uint32_t(a)|uint32_t(b));
}
inline constexpr bool hasFeature(SpectraFxFeature mask,SpectraFxFeature feature) {
    return (uint32_t(mask)&uint32_t(feature))!=0;
}

struct SpectraFxBackendRequest {
    SpectraFxExecutionPreference preference = SpectraFxExecutionPreference::Auto;
    SpectraFxFeature required = SpectraFxFeature::Billboard;
    uint32_t particles = 0;
    bool allowCpuFallback = true;
};
struct SpectraFxBackendDecision {
    SpectraFxExecutionBackend backend = SpectraFxExecutionBackend::Cpu;
    bool accepted = false;
    const char* reason = "not evaluated";
};

// The implemented GPU backend currently handles only simple world-space,
// unsorted alpha/additive billboards and simple world-Y ground plane bounce.
// Vulkan and GLES 3.1 are opt-in (same kernel body as Metal, see
// engine/compute/shaders/particles.fdg). Auto keeps the historical CPU path there.
// Feedback and sorted alpha require the Metal extensions.
// Mesh/scene/terrain/depth collisions still stay CPU.
// The rules are in engine/fledge/fx_backend.fdg.
SpectraFxBackendDecision chooseSpectraFxBackend(const gfx::Device& device,const SpectraFxBackendRequest& request);
const char* spectraFxBackendReason(int chosen); // a number of fx_backend.fdg

} // namespace nemi::fx
