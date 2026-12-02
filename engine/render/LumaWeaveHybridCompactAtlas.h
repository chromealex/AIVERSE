#pragma once
#include "LumaWeaveHybridAtlas.h"
#include <algorithm>
namespace aiverse::render::hybrid {
struct CompactLevel { uint32_t x{},y{},width{},height{}; };
struct CompactAtlas {
    std::array<CompactLevel,15> levels{};
    uint32_t count{},width{},height{};
    uint64_t bytes{};
};
// Base level on top, level 1 below left, remaining levels stacked
// in a column to its right. Narrow images use vertical packing.
inline std::optional<CompactAtlas> planCompactAtlas(uint32_t w,uint32_t h,
    uint32_t limit,uint64_t budget) noexcept {
    if(!w||!h||w>16384||h>16384||w>limit||h>limit) return {};
    CompactAtlas p{};
    p.width=w;p.height=h;
    uint32_t lw=w,lh=h,rightY=h,firstWidth=0;
    for(uint32_t i=0;;++i) {
        if(i>=p.levels.size()) return {};
        uint32_t x=0,y=0;
        if(i==1){y=h;firstWidth=lw;rightY=h;}
        if(i>=2){
            if(firstWidth+lw<=w){x=firstWidth;y=rightY;rightY+=lh;}
            else {y=p.height;rightY=y+lh;}
        }
        if(x+lw>limit||y+lh>limit) return {};
        p.levels[i]={x,y,lw,lh};
        p.count=i+1;p.height=std::max(p.height,y+lh);
        if(lw==1&&lh==1) break;
        lw=(lw+1)/2;lh=(lh+1)/2;
    }
    p.bytes=uint64_t(p.width)*p.height*8;
    if(p.bytes>budget) return {};
    return p;
}
}
