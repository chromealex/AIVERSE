// Camera-independent directional-light axes and shared page depth encoding
// (engine/fledge/sun_shadow.fdg).
// Finite-world reference path: an explicit complete caster envelope is
// required before a raster consumer may certify pages. No frustum-fitted Z.
#pragma once
#include "SunShadowAudience.h"
#include "Math3D.h"
#include "SunShadowClipmap.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace nemi::render {
inline constexpr float kSunVsmFiniteWorldLimit = 8192.f;

inline bool sunVsmFinitePoint(float3 p) {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
}
inline bool sunVsmSamePoint(float3 a,float3 b) {
    return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
struct SunVsmWorldBounds {
    float3 lo{},hi{};
    bool valid() const;
};
// The box around `local` moved by an affine matrix. False if either is not valid.
bool sunVsmMoveBounds(const SunVsmWorldBounds& local,const mat4& world,SunVsmWorldBounds& out);
// Host-side finite envelope builder. It is not a completeness certificate:
// each source owner must enumerate every possible caster/receiver and
// retain its immutable resources. A single invalid source poisons the
// builder; never publish a partial envelope after an omitted source.
class SunVsmEnvelopeBuilder {
public:
    bool append(const SunVsmWorldBounds& local,const mat4& world=mat4{});
    bool reject(){failed_=true;return false;}
    bool finish(SunVsmWorldBounds& out)const;
    size_t count()const{return size_t(count_);}
private:
    SunVsmWorldBounds bounds_{};
    int count_=0;
    bool failed_=false;
};
struct SunVsmProjection {
    float3 right{},up{},towardsSun{};
    float minLightZ=0,maxLightZ=0;
    uint64_t worldEpoch=0,spaceRevision=0;
    SunVsmAudience audience{};
    bool valid() const {return worldEpoch&&spaceRevision&&audience.valid()&&maxLightZ>minLightZ;}
    float3 project(float3 p)const {
        return {dot(right,p),dot(up,p),dot(towardsSun,p)};
    }
    SunVsmFrame frameAt(float3 focus)const {
        if(!valid()||!sunVsmFinitePoint(focus))return {};
        const auto p=project(focus);
        return SunVsmFrame::at(p.x,p.y,spaceRevision);
    }
    float depth01(float3 p)const {
        return valid()?(maxLightZ-project(p).z)/(maxLightZ-minLightZ):-1.f;
    }
    // Same depth normalization for every level/page. Absolute XY lattice,
    // positive Y up in light space; API handles native clip depth convention.
    bool pageMatrix(SunVsmPage page,bool zeroToOne,mat4& out)const;
    // Conservative: covers rounding at grazing page boundaries.
    SunVsmBounds projectBounds(const SunVsmWorldBounds& box)const;
};
void sunVsmLightAxes(float3 sun,const SunVsmWorldBounds& box,SunVsmProjection& out);

class SunVsmProjectionTracker {
public:
    const SunVsmProjection& projection()const{return projection_;}
    void invalidate(){projection_={};}
    // Bounds are scene/caster bounds, not moving camera bounds. Padding and
    // 64m snapping allow motion within the declared envelope. Changes in
    // light basis, normalized depth interval or scene epoch invalidate.
    bool update(float3 sun,const SunVsmWorldBounds& box,uint64_t epoch,SunVsmAudience audience={}) {
        if(!epoch||!audience.valid()||!box.valid()||!sunVsmFinitePoint(sun)||length(sun)<1e-6f||
           !std::isfinite(length(sun))){invalidate();return false;}
        SunVsmProjection next;
        sunVsmLightAxes(sun,box,next);
        next.worldEpoch=epoch;next.audience=audience;
        if(projection_.valid()&&projection_.worldEpoch==epoch&&projection_.audience==audience&&
           sunVsmSamePoint(projection_.towardsSun,next.towardsSun)&&
           sunVsmSamePoint(projection_.right,next.right)&&sunVsmSamePoint(projection_.up,next.up)&&
           projection_.minLightZ==next.minLightZ&&projection_.maxLightZ==next.maxLightZ)
            return true;
        if(revision_==std::numeric_limits<uint64_t>::max()){invalidate();return false;}
        next.spaceRevision=++revision_;
        projection_=next;
        return true;
    }
private:
    uint64_t revision_=0;
    SunVsmProjection projection_;
};

bool sunVsmReconstructReceiver(const mat4& inverseViewProj,float2 uv,
                              float depth,bool zeroToOne,float3& world);
// Equal-depth adjacent-pixel footprint: stable even at silhouette
// discontinuities. The sampling shader must use this same metric.
SunVsmSelection sunVsmReceiverSelection(const SunVsmProjection& p,
        const SunVsmFrame& f,const mat4& inverseViewProj,float3 eye,float2 uv,
        float depth,int width,int height,bool zeroToOne);
// The inverse of a finite matrix whose product with it is one to 0.02.
bool shadowViewInverse(const mat4& viewProj,mat4& out);
} // namespace nemi::render
