// Shared render-only homogeneous clip rejection. Invalid/ambiguous inputs
// retain geometry; reject only when every corner is outside one plane.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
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
} // namespace aiverse::render
