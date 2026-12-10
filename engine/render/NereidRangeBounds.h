// Mesh-local NEREID range bounds and conservative per-view rejection.
#pragma once
#include "ConservativeClipAabb.h"
#include "Math3D.h"
#include <limits>
namespace aiverse::render {
struct NereidRangeBounds {
    float3 lo{},hi{};
    bool valid=false;
};
inline bool nereidRangeVisible(const NereidRangeBounds& bounds,
        const mat4& model,const mat4& vp,bool zeroToOne) {
    if(!bounds.valid)return true;
    // Resident ocean vertices use a translation only. Keep arbitrary
    // external model transforms rather than guessing GPU bounds.
    for(int r=0;r<4;++r)for(int c=0;c<4;++c) {
        const float v=model.at(r,c);
        if(!std::isfinite(v))return true;
        if(c==3&&r<3)continue;
        if(v!=(r==c?1.f:0.f))return true;
    }
    const float lower[3]={bounds.lo.x,bounds.lo.y,bounds.lo.z};
    const float upper[3]={bounds.hi.x,bounds.hi.y,bounds.hi.z};
    double axes[3][2]{};
    for(int i=0;i<3;++i) {
        if(!std::isfinite(lower[i])||!std::isfinite(upper[i])||
           lower[i]>upper[i])return true;
        const float a=lower[i]+model.at(i,3),b=upper[i]+model.at(i,3);
        if(!std::isfinite(a)||!std::isfinite(b))return true;
        // Match GPU float translation and expand by one float ULP.
        axes[i][0]=std::nextafter(a,-std::numeric_limits<float>::infinity());
        axes[i][1]=std::nextafter(b,std::numeric_limits<float>::infinity());
    }
    return conservativeClipAabbVisible(axes[0],axes[1],axes[2],vp.m,zeroToOne);
}
} // namespace aiverse::render
