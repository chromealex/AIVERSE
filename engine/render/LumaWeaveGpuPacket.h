// LumaWeave immutable GPU-facing source packet and cluster CSR contract.
// No gfx::Device ownership: the renderer uploads this snapshot only after the
// source registry/cluster revision matches, outside render/compute encoders.
// Direct-light energy is kept separate from the GI bounce atlas.
// The code is Fledge: engine/fledge/luma_lights.fdg.
#pragma once
#include "LumaWeaveClusters.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::render {

struct LumaGpuLight {
    float4 positionRadius{}; // xyz world, w = finite radius
    float4 colorIntensity{}; // linear rgb, w = intensity; NOT pre-exposed or baked
    float4 directionCone{};  // xyz direction / tube axis, w = spot cosOuter, tube half length, -2 omni
    float4 settings{};       // x = cosInner, y = importanceBias, z = shadowEnabled, w = area source radius
    std::array<uint32_t,4> identity{}; // key low/high, source kind, contributesToGi flag
};
static_assert(sizeof(LumaGpuLight)==80, "LumaWeave GPU light buffer ABI changed");

struct LumaGpuReceiver {
    float4 worldPosition{}; // xyz, w = isValid (0 or 1)
    float4 normal{};        // xyz geometric normal; w = reserved
};
static_assert(sizeof(LumaGpuReceiver)==32, "LumaWeave GPU receiver buffer ABI changed");

// Uniform layout for a future Metal direct-light resolve. Do not add std140
// array padding by assuming vec3/float3 is tightly packed.
struct LumaGpuGridUniforms {
    float4 origin{};     // xyz world grid corner
    float4 cellSize{};   // xyz cell dimensions, w = 1 bounded grid (no light outside)
    std::array<uint32_t,4> dims{}; // nx, ny, nz, total cluster count
    std::array<uint32_t,4> limits{}; // source count, reference count, receivers, samples
};
static_assert(sizeof(LumaGpuGridUniforms)==64);

// CPU-only provenance of the unchanged 80-byte GPU light entries.
struct LumaShadowSourcePolicy {
    uint64_t key=0,lifetime=0;
    ShadowVisibilityMode mode=ShadowVisibilityMode::Auto;
    bool operator==(const LumaShadowSourcePolicy&)const=default;
};
struct LumaGpuInputPacket {
    uint64_t sourceRevision=0;
    uint64_t clusterGeneration=0; // view/camera origin may change with sources unchanged
    std::vector<LumaGpuLight> lights;             // sorted by stable LumaLight::key
    std::vector<LumaGpuClusterEntry> cells;        // 16-byte entries
    std::vector<uint32_t> candidateIndices;       // sorted registry indices
    LumaGpuGridUniforms uniforms{};
    std::vector<LumaShadowSourcePolicy> shadowSources; // same ordinal; not part of legacy GPU upload
    size_t totalBytes() const {
        return lights.size()*sizeof(LumaGpuLight)+
               cells.size()*sizeof(LumaGpuClusterEntry)+
               candidateIndices.size()*sizeof(uint32_t)+sizeof(uniforms);
    }
};

LumaGpuLight packLumaGpuLight(const LumaLight& light);
LumaGpuInputPacket packLumaSources(const LumaWeaveRegistry& registry,const LumaWeaveClusters& clusters);

} // namespace nemi::render
