#pragma once
// Current-frame spatial fade only. The true viewport border is not a
// tile seam. Every internal tile border has zero refinement weight.
#include <algorithm>
#include <cstdint>

namespace aiverse::render::macro {
constexpr uint32_t maxTileFeatherPixels=8;
constexpr uint32_t defaultTileFeatherPixels=4;

inline float tileFeatherWeight(uint32_t w,uint32_t h,uint32_t x,uint32_t y,
        uint32_t tw,uint32_t th,uint32_t localPixel,uint32_t radius) noexcept {
    if(!w||!h||!tw||!th||tw>32||th>32||x>=w||y>=h||
       tw>w-x||th>h-y||localPixel>=tw*th||radius>maxTileFeatherPixels)return 0.f;
    if(!radius)return 1.f;
    const uint32_t lx=localPixel%tw,ly=localPixel/tw;
    uint32_t d=radius;
    if(x)d=std::min(d,lx);
    if(y)d=std::min(d,ly);
    if(tw<w-x)d=std::min(d,tw-1u-lx);
    if(th<h-y)d=std::min(d,th-1u-ly);
    const float t=float(d)/float(radius);
    return t*t*(3.f-2.f*t);
}
} // namespace aiverse::render::macro
