#pragma once
// MACRO screen-scale admission for the existing native material permutations.
// No new geometry, resource allocation, persistent IDs or camera state.
#include "MacroAnalytic.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace aiverse::render::macro {
constexpr uint8_t screenDetailColour=1u,screenDetailHeight=2u,screenDetailGrains=4u;
constexpr uint8_t screenDetailAll=screenDetailColour|screenDetailHeight|screenDetailGrains;

// Upper estimate of screen pixels per WORLD metre over an affine source
// primitive's bounds. For perspective, bound each projection derivative
// |d(x/w)| <= (|grad x| + max|x/w|*|grad w|)/min(w).
// Positive homogeneous w makes the extrema of x/w and y/w occur at the
// corners. Invalid/eye-crossing bounds retain the authored detail instead
// of accidentally suppressing a close surface. A margin covers the shader's
// local metric tolerance and ordinary float transform roundoff.
inline double projectedDetailPixelsPerMetre(const mat4& viewProjection,const mat4& world,
        float3 lo,float3 hi,int width,int height) noexcept {
    constexpr double unknown=std::numeric_limits<double>::infinity();
    if(width<=0||height<=0)return unknown;
    for(float v:viewProjection.m)if(!std::isfinite(v))return unknown;
    for(float v:world.m)if(!std::isfinite(v))return unknown;
    if(world.at(3,0)!=0||world.at(3,1)!=0||world.at(3,2)!=0||world.at(3,3)!=1)return unknown;
    const auto finite=[](float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);};
    if(!finite(lo)||!finite(hi)||lo.x>hi.x||lo.y>hi.y||lo.z>hi.z)return unknown;
    const auto rowNorm=[&](int row){
        return std::hypot(double(viewProjection.at(row,0)),
            double(viewProjection.at(row,1)),double(viewProjection.at(row,2)));
    };
    const double rw=rowNorm(3);
    const auto bound=[&](double minW,double nx,double ny) {
        if(!(minW>1e-8))return unknown;
        const double px=.5*width*(rowNorm(0)+nx*rw)/minW;
        const double py=.5*height*(rowNorm(1)+ny*rw)/minW;
        const double upper=1.05*std::max(px,py);
        return std::isfinite(upper)&&upper>0?upper:unknown;
    };
    if(rw==0.)return bound(viewProjection.at(3,3),0.,0.);
    double minW=unknown,nx=0.,ny=0.;
    for(unsigned corner=0;corner<8;++corner){
        const double v[4]={corner&1u?hi.x:lo.x,corner&2u?hi.y:lo.y,
                           corner&4u?hi.z:lo.z,1.};
        double pos[4]{},q[4]{};
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)pos[r]+=double(world.at(r,c))*v[c];
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)q[r]+=double(viewProjection.at(r,c))*pos[c];
        if(!std::isfinite(q[0])||!std::isfinite(q[1])||!std::isfinite(q[3])||q[3]<=1e-8)
            return unknown;
        minW=std::min(minW,q[3]);
        nx=std::max(nx,std::abs(q[0]/q[3]));
        ny=std::max(ny,std::abs(q[1]/q[3]));
    }
    return bound(minW,nx,ny);
}

// Screen scale is a work-admission estimate, not the fragment footprint.
// Thresholds match the zero-contribution side of the actual shader filters:
// colour band >2 px, continuous chart pitch >1 px, grain diameter >2 px.
// The existing derivative filters still fade each actual sample smoothly.
// A caller opting in certifies the authored world-metric UV chart. Unknown
// projected scale or height extent retains that possible route; native
// resource/physical-chart/shader admission still decides what can draw.
inline uint8_t projectedDetailMask(const MaterialProfile& p,double pixelsPerMetre,
        int heightWidth,int heightHeight) noexcept {
    if(p.mode==MaterialMode::Off||!validMaterialProfile(p))return 0;
    const bool unknown=!std::isfinite(pixelsPerMetre)||pixelsPerMetre<=0.;
    const auto visible=[&](double metres,double pixels){return unknown||metres*pixelsPerMetre>pixels;};
    uint8_t mask=0;
    // Coating mean appearance must persist when its patches become unresolved.
    const bool sediment=p.appearance.pattern==AppearancePattern::SedimentLight||p.appearance.pattern==AppearancePattern::SedimentDark;
    const bool tileVisible=sediment&&visible(std::max(p.tileMetresU,p.tileMetresV),1.);
    if(coatingEnabled(p)||(appearanceEnabled(p)&&(visible(p.appearance.firstScaleMetres,2.)||tileVisible)))mask|=screenDetailColour;
    if(heightReliefProfileEnabled(p)&&(heightWidth<2||heightHeight<2||
       visible(std::min(double(p.tileMetresU)/heightWidth,double(p.tileMetresV)/heightHeight),1.)))
        mask|=screenDetailHeight;
    if(analyticSurfaceEnabled(p)&&visible(grainMaximumTransverseMetres(p.grain),p.grain.layoutVersion==10?.45:2.))mask|=screenDetailGrains;
    return mask;
}

// A GPU ICB material may intentionally reach Base during auto retreat.
// This differs from a shader/resource failure that unexpectedly returns
// Base while an authored detail route is still requested.
constexpr bool gpuIcbScreenModeAllowed(bool fused,bool automatic,uint8_t mask,uint8_t mode) noexcept {
    if(mode>4)return false;
    if(!fused)return mode==0;
    if(!mode)return automatic&&!(mask&screenDetailAll);
    const uint8_t required=mode==1?screenDetailColour:mode==2?screenDetailGrains:
        mode==3?screenDetailHeight:uint8_t(screenDetailHeight|screenDetailGrains);
    return (mask&required)==required;
}

// Renderer permutation numbering is historical and is NOT tier order.
constexpr uint8_t logicalScreenDetail(uint8_t permutation) noexcept {
    return permutation==3?2u:(permutation==2||permutation==4)?3u:permutation==1?1u:0u;
}
} // namespace aiverse::render::macro
