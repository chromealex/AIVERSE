#pragma once
// Shared CPU numerical contract for the view-dependent bounded relief field.
// Keep the two backend shader implementations in MacroAnalyticShaders.h in sync.
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
template<class T>
inline T reliefViewAngleFade(T cosine) noexcept {
    const T t=std::clamp((cosine-T(.2))/(T(.6)-T(.2)),T(0),T(1));
    return t*t*(T(3)-T(2)*t);
}

// Scale the actual height field, not just the ray interval, before solving
// roots. The L1 travel bound leaves room for both endpoints and corner ties
// in the 64-cell DDA. For a composite also reserve room for the grain envelope
// inside the 64-candidate rectangle. A zero grainCell means height-only.
template<class T>
inline T boundedReliefHeightFade(T footprintFade,T dirX,T dirY,T dirZ,
        T bound,T pitchU,T pitchV,T grainCell=T(0),bool denseAuthored=false) noexcept {
    const T cutoff=denseAuthored?T(.015):T(.2);
    if(!(dirZ>cutoff))return T(0);
    const T t=std::clamp((dirZ-cutoff)/((denseAuthored?T(.12):T(.6))-cutoff),T(0),T(1));
    const T fade=footprintFade*t*t*(T(3)-T(2)*t);
    if(!(fade>T(0)))return T(0);
    const T distance=bound*fade/dirZ;
    const T u=std::abs(dirX)*distance,v=std::abs(dirY)*distance;
    T scale=T(60)/std::max(T(60),u*pitchU+v*pitchV);
    if(grainCell>T(0)){
        const T limit=T(8)*grainCell;
        scale=std::min(scale,limit/std::max(limit,u+v));
    }
    return fade*scale;
}
} // namespace aiverse::render::macro
