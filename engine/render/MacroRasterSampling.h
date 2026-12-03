#pragma once
// View-wide raster baseline: one existing scene rasterization at integer
// supersampled extent. PRISMA owns colour resolve; never resolve mixed depth.
#include <cstdint>

namespace aiverse::render::macro {

constexpr uint32_t maxRasterSampleExtent=8192;
constexpr uint64_t maxRasterSampleBudget=16ull*1024*1024;

struct RasterSamplingPlan {
    uint32_t outputWidth=0,outputHeight=0,renderWidth=0,renderHeight=0;
    uint32_t samplesPerAxis=1;
    uint64_t sampleCount=0;
    bool budgetLimited=false;
    bool active()const noexcept{return samplesPerAxis>1;}
    bool matches(uint32_t w,uint32_t h,uint32_t ow,uint32_t oh)const noexcept{
        return active()&&w==renderWidth&&h==renderHeight&&ow==outputWidth&&oh==outputHeight;
    }
};

// The chosen integer rate applies to every source pixel, never a partial
// viewport. A budget may reduce 4x4 to 2x2 or native resolution. Native
// rendering remains the fallback even when its size exceeds the MACRO cap.
inline bool planRasterSampling(uint32_t width,uint32_t height,uint32_t rate,
        uint64_t budget,RasterSamplingPlan& out) noexcept {
    if(!width||!height||(rate!=1&&rate!=2&&rate!=4)||budget>maxRasterSampleBudget)
        return false;
    RasterSamplingPlan p;
    p.outputWidth=width;p.outputHeight=height;
    while(rate>1){
        const uint64_t w=uint64_t(width)*rate,h=uint64_t(height)*rate;
        if(w<=maxRasterSampleExtent&&h<=maxRasterSampleExtent&&w*h<=budget)break;
        rate/=2;p.budgetLimited=true;
    }
    p.samplesPerAxis=rate;
    p.renderWidth=width*rate;p.renderHeight=height*rate;
    p.sampleCount=uint64_t(p.renderWidth)*p.renderHeight;
    out=p;return true;
}

inline uint32_t rasterSamplingRateFromString(const char* value) noexcept {
    if(!value||value[0]==0||value[1]!=0)return 1;
    return value[0]=='2'?2u:value[0]=='4'?4u:1u;
}

} // namespace aiverse::render::macro
