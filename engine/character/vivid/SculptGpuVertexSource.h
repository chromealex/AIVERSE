// Stage 7AT — real Renderer3D 60-byte GPU ModelVertex source for VIVID ID.
// Metal-only compute expansion borrows the actor's current-frame vertexOverride.
// It does not own, read back or duplicate the GPU vertex buffer. CPU-supplied
// topology, palette and pose metadata exactly specify which source vertices
// and MotionWeave joint transforms to evaluate in the GPU compute kernel.
// Rendering still validates the source/LOD with Renderer3D provenance.
#pragma once
#include "SculptGpuAlphaMask.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace nemi::vivid {

struct SculptGpuSourceIndex {
    std::uint32_t vertex=0;
    std::uint32_t triangleId=0; // same little-endian RGBA word as packSculptTriangleId
};
static_assert(sizeof(SculptGpuSourceIndex)==8);

struct SculptGpuSkinInfluence {
    std::uint32_t joints[4]{};
    float weights[4]{};
};
static_assert(sizeof(SculptGpuSkinInfluence)==32);

// Renderer3D's SKINNED shaders use exactly three float4 ROWS per
// local-palette matrix (U3), not a full 4x4 array in the vertex shader.
// The ID compute reuses the identical 48-byte row layout and arithmetic.
struct alignas(16) SculptGpuSkinRows {
    float row0[4]{};
    float row1[4]{};
    float row2[4]{};
};
static_assert(sizeof(SculptGpuSkinRows)==48);
std::vector<SculptGpuSkinRows> sculptGpuRendererSkinRows(
        std::span<const render::mat4> matrices);

// Layout matches the 64-byte float4x4 following four uint32 in MSL.
struct alignas(16) SculptGpuSourceParams {
    std::uint32_t count=0,vertices=0,skinned=0,jointMatrices=0;
    render::mat4 rigidWorld{};
};
static_assert(sizeof(SculptGpuSourceParams)==80);

// Per-original-vertex UV and colour alpha. Positions are NEVER stored here.
struct SculptGpuSourceMaskInput {
    float uvAlpha[4]{};
};
static_assert(sizeof(SculptGpuSourceMaskInput)==16);

struct SculptGpuVertexSource {
    bool maskedSelection=false; // homogeneous standard AlphaMode::Mask only
    gfx::TextureHandle maskBaseTexture{}; // BORROWED until same-frame ID draw
    SculptGpuMaskUniform maskUniform{};
    std::vector<SculptGpuSourceMaskInput> maskInputs;
    gfx::BufferHandle actualVertexOverride{}; // BORROWED current-frame 60B buffer
    std::uint32_t sourceVertexCount=0;
    SculptGpuSourceParams params{};
    std::vector<SculptGpuSourceIndex> indices;
    std::vector<SculptGpuSkinInfluence> influences;
    std::vector<render::mat4> jointMatrices;
};

// CPU derives ONLY topology/skin palette and matrices. GPU vertex positions
// come from the exact 60B stream Renderer3D uses for the colour draw.
// Whole-primitive source-ID validity and material semantics must be verified
// by VIVID's existing source-map and renderer-provenance gates.
bool prepareSculptGpuVertexSource(
        const render::Model& model,
        std::size_t meshId,
        std::span<const render::mat4> nodeWorld,
        const render::mat4& selectedWorld,
        gfx::BufferHandle currentGpuVertexOverride,
        std::uint32_t overrideVertexCount,
        std::span<const std::uint32_t> authorIds,
        std::size_t authorSourceCount,
        SculptGpuVertexSource& output);

// Stage 7AY: bounded pure-source validation for an independent sampled
// Mask depth blocker. This proves only input shape/material finiteness;
// the host still must verify the corresponding CURRENT Renderer3D
// colour-pass ModelDraw/mesh/LOD/override before using its GPU buffer.
bool sculptGpuMaskedOccluderInputsValid(
        const SculptGpuVertexSource& source,
        gfx::BufferHandle selectedGpuSource) noexcept;

// The same cap is enforced by renderer collection and ID compute.
inline constexpr std::size_t kSculptGpuMaxMaskOccluders=4u;
inline bool sculptGpuMaskSourceSetValid(
        std::span<const SculptGpuVertexSource* const> sources,
        gfx::BufferHandle selectedGpuBuffer) noexcept {
    if(!selectedGpuBuffer.valid() ||
       sources.size()>kSculptGpuMaxMaskOccluders)return false;
    for(std::size_t i=0;i<sources.size();++i) {
        if(!sources[i] ||
           !sculptGpuMaskedOccluderInputsValid(
                *sources[i],selectedGpuBuffer))
            return false;
        for(std::size_t j=0;j<i;++j)
            if(sources[i]->actualVertexOverride==
               sources[j]->actualVertexOverride)
                return false;
    }
    return true;
}

} // namespace nemi::vivid
