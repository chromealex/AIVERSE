#pragma once
// How dark the grains of a MACRO surface make each other, up to 3 cells away: engine/fledge/grain_rays.fdg. Nothing else of the scene gives this shade.
#include "MacroAnalytic.h"

namespace nemi::render::macro {
constexpr uint32_t maxMicroShadowCandidates=32;
constexpr float microShadowRangeCells=3.f,microShadowBiasCells=.002f;

struct MicroShadowReceiver {
    float rayCells=0.f; // where on the ray to the eye it is
    bool grainHit=false; // on the grain of this cell
    int32_t cellU=0,cellV=0;
};
struct MicroShadowResult {
    float visibility=1.f;
    uint32_t candidates=0;
    bool complete=true;
};

// Where a ray to the light goes into a grain of radius 1. It may start in it.
bool microShadowGrainEntry(float3 q,float3 d,float limit,uint32_t seed,int32_t u,int32_t v,uint8_t layout,float& entry,float* chord=nullptr) noexcept;

namespace detail {
MicroShadowResult shadeOn(const MaterialProfile& p,const AnalyticSample& s,const MicroShadowReceiver& receiver,float3 light,bool composite,
        float substrateFade,GrainGroundAt at,void* self) noexcept;
}
template<class Anchor>
inline MicroShadowResult evaluateMicroShadow(const MaterialProfile& p,const AnalyticSample& s,
        const MicroShadowReceiver& receiver,float3 light,bool composite,float substrateFade,Anchor&& anchor) {
    using Ground=detail::GroundOf<Anchor>;
    return detail::shadeOn(p,s,receiver,light,composite,substrateFade,
        Ground::normals||(composite&&substrateFade>0.f)?&Ground::at:nullptr,const_cast<void*>(static_cast<const void*>(&anchor)));
}
inline MicroShadowResult evaluateStandaloneMicroShadow(const MaterialProfile& p,const AnalyticSample& s,const MicroShadowReceiver& receiver,float3 light) {
    return detail::shadeOn(p,s,receiver,light,false,0.f,nullptr,nullptr);
}
} // namespace nemi::render::macro
