// Shared render-only homogeneous clip rejection. Invalid/ambiguous inputs
// retain geometry; reject only when every corner is outside one plane.
#pragma once
#include "Math3D.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
namespace aiverse::render {
inline bool conservativeClipAabbVisible(const double (&xs)[2],
        const double (&ys)[2],const double (&zs)[2],const float* vp,
        bool zeroToOne) {
    if(xs[0]>xs[1]||ys[0]>ys[1]||zs[0]>zs[1])return true;
    std::array<bool,6> allOutside{true,true,true,true,true,true};
    for(double x:xs)for(double y:ys)for(double z:zs) {
        const double p[4]={x,y,z,1.0};
        double clip[4]{},scale=1.0;
        for(unsigned row=0;row<4;++row)for(unsigned col=0;col<4;++col) {
            const double term=double(vp[col*4+row])*p[col];
            clip[row]+=term;scale+=std::abs(term);
        }
        if(!std::isfinite(scale))return true;
        const double eps=scale*2e-6+1e-5;
        const double w=clip[3];
        const double dist[6]={w+clip[0],w-clip[0],w+clip[1],w-clip[1],
                              zeroToOne?clip[2]:w+clip[2],w-clip[2]};
        for(size_t i=0;i<6;++i)allOutside[i]=allOutside[i]&&dist[i]<-eps;
    }
    return std::none_of(allOutside.begin(),allOutside.end(),[](bool v){return v;});
}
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
