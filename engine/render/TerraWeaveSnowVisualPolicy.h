#pragma once
// Derived snow appearance, independent of the authoritative mass/physics.
// Six bounded terrain material buckets (0..5 centimetres); the optical
// conversion caps thickness at 5 cm. Never change substrate height here.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>
#include <cstdint>
#include <span>
#include <vector>

namespace aiverse::terraweave {
inline constexpr uint8_t snowTerrainMaxBucket=5;
inline uint8_t snowTriangleBucket(uint16_t a,uint16_t b,uint16_t c)noexcept{
    const uint32_t sum=uint32_t(a)+b+c;
    return sum?uint8_t(std::min<uint32_t>(snowTerrainMaxBucket,std::max(1u,(sum+1)/3))):0;
}
// Exactly the collision grid diagonal/order: (a,c,b), (a,d,c).
inline bool snowTerrainBuckets(std::span<const uint16_t> depth,uint32_t resolution,
                               std::vector<uint8_t>& out){
    if(resolution<2||resolution>129||depth.size()!=size_t(resolution)*resolution)return false;
    for(auto h:depth)if(h>20000)return false;
    std::vector<uint8_t> next;next.reserve(size_t(resolution-1)*(resolution-1)*2);
    for(uint32_t y=0;y+1<resolution;++y)for(uint32_t x=0;x+1<resolution;++x){
        const size_t a=size_t(y)*resolution+x,b=a+1,d=a+resolution,c=d+1;
        next.push_back(snowTriangleBucket(depth[a],depth[c],depth[b]));
        next.push_back(snowTriangleBucket(depth[a],depth[d],depth[c]));
    }
    out=std::move(next);return true;
}
inline bool snowBuriesGrass(float maximumVerticalMetres,int32_t depthCm,bool windSway)noexcept{
    if(!std::isfinite(maximumVerticalMetres)||maximumVerticalMetres<=0.f||depthCm<=0)return false;
    // Keep an extra conservative 0.25 m for the existing vertex wind bound.
    return float(depthCm)*.01f>=maximumVerticalMetres+(windSway?.25f:0.f);
}
} // namespace aiverse::terraweave
