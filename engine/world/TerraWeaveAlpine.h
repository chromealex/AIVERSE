// Opt-in native alpine height source. Integer world-space samples, no project solver.
#pragma once
#include "engine/world/TerraWeave.h"
#include "engine/core/Fixed.h"
namespace nemi::terraweave {
enum class AlpineMorphology : uint8_t { LegacyCone=0, RidgedMassif=1, CraggedMassif=2 };
struct AlpinePeak {
    int64_t xCm=0,zCm=0;
    int32_t radiusXcm=10000,radiusZcm=16000,heightCm=12000;
    int32_t shearPermille=0;
    AlpineMorphology morphology=AlpineMorphology::LegacyCone; // old seeds stay exact
};
inline int32_t alpineHeightCm(const TerrainSettings& terrain,
        const std::vector<AlpinePeak>& peaks,int64_t x,int64_t z,
        int32_t valleyHalfWidthCm=0,int32_t valleyBlendCm=10000) {
    detail::checkExtent(x,z,0,"Terra alpine sample");
    if(peaks.size()>32)throw std::length_error("Terra alpine peak budget");
    auto fault=fledge::MountainFault::None;
    const int32_t height=fledge::mountainHeight(terrain,peaks,x,z,valleyHalfWidthCm,valleyBlendCm,fault);
    if(fault==fledge::MountainFault::Mountain)throw std::invalid_argument("Terra alpine profile");
    if(fault==fledge::MountainFault::Valley)throw std::invalid_argument("Terra alpine valley");
    if(fault==fledge::MountainFault::Terrain)throw std::invalid_argument("TerraWeave terrain settings");
    return height;
}
} // namespace nemi::terraweave
