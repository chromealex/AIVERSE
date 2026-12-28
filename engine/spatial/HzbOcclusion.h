#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::spatial {

// Hierarchical-Z (HZB) occlusion, owned by SPATIUM (stage 41). One algorithm,
// three consumers: the CPU reference below, the storage-buffer GPU path in
// GpuHzbOcclusion.h, and the renderer's texture-based two-pass occlusion,
// which only supplies texture access and draw partitioning. Both use
// engine/compute/shaders/hidden_box.fdg.
//
// Depth is [0,1] with 1 = far (not reversed). A pyramid texel stores the
// FARTHEST depth of its footprint; a box is hidden only if its nearest
// projected depth is behind every covering texel by more than kHzbBias.
// Anything uncertain (clip crossing, NaN, too-large footprint) is visible.
//
// Conventions match the two renderer pyramids:
//  - HzbConvention::metalTiled(): level 0 is the depth reduced 4x4, every
//    level reduces 4x4, clip z in [0,w], NDC y up -> texel y down.
//  - HzbConvention::halving(): level 0 is the full-resolution depth, every
//    level reduces 2x2, GL clip (|xyz| < w), xyz*0.5+0.5.
struct HzbConvention {
    uint32_t baseShift=0,levelShift=1,refineSpan=1,maxSpan=3;
    bool zeroToOneClip=false;
    static constexpr HzbConvention metalTiled(){return {2,2,11,11,true};}
    static constexpr HzbConvention halving(){return {0,1,1,3,false};}
    bool valid()const{return baseShift<=4&&levelShift>=1&&levelShift<=4&&refineSpan<=maxSpan&&maxSpan<=64;}
};
inline constexpr float kHzbBias=0.0001f;
inline constexpr uint32_t kHzbMaxLevels=16;

struct HzbPyramid {
    uint32_t sourceWidth=0,sourceHeight=0;
    HzbConvention convention{};
    std::vector<uint32_t> width,height;
    std::vector<std::vector<float>> levels;
    uint32_t levelCount()const{return uint32_t(levels.size());}
    float at(uint32_t level,uint32_t x,uint32_t y)const{return levels[level][size_t(y)*width[level]+x];}
};
inline float hzbSanitize(float z){return std::isfinite(z)&&z>=0.f&&z<=1.f?z:1.f;}
// Builds `maxLevels` levels (fewer if the top reaches 1x1). Level sizes use
// ceil division by the block size, as the GPU builders do.
inline HzbPyramid buildHzbPyramid(std::span<const float> depth,uint32_t w,uint32_t h,
                                  HzbConvention c,uint32_t maxLevels){
    HzbPyramid p;
    if(!c.valid()||!w||!h||depth.size()!=size_t(w)*h||!maxLevels||maxLevels>kHzbMaxLevels)return p;
    p.sourceWidth=w;p.sourceHeight=h;p.convention=c;
    uint32_t sw=w,sh=h;const float* src=depth.data();bool first=true;
    for(uint32_t l=0;l<maxLevels;++l){
        const uint32_t shift=first?c.baseShift:c.levelShift,block=1u<<shift;
        const uint32_t dw=(sw+block-1)>>shift,dh=(sh+block-1)>>shift;
        std::vector<float> out(size_t(dw)*dh);
        for(uint32_t y=0;y<dh;++y)for(uint32_t x=0;x<dw;++x){
            float farthest=0;
            for(uint32_t j=0;j<block;++j)for(uint32_t i=0;i<block;++i){
                const uint32_t qx=x*block+i,qy=y*block+j;
                if(qx>=sw||qy>=sh)continue;
                const float z=src[size_t(qy)*sw+qx];
                farthest=std::max(farthest,first?hzbSanitize(z):z);
            }
            out[size_t(y)*dw+x]=farthest;
        }
        p.width.push_back(dw);p.height.push_back(dh);p.levels.push_back(std::move(out));
        src=p.levels.back().data();sw=dw;sh=dh;first=false;
        if(dw==1&&dh==1)break;
    }
    return p;
}
// m: column-major clip-from-object matrix (m[col*4+row]). CPU reference of
// the shader test; float rounding (FMA, division) may differ on hardware, so
// parity tests use exactly representable inputs.
inline bool hzbBoxHidden(const HzbPyramid& p,const std::array<float,16>& m,
                         const std::array<float,3>& low,const std::array<float,3>& high){
    const auto& c=p.convention;
    if(p.levels.empty())return false;
    for(int i=0;i<3;++i)if(!std::isfinite(low[i])||!std::isfinite(high[i])||low[i]>high[i])return false;
    float lo[2]={1,1},hi[2]={0,0},nearest=1;
    for(int k=0;k<8;++k){
        const float v[4]={(k&1)?high[0]:low[0],(k&2)?high[1]:low[1],(k&4)?high[2]:low[2],1};
        float q[4];
        for(int r=0;r<4;++r)q[r]=m[r]*v[0]+m[4+r]*v[1]+m[8+r]*v[2]+m[12+r]*v[3];
        for(float x:q)if(!std::isfinite(x))return false;
        float u,t,z;
        if(c.zeroToOneClip){
            if(q[3]<=1e-5f||q[2]<=0||q[2]>=q[3]||std::fabs(q[0])>q[3]||std::fabs(q[1])>q[3])return false;
            u=q[0]/q[3]*.5f+.5f;t=q[1]/q[3]*-.5f+.5f;z=q[2]/q[3];
        }else{
            if(q[3]<=1e-5f||std::fabs(q[0])>=q[3]||std::fabs(q[1])>=q[3]||std::fabs(q[2])>=q[3])return false;
            u=q[0]/q[3]*.5f+.5f;t=q[1]/q[3]*.5f+.5f;z=q[2]/q[3]*.5f+.5f;
        }
        lo[0]=std::min(lo[0],u);lo[1]=std::min(lo[1],t);hi[0]=std::max(hi[0],u);hi[1]=std::max(hi[1],t);
        nearest=std::min(nearest,z);
    }
    const int64_t size[2]={p.sourceWidth,p.sourceHeight};
    int64_t a[2],b[2];
    for(int i=0;i<2;++i){
        a[i]=std::max<int64_t>(int64_t(std::floor(lo[i]*float(size[i])))-1,0);
        b[i]=std::min<int64_t>(int64_t(std::ceil(hi[i]*float(size[i])))+1,size[i]-1);
        a[i]>>=c.baseShift;b[i]>>=c.baseShift;
    }
    uint32_t level=0;
    auto wide=[&](uint32_t span){return b[0]-a[0]>int64_t(span)||b[1]-a[1]>int64_t(span);};
    while(level+1<p.levelCount()&&wide(c.refineSpan)){for(int i=0;i<2;++i){a[i]>>=c.levelShift;b[i]>>=c.levelShift;}++level;}
    if(wide(c.maxSpan))return false;
    for(int64_t y=a[1];y<=b[1];++y)for(int64_t x=a[0];x<=b[0];++x){
        if(uint64_t(x)>=p.width[level]||uint64_t(y)>=p.height[level])return false;
        if(!(nearest>p.at(level,uint32_t(x),uint32_t(y))+kHzbBias))return false;
    }
    return true;
}

} // namespace nemi::spatial
