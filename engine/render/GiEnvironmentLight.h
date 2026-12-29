// Optional *indirect-only* sun and sky inputs for moving-probe first bounce.
// These are not the direct sun/hemisphere terms in Lighting or a baked GI base.
// Default zero energy prevents double counting previously baked environmental light.
#pragma once
#include "Math3D.h"

namespace nemi::render {

struct GiEnvironmentLight {
    // World-space direction FROM receiver TOWARD the sun (same as Lighting::sunDir).
    float3 sunDirection{0,1,0};
    float3 sunColor{1,1,1};
    float sunIntensity=0;
    // Cheap directional-overhead sky visibility: the sky is sampled along +Y.
    // This is a deliberately bounded one-ray approximation, not multi-bounce sky RT.
    float3 skyColor{1,1,1};
    float skyIntensity=0;

    bool enabled() const { return sunIntensity>0 || skyIntensity>0; }
    bool valid() const; // engine/fledge/gi_bounce.fdg
    bool operator==(const GiEnvironmentLight& b) const {
        return sunDirection.x==b.sunDirection.x &&
               sunDirection.y==b.sunDirection.y &&
               sunDirection.z==b.sunDirection.z &&
               sunColor.x==b.sunColor.x && sunColor.y==b.sunColor.y &&
               sunColor.z==b.sunColor.z && sunIntensity==b.sunIntensity &&
               skyColor.x==b.skyColor.x && skyColor.y==b.skyColor.y &&
               skyColor.z==b.skyColor.z && skyIntensity==b.skyIntensity;
    }
};

} // namespace nemi::render
