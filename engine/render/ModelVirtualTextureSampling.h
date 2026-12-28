// Opt-in native model-material VT colour sampling, independent of the game.
// Slots 13/14 are free ONLY for built-in non-graph material variants;
// custom shader graphs already allocate tex13 and upwards.
// No effect on shadow, selection, postprocess or other shader pipelines.
#pragma once
#include "../gfx/Gfx.h"
#include "engine/core/HashPrimitives.h"
#include "../gfx/VirtualTextureSampling.h"
#include "Model.h"
#include <cmath>
#include <bit>
#include <cstdint>
#include <string>

namespace nemi::render {

// One VT domain per draw/material. The caller owns both textures and must
// keep them alive until in-flight GPU work is complete.
struct ModelVirtualTextureBinding {
    gfx::TextureHandle physicalAtlas;
    gfx::TextureHandle pageTable;
    int layer = 0;
    float gutterPixels = 2.0f;
    // Opt-in indexed virtual mip table. The resolver supplies original
    // logical virtual texture resolution (excluding page gutters), so
    // fragment derivatives select correct virtual LOD.
    bool indexedMipTable = false;
    int virtualMipLevels = 1;
    float virtualWidthPixels = 0, virtualHeightPixels = 0;
    float virtualMipBias = 0;
    int virtualAnisotropyTaps = 1; // 1/2/4/8, each tap resolves page independently
    // Match the original material's U/V sampler modes. ClampToBorder
    // cannot be represented by the current RGBA8 page-table layout.
    gfx::SamplerAddressMode addressU = gfx::SamplerAddressMode::ClampToEdge;
    gfx::SamplerAddressMode addressV = gfx::SamplerAddressMode::ClampToEdge;
    bool valid() const {
        return physicalAtlas.valid() && pageTable.valid() &&
               layer >= 0 && layer < 16 &&
               std::isfinite(gutterPixels) && gutterPixels >= 0 &&
               (!indexedMipTable ||
                (virtualMipLevels >= 1 && virtualMipLevels <= 30 &&
                 std::isfinite(virtualWidthPixels) && virtualWidthPixels > 0 &&
                 std::isfinite(virtualHeightPixels) && virtualHeightPixels > 0 &&
                 std::isfinite(virtualMipBias) &&
                 (virtualAnisotropyTaps==1 || virtualAnisotropyTaps==2 ||
                  virtualAnisotropyTaps==4 || virtualAnisotropyTaps==8))) &&
               (indexedMipTable || virtualAnisotropyTaps==1) &&
               addressU <= gfx::SamplerAddressMode::MirrorRepeat &&
               addressV <= gfx::SamplerAddressMode::MirrorRepeat;
    }
    bool operator==(const ModelVirtualTextureBinding&) const = default;
};

// External atlas identity is part of a GPU draw group. Source Material
// equivalence alone cannot compare archive generations or VT layers.
inline uint64_t modelVirtualTextureBindingHash(const ModelVirtualTextureBinding& b) {
    if (!b.valid()) return 0;
    uint64_t hash = kFnv64Offset;
    const auto mix = [&hash](uint32_t n) { hash = fnvMix64(hash, uint64_t(n)); };
    mix(b.physicalAtlas.id);
    mix(b.pageTable.id);
    mix(uint32_t(b.layer));
    mix(b.gutterPixels == 0 ? 0u : std::bit_cast<uint32_t>(b.gutterPixels));
    mix(uint32_t(b.addressU));
    mix(uint32_t(b.addressV));
    mix(uint32_t(b.indexedMipTable));
    if(b.indexedMipTable) {
        mix(uint32_t(b.virtualMipLevels));
        mix(std::bit_cast<uint32_t>(b.virtualWidthPixels));
        mix(std::bit_cast<uint32_t>(b.virtualHeightPixels));
        mix(b.virtualMipBias == 0 ? 0u : std::bit_cast<uint32_t>(b.virtualMipBias));
        mix(uint32_t(b.virtualAnisotropyTaps));
    }
    return hash;
}
inline bool compatibleModelVirtualTextureBinding(
    bool leftEnabled, const ModelVirtualTextureBinding& left,
    bool rightEnabled, const ModelVirtualTextureBinding& right) {
    return leftEnabled == rightEnabled &&
           (!leftEnabled || left == right);
}

struct ModelVirtualTextureUniforms {
    float layer = 0, gutterPixels = 2, addressU = 0, addressV = 0;
};
static_assert(sizeof(ModelVirtualTextureUniforms) == 16);
struct ModelVirtualTextureTrilinearUniforms {
    ModelVirtualTextureUniforms base;
    float widthPixels = 0, heightPixels = 0, mipLevels = 0, mipBias = 0;
    float anisotropyTaps = 1, reserved0 = 0, reserved1 = 0, reserved2 = 0;
};
static_assert(sizeof(ModelVirtualTextureTrilinearUniforms) == 48);

// Source graph samplers occupy slots 13..16. Metal's RHI has 32 fragment
// texture slots (but 16 dynamic samplers); graph slot 16 already uses a
// constexpr sampler. The VT atlas/table use the existing s1 sampler and
// a texel read, respectively, so they can occupy slots 17/18 on Metal.
// GL33/GLES3/Vulkan remain limited to resource indices 0..15.
inline bool supportsModelGraphSourceTextures(const gfx::Device& dev,
                                             size_t sources) {
    return sources <= 4 &&
           13 + int(sources) <= dev.maxFragmentTextureSlots();
}

} // namespace nemi::render
