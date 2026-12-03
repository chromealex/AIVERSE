#pragma once
// Shared bounded far-appearance approximation for an existing snow coating.
// This is optical opacity, not snow mass, geometry, or a microgeometry replay.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aiverse::render::macro {
inline constexpr float snowOpticalTintR=.86f,snowOpticalTintG=.90f,snowOpticalTintB=.94f;
inline float snowCoatingOpticalWeight(float coverage,float thicknessMetres)noexcept{
    if(!std::isfinite(coverage)||!std::isfinite(thicknessMetres)||coverage<=0.f||thicknessMetres<=0.f)return 0.f;
    return std::min(coverage,1.f)*(1.f-std::exp(-900.f*std::min(thicknessMetres,.05f)));
}
inline uint8_t snowOpticalByte(float weight)noexcept{
    if(!std::isfinite(weight)||weight<=0.f)return 0;
    return uint8_t(std::min(weight,1.f)*255.f+.5f);
}
// Match the mean of the three normalized UByte4N vertex alpha values.
// GI is diffuse per triangle; raster shading interpolates the vertex values.
inline float snowTriangleOpticalWeight(uint8_t a,uint8_t b,uint8_t c)noexcept{
    return float(uint32_t(a)+uint32_t(b)+uint32_t(c))/765.f;
}
inline float snowOpticalBlend(float base,float tint,float weight)noexcept{
    return base+(tint-base)*weight;
}
} // namespace aiverse::render::macro
