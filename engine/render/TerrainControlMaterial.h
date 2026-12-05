// Shared material-palette resolution and numerical sampling contract.
// The existing texture asset/streaming owner retains all texture handles.
// No second material asset database or virtual-texture page table.
#pragma once
#include "engine/render/TerrainControlMapRhi.h"
#include <cmath>

namespace aiverse::render {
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
inline float terrainControlHeightBlend(float weight,float baseHeight,float overlayHeight,float strength) {
    if(!std::isfinite(weight)||!std::isfinite(baseHeight)||!std::isfinite(overlayHeight)||
       !std::isfinite(strength)||strength<0||strength>8)
        throw std::invalid_argument("TerrainControl invalid height blending");
    weight=std::clamp(weight,0.f,1.f);
    if(weight==0||weight==1||strength==0)return weight;
    const float a=(1.f-weight)*std::exp2(strength*std::clamp(baseHeight,0.f,1.f));
    const float b=weight*std::exp2(strength*std::clamp(overlayHeight,0.f,1.f));
    return b/(a+b);
}

// 16 rotations over a turn, eight half-octave scale codes, code 3 neutral.
// Compute the phase at the current integer render origin in double, then
// use only rebased local offsets in the shader. Arbitrary-angle rotated
// UVs cannot be obtained by rotating a pre-wrapped unrotated coordinate.
struct TerrainControlUvTransform {
    std::array<double,2> phase{}; // [0,1) texture phase at render origin
    std::array<double,2> rowX{},rowZ{}; // UV per world metre
    std::array<int32_t,2> detilePatch{}; // absolute 4-repeat patch at origin
    std::array<double,2> detilePhase{}; // phase in [0,4)
};
inline TerrainControlUvTransform terrainControlUvTransform(uint32_t repeatCm,uint8_t rotation,
        uint8_t scale,int64_t originXcm,int64_t originZcm) {
    if(!repeatCm||repeatCm>1000000||rotation>15||scale>7||
       originXcm< -terrain::kTerrainControlWorldLimitCm||originXcm>terrain::kTerrainControlWorldLimitCm||
       originZcm< -terrain::kTerrainControlWorldLimitCm||originZcm>terrain::kTerrainControlWorldLimitCm)
        throw std::invalid_argument("TerrainControl UV transform");
    constexpr double turn=6.283185307179586476925286766559;
    const double angle=double(rotation)*turn/16.0;
    const double frequency=std::exp2((double(scale)-3.0)*0.5)*100.0/double(repeatCm);
    const double c=std::cos(angle),s=std::sin(angle);
    TerrainControlUvTransform out;
    out.rowX={c*frequency,-s*frequency};out.rowZ={s*frequency,c*frequency};
    for(size_t i=0;i<2;++i) {
        const auto& row=i?out.rowZ:out.rowX;
        const double uv=(double(originXcm)*row[0]+double(originZcm)*row[1])*0.01;
        out.phase[i]=uv-std::floor(uv);
        const double patch=std::floor(uv/4.0);
        out.detilePatch[i]=int32_t(patch);
        out.detilePhase[i]=uv-4.0*patch;
    }
    return out;
}

// Deterministic unsigned integer hash, mirrored by shader languages.
// The host/fragment passes a stable absolute patch key, never a camera ID.
inline uint32_t terrainControlDetileHash(int32_t x,int32_t z,uint32_t slot) {
    uint32_t v=uint32_t(x)*0x9e3779b9u^uint32_t(z)*0x85ebca6bu^slot*0xc2b2ae35u;
    v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;return v^(v>>16);
}
} // namespace aiverse::render
