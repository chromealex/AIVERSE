#pragma once
#include <cmath>
#include <cstdint>
#include <string>
namespace aiverse::fx {
// Future births only. Absolute values, independent of render appearance.
// No program replacement, burst replay, RNG or scheduler reset.
struct LiveGraphEmission {
    float burstsPerSecond=0,particleLifetime=1,particleSpeed=1;
    friend bool operator==(const LiveGraphEmission&,const LiveGraphEmission&)=default;
    bool valid()const noexcept {
        return std::isfinite(burstsPerSecond)&&burstsPerSecond>=0&&burstsPerSecond<=120&&
            std::isfinite(particleLifetime)&&particleLifetime>=.01f&&particleLifetime<=60.f&&
            std::isfinite(particleSpeed)&&particleSpeed>=0&&particleSpeed<=500.f;
    }
};
struct LiveGraphEmissionTarget {
    uint64_t publication=0,version=0;
    LiveGraphEmission value{};
    std::string name;
};
} // namespace aiverse::fx
