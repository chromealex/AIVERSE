// Optional presentation-only morph publication. Exactly the floats written to
// the existing R32F atlas are retained for checked selected-surface readers.
// No second mesh, GPU texture, simulation state, or shader binding.
#pragma once
#include "engine/render/GeometryClipmapSeamTransition.h"
#include <memory>

namespace aiverse::render {
struct GeometryClipmapBakedMorphSettings {
    float morphCells=0.f;
    int64_t tileSpanCm=0;
    bool operator==(const GeometryClipmapBakedMorphSettings&)const=default;
};
inline bool validGeometryClipmapBakedMorphSettings(const GeometryClipmapPlan& p,
        GeometryClipmapBakedMorphSettings settings) {
    return p.count>1&&p.count<=kGeometryClipmapMaxLevels&&p.quarterCells>=4&&p.quarterCells<=64&&
        std::isfinite(settings.morphCells)&&settings.morphCells>0.f&&
        settings.morphCells<=float(p.quarterCells-1)&&
        settings.tileSpanCm>0&&settings.tileSpanCm<=409600;
}
struct GeometryClipmapBakedMorph {
    GeometryClipmapHeightWindow window;
    GeometryClipmapBakedMorphSettings settings;
    const GeometryClipmapHeightPages* source=nullptr; // non-owning identity
    int32_t minHeightCm=0,maxHeightCm=0; // conservative atlas-wide bounds
    std::vector<float> metres;
};
using GeometryClipmapBakedMorphLease=std::shared_ptr<const GeometryClipmapBakedMorph>;

inline bool geometryClipmapBakedMorphMatches(const GeometryClipmapBakedMorph& baked,
        const GeometryClipmapHeightWindow& window,GeometryClipmapBakedMorphSettings settings) {
    const auto& p=window.plan;
    if(!baked.source||baked.window!=window||baked.settings!=settings||
       !validGeometryClipmapBakedMorphSettings(p,settings))return false;
    const size_t n=4*p.quarterCells+1;
    return baked.metres.size()==n*n*p.count;
}
inline float geometryClipmapBakedMorphHeight(const GeometryClipmapBakedMorph& baked,
        uint32_t level,int64_t x,int64_t z) {
    const auto& p=baked.window.plan;
    if(level>=p.count)throw std::out_of_range("GeometryClipmap baked morph level");
    const auto& l=p.levels[level];
    if(x<l.originXcm||x>l.originXcm+l.extentCm||z<l.originZcm||z>l.originZcm+l.extentCm)
        throw std::out_of_range("GeometryClipmap baked morph coverage");
    const uint32_t n=4*p.quarterCells+1;
    const auto tx=geometryClipmapHeightTexel(x,l.spacingCm,n);
    const auto tz=geometryClipmapHeightTexel(z,l.spacingCm,n);
    return baked.metres.at((size_t(level)*n+tz)*n+tx);
}

// Only a full batch can replace every texel. Evaluate all levels against the
// canonical source, never against already-morphed parent levels. On refusal
// the original upload batch is left unchanged. The renderer publishes the
// lease only after every checked upload succeeds.
inline GeometryClipmapBakedMorphLease bakeGeometryClipmapMorph(GeometryClipmapHeightPages& pages,
        GeometryClipmapHeightBatch& batch,GeometryClipmapBakedMorphSettings settings) {
    try {
        const auto& p=batch.after.plan;
        if(!validGeometryClipmapBakedMorphSettings(p,settings)||batch.before||
           pages.stamp()!=batch.after.stamp)return {};
        validateGeometryClipmapHeightPlan(p,pages.worldLimitCm());
        const uint32_t n=4*p.quarterCells+1;
        const size_t count=size_t(n)*n*p.count;
        if(count>kGeometryClipmapMaxHeightTexels||batch.metres.size()!=count||
           batch.uploads.size()!=p.count)return {};
        const std::array<float,16> identity{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
        for(uint32_t level=0;level<p.count;++level){
            const auto& r=batch.uploads[level];
            if(r.layer!=level||r.x||r.z||r.width!=n||r.height!=n||
               r.firstTexel!=size_t(level)*n*n)return {};
            (void)makeGeometryClipmapDrawUniforms(p,level,identity,{},settings.morphCells,{},settings.tileSpanCm);
        }
        GeometryClipmapBakedMorph next;
        next.window=batch.after;next.settings=settings;next.source=&pages;
        next.metres.resize(count);
        float lo=std::numeric_limits<float>::max(),hi=-lo;
        auto sample=[&](int64_t spacing,int64_t x,int64_t z){return pages.sampleCm(spacing,x,z);};
        for(uint32_t level=0;level<p.count;++level){
            const auto& l=p.levels[level];
            for(uint32_t z=0;z<n;++z)for(uint32_t x=0;x<n;++x){
                const int64_t wx=l.originXcm+x*l.spacingCm,wz=l.originZcm+z*l.spacingCm;
                const auto tx=geometryClipmapHeightTexel(wx,l.spacingCm,n);
                const auto tz=geometryClipmapHeightTexel(wz,l.spacingCm,n);
                const float v=clipmap_transition_detail::vertexMorphHeight(p,level,
                    {uint16_t(x),uint16_t(z)},settings.tileSpanCm,settings.morphCells,sample).metres;
                if(!std::isfinite(v)||std::abs(v)>10000.f)return {};
                next.metres[(size_t(level)*n+tz)*n+tx]=v;
                lo=std::min(lo,v);hi=std::max(hi,v);
            }
        }
        if(pages.stamp()!=batch.after.stamp)return {};
        // Cover cm->float re-conversion at cull time, including extrema.
        next.minHeightCm=int32_t(std::floor(double(lo)*100.0))-2;
        next.maxHeightCm=int32_t(std::ceil(double(hi)*100.0))+2;
        auto result=std::make_shared<const GeometryClipmapBakedMorph>(std::move(next));
        batch.metres=result->metres;
        return result;
    } catch(const std::logic_error&) {return {};}
}
} // namespace aiverse::render
