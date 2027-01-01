// Stage 7AN paired GLSL ES300 / Metal GPU ID pass, ready for the shared RHI.
// Input must be WORLD-space *already morphed then skinned* CPU/GPU positions.
// Full GPU-only model deformation, occluder integration and async pixel
// readback are intentionally left to the canonical renderer integration.
#pragma once
#include "engine/render/shaders/generated/sculpt_id.h"
#include "SculptGpuPickContract.h"
#include "engine/gfx/Gfx.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <limits>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace nemi::vivid {

struct SculptGpuIdVertex {
    render::float3 world{};
    std::uint8_t rgba[4]{};
};
static_assert(sizeof(SculptGpuIdVertex)==16);
static_assert(offsetof(SculptGpuIdVertex,rgba)==12);
static_assert(std::is_trivially_copyable_v<SculptGpuIdVertex>);

// Each mesh-local triangle is emitted as three independent vertices so that
// every fragment sees ONE ID for the triangle, with no interpolation/flat
// provoking-vertex ambiguity across GLES, Vulkan and Metal. An ineligible
// LOD/clone triangle writes zero ID while *still* contributing depth.
bool buildSculptGpuIdVertices(
        const render::Model& model,
        const SkinnedWeightSurface& surface,
        std::size_t sourceVertexCount,
        std::span<const std::uint32_t> authorIds,
        std::vector<SculptGpuIdVertex>& output);

// Attribute 0 = float3 world position, attribute 1 = normalized UByte4
// RGBA ID, 16 bytes per expanded vertex. U0=viewProj matrix, 64 bytes.
// Pipeline: RGBA8 LINEAR, color write ON, blend OFF, dither OFF,
// depth test/write ON, MSAA OFF, no tone mapping/postFX, cull policy matching
// the selected mesh. Render the full viewport or scissor 1x1 around a click.
// Depth must have all scene occluders, which write ZERO ID, not a ghost hit.
// NOTE: DeviceInfo::clipDepthZeroToOne selects the camera projection matrix.
// Canonical RHI descriptor helpers for a future opt-in GPU pass. They only
// describe resources: they DO NOT allocate a shader, texture, pipeline, draw,
// or read pixels. The host owns all resources and all completion fences.
inline gfx::ShaderDesc sculptGpuIdShaderDesc() noexcept {
    gfx::ShaderDesc d;
    d.glslVertex=render::sculpt_id::kVertex;
    d.glslFragment=render::sculpt_id::kFragment;
    d.msl=render::sculpt_id::kMetal;
    d.textureSlots=0;
    d.uniformSlots=1;
    d.label="VIVID depth-tested mesh triangle ID";
    return d;
}
inline gfx::PipelineDesc sculptGpuIdPipelineDesc(
        gfx::ShaderHandle shader,
        gfx::CullMode cull=gfx::CullMode::Back) noexcept {
    gfx::PipelineDesc d;
    d.shader=shader;
    d.attrs[0]={0,gfx::VertexFormat::Float3,0};
    d.attrs[1]={1,gfx::VertexFormat::UByte4N,12};
    d.attrCount=2;
    d.stride=sizeof(SculptGpuIdVertex);
    d.primitive=gfx::Primitive::Triangles;
    d.cull=cull;
    d.depthTest=true;
    d.depthWrite=true;
    d.blend=gfx::BlendMode::Opaque;
    d.colorFormat=gfx::PixelFormat::RGBA8;
    d.label="VIVID linear ID/depth pass";
    return d;
}

} // namespace nemi::vivid
