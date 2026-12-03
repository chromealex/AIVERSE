// Terrain palette adapter for the canonical MACRO material contract.
// No second profile schema, texture asset owner or normal integration solver.
#pragma once
#include "engine/world/TerrainControlMap.h"
#include "engine/render/GeometryClipmapDrawData.h"
#include "engine/render/MacroAnalytic.h"
#include "engine/render/TerrainControlAppearanceChart.h"
#include "engine/render/MacroNormal.h"
#include <memory>

namespace aiverse::render {
struct TerrainControlMacroSlot {
    std::string materialAsset;
    uint64_t domainKey=0; // stable asset/chart identity, never camera/LOD ID
    macro::MaterialProfile profile{};
    std::shared_ptr<const macro::NormalHeightTile> relief;
};
struct TerrainControlMacroPalette {
    // Fixed world chart anchor, never the moving render/camera origin.
    int64_t chartXcm=0,chartZcm=0;
    std::array<std::optional<TerrainControlMacroSlot>,32> slots{};
};

inline bool terrainMacroMetricMatches(const macro::MaterialProfile& p,uint32_t repeatCm) {
    const double m=double(repeatCm)*0.01;
    return m>0&&std::abs(double(p.tileMetresU)-m)<=m*1e-5&&
                std::abs(double(p.tileMetresV)-m)<=m*1e-5;
}

// Asset/import-time only. Reuse MACRO's periodic least-squares normal
// integration or explicit-height path; never solve on a rendering frame.
inline std::shared_ptr<const macro::NormalHeightTile> bakeTerrainMacroRelief(
        const macro::MaterialProfile& profile,uint32_t repeatCm,macro::NormalTileInput input,
        std::string* error=nullptr) {
    if(!macro::validMaterialProfile(profile)||profile.mode==macro::MaterialMode::Off||
       !terrainMacroMetricMatches(profile,repeatCm)||
       (profile.mode==macro::MaterialMode::NormalHeight)!=!input.heightRgba.empty()){
        if(error)*error="terrain MACRO incompatible material metric/height source";
        return {};
    }
    input.tileMetresU=profile.tileMetresU;input.tileMetresV=profile.tileMetresV;
    input.maxDisplacementMetres=profile.maxDisplacementMetres;
    macro::NormalHeightTile tile;
    if(!macro::buildNormalHeightTile(input,tile,error))return {};
    return std::make_shared<const macro::NormalHeightTile>(std::move(tile));
}

inline bool validTerrainControlMacroPalette(const TerrainControlMacroPalette& a,
        const terrain::TerrainMaterialPalette& palette) {
    if(a.chartXcm< -kGeometryClipmapLimitCm||a.chartXcm>kGeometryClipmapLimitCm||
       a.chartZcm< -kGeometryClipmapLimitCm||a.chartZcm>kGeometryClipmapLimitCm)return false;
    for(size_t i=0;i<32;++i)if(a.slots[i]){
        const auto& s=*a.slots[i];const auto& p=s.profile;
        if(!palette[i]||s.materialAsset!=palette[i]->materialAsset||
           !macro::validMaterialProfile(p))return false;
        if(p.mode==macro::MaterialMode::Off){if(s.relief)return false;continue;}
        if(!s.domainKey||!terrainMacroMetricMatches(p,palette[i]->repeatCm))return false;
        if(s.relief){
            const auto& t=*s.relief;
            if(t.width<2||t.height<2||t.width>macro::maxNormalTileSide||
               t.height>macro::maxNormalTileSide||t.heights.size()!=size_t(t.width)*t.height||
               t.normals.size()!=t.heights.size()||
               t.explicitHeight!=(p.mode==macro::MaterialMode::NormalHeight))return false;
        }
    }
    return true;
}

// Reuse the canonical 48-byte MACRO appearance packing for each slot.
// World X/Z metric chart coordinates are passed directly (metric.xy=1).
// Unlike texture UVs, procedural appearance is not wrapped per repeat.
struct alignas(16) TerrainControlMacroGpuUniforms {
    std::array<macro::AppearanceGpuParams,32> slots{};
    std::array<float,4> chartOffset{}; // render origin minus fixed chart, metres
    std::array<std::array<TerrainAppearanceOrigin,4>,32> appearanceOrigins{};
};
static_assert(sizeof(TerrainControlMacroGpuUniforms)==3600);
inline std::optional<TerrainControlMacroGpuUniforms> packTerrainControlMacroAppearance(
        const TerrainControlMacroPalette& palette,GeometryClipmapRenderOriginCm origin,
        uint8_t detailCap) {
    if(!detailCap||detailCap>3||std::abs(double(origin.x))>kGeometryClipmapLimitCm||
       std::abs(double(origin.z))>kGeometryClipmapLimitCm||
       std::abs(double(palette.chartXcm))>kGeometryClipmapLimitCm||std::abs(double(palette.chartZcm))>kGeometryClipmapLimitCm)return {};
    TerrainControlMacroGpuUniforms u;
    u.chartOffset={float(double(origin.x-palette.chartXcm)*0.01),
                   float(double(origin.z-palette.chartZcm)*0.01),0,0};
    bool any=false;
    for(size_t i=0;i<32;++i)if(palette.slots[i]){
        const auto& s=*palette.slots[i];
        auto& dst=u.slots[i];
        if(macro::packAppearanceGpu(s.profile,s.domainKey,dst)){
            u.appearanceOrigins[i]=terrainAppearanceOrigins(origin.x-palette.chartXcm,origin.z-palette.chartZcm,dst);
            dst.metric[0]=dst.metric[1]=1.f;
            dst.keys[2]=std::min(dst.keys[2],uint32_t(detailCap));
            any=true;
        }else if((detailCap>=2&&s.relief&&macro::heightReliefProfileEnabled(s.profile))||
                 (detailCap==3&&macro::analyticSurfaceEnabled(s.profile))){
            // Geometry needs the same immutable chart even when authored
            // procedural colour strength is zero. Keep the colour kernel inert.
            dst.metric[0]=dst.metric[1]=1.f;
            dst.keys[2]=std::min(uint32_t(s.profile.maxDetail),uint32_t(detailCap));
            any=true;
        }
    }
    if(!any)return {};
    return u;
}
} // namespace aiverse::render
