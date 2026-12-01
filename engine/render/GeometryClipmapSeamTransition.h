// Presentation-only seam replacement geometry. No skirts, no overlap with
// the original blocks. Every boundary breakpoint remains an actual vertex.
#pragma once
#include "engine/render/GeometryClipmapBlocks.h"
#include "engine/render/GeometryClipmapCoverage.h"
#include <limits>

namespace aiverse::render {
struct GeometryClipmapTransitionSettings {
    bool enabled=false;
    float morphCells=0.f; // masked spatial morph, pinned at all tile boundaries
    int32_t maxHeightDeltaCm=200; // refuse large corrections
    uint32_t maxTransitionTriangles=65536;
};

struct GeometryClipmapTransitionVertex {
    // Split integer world cm into two exactly representable float parts.
    // The shader reconstructs int32 X/Z BEFORE camera-relative subtraction.
    float xHigh=0,zHigh=0,xLow=0,zLow=0,heightMetres=0,padding=0;
    bool operator==(const GeometryClipmapTransitionVertex&)const=default;
};
static_assert(sizeof(GeometryClipmapTransitionVertex)==24);
struct GeometryClipmapTransitionMesh {
    std::vector<GeometryClipmapTransitionVertex> vertices;
    std::vector<uint32_t> indices;
    bool empty()const noexcept{return indices.empty();}
    bool operator==(const GeometryClipmapTransitionMesh&)const=default;
};
struct GeometryClipmapSeamPoint {
    int64_t x=0,z=0;
    float heightMetres=0;
};
inline GeometryClipmapTransitionVertex geometryClipmapTransitionVertex(GeometryClipmapSeamPoint p) {
    constexpr int64_t radix=65536;
    if(p.x< -kGeometryClipmapLimitCm||p.x>kGeometryClipmapLimitCm||
       p.z< -kGeometryClipmapLimitCm||p.z>kGeometryClipmapLimitCm||
       !std::isfinite(p.heightMetres)||std::abs(p.heightMetres)>10000.f)
        throw std::invalid_argument("GeometryClipmap transition vertex range");
    return {float(p.x/radix),float(p.z/radix),float(p.x%radix),
            float(p.z%radix),p.heightMetres,0.f};
}

namespace clipmap_transition_detail {
using Profile=std::span<const GeometryClipmapBoundaryPoint>;
using Edges=std::array<Profile,4>;
inline float smoothWeight(float x) {
    const float t=std::clamp(x,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
inline float heightMetres(int32_t cm){return float(cm)*0.01f;}
inline std::optional<double> profileHeightCm(Profile profile,int64_t along) {
    if(profile.size()<2||along<profile.front().alongCm||along>profile.back().alongCm)
        return std::nullopt;
    auto hi=std::lower_bound(profile.begin(),profile.end(),along,[](const auto& a,int64_t x){
        return a.alongCm<x;
    });
    if(hi==profile.end())return std::nullopt;
    if(hi->alongCm==along)return double(hi->heightCm);
    if(hi==profile.begin())return std::nullopt;
    const auto& a=*(hi-1);const auto& b=*hi;
    return double(clipmap_coverage_detail::interpNumerator(a.heightCm,b.heightCm,
                  a.alongCm,b.alongCm,along))/double(b.alongCm-a.alongCm);
}

// Compare both profiles at every breakpoint. Endpoint equality is mandatory:
// a corner must never be displaced relative to a different selected tile.
// The delta bound applies to the actual linear surfaces, not just knots
// present in one of them.
inline bool compatibleCorrection(Profile own,Profile target,int64_t lo,int64_t hi,int32_t maxDelta) {
    using namespace clipmap_coverage_detail;
    if(maxDelta<0||maxDelta>100000||!validProfile(own,lo,hi)||!validProfile(target,lo,hi)||
       own.front().heightCm!=target.front().heightCm||own.back().heightCm!=target.back().heightCm)
        return false;
    auto check=[&](Profile a,Profile b) {
        size_t j=1;
        for(const auto& k:a) {
            while(j<b.size()&&b[j].alongCm<k.alongCm)++j;
            if(j==b.size())return false;
            const auto& u=b[j-1];const auto& v=b[j];
            const int64_t d=v.alongCm-u.alongCm;
            const int64_t diff=interpNumerator(u.heightCm,v.heightCm,u.alongCm,v.alongCm,k.alongCm)-
                               int64_t(k.heightCm)*d;
            if(diff< -int64_t(maxDelta)*d||diff>int64_t(maxDelta)*d)return false;
        }
        return true;
    };
    return check(own,target)&&check(target,own);
}

inline int64_t area2(const GeometryClipmapSeamPoint& a,const GeometryClipmapSeamPoint& b,
                     const GeometryClipmapSeamPoint& c) {
    return (b.x-a.x)*(c.z-a.z)-(b.z-a.z)*(c.x-a.x);
}
inline bool sameXZ(const GeometryClipmapSeamPoint& a,const GeometryClipmapSeamPoint& b) {
    return a.x==b.x&&a.z==b.z;
}

// Split a triangle along each original edge, preserving its winding and
// every edge breakpoint. No centroid, no degenerate collinear fan.
// The current triangle incident on that original edge is uniquely found
// before splitting; adjacent original edges remain intact.
inline bool splitTriangle(const std::array<GeometryClipmapSeamPoint,3>& original,
        const std::array<std::vector<GeometryClipmapSeamPoint>,3>& inserted,
        std::vector<std::array<GeometryClipmapSeamPoint,3>>& out,size_t maxTriangles) {
    if(!maxTriangles||area2(original[0],original[1],original[2])>=0)return false;
    out.clear();out.push_back(original);
    for(size_t e=0;e<3;++e) {
        if(inserted[e].empty())continue;
        if(inserted[e].size()>maxTriangles-out.size())return false;
        const auto& a=original[e];const auto& b=original[(e+1)%3];
        size_t found=out.size(),edge=0;
        for(size_t i=0;i<out.size()&&found==out.size();++i)
            for(size_t j=0;j<3;++j)if(sameXZ(out[i][j],a)&&sameXZ(out[i][(j+1)%3],b)){
                found=i;edge=j;break;
            }
        if(found==out.size())return false;
        const auto apex=out[found][(edge+2)%3];
        auto prev=a;
        bool first=true;
        const auto emit=[&](GeometryClipmapSeamPoint next) {
            const std::array<GeometryClipmapSeamPoint,3> t{prev,next,apex};
            if(area2(t[0],t[1],t[2])>=0)return false;
            if(first){out[found]=t;first=false;}else out.push_back(t);
            prev=next;return true;
        };
        for(const auto& knot:inserted[e])if(!emit(knot))return false;
        if(!emit(b))return false;
    }
    return true;
}

// One CPU reference for the actual shared VS spatial morph. Sample receives
// the atlas layer spacing explicitly so a parent tap is read from the same
// canonical page domain used by the GPU upload. Zero span is a whole ring.
// Invariant means the shader's output is independent of interpolation/FMA
// rounding: no active blend, a shared parent vertex, a pinned tile edge,
// or all parent heights exactly equal the fine height. A generic CPU
// reference match is NOT an exact native raster parity certificate.
struct MorphHeightSample {
    float metres=0;
    bool invariant=false;
};
template<class Sample>
MorphHeightSample vertexMorphHeight(const GeometryClipmapPlan& p,uint32_t level,
        GeometryClipmapVertex v,int64_t span,float morphCells,Sample& sample) {
    if(!p.count||p.count>kGeometryClipmapMaxLevels||p.quarterCells<4||p.quarterCells>64||
       level>=p.count||v.x>4*p.quarterCells||v.z>4*p.quarterCells||
       span<0||span>409600||!std::isfinite(morphCells)||morphCells<0||
       morphCells>float(p.quarterCells-1))
        throw std::invalid_argument("GeometryClipmap morph input");
    const auto& l=p.levels[level];
    if(l.spacingCm<=0||l.spacingCm>kGeometryClipmapLimitCm)
        throw std::invalid_argument("GeometryClipmap morph spacing");
    const int64_t wx=l.originXcm+v.x*l.spacingCm,wz=l.originZcm+v.z*l.spacingCm;
    const auto read=[&](int64_t spacing,int64_t a,int64_t b){
        const int64_t h=sample(spacing,a,b);
        if(!clipmap_coverage_detail::validHeight(h))throw std::out_of_range("GeometryClipmap morph height");
        return heightMetres(int32_t(h));
    };
    const float fine=read(l.spacingCm,wx,wz);
    if(morphCells<=0||level+1>=p.count)return {fine,true};
    const uint32_t m=4*p.quarterCells;
    const auto edge=std::min({uint32_t(v.x),uint32_t(v.z),m-v.x,m-v.z});
    if(float(edge)>=morphCells)return {fine,true};
    int64_t distance=0;
    if(span){
        const int64_t tx=geometryClipmapPositiveMod(wx,uint32_t(span));
        const int64_t tz=geometryClipmapPositiveMod(wz,uint32_t(span));
        distance=std::min({tx,tz,span-tx,span-tz});
        if(!distance)return {fine,true};
    }
    const auto& parent=p.levels[level+1];
    if(parent.spacingCm!=2*l.spacingCm||(wx-parent.originXcm)%l.spacingCm||
       (wz-parent.originZcm)%l.spacingCm)
        throw std::invalid_argument("GeometryClipmap morph parent alignment");
    const int64_t dx=(wx-parent.originXcm)/l.spacingCm,dz=(wz-parent.originZcm)/l.spacingCm;
    if(dx<0||dz<0||dx/2>=m||dz/2>=m)
        throw std::out_of_range("GeometryClipmap morph parent coverage");
    if(!(dx%2)&&!(dz%2))return {fine,true};
    const int64_t x=parent.originXcm+(dx/2)*parent.spacingCm;
    const int64_t z=parent.originZcm+(dz/2)*parent.spacingCm;
    const float a=read(parent.spacingCm,x,z),b=read(parent.spacingCm,x+parent.spacingCm,z),
                c=read(parent.spacingCm,x+parent.spacingCm,z+parent.spacingCm),
                d=read(parent.spacingCm,x,z+parent.spacingCm);
    if(a==fine&&b==fine&&c==fine&&d==fine)return {fine,true};
    const float coarse=geometryClipmapCoarseHeight(a,b,c,d,float(dx%2)*0.5f,float(dz%2)*0.5f);
    float weight=1.f-smoothWeight(float(edge)/morphCells);
    if(span)weight*=smoothWeight(float(distance)/(float(l.spacingCm)*morphCells));
    return {std::clamp(fine+(coarse-fine)*weight,std::min(fine,coarse),std::max(fine,coarse)),false};
}

// Preserve the existing coverage/transition planner API and arithmetic.
// Its canonical sampler is independent of cache spacing.
template<class Sample>
float maskedVertexHeight(const GeometryClipmapPlan& p,uint32_t level,
        GeometryClipmapVertex v,int64_t span,float morphCells,Sample& sample) {
    auto read=[&](int64_t,int64_t x,int64_t z){return sample(x,z);};
    return vertexMorphHeight(p,level,v,span,morphCells,read).metres;
}
} // namespace clipmap_transition_detail
} // namespace aiverse::render
