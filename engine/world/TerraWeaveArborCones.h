// Seed-cone placement on existing woody shoots, tree-local centimetres.
#pragma once
#include "TerraWeaveArborShoots.h"

namespace aiverse::terraweave {
struct ArborSeedCone {
    uint64_t id;
    uint32_t ownerShoot;
    float station;
    ArborShootVector rootCm,axis;
    float lengthCm,radiusCm;
    uint32_t scaleCount;
};

inline std::vector<ArborSeedCone> buildArborSeedCones(const ArborShootLayout& crown,const TreePreset& preset,
                                                      const PlantEnvironment& environment={}) {
    using namespace arbor_detail;
    const bool spruce=preset.name=="spruce",pine=preset.name=="pine",fir=preset.name=="fir",larch=preset.name=="larch";
    if ((!spruce&&!pine&&!fir&&!larch)||crown.shoots.empty()) return {};
    // Age is a presentation fraction of this species' maturity interval.
    if(environment.matureTicks && environment.ageTicks<environment.matureTicks/3)return {};
    std::vector<uint32_t> candidates;
    float top=0;
    for(const auto& shoot:crown.shoots) top=std::max(top,shoot.tipCm.y);
    for(uint32_t i=0;i<crown.shoots.size();++i) {
        const auto& s=crown.shoots[i];
        if(s.parentShoot<0 || s.tipCm.y<top*(fir?.65f:.43f))continue;
        const auto span=s.tipCm-s.baseCm;
        if(larch && shootDot(span,span)>1.65f*1.65f)continue;
        candidates.push_back(i);
    }
    const auto rank=[&](uint32_t i){return detail::mix64(crown.shoots[i].id^0x97be6312daba3bc5ULL);};
    std::sort(candidates.begin(),candidates.end(),[&](uint32_t a,uint32_t b){return rank(a)<rank(b);});
    candidates.resize(std::min<size_t>(candidates.size(),fir?16u:24u));
    std::vector<ArborSeedCone> result;
    for(uint32_t i:candidates){
        const auto& s=crown.shoots[i];const uint64_t id=rank(i);
        const float u=.74f+.22f*shootUnit(id,1);
        const auto twig=normalize(s.tipCm-s.midCm);
        const float vertical=spruce?-1.f:pine?-.72f:1.f;
        const auto axis=normalize(V3{twig.x*(pine?.68f:.16f),vertical,twig.z*(pine?.68f:.16f)});
        const float size=shootUnit(id,2),width=shootUnit(id,3);
        const float length=spruce?10.f+size*5.f:fir?10.f+size*4.f:pine?2.8f+size*2.f:2.5f+size*1.6f;
        const float radius=spruce?1.55f+width*.50f:fir?1.65f+width*.65f:pine?1.1f+width*.55f:.85f+width*.36f;
        const unsigned scales=(spruce?95u:fir?120u:pine?48u:25u)+unsigned(shootUnit(id,4)*(larch?10.f:16.f));
        result.push_back({id,i,u,arborShootPoint(s,u),axis,length,radius,scales});
    }
    return result;
}
} // namespace aiverse::terraweave
