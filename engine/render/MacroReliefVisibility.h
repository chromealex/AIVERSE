#pragma once
// How much of the relief of a surface is left for a view: engine/fledge/relief_rays.fdg, and macro_hit.fdg for the shaders.

namespace nemi::render::macro {
float reliefViewAngleFade(float cosine) noexcept;
// The ray (of length 1, z up) needs no more than 64 texels then, and with grains of `grainCell` no more than 8 of their cells. 0 for `grainCell`: heights only.
double boundedReliefHeightFade(double footprintFade,double dirX,double dirY,double dirZ,double bound,double pitchU,double pitchV,
        double grainCell=0,bool denseAuthored=false) noexcept;
} // namespace nemi::render::macro
