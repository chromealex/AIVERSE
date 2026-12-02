// Asset-time publication of canonical MACRO signed height charts for terrain.
// The existing material asset owner allocates, uploads and retires the array;
// this adapter never owns a GPU texture or performs a normal bake in a draw.
#pragma once
#include "engine/render/TerrainControlMacroProfiles.h"
#include "engine/render/TerrainControlMaterial.h"
#include "engine/render/MacroNormalBake.h"
#include "engine/render/MacroReliefGpu.h"
#include <limits>

namespace aiverse::render {
constexpr int kTerrainMacroReliefTextureSlot=14;
constexpr int kTerrainMacroReliefTextureSlots=15;
constexpr uint64_t kTerrainMacroReliefTexelBudget=macro::maxDerivedReliefTexels;

struct TerrainMacroReliefLayout {
    std::shared_ptr<const TerrainControlMacroPalette> palette;
    uint32_t width=0,height=0,layers=0;
    // 0 = absent; otherwise one-based physical layer index. Original
    // per-chart width/height come from the retained canonical tile.
    std::array<uint8_t,32> layer{};
};
struct TerrainMacroReliefUpload {
    TerrainMacroReliefLayout layout;
    // Padded, linear RGBA8 signed RG16 data, mip 0 only, layer-major.
    std::vector<uint8_t> bytes;
};
// Opt-in retention of the exact signed RG16 transfer, logical tile
// bytes only. No new texture, readback or repeat normal solve.
struct TerrainMacroRayHeightGeneration {
    const gfx::Device* device=nullptr;
    gfx::TextureHandle texture{};
    std::array<std::vector<uint8_t>,32> rg;
    size_t bytes=0;
};
inline constexpr size_t kTerrainMacroRayHeightBytes=16u*1024u*1024u;
struct TerrainMacroReliefPublication {
    TerrainMacroReliefLayout layout;
    gfx::TextureHandle texture{};
    // Asset-time conservative absolute derivatives (metres per UV unit)
    // of the exact signed RG16 periodic bilinear field, not the normal map.
    std::array<std::array<float,2>,32> slopeUv{};
    std::shared_ptr<const TerrainMacroRayHeightGeneration> rayHeight;
};
using TerrainMacroReliefLease=std::shared_ptr<const TerrainMacroReliefPublication>;

inline bool validTerrainMacroReliefLayout(const TerrainMacroReliefLayout& l) {
    if(!l.palette||l.width<2||l.height<2||l.width>macro::maxNormalTileSide||
       l.height>macro::maxNormalTileSide||!l.layers||l.layers>32||
       uint64_t(l.width)*l.height*l.layers>kTerrainMacroReliefTexelBudget)return false;
    uint64_t seen=0;
    for(size_t i=0;i<32;++i)if(l.layer[i]){
        const auto layer=l.layer[i];const auto& s=l.palette->slots[i];
        if(layer>l.layers||(seen&(uint64_t(1)<<(layer-1)))||!s||!s->domainKey||
           !s->relief||!macro::heightReliefProfileEnabled(s->profile))return false;
        const auto& t=*s->relief;
        if(t.width<2||t.height<2||t.width>l.width||t.height>l.height||
           t.heights.size()!=size_t(t.width)*t.height||t.normals.size()!=t.heights.size()||
           t.explicitHeight!=(s->profile.mode==macro::MaterialMode::NormalHeight))return false;
        seen|=uint64_t(1)<<(layer-1);
    }
    return seen==((uint64_t(1)<<l.layers)-1);
}

// No resampling: heterogeneous tile sizes retain the exact texel-centred
// periodic field in a padded array layer. All padding is signed zero.
// Build once per immutable palette publication. Failure preserves out.
inline bool buildTerrainMacroReliefUpload(
        const std::shared_ptr<const TerrainControlMacroPalette>& palette,TerrainMacroReliefUpload& out) {
    if(!palette)return false;
    TerrainMacroReliefUpload next;auto& l=next.layout;l.palette=palette;
    for(size_t i=0;i<32;++i)if(const auto& s=palette->slots[i];s&&s->relief&&
            macro::heightReliefProfileEnabled(s->profile)){
        const auto& t=*s->relief;
        if(!s->domainKey||t.width<2||t.height<2||t.width>macro::maxNormalTileSide||
           t.height>macro::maxNormalTileSide||t.heights.size()!=size_t(t.width)*t.height||
           t.normals.size()!=t.heights.size())return false;
        l.width=std::max(l.width,t.width);l.height=std::max(l.height,t.height);
        l.layer[i]=uint8_t(++l.layers);
    }
    if(!validTerrainMacroReliefLayout(l))return false;
    const size_t texels=size_t(l.width)*l.height*l.layers;
    next.bytes.resize(texels*4);
    for(size_t i=0;i<texels;++i){next.bytes[i*4]=128;next.bytes[i*4+3]=255;}
    for(size_t slot=0;slot<32;++slot)if(l.layer[slot]){
        const auto& s=*palette->slots[slot];const auto& t=*s.relief;
        const float bound=s.profile.maxDisplacementMetres;
        for(uint32_t y=0;y<t.height;++y)for(uint32_t x=0;x<t.width;++x){
            const float h=t.heights[size_t(y)*t.width+x];
            if(!std::isfinite(h)||std::abs(h)>bound)return false;
            const uint16_t code=macro::encodeDerivedRelief(h,bound);
            const size_t offset=((size_t(l.layer[slot]-1)*l.height+y)*l.width+x)*4;
            next.bytes[offset]=uint8_t(code>>8);next.bytes[offset+1]=uint8_t(code&255);
        }
    }
    out=std::move(next);return true;
}
inline gfx::TextureDesc terrainMacroReliefTextureDesc(const TerrainMacroReliefLayout& l) {
    if(!validTerrainMacroReliefLayout(l))throw std::invalid_argument("Terrain MACRO relief layout");
    gfx::TextureDesc d{};d.width=int(l.width);d.height=int(l.height);
    d.format=gfx::PixelFormat::RGBA8;d.filter=gfx::Filter::Nearest;d.repeat=true;
    d.dimension=gfx::TextureDimension::Texture2DArray;d.arrayLayers=int(l.layers);
    d.mipLevels=1;d.label="Terrain MACRO signed relief";return d;
}
inline bool terrainMacroReliefTextureMatches(const TerrainMacroReliefLayout& l,
        gfx::TextureHandle texture,std::span<const gfx::TextureResourceInfo> resources) {
    if(!validTerrainMacroReliefLayout(l))return false;
    const auto* r=terrainControlTextureResource(resources,texture);
    return terrainControlSampledArray(r)&&r->format==gfx::PixelFormat::RGBA8&&
        r->width==int(l.width)&&r->height==int(l.height)&&r->arrayLayers==int(l.layers)&&r->mipLevels==1;
}

// Validate the full upload before the first transfer: a stale or edited
// CPU plan must not publish heights different from the retained canonical
// bake. This is asset-time work, never repeated during rendering.
inline bool validTerrainMacroReliefUpload(const TerrainMacroReliefUpload& plan) {
    const auto& l=plan.layout;
    if(!validTerrainMacroReliefLayout(l)||
       plan.bytes.size()!=size_t(l.width)*l.height*l.layers*4)return false;
    for(size_t slot=0;slot<32;++slot)if(l.layer[slot]){
        const auto& s=*l.palette->slots[slot];const auto& t=*s.relief;
        const float bound=s.profile.maxDisplacementMetres;
        for(uint32_t y=0;y<l.height;++y)for(uint32_t x=0;x<l.width;++x){
            uint16_t code=32768;
            if(y<t.height&&x<t.width){
                const float h=t.heights[size_t(y)*t.width+x];
                if(!std::isfinite(h)||std::abs(h)>bound)return false;
                code=macro::encodeDerivedRelief(h,bound);
            }
            const size_t i=((size_t(l.layer[slot]-1)*l.height+y)*l.width+x)*4;
            if(plan.bytes[i]!=uint8_t(code>>8)||plan.bytes[i+1]!=uint8_t(code&255)||
               plan.bytes[i+2]!=0||plan.bytes[i+3]!=255)return false;
        }
    }
    return true;
}

// Adjacent signed integer codes bound each partial derivative of a
// periodic bilinear cell. Include the last/first logical texel edge and
// round outward; padding is never part of the authored field.
inline bool terrainMacroReliefSlopeBounds(const TerrainMacroReliefUpload& plan,
        std::array<std::array<float,2>,32>& out) {
    if(!validTerrainMacroReliefUpload(plan))return false;
    const auto& l=plan.layout;
    std::array<std::array<float,2>,32> next{};
    for(size_t slot=0;slot<32;++slot)if(l.layer[slot]){
        const auto& s=*l.palette->slots[slot];const auto& t=*s.relief;
        const auto code=[&](uint32_t x,uint32_t y){
            const size_t i=((size_t(l.layer[slot]-1)*l.height+y)*l.width+x)*4;
            return int(plan.bytes[i])*256+int(plan.bytes[i+1]);
        };
        int du=0,dv=0;
        for(uint32_t y=0;y<t.height;++y)for(uint32_t x=0;x<t.width;++x){
            du=std::max(du,std::abs(code(x,y)-code((x+1)%t.width,y)));
            dv=std::max(dv,std::abs(code(x,y)-code(x,(y+1)%t.height)));
        }
        // Two code units of headroom also cover float decode/interpolation
        // roundoff. Zero slopes are still safely admitted with this margin.
        const double unit=double(s.profile.maxDisplacementMetres)/32767.0;
        const auto upper=[&](int diff,uint32_t n){
            return std::nextafter(float(double(diff+2)*unit*n*1.00001),
                                  std::numeric_limits<float>::infinity());
        };
        next[slot]={upper(du,t.width),upper(dv,t.height)};
    }
    out=next;return true;
}

// Only the existing owner may call this on an unpublished new array.
// If any upload fails, no lease is published; the caller retires the
// incomplete texture through its actual resource fence/budget owner.
inline TerrainMacroReliefLease uploadTerrainMacroRelief(gfx::Device& d,
        gfx::TextureHandle texture,const TerrainMacroReliefUpload& plan,
        bool retainRayHeightVisibility=false) {
    const auto& l=plan.layout;
    if(!d.gpuHealthy()||!d.gpuSubmissionFence()||!d.canUpdateSharedBuffers()||
       !terrainMacroReliefTextureMatches(l,texture,d.textureResources()))return {};
    std::array<std::array<float,2>,32> slope{};
    if(!terrainMacroReliefSlopeBounds(plan,slope))return {};
    std::shared_ptr<TerrainMacroRayHeightGeneration> rayHeight;
    if(retainRayHeightVisibility){
        rayHeight=std::make_shared<TerrainMacroRayHeightGeneration>();
        rayHeight->device=&d;rayHeight->texture=texture;
        // Prepare the compact immutable receipt before the first transfer.
        // Authored and normal-derived terrain both use signed RG16.
        for(size_t slot=0;slot<32;++slot)if(l.layer[slot]){
            const auto& tile=*l.palette->slots[slot]->relief;
            const size_t bytes=size_t(tile.width)*tile.height*2u;
            if(bytes>kTerrainMacroRayHeightBytes-rayHeight->bytes)return {};
            auto& rg=rayHeight->rg[slot];rg.resize(bytes);
            for(uint32_t y=0;y<tile.height;++y)for(uint32_t x=0;x<tile.width;++x){
                const size_t from=((size_t(l.layer[slot]-1u)*l.height+y)*l.width+x)*4u;
                const size_t to=(size_t(y)*tile.width+x)*2u;
                rg[to]=plan.bytes[from];rg[to+1u]=plan.bytes[from+1u];
            }
            rayHeight->bytes+=bytes;
        }
    }
    const size_t layerBytes=size_t(l.width)*l.height*4;
    for(uint32_t layer=0;layer<l.layers;++layer){
        gfx::TextureUploadDesc u{};u.arrayLayer=int(layer);u.width=int(l.width);u.height=int(l.height);
        u.rowPitchBytes=int(l.width*4);u.slicePitchBytes=int(layerBytes);
        u.data=plan.bytes.data()+size_t(layer)*layerBytes;
        if(!d.updateTextureRegion(texture,u)||!d.gpuHealthy())return {};
    }
    return std::make_shared<const TerrainMacroReliefPublication>(
        TerrainMacroReliefPublication{l,texture,slope,std::move(rayHeight)});
}

inline bool terrainMacroReliefPublicationMatches(const TerrainMacroReliefLease& r,
        const std::shared_ptr<const TerrainControlMacroPalette>& palette,
        TerrainControlMaterialArrays arrays,std::span<const gfx::TextureResourceInfo> resources) {
    return r&&r->layout.palette==palette&&r->texture!=arrays.baseAo&&
           r->texture!=arrays.normalRoughness&&r->texture!=arrays.height&&
           terrainMacroReliefTextureMatches(r->layout,r->texture,resources);
}

// Retain the canonical 112-byte per-slot U6. For relief records ONLY,
// keys[3] = 1-based layer, shape.xy = original tile width/height,
// grain.x = signed RG16 encoding, grain.w = canonical metre bound.
// Optional combined-field preparation fills grain.yz with certified UV
// slope bounds and shape.w with a certified normalized PBR height extent.
// Grain-only records retain keys[3]==0 and their original ABI.
inline bool packTerrainMacroReliefSlot(const TerrainMacroReliefLayout& l,uint32_t slot,
        uint8_t cap,float3 towardCamera,bool orthographic,bool depthZeroToOne,
        macro::AnalyticGpuParams& out) {
    if(cap<2||cap>3||slot>=32||!validTerrainMacroReliefLayout(l)||!l.layer[slot])return false;
    const auto& s=*l.palette->slots[slot];
    macro::AnalyticGpuParams q;
    if(s.profile.fineRelief!=macro::FineReliefProfile{})return false;
    if(!macro::packHeightReliefGpu(s.profile,towardCamera,orthographic,depthZeroToOne,q))return false;
    q.appearance.keys[2]=std::min(q.appearance.keys[2],uint32_t(cap));
    q.appearance.keys[3]=l.layer[slot];
    q.shape[0]=float(s.relief->width);q.shape[1]=float(s.relief->height);
    q.grain[0]=1.f; // both explicit and derived terrain charts use RG16
    out=q;return true;
}
// Composite slots preserve the canonical grain and shape parameters.
// Terrain U5 still owns all albedo-band parameters. For this union only,
// U6 detail.xy = logical height size, detail.zw = signed UV slopes;
// pigment.z = composite tag, pigment.w = normalized blend extent.
// keys.w stays the exact one-based signed array layer.
// The shader can recover the same continuous-only substrate record.
inline bool promoteTerrainMacroCompositeSlot(const TerrainMacroReliefLayout& l,uint32_t slot,
        uint8_t cap,float3 towardCamera,bool orthographic,bool depthZeroToOne,
        macro::AnalyticGpuParams& substrate) {
    if(cap!=3||slot>=32||!validTerrainMacroReliefLayout(l)||!l.layer[slot]||
       substrate.appearance.keys[3]!=l.layer[slot]||substrate.pigment[2]!=0.f)return false;
    const auto& s=*l.palette->slots[slot];
    macro::AnalyticGpuParams q;
    if(s.profile.grain.layoutVersion!=1||s.profile.grain.microShadowStrength>0.f||
       macro::coatingAuthored(s.profile.coating))return false;
    if(!macro::packCompositeReliefGpu(s.profile,towardCamera,orthographic,depthZeroToOne,q))return false;
    q.appearance.keys[3]=l.layer[slot];
    q.appearance.detail[0]=substrate.shape[0];q.appearance.detail[1]=substrate.shape[1];
    q.appearance.detail[2]=substrate.grain[1];q.appearance.detail[3]=substrate.grain[2];
    q.pigment[2]=1.f;q.pigment[3]=substrate.shape[3];
    substrate=q;return true;
}
} // namespace aiverse::render
