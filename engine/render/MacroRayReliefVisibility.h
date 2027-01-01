#pragma once
// Rays of light that meet a triangle with heights of a picture, and with grains on them: engine/fledge/relief_rays.fdg. The tile is the one from the import,
// which says nothing about the heights on the graphics card.
#include "MacroComposite.h"
#include "MacroRayGrainVisibility.h"
#include <memory>

namespace nemi::render::macro {
enum class RayReliefMode : uint8_t { Continuous, Composite };
struct RayReliefSource {
    MaterialProfile material;
    std::shared_ptr<const NormalHeightTile> tile;
    RayReliefMode mode=RayReliefMode::Continuous;
};
constexpr uint32_t kRayReliefMaxCells=64;

// Looks at each height and normal: once for a material, not for a ray.
bool validRayReliefSource(const RayReliefSource& source) noexcept;
inline float rayReliefPadding(const RayReliefSource& source)noexcept {return 2.f*source.material.maxDisplacementMetres;}
bool rayReliefAxes(const GiGpuBvhTri& t,const std::array<float2,3>& uv,const RayReliefSource& source,RayGrainAxes& axes)noexcept;
inline bool rayReliefChartValid(const GiGpuBvhTri& t,const std::array<float2,3>& uv,const RayReliefSource& source)noexcept{
    RayGrainAxes axes;return rayReliefAxes(t,uv,source,axes);
}
// UV is on the picture, where a repeat is 1, not in metres as for grains alone.
float rayReliefDistance(const GiGpuBvhTri& t,const std::array<float2,3>& uv,const RayReliefSource& source,float3 direction,float u,float v,
        float baseHit,float limit,float2 cone) noexcept;
} // namespace nemi::render::macro
