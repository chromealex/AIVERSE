#pragma once
#include "Math3D.h"
#include "StaticPointShadows.h"
#include "StaticDiffuseField.h"
#include <cstdint>
#include <vector>

namespace nemi::render {
struct PointLight;
// Immutable point lights, binned conservatively in world space (lamp_grid.fdg). No view-dependent selection.
struct StaticLightGrid {
    std::vector<float4> texels;
    float4 origin{}, size{};
    int maxCellLights=0;
    // Runtime relighting without a rebake (light switches, dimmers): indexLights() finds, for every
    // source light, the texel of each radiance record (one per overlapped cell) and keeps the baked
    // radiance; setLightScale() rewrites only those texels (RGB multiplier of the baked radiance, so
    // intensity and tint). Layout, cell lists and baked shadow maps never change, so a light that is
    // scaled to zero keeps its record and its shadow map. Works on built and on cache-decoded grids.
    std::vector<std::vector<uint32_t>> lightRecords;
    std::vector<float3> bakedRadiance;
    size_t indexLights(const std::vector<PointLight>& lights);
    // Returns false for an unknown light or a nonfinite/negative scale. Appends changed texel indices.
    bool setLightScale(size_t light,float3 scale,std::vector<uint32_t>* changed=nullptr);
    // Prepare a fixed-radiance upload copy. Keep the original for later relighting;
    // bind sun=(1,1,1), sky=(0,0,0) afterwards. Point lights remain independently scaled.
    void combineEnvironment(float3 sun,float3 sky);
    void build(const std::vector<PointLight>& lights,float cellSize,const std::vector<StaticPointShadow>* shadows=nullptr,const StaticDiffuseField* diffuse=nullptr);
};
}
