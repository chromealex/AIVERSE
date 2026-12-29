// Shared material-palette resolution and numerical sampling contract.
// The existing texture asset/streaming owner retains all texture handles.
// No second material asset database or virtual-texture page table.
#pragma once
#include "engine/render/TerrainControlMapRhi.h"

namespace nemi::render {
struct TerrainControlMaterialLayers {
    uint32_t baseAo=0,normalRoughness=0,height=0;
    bool operator==(const TerrainControlMaterialLayers&)const=default;
};
// Each asset resolves independently in the existing texture-array package.
// Packed base RGB/AO and normal RGB/roughness follow terrain-pbr. Height
// is a linear scalar map; it is NOT authoritative terrain elevation.
struct TerrainControlResolvedMaterial {
    std::string materialAsset;
    TerrainControlMaterialLayers layers{};
};
struct TerrainControlMaterialArrays {
    gfx::TextureHandle baseAo{},normalRoughness{},height{};
};
struct alignas(16) TerrainControlMaterialGpuSlot {
    std::array<float,4> values{}; // baseAo layer, normal/roughness layer, height layer, repeat cm
};
static_assert(sizeof(TerrainControlMaterialGpuSlot)==16);
struct TerrainControlResolvedPalette {
    std::array<TerrainControlMaterialGpuSlot,32> slots{};
    uint32_t usedMask=0;
    uint32_t stochasticMask=0; // slots with TerrainMaterialSlot::stochasticTiling
};

inline const gfx::TextureResourceInfo* terrainControlTextureResource(
        std::span<const gfx::TextureResourceInfo> resources,gfx::TextureHandle h) {
    if(!h.valid())return nullptr;
    const auto it=std::find_if(resources.begin(),resources.end(),[&](const auto& r){return r.handle==h;});
    return it==resources.end()?nullptr:&*it;
}
inline bool terrainControlSampledArray(const gfx::TextureResourceInfo* r) {
    return r&&r->dimension==gfx::TextureDimension::Texture2DArray&&r->sampleCount==1&&
           r->width>0&&r->height>0&&r->depth==1&&r->arrayLayers>0&&
           r->arrayLayers<=65536&&r->mipLevels>0&&!r->renderTarget&&!r->storage;
}

// Metadata must come from the actual live Device resource registry, not
// guessed layer counts. Missing/ambiguous asset IDs and invalid format or
// layer bindings fail closed. Array ownership and residency are external.
inline std::optional<TerrainControlResolvedPalette> resolveTerrainControlPalette(
        const terrain::TerrainMaterialPalette& palette,
        std::span<const TerrainControlResolvedMaterial> resolved,
        TerrainControlMaterialArrays arrays,std::span<const gfx::TextureResourceInfo> resources) {
    terrain::validateTerrainMaterialPalette(palette);
    if(resolved.size()>4096)return std::nullopt;
    const auto* base=terrainControlTextureResource(resources,arrays.baseAo);
    const auto* normal=terrainControlTextureResource(resources,arrays.normalRoughness);
    const auto* height=terrainControlTextureResource(resources,arrays.height);
    if(!terrainControlSampledArray(base)||!terrainControlSampledArray(normal)||
       !terrainControlSampledArray(height)||arrays.baseAo==arrays.normalRoughness||
       arrays.baseAo==arrays.height||arrays.normalRoughness==arrays.height)
        return std::nullopt;
    if((base->format!=gfx::PixelFormat::RGBA8_sRGB&&base->format!=gfx::PixelFormat::RGBA8)||
       normal->format!=gfx::PixelFormat::RGBA8||
       (height->format!=gfx::PixelFormat::R8&&height->format!=gfx::PixelFormat::R16F&&
        height->format!=gfx::PixelFormat::R32F&&height->format!=gfx::PixelFormat::RGBA8))
        return std::nullopt;
    TerrainControlResolvedPalette out;
    for(uint32_t i=0;i<32;++i)if(palette[i]) {
        const TerrainControlResolvedMaterial* match=nullptr;
        for(const auto& item:resolved)if(item.materialAsset==palette[i]->materialAsset) {
            if(match)return std::nullopt;
            match=&item;
        }
        if(!match||match->layers.baseAo>=uint32_t(base->arrayLayers)||
           match->layers.normalRoughness>=uint32_t(normal->arrayLayers)||
           match->layers.height>=uint32_t(height->arrayLayers))return std::nullopt;
        out.slots[i].values={float(match->layers.baseAo),float(match->layers.normalRoughness),
                             float(match->layers.height),float(palette[i]->repeatCm)};
        out.usedMask|=uint32_t(1)<<i;
        if(palette[i]->stochasticTiling)out.stochasticMask|=uint32_t(1)<<i;
    }
    return out;
}

// Smooth, monotone height contrast: preserve 0/1 paint weights, equal
// heights and strength zero. Height blend never modifies terrain geometry.
float terrainControlHeightBlend(float weight,float baseHeight,float overlayHeight,float strength);

// 16 rotations over a turn, eight half-octave scale codes, code 3 neutral.
// Compute the phase at the current integer render origin in double, then
// use only rebased local offsets in the shader. Arbitrary-angle rotated
// UVs cannot be obtained by rotating a pre-wrapped unrotated coordinate.
struct TerrainControlUvTransform {
    std::array<double,2> rowX{},rowZ{}; // UV per world metre
    std::array<int32_t,2> detilePatch{}; // absolute 4-repeat patch at origin
    std::array<double,2> detilePhase{}; // phase in [0,4)
};
TerrainControlUvTransform terrainControlUvTransform(uint32_t repeatCm,uint8_t rotation,uint8_t scale,int64_t originXcm,int64_t originZcm);

// Deterministic unsigned integer hash, mirrored by shader languages.
// The host/fragment passes a stable absolute patch key, never a camera ID.
uint32_t terrainControlDetileHash(int32_t x,int32_t z,uint32_t slot);
} // namespace nemi::render
