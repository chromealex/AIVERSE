// Optional VIVID GPU alpha-tested ID/depth geometry.
// Uses exactly the same canonical base-texture alpha, cutoff, UV transform
// and GPU sampler as Renderer3D's ordinary AlphaMode::Mask path when it is
// representable. Unknown/custom material graphs remain conservative opaque
// zero-ID occluders; this never guesses texture alpha on the CPU.
#pragma once
#include "engine/render/shaders/generated/sculpt_mask.h"
#include "SculptGpuSceneOccluders.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace nemi::vivid {

struct SculptGpuMaskVertex {
    render::float3 world{};
    std::uint8_t rgba[4]{};
    float uvAlpha[4]{}; // uv.xy, interpolated vertex alpha in z, reserved w
};
static_assert(sizeof(SculptGpuMaskVertex)==32);
static_assert(offsetof(SculptGpuMaskVertex,rgba)==12);
static_assert(offsetof(SculptGpuMaskVertex,uvAlpha)==16);

struct alignas(16) SculptGpuMaskUniform {
    float alpha[4]{}; // alpha factor, cutoff, unused, unused
    float uv0[4]{}; // offset.xy, scale.xy
    float uv1[4]{}; // rotation, unused
};
static_assert(sizeof(SculptGpuMaskUniform)==48);

struct SculptGpuMaskBatch {
    gfx::TextureHandle baseTexture{};
    SculptGpuMaskUniform uniform{};
    std::vector<SculptGpuMaskVertex> vertices;
};

// Only sampled standard alpha-masked materials are handled exactly by this
// shader. Unknown ShaderGraph/Team/opaque-custom/absent GPU texture inputs
// must stay opaque ZERO-ID blockers; false negatives are safer than
// accidentally claiming a hidden source vertex is visible.
inline bool sculptGpuMaskEligible(const render::Model& model,
                                   const render::Material& m) noexcept {
    if(m.alpha!=render::AlphaMode::Mask || m.transparent ||
       m.shaderGraph || m.team!=render::TeamMode::None ||
       !render::resolvedMaterialTexture(model,m,&render::Material::baseTex).valid() ||
       !std::isfinite(m.alphaCutoff) || m.alphaCutoff<0.f ||
       m.alphaCutoff>1.f || !std::isfinite(m.baseColor.w) ||
       m.baseColor.w<0.f || m.baseColor.w>1.f ||
       !std::isfinite(m.uvRotation) ||
       !std::isfinite(m.uvOffset.x) || !std::isfinite(m.uvOffset.y) ||
       !std::isfinite(m.uvScale.x) || !std::isfinite(m.uvScale.y) ||
       m.vertexOcclusion || m.backOcclusion)
        return false;
    return true;
}

inline gfx::ShaderDesc sculptGpuMaskShaderDesc() noexcept {
    gfx::ShaderDesc desc;
    desc.glslVertex=render::sculpt_mask::kVertex;
    desc.glslFragment=render::sculpt_mask::kFragment;
    desc.msl=render::sculpt_mask::kMetal;
    desc.textureSlots=1;
    desc.uniformSlots=2;
    desc.label="VIVID alpha-tested triangle ID";
    return desc;
}
inline gfx::PipelineDesc sculptGpuMaskPipelineDesc(
        gfx::ShaderHandle shader) noexcept {
    auto d=sculptGpuIdPipelineDesc(shader,gfx::CullMode::None);
    d.attrs[2]={2,gfx::VertexFormat::Float4,16};
    d.attrCount=3;
    d.stride=sizeof(SculptGpuMaskVertex);
    d.label="VIVID alpha-tested scene ID/depth pass";
    return d;
}

// One call per mesh. Selectable mesh ordinals must use the SAME primitive
// ordering as resolveSculptGpuTriangle. Other mesh/hair occluders pass
// selectable=false, which writes ID 0 without changing hardware depth.
// Only a supported Mask material with a live GPU base texture is routed
// to the alpha fragment shader; every other Mask/Blend/custom material
// is a conservative zero-ID full-triangle depth blocker.
// Build outputs into local staging first; caller owns a whole-click scene
// transaction and discards all outputs on a failed mesh.
bool appendSculptGpuMaterialGeometry(
        const render::Model& model,
        const SkinnedWeightSurface& surface,
        std::size_t sourceVertexCount,
        std::span<const std::uint32_t> authorIds,
        bool selectable,
        std::vector<SculptGpuIdVertex>& opaque,
        std::vector<SculptGpuMaskBatch>& masks,
        std::size_t maxTriangles=1000000u);

} // namespace nemi::vivid
