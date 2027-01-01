#pragma once
#include "engine/render/MacroAppearanceShared.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace nemi::render {
// XY contain the low 32 bits of the signed noise cell. ZW are unsigned
// Q0.32 fractions. Doubling a packed axis transports its global cell
// and origin phase to each finer octave without adding large floats.
using TerrainAppearanceOrigin = std::array<uint32_t,4>;

void splitTerrainAppearanceAxis(int64_t numeratorCm,uint32_t divisor,float scale,uint32_t& cell,uint32_t& fraction);

inline std::array<TerrainAppearanceOrigin,4> terrainAppearanceOrigins(
        int64_t xcm,int64_t zcm,const macro::AppearanceGpuParams& a) {
    const auto pattern=macro::AppearancePattern((a.keys[1]>>8u)&255u);
    const auto axes=macro::appearanceAxisScale(pattern);
    const auto make=[](int64_t x,int64_t z,unsigned du,unsigned dv,float scale){
        TerrainAppearanceOrigin out{};
        splitTerrainAppearanceAxis(x,du,scale,out[0],out[2]);
        splitTerrainAppearanceAxis(z,dv,scale,out[1],out[3]);
        return out;
    };
    const float coarse=a.metric[2];
    const unsigned du=unsigned(1./axes.u),dv=unsigned(1./axes.v);
    const auto plain=make(xcm,zcm,du,dv,coarse);
    if(pattern!=macro::AppearancePattern::SedimentLight&&pattern!=macro::AppearancePattern::SedimentDark)
        return {plain,plain,plain,plain};
    const int bands=int(a.keys[1]&255u);
    const float fine=std::min(coarse,std::max(std::ldexp(coarse,1-bands),a.metric[3]*32.f));
    // The sediment lattice bases are (4/5,3/5) and (7/25,-24/25).
    return {plain,make(4*xcm+3*zcm,-3*xcm+4*zcm,5,5,coarse),
        make(7*xcm-24*zcm,24*xcm+7*zcm,25,25,coarse),make(xcm,zcm,1,1,fine)};
}
}
