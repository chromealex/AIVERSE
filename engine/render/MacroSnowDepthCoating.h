#pragma once
// Shared optical conversion from a validated physical depth. Geometry
// consumers never need to invent an SWE value just to set appearance.
#include "MacroMaterialBlock.h"
#include "MacroSnowOpticalWeight.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
struct SnowCoatingPolicy {
    float fullCoverageDepthMetres=.02f;
    float patchScaleMetres=.05f;
};
inline bool snowCoatingFromDepth(float depth,SnowCoatingPolicy policy,CoatingProfile& out)noexcept{
    if(!std::isfinite(depth)||depth<0.f||depth>200.f||
       !std::isfinite(policy.fullCoverageDepthMetres)||policy.fullCoverageDepthMetres<=0.f||
       policy.fullCoverageDepthMetres>200.f||!std::isfinite(policy.patchScaleMetres)||
       policy.patchScaleMetres<coatingMinScale||policy.patchScaleMetres>coatingMaxScale)return false;
    CoatingProfile next;
    if(depth>0.f){
        next.kind=CoatingKind::Snow;
        next.coverage=std::clamp(depth/policy.fullCoverageDepthMetres,0.f,1.f);
        next.thicknessMetres=std::min(depth,coatingMaxThickness);
        next.scaleMetres=policy.patchScaleMetres;
    }
    out=next;return true;
}
// Quantize the far-appearance opacity for an existing normalized color
// attribute. Invalid physical input must not masquerade as dry snow.
inline bool snowOpticalByteFromDepth(float depth,SnowCoatingPolicy policy,uint8_t& out)noexcept{
    CoatingProfile coat;
    if(!snowCoatingFromDepth(depth,policy,coat))return false;
    out=snowOpticalByte(snowCoatingOpticalWeight(coat.coverage,coat.thicknessMetres));
    return true;
}
inline bool applySnowDepthCoating(const MaterialProfile& base,float depth,
                                  SnowCoatingPolicy policy,MaterialProfile& out)noexcept{
    CoatingProfile coat;
    if(!snowCoatingFromDepth(depth,policy,coat)||!validMaterialProfile(base))return false;
    if(coat.kind==CoatingKind::None){out=base;return true;}
    if(base.mode==MaterialMode::Off||base.transmission.strength>0.f)return false;
    auto next=base;next.coating=coat;
    if(!validMaterialProfile(next))return false;
    out=next;return true;
}
} // namespace aiverse::render::macro
