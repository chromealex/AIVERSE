// Exact bounded CPU continuity stamp for static terrain camera reprojection.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/StaticSurfaceHistory.h"
#include <bit>

namespace aiverse::render {
inline std::optional<StaticSurfaceHistoryKey> makeGeometryClipmapTemporalKey(
        const std::shared_ptr<GeometryClipmapGpuRenderer>& owner,
        const GeometryClipmapGpuLease& view,const TerrainControlPbrLease& material,
        GeometryClipmapRenderOriginCm origin,float morphCells,std::array<float,3> colour,
        bool castSunShadow,uint64_t coverageVersion,int64_t tileSpanCm,
        const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask={}){
    if(!owner||!owner->owns(view)||!material||!material->assets||
       material->virtualTexture||!geometryClipmapReceiverRouteStable(material)||
       !terrainControlPbrMatches(material,origin,view->observerId)||
       !coverageVersion||tileSpanCm<=0||tileSpanCm>409600||
       !std::isfinite(morphCells)||morphCells<0.f||morphCells>float(view->window.plan.quarterCells-1)||
       !std::all_of(colour.begin(),colour.end(),[](float f){return std::isfinite(f)&&f>=0.f&&f<=1.f;})||
       (mask&&(!owner->ownsMasked(view,*mask)||mask->coverageVersion!=coverageVersion||
               mask->tileSpanCm!=tileSpanCm||mask->morphCells!=morphCells)))return {};
    // Never use a hash to decide whether previous geometry was identical.
    // Include exact regular block bounds, suppression roster and seam
    // vertex/index bits. At the CPU budget limit retain the ordinary route.
    constexpr size_t fixed=20;
    size_t words=fixed;
    if(mask){
        const auto charge=[&](size_t n,size_t width){
            if(n>(kStaticSurfaceHistoryMaxWords-words)/width)return false;
            words+=n*width;return true;
        };
        if(!charge(mask->suppressed.size(),2)||!charge(mask->blocks.size(),4)||
           !charge(mask->transition.vertices.size(),6)||!charge(mask->transition.indices.size(),1))return {};
    }
    StaticSurfaceHistoryKey key;
    key.generations={owner,view,material};
    auto& out=key.words;out.reserve(words);
    const auto put64=[&](uint64_t x){out.push_back(uint32_t(x));out.push_back(uint32_t(x>>32));};
    const auto putFloat=[&](float x){out.push_back(std::bit_cast<uint32_t>(x));};
    out.push_back(1u); // key version
    put64(uint64_t(origin.x));put64(uint64_t(origin.y));put64(uint64_t(origin.z));
    put64(coverageVersion);put64(uint64_t(tileSpanCm));
    putFloat(morphCells);for(float c:colour)putFloat(c);
    out.push_back(castSunShadow?1u:0u);
    out.push_back(mask?uint32_t(mask->suppressed.size()):0u);
    out.push_back(mask?uint32_t(mask->blocks.size()):0u);
    out.push_back(mask?uint32_t(mask->transition.vertices.size()):0u);
    out.push_back(mask?uint32_t(mask->transition.indices.size()):0u);
    if(mask){
        for(const auto& k:mask->suppressed){out.push_back(uint32_t(k.x));out.push_back(uint32_t(k.z));}
        for(const auto& b:mask->blocks){
            out.push_back(b.level);out.push_back(b.block);
            out.push_back(uint32_t(b.minHeightCm));out.push_back(uint32_t(b.maxHeightCm));
        }
        for(const auto& v:mask->transition.vertices){
            putFloat(v.xHigh);putFloat(v.zHigh);putFloat(v.xLow);putFloat(v.zLow);
            putFloat(v.heightMetres);putFloat(v.padding);
        }
        out.insert(out.end(),mask->transition.indices.begin(),mask->transition.indices.end());
    }
    if(out.size()!=words||!key.valid())return {};
    return key;
}
} // namespace aiverse::render
