// Native MACRO grain-only palette ABI for the selected terrain chart.
// Grain-only slots and continuous-relief slots share the frame-local U6 ABI.
#pragma once
#include "engine/render/TerrainControlMacroProfiles.h"
#include "engine/render/MacroAnalytic.h"

namespace aiverse::render {
struct alignas(16) TerrainControlMacroGrainGpuUniforms {
    std::array<macro::AnalyticGpuParams,32> slots{};
};
static_assert(sizeof(TerrainControlMacroGrainGpuUniforms)==3584&&
              alignof(TerrainControlMacroGrainGpuUniforms)==16);

// An absent/zero grain record is ordinary terrain. A baked relief tile
// needs the canonical composite-height solver, not the grain-only solver.
// A displaced base also requires a residual-frequency contract first.
// The caller supplies the same fixed chart offset in the existing U5.
inline std::optional<TerrainControlMacroGrainGpuUniforms> packTerrainControlMacroGrains(
        const TerrainControlMacroPalette& palette,uint8_t detailCap,bool baseDisplaced,
        float3 towardCamera,bool orthographic,bool depthZeroToOne) {
    if(detailCap!=3||baseDisplaced||
       palette.chartXcm< -kGeometryClipmapLimitCm||palette.chartXcm>kGeometryClipmapLimitCm||
       palette.chartZcm< -kGeometryClipmapLimitCm||palette.chartZcm>kGeometryClipmapLimitCm)return {};
    TerrainControlMacroGrainGpuUniforms u;
    bool any=false;
    for(size_t i=0;i<u.slots.size();++i)if(palette.slots[i]){
        const auto& s=*palette.slots[i];
        if(!s.domainKey||s.relief)continue;
        macro::AnalyticGpuParams p;
        if(!macro::packAnalyticGpu(s.profile,towardCamera,orthographic,depthZeroToOne,p))continue;
        // The shader chart is fixed world X/Z in metres rather than wrapped
        // material UV. Keep the canonical grain seed, extent and density.
        p.appearance.metric[0]=p.appearance.metric[1]=1.f;
        u.slots[i]=p;any=true;
    }
    if(!any)return {};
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
} // namespace aiverse::render
