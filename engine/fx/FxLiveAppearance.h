#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace aiverse::fx {
// Presentation multipliers only. No particle, instance, emitter clock,
// collision, or definition mutation. Values are absolute multipliers.
struct LiveFxAppearance {
    std::array<float,4> tint{1,1,1,1};
    float size=1;
    friend bool operator==(const LiveFxAppearance&,const LiveFxAppearance&)=default;
    bool valid()const noexcept {
        for(float c:tint)if(!std::isfinite(c)||c<0||c>1)return false;
        return std::isfinite(size)&&size>=0.25f&&size<=4.f;
    }
};
struct LiveFxTarget {
    int effect=-1;
    std::uint64_t publication=0,version=0;
    LiveFxAppearance appearance;
    std::uint32_t particles=0;
    std::string name;
};
} // namespace aiverse::fx
