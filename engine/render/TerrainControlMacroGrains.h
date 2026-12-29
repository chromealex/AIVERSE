// Native MACRO grain-only palette ABI for the selected terrain chart.
// Grain-only slots and continuous-relief slots share the frame-local U6 ABI.
#pragma once
#include "engine/render/TerrainControlMacroProfiles.h"
#include "engine/render/MacroAnalytic.h"
#include <cstddef>
#include <cmath>

namespace nemi::render {
// Stable cell identity is modulo 2^32, exactly as the canonical MACRO
// unsigned lattice hash. The local phase is in CELL units, never metres.
struct alignas(16) TerrainMacroGrainChart {
    std::array<uint32_t,2> cell{};
    std::array<float,2> phase{};
};
static_assert(sizeof(TerrainMacroGrainChart)==16&&alignof(TerrainMacroGrainChart)==16);

struct alignas(16) TerrainControlMacroGrainGpuUniforms {
    std::array<macro::AnalyticGpuParams,32> slots{};
    std::array<TerrainMacroGrainChart,32> charts{};
};
static_assert(sizeof(TerrainControlMacroGrainGpuUniforms)==4096&&
              alignof(TerrainControlMacroGrainGpuUniforms)==16&&
              offsetof(TerrainControlMacroGrainGpuUniforms,charts)==3584);

// Exact division of integer centimetres by the represented binary32
// cell width: cm / (100 * mantissa * 2^(exponent-24)). Do not compute
// a huge floating quotient then fract() it. Long division preserves the
// integer remainder and the low 32 bits of the quotient on platforms
// where long double == double (including Apple Silicon).
bool splitTerrainMacroGrainAxis(int64_t deltaCm,float cellMetres,uint32_t& cell,float& phase) noexcept;

inline bool packTerrainMacroGrainCharts(TerrainControlMacroGrainGpuUniforms& u,
        const TerrainControlMacroPalette& palette,GeometryClipmapRenderOriginCm origin) noexcept {
    if(origin.x< -kGeometryClipmapLimitCm||origin.x>kGeometryClipmapLimitCm||
       origin.z< -kGeometryClipmapLimitCm||origin.z>kGeometryClipmapLimitCm||
       palette.chartXcm< -kGeometryClipmapLimitCm||palette.chartXcm>kGeometryClipmapLimitCm||
       palette.chartZcm< -kGeometryClipmapLimitCm||palette.chartZcm>kGeometryClipmapLimitCm)return false;
    std::array<TerrainMacroGrainChart,32> charts{};
    for(size_t i=0;i<u.slots.size();++i){
        const auto& p=u.slots[i];
        const bool granular=p.appearance.keys[2]>=3&&p.grain[0]>0.f&&p.grain[3]>0.f&&
            (p.appearance.keys[3]==0||p.pigment[2]==1.f);
        if(!granular)continue;
        if(!splitTerrainMacroGrainAxis(origin.x-palette.chartXcm,p.grain[0],charts[i].cell[0],charts[i].phase[0])||
           !splitTerrainMacroGrainAxis(origin.z-palette.chartZcm,p.grain[0],charts[i].cell[1],charts[i].phase[1]))return false;
    }
    u.charts=charts;return true;
}

// An absent/zero grain record is ordinary terrain. A baked relief tile
// needs the canonical composite-height solver, not the grain-only solver.
// A displaced base also requires a residual-frequency contract first.
// U5 still owns the coarse chart appearance; analytic grains use split U6 chart identity.
inline std::optional<TerrainControlMacroGrainGpuUniforms> packTerrainControlMacroGrains(
        const TerrainControlMacroPalette& palette,uint8_t detailCap,bool baseDisplaced,
        float3 towardCamera,bool orthographic,bool depthZeroToOne,GeometryClipmapRenderOriginCm origin={}) {
    if(detailCap!=3||baseDisplaced||
       palette.chartXcm< -kGeometryClipmapLimitCm||palette.chartXcm>kGeometryClipmapLimitCm||
       palette.chartZcm< -kGeometryClipmapLimitCm||palette.chartZcm>kGeometryClipmapLimitCm)return {};
    TerrainControlMacroGrainGpuUniforms u;
    bool any=false;
    for(size_t i=0;i<u.slots.size();++i)if(palette.slots[i]){
        const auto& s=*palette.slots[i];
        if(!s.domainKey||s.relief||s.profile.grain.layoutVersion!=1||
           s.profile.grain.microShadowStrength>0.f||macro::coatingAuthored(s.profile.coating))continue;
        macro::AnalyticGpuParams p;
        if(!macro::packAnalyticGpu(s.profile,towardCamera,orthographic,depthZeroToOne,p))continue;
        // The shader chart is fixed world X/Z in metres rather than wrapped
        // material UV. Keep the canonical grain seed, extent and density.
        p.appearance.metric[0]=p.appearance.metric[1]=1.f;
        u.slots[i]=p;any=true;
    }
    if(!any||!packTerrainMacroGrainCharts(u,palette,origin))return {};
    return u;
}
// Match model MACRO demand policy: continuous height requests 2x2;
// grain-only Macro3 can request 4x4. A combined publication takes the
// maximum, but the shared planner still owns budget downgrade.
inline uint32_t terrainControlMacroTileRate(const TerrainControlMacroGrainGpuUniforms& u) {
    uint32_t rate=0;
    for(const auto& p:u.slots){
        if(p.appearance.keys[3]!=0&&p.pigment[2]==1.f&&
           p.appearance.keys[2]>=3&&p.grain[0]>0.f&&p.grain[3]>0.f)return 4u;
        if(p.appearance.keys[3]!=0&&p.appearance.keys[2]>=2&&p.grain[3]>0.f)
            rate=std::max(rate,2u);
        else if(p.appearance.keys[3]==0&&p.appearance.keys[2]>=3&&p.grain[0]>0.f&&p.grain[3]>0.f)
            return 4u;
    }
    return rate;
}
} // namespace nemi::render
