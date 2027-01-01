// SpectraFX view-distance scalability for presentation-only GPU effects.
// The range and the share are in engine/fledge/emitter_files.fdg. No graphics device access, no ECS/authoritative gameplay state.
#pragma once
#include <algorithm>
#include <cmath>
#include "../render/Math3D.h"

namespace nemi::fx {

struct SpectraFxGpuLodSettings {
    float nearDistance=0;
    float farDistance=0; // 0 disables distance LOD
    float farSpawnScale=0.15f;
    bool cullBeyondFar=true;

    bool validate() const;
    float spawnScale(float distance) const; // the share of new particles
    bool visible(float distance) const {
        return validate() && (farDistance==0 || !cullBeyondFar ||
                              (std::isfinite(distance)&&distance<=farDistance));
    }
};

inline float spectraFxDistance(render::float3 a,render::float3 b) {
    const float dx=a.x-b.x,dy=a.y-b.y,dz=a.z-b.z;
    const double squared=double(dx)*dx+double(dy)*dy+double(dz)*dz;
    return std::isfinite(squared) ? float(std::sqrt(squared))
                                  : 1e30f;
}
} // namespace nemi::fx
