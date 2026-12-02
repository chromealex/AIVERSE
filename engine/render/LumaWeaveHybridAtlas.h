#pragma once
#include <array>
#include <cstdint>
#include <optional>

namespace aiverse::render::hybrid {
struct AtlasLevel {
    uint32_t width{}, height{}, offsetY{}, groupsX{}, groupsY{};
};
struct AtlasLayout {
    std::array<AtlasLevel,15> levels{};
    uint32_t count{}, width{}, height{};
    uint64_t bytes{};
};
// RG32F, explicit ceil-sized levels packed vertically.
// Returns no plan when device dimensions or memory budget cannot admit it.
inline std::optional<AtlasLayout> planAtlas(uint32_t w,uint32_t h,
    uint32_t maxTextureSize,uint64_t maxBytes) noexcept {
    if(!w||!h||w>16384||h>16384||w>maxTextureSize||h>maxTextureSize)
        return std::nullopt;
    AtlasLayout p{};
    p.width=w;
    for(;;) {
        if(p.count==p.levels.size() || h>maxTextureSize-p.height)
            return std::nullopt;
        p.levels[p.count++]={w,h,p.height,(w+7)/8,(h+7)/8};
        p.height+=h;
        if(w==1&&h==1) break;
        w=(w+1)/2; h=(h+1)/2;
    }
    p.bytes=uint64_t(p.width)*p.height*8;
    if(p.bytes>maxBytes) return std::nullopt;
    return p;
}
struct ViewResourceKey {
    uint64_t world{}, camera{}, deviceGeneration{};
    uint32_t width{},height{};
    bool reversedZ{};
    bool operator==(const ViewResourceKey& b) const noexcept {
        return world==b.world && camera==b.camera &&
            deviceGeneration==b.deviceGeneration && width==b.width &&
            height==b.height && reversedZ==b.reversedZ;
    }
};
}
