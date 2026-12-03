// Asset-time adapter for the existing terrain material publication.
// The importer supplies decoded immutable pixels of its ACTUAL resolved
// PBR layers. No filesystem, GPU readback, graph evaluation or per-frame bake.
#pragma once
#include "engine/render/TerrainControlDisplacement.h"

namespace aiverse::render {
struct TerrainMacroImportSource {
    // Bind decoded source pixels to the exact original immutable asset
    // generation, not merely a layer number that may survive hot reload.
    std::shared_ptr<const TerrainControlPbrAssets> materialPublication;
    TerrainControlResolvedMaterial material;
    uint64_t domainKey=0; // stable asset/chart identity from the asset owner
    macro::MaterialProfile profile{};
    uint32_t normalWidth=0,normalHeight=0;
    std::shared_ptr<const std::vector<uint8_t>> normalRgba;
    std::vector<TerrainDisplacementHeightMip> heightMips;
    float displacementMetres=0.f;
    // The existing owner attests the exact layer generation and decoded
    // pixels (linear RGB tangent normal, linear UNORM8 red height).
    bool normalSourceCertified=false,heightSourceCertified=false;
    // Authored NormalHeight must refer to this actual terrain height
    // channel. Do not silently substitute a different authored texture.
    bool explicitHeightMatchesTerrain=false;
};

enum class TerrainMacroImportSlotStatus:uint8_t {
    Missing,Off,InvalidSource,InvalidProfile,AppearanceOnly,GrainOnly,
    ReliefReady,BakeRefused,BudgetRefused
};
struct TerrainMacroImportSlotEvidence {
    TerrainControlMaterialLayers layers{};
    uint32_t normalWidth=0,normalHeight=0;
    uint32_t heightWidth=0,heightHeight=0,heightMipCount=0;
};
struct TerrainMacroImportPlan {
    std::shared_ptr<const TerrainControlPbrAssets> base;
    terrain::TerrainMaterialPalette terrainPalette;
    std::shared_ptr<const TerrainControlMacroPalette> macroPalette;
    std::optional<TerrainMacroReliefUpload> upload;
    std::shared_ptr<const TerrainDisplacementAssets> displacement;
    std::array<TerrainMacroImportSlotEvidence,32> evidence{};
    std::array<TerrainMacroImportSlotStatus,32> status{};
    uint32_t reliefMask=0;
    // Imported MACRO normally uses the stable direct height blend for
    // planned relief slots, if the original owner certifies that array.
    // Opt out to preserve virtual height blending and its ray refusal.
    bool stableHeightBlend=true;
    // Optional independent direct PBR height evidence, including zero-amplitude slots.
    std::shared_ptr<const TerrainDisplacementAssets> rayBlend;
};
using TerrainMacroImportLease=std::shared_ptr<const TerrainMacroImportPlan>;

// Full CPU mip chain validation; the existing displacement validator
// checks the aggregate 64 MiB retained source budget at the end.
inline bool terrainMacroImportHeightValid(const TerrainMacroImportSource& s) {
    if(!s.heightSourceCertified||s.heightMips.empty()||s.heightMips.size()>14)return false;
    uint32_t w=s.heightMips.front().width,h=s.heightMips.front().height;
    if(!w||!h||w>8192||h>8192)return false;
    for(size_t i=0;i<s.heightMips.size();++i){
        const auto& m=s.heightMips[i];
        if(m.width!=w||m.height!=h||!m.red||m.red->size()!=size_t(w)*h)return false;
        if(w==1&&h==1)return i+1==s.heightMips.size();
        w=std::max(1u,w/2);h=std::max(1u,h/2);
    }
    return false;
}
inline bool terrainMacroImportNormalValid(const TerrainMacroImportSource& s) {
    return s.normalSourceCertified&&s.normalRgba&&s.normalWidth>=2&&s.normalHeight>=2&&
        s.normalWidth<=macro::maxNormalTileSide&&s.normalHeight<=macro::maxNormalTileSide&&
        s.normalRgba->size()==size_t(s.normalWidth)*s.normalHeight*4;
}

// Worker/asset thread. Stable slot order and padded-array budget determine
// the optional relief subset. A refusal of one bake never disables an
// unrelated valid material or ordinary PBR. Do not call from a draw.
inline TerrainMacroImportLease buildTerrainMacroImport(
        const std::shared_ptr<const TerrainControlPbrAssets>& base,
        const terrain::TerrainMaterialPalette& palette,
        std::span<const TerrainMacroImportSource> sources,
        int64_t chartXcm=0,int64_t chartZcm=0,uint32_t maxIterations=256,
        bool stableHeightBlend=true,bool retainRayBlend=false) {
    if(!base||!base->retain||!base->markUsed||!base->repeatSamplingCertified||
       base->macroPalette||base->macroRelief||base->resolved.size()>4096||sources.size()>4096||
       chartXcm< -kGeometryClipmapLimitCm||chartXcm>kGeometryClipmapLimitCm||
       chartZcm< -kGeometryClipmapLimitCm||chartZcm>kGeometryClipmapLimitCm||
       !maxIterations||maxIterations>2048)return {};
    terrain::validateTerrainMaterialPalette(palette);
    TerrainMacroImportPlan next;next.base=base;next.terrainPalette=palette;
    next.stableHeightBlend=stableHeightBlend;
    auto profiles=std::make_shared<TerrainControlMacroPalette>();
    profiles->chartXcm=chartXcm;profiles->chartZcm=chartZcm;
    auto displacement=std::make_shared<TerrainDisplacementAssets>();
    displacement->materialAssets=base;displacement->linearHeightSourceCertified=true;
    uint32_t maxW=0,maxH=0,layers=0;
    for(uint32_t slot=0;slot<32;++slot){
        if(!palette[slot])continue;
        const auto& id=palette[slot]->materialAsset;
        const TerrainControlResolvedMaterial* resolved=nullptr;
        for(const auto& item:base->resolved)if(item.materialAsset==id){
            if(resolved)return {};
            resolved=&item;
        }
        if(!resolved)return {}; // ordinary PBR itself cannot resolve this slot
        const TerrainMacroImportSource* src=nullptr;
        for(const auto& item:sources)if(item.material.materialAsset==id){
            if(src)return {}; // never silently choose an ambiguous pixel generation
            src=&item;
        }
        if(!src)continue;
        auto& status=next.status[slot];auto& evidence=next.evidence[slot];
        if(src->materialPublication!=base||src->material.layers!=resolved->layers){
            status=TerrainMacroImportSlotStatus::InvalidSource;continue;
        }
        evidence.layers=resolved->layers;
        const bool heightValid=terrainMacroImportHeightValid(*src);
        if(heightValid){
            const auto& mip=src->heightMips.front();
            evidence.heightWidth=mip.width;evidence.heightHeight=mip.height;
            evidence.heightMipCount=uint32_t(src->heightMips.size());
            if(std::isfinite(src->displacementMetres)&&src->displacementMetres>=0.f&&
               src->displacementMetres<=10.f)
                displacement->slots[slot]={src->displacementMetres,src->heightMips};
        }
        auto p=src->profile;
        if(p.mode==macro::MaterialMode::Off){
            status=TerrainMacroImportSlotStatus::Off;continue;
        }
        // Terrain's heightTex identifies the resolved terrain height layer,
        // never a Model image index. Library authoring may leave it unresolved.
        if(p.mode==macro::MaterialMode::NormalHeight){
            if(!src->explicitHeightMatchesTerrain||!heightValid||resolved->layers.height>65535u){
                status=TerrainMacroImportSlotStatus::InvalidSource;continue;
            }
            p.heightTex=int(resolved->layers.height);
        }
        if(!src->domainKey||!macro::validMaterialProfile(p)||
           !terrainMacroMetricMatches(p,palette[slot]->repeatCm)){
            status=TerrainMacroImportSlotStatus::InvalidProfile;continue;
        }
        TerrainControlMacroSlot item{id,src->domainKey,p,{}};
        status=macro::analyticSurfaceEnabled(p)?TerrainMacroImportSlotStatus::GrainOnly:
            TerrainMacroImportSlotStatus::AppearanceOnly;
        if(macro::heightReliefProfileEnabled(p)){
            if(!terrainMacroImportNormalValid(*src)||
               (p.mode==macro::MaterialMode::NormalHeight&&
                (evidence.heightWidth!=src->normalWidth||evidence.heightHeight!=src->normalHeight))){
                status=TerrainMacroImportSlotStatus::BakeRefused;
            }else{
                const uint32_t w=std::max(maxW,src->normalWidth),h=std::max(maxH,src->normalHeight);
                // Charge the actual padded layer rectangle, including earlier
                // smaller tiles, before invoking the expensive normal solve.
                if(uint64_t(w)*h*(layers+1)>kTerrainMacroReliefTexelBudget)
                    status=TerrainMacroImportSlotStatus::BudgetRefused;
                else{
                    macro::NormalTileInput input{};
                    input.width=src->normalWidth;input.height=src->normalHeight;
                    input.normalRgba=*src->normalRgba;input.maxIterations=maxIterations;
                    // PBR uses packed RGB normals with no extra XY scale.
                    std::vector<uint8_t> height;
                    if(p.mode==macro::MaterialMode::NormalHeight){
                        const auto& red=*src->heightMips.front().red;
                        height.resize(red.size()*4,255);
                        for(size_t i=0;i<red.size();++i)height[i*4]=red[i];
                        input.heightRgba=height;
                    }
                    item.relief=bakeTerrainMacroRelief(p,palette[slot]->repeatCm,input);
                    if(item.relief){
                        evidence.normalWidth=input.width;evidence.normalHeight=input.height;
                        maxW=w;maxH=h;++layers;next.reliefMask|=uint32_t(1)<<slot;
                        status=TerrainMacroImportSlotStatus::ReliefReady;
                    }else status=TerrainMacroImportSlotStatus::BakeRefused;
                }
            }
        }
        profiles->slots[slot]=std::move(item);
    }
    if(!validTerrainControlMacroPalette(*profiles,palette))return {};
    next.macroPalette=profiles;
    if(next.reliefMask){
        TerrainMacroReliefUpload upload;
        if(!buildTerrainMacroReliefUpload(profiles,upload))return {};
        next.upload=std::move(upload);
    }
    if(retainRayBlend&&validTerrainDisplacementAssets(*displacement,palette,false))next.rayBlend=displacement;
    if(validTerrainDisplacementAssets(*displacement,palette))next.displacement=std::move(displacement);
    return std::make_shared<const TerrainMacroImportPlan>(std::move(next));
}

// Owner-thread commit checks the exact live array dimensions and layers
// against the source evidence, not the texture name or a guessed format.
inline bool terrainMacroImportMatchesResources(const TerrainMacroImportPlan& p,
        std::span<const gfx::TextureResourceInfo> resources) {
    if(!p.base||!p.macroPalette||p.base->macroPalette||p.base->macroRelief||
       !validTerrainControlMacroPalette(*p.macroPalette,p.terrainPalette))return false;
    const auto resolved=resolveTerrainControlPalette(p.terrainPalette,p.base->resolved,p.base->arrays,resources);
    if(!resolved||(p.reliefMask&~resolved->usedMask)||bool(p.upload)!=bool(p.reliefMask)||
       (p.upload&&(p.upload->layout.palette!=p.macroPalette||!validTerrainMacroReliefLayout(p.upload->layout)))||
       (p.displacement&&(p.displacement->materialAssets!=p.base||
         !validTerrainDisplacementAssets(*p.displacement,p.terrainPalette)))||
       (p.rayBlend&&(p.rayBlend->materialAssets!=p.base||
         !validTerrainDisplacementAssets(*p.rayBlend,p.terrainPalette,false))))return false;
    const auto* normal=terrainControlTextureResource(resources,p.base->arrays.normalRoughness);
    const auto* height=terrainControlTextureResource(resources,p.base->arrays.height);
    for(size_t i=0;i<32;++i){
        const auto& e=p.evidence[i];
        if(!p.terrainPalette[i])continue;
        const bool relief=(p.reliefMask&(uint32_t(1)<<i))!=0;
        if(relief!=bool(p.macroPalette->slots[i]&&p.macroPalette->slots[i]->relief)||
           (p.upload&&relief!=(p.upload->layout.layer[i]!=0)))return false;
        if(relief||p.displacement||p.rayBlend){
            const auto& actual=resolved->slots[i].values;
            if(float(e.layers.baseAo)!=actual[0]||float(e.layers.normalRoughness)!=actual[1]||
               float(e.layers.height)!=actual[2])return false;
        }
        if(relief){
            if(!e.normalWidth||!e.normalHeight||normal->width!=int(e.normalWidth)||
               normal->height!=int(e.normalHeight)||e.layers.normalRoughness>=uint32_t(normal->arrayLayers))
                return false;
        }
        const bool explicitRelief=(p.reliefMask&(uint32_t(1)<<i))&&
            p.macroPalette->slots[i]&&p.macroPalette->slots[i]->profile.mode==macro::MaterialMode::NormalHeight;
        if(explicitRelief||p.displacement||p.rayBlend){
            if(!e.heightWidth||!e.heightHeight||height->width!=int(e.heightWidth)||
               height->height!=int(e.heightHeight)||
               e.layers.height>=uint32_t(height->arrayLayers)||
               (height->format!=gfx::PixelFormat::R8&&height->format!=gfx::PixelFormat::RGBA8))
                return false;
            if((p.displacement||p.rayBlend)&&e.heightMipCount!=uint32_t(height->mipLevels))return false;
            if(p.rayBlend){
                const auto& m=p.rayBlend->slots[i].mips;
                if(m.empty()||m.front().width!=e.heightWidth||m.front().height!=e.heightHeight||
                   m.size()!=e.heightMipCount)return false;
            }
        }
    }
    return true;
}
} // namespace aiverse::render
