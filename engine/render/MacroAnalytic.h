#pragma once
// First live meshless granular surface path: analytical hits in the source
// triangle's raster footprint. No new mesh, topology or persistent points.
#include "MacroAppearanceShared.h"
#include "Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {

// Conservative admission for the 3x3-cell neighbourhood and view-angle cap.
// Larger/overlapping grains need a wider traversal; keep the base for now.
inline bool analyticSurfaceEnabled(const MaterialProfile& p) noexcept {
    return p.mode==MaterialMode::Granular&&validMaterialProfile(p)&&p.maxDetail>=3&&
           p.density>0&&p.grain.maxHeight>0&&
           p.grain.maxDiameter<=p.grain.cellMetres&&
           std::min(p.grain.maxHeight,p.maxDisplacementMetres)<=.5f*p.grain.cellMetres;
}
inline bool equivalentAnalyticSurface(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=analyticSurfaceEnabled(a),y=analyticSurfaceEnabled(b);
    return x==y&&(!x||(a.grain==b.grain&&a.density==b.density&&
                       a.tileMetresU==b.tileMetresU&&a.tileMetresV==b.tileMetresV&&
                       a.maxDisplacementMetres==b.maxDisplacementMetres));
}
// The continuous height permutation has its own admission and texture binding.
// This profile-only predicate also prevents unsupported ICB/material batching.
inline bool heightReliefProfileEnabled(const MaterialProfile& p) noexcept {
    return (p.mode==MaterialMode::NormalHeight||p.mode==MaterialMode::Normal)&&
           p.maxDetail>=2&&validMaterialProfile(p);
}
inline bool equivalentHeightReliefProfile(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=heightReliefProfileEnabled(a),y=heightReliefProfileEnabled(b);
    return x==y&&(!x||(a.mode==b.mode&&a.tileMetresU==b.tileMetresU&&a.tileMetresV==b.tileMetresV&&
        a.maxDisplacementMetres==b.maxDisplacementMetres&&a.maxDetail==b.maxDetail));
}
inline bool fusedMacroEnabled(const MaterialProfile& p) noexcept {
    return appearanceEnabled(p)||analyticSurfaceEnabled(p)||heightReliefProfileEnabled(p);
}

// Extends the appearance U6 prefix without altering its legacy 48B ABI.
// GPU parameters use physical metres; local intersections use cell units.
struct alignas(16) AnalyticGpuParams {
    AppearanceGpuParams appearance;
    float grain[4]{}; // granular: cell, minDiameter, maxDiameter, height limit; relief: [0] derived RG16 flag, [3] bound
    float shape[4]{}; // minAspect, density, depthZeroToOne, reserved
    float view[4]{};  // unit toward-camera direction, orthographic flag
    float pigment[4]{}; // grainMix, grainTint, reserved, reserved
};
static_assert(sizeof(AnalyticGpuParams)==112&&alignof(AnalyticGpuParams)==16);

inline bool packAnalyticGpu(const MaterialProfile& p,float3 towardCamera,
                            bool orthographic,bool depthZeroToOne,
                            AnalyticGpuParams& out) noexcept {
    if(!analyticSurfaceEnabled(p)||!std::isfinite(towardCamera.x)||
       !std::isfinite(towardCamera.y)||!std::isfinite(towardCamera.z)||
       std::abs(dot(towardCamera,towardCamera)-1.f)>1e-3f)return false;
    AnalyticGpuParams q;
    if(!packAppearanceGpu(p,0,q.appearance)){
        q.appearance.metric[0]=p.tileMetresU;q.appearance.metric[1]=p.tileMetresV;
        q.appearance.keys[0]=appearanceSeed(p.grain.seed,0);
        q.appearance.keys[2]=p.maxDetail;
    }
    q.grain[0]=p.grain.cellMetres;q.grain[1]=p.grain.minDiameter;
    q.grain[2]=p.grain.maxDiameter;
    q.grain[3]=std::min(p.grain.maxHeight,p.maxDisplacementMetres);
    q.shape[0]=p.grain.minAspect;q.shape[1]=p.density;q.shape[2]=depthZeroToOne?1.f:0.f;
    q.view[0]=towardCamera.x;q.view[1]=towardCamera.y;q.view[2]=towardCamera.z;
    q.view[3]=orthographic?1.f:0.f;
    q.pigment[0]=p.appearance.grainMix;q.pigment[1]=p.appearance.grainTint;
    out=q;return true;
}

struct AnalyticSample {
    float2 lattice{}; // canonical unwrapped metric UV divided by cell metres
    float3 toward{0,0,1}; // unit (U,V,N) ray from base surface toward camera
    float footprintCells=0;
    float maxRayCells=1e6f;
};
struct AnalyticHit {
    bool hit=false;
    float rayCells=0; // positive displacement along ray, in cell units
    float3 normal{0,0,1};
    float visibility=0;
    int32_t cellU=0,cellV=0;
    // Grain-centre-relative projected coordinates, in metres. The physical
    // pigment is evaluated here, not at the original chart's absolute UV.
    float2 localMetres{};
    float localFootprintMetres=0;
};

inline float analyticRandom(uint32_t seed,int32_t u,int32_t v,uint32_t ch) {
    return float(appearanceLatticeHash(seed,uint32_t(u),uint32_t(v),ch)>>8)*(1.f/16777215.f);
}
inline float analyticSmooth(float a,float b,float v) {
    const float t=std::clamp((v-a)/(b-a),0.f,1.f);return t*t*(3.f-2.f*t);
}

// CPU numerical reference of the live shader's bounded local ellipsoid
// intersections. Returns a base miss on unsupported angle/precision/size.
// Candidate IDs are material lattice cells, not pixels or source triangles.
inline AnalyticHit intersectAnalyticGrains(const MaterialProfile& p,const AnalyticSample& s) {
    AnalyticHit best;
    const auto finite=[](float v){return std::isfinite(v);};
    if(!analyticSurfaceEnabled(p)||!finite(s.lattice.x)||!finite(s.lattice.y)||
       std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))>=1048576.f||
       !finite(s.footprintCells)||s.footprintCells<0||!finite(s.maxRayCells)||s.maxRayCells<=0||
       !finite(s.toward.x)||!finite(s.toward.y)||!finite(s.toward.z)||
       std::abs(dot(s.toward,s.toward)-1.f)>1e-3f||s.toward.z<.6f)return best;
    const float cell=p.grain.cellMetres;
    const float fp=std::max({s.footprintCells,
        std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))*0.0000002384185791015625f,1e-8f});
    const float fade=analyticSmooth(2.f,8.f,p.grain.maxDiameter/cell/fp);
    const float h=std::min(p.grain.maxHeight,p.maxDisplacementMetres)/cell*fade;
    if(h<=1e-6f)return best;
    const int32_t iu=int32_t(std::floor(s.lattice.x)),iv=int32_t(std::floor(s.lattice.y));
    const float fu=s.lattice.x-float(iu),fv=s.lattice.y-float(iv);
    const uint32_t seed=appearanceSeed(p.grain.seed,0);
    for(int32_t v=-1;v<=1;++v)for(int32_t u=-1;u<=1;++u){
        const int32_t x=iu+u,y=iv+v;
        if(p.density<1.f&&analyticRandom(seed,x,y,0)>=p.density)continue;
        const float cx=float(u)+.35f+.3f*analyticRandom(seed,x,y,1)-fu;
        const float cy=float(v)+.35f+.3f*analyticRandom(seed,x,y,2)-fv;
        const float radius=.5f*(p.grain.minDiameter+
            (p.grain.maxDiameter-p.grain.minDiameter)*analyticRandom(seed,x,y,3))/cell;
        const float rv=radius*(p.grain.minAspect+(1.f-p.grain.minAspect)*analyticRandom(seed,x,y,4));
        if(radius<=1e-6f||rv<=1e-6f)continue;
        const float3 q{-cx/radius,-cy/rv,0},d{s.toward.x/radius,s.toward.y/rv,s.toward.z/h};
        const float a=dot(d,d),b=dot(q,d),c=dot(q,q)-1.f,disc=b*b-a*c;
        if(!finite(disc)||disc<0||a<=0)continue;
        const float t=(-b+std::sqrt(disc))/a;
        if(!finite(t)||t<=best.rayCells||t>=s.maxRayCells)continue;
        const float3 l=q+d*t;
        const float3 n=normalize(float3{l.x/radius,l.y/rv,l.z/h});
        if(n.z<0)continue;
        // Use the unblended analytical normal for the footprint estimate;
        // the base footprint is enlarged at glancing hits on the grain.
        const float localFootprint=fp*cell/std::max(.05f,dot(n,s.toward));
        best={true,t,normalize(lerp(float3{0,0,1},n,fade)),fade,x,y,
              {l.x*radius*cell,l.y*rv*cell},localFootprint};
    }
    return best;
}

} // namespace aiverse::render::macro
