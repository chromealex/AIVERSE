#pragma once
// Optional read-only PHYSIS -> MACRO presentation adapter.
// Only the existing single optical coating is modified in a returned copy.
// Actual snow depth is owned by PHYSIS and composed by the terrain host;
// never feed optical thickness, visual coverage or particles into SWE.
#include "MacroMaterialBlock.h"
#include "../physis/Physis.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
struct SnowCoatingPolicy {
    float fullCoverageDepthMetres=.02f;
    float patchScaleMetres=.05f;
};
inline bool snowCoatingFromSurface(const physis::SnowSurfaceSample& snow,
                                   SnowCoatingPolicy policy,CoatingProfile& out) noexcept {
    if(!std::isfinite(policy.fullCoverageDepthMetres)||policy.fullCoverageDepthMetres<=0.f||
       policy.fullCoverageDepthMetres>200.f||!std::isfinite(policy.patchScaleMetres)||
       policy.patchScaleMetres<coatingMinScale||policy.patchScaleMetres>coatingMaxScale||
       snow.waterEquivalent<Fixed{}||snow.waterEquivalent>physis::snowpackMaxSWE||
       snow.depth<snow.waterEquivalent||snow.depth>Fixed::fromInt(200)||
       (snow.waterEquivalent==Fixed{}&&snow.depth!=Fixed{})||
       snow.layerTick>snow.climateTick)return false;
    const float depth=float(snow.depth.toDouble()); // presentation only
    CoatingProfile next;
    if(depth>0.f){
        next.kind=CoatingKind::Snow;
        next.coverage=std::clamp(depth/policy.fullCoverageDepthMetres,0.f,1.f);
        next.thicknessMetres=std::min(depth,coatingMaxThickness);
        next.scaleMetres=policy.patchScaleMetres;
    }
    out=next;
    return true;
}
// Caller explicitly opts into dynamic snow replacing the one authored
// coating while present. Always pass the immutable authored base, never
// the previous frame's result. Zero snow restores that base exactly.
// Off and active transmission are not silently reclassified.
inline bool applySnowpackCoating(const MaterialProfile& base,
                                const physis::SnowSurfaceSample& snow,
                                SnowCoatingPolicy policy,MaterialProfile& out) noexcept {
    CoatingProfile coat;
    if(!snowCoatingFromSurface(snow,policy,coat)||!validMaterialProfile(base))return false;
    if(coat.kind==CoatingKind::None){out=base;return true;}
    if(base.mode==MaterialMode::Off||base.transmission.strength>0.f)return false;
    auto next=base;
    next.coating=coat;
    if(!validMaterialProfile(next))return false;
    out=next;
    return true;
}
} // namespace aiverse::render::macro
