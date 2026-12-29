// How particles that are little clouds look. Their node of a graph is read by engine/fledge/effect_branches.fdg.
#pragma once
#include "SpectraParticleVolumeTexture.h"
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <memory>
namespace nemi::spectra {
enum class VolumetricParticleShape : uint32_t { Sphere, Ellipsoid, Box, Capsule };
struct VolumetricParticleMaterial {
    bool enabled=false;
    // From here to sparseTexture words of 4 bytes in the order of volume_records.fdg, which reads and checks them in place.
    float density=2,emission=0;
    uint32_t steps=12;
    VolumetricParticleShape shape=VolumetricParticleShape::Sphere;
    render::float3 axes{1,1,1}; // radii relative to particle half-size
    float noiseFrequency=3,noiseStrength=0;
    uint32_t noiseOctaves=3;
    uint32_t adaptiveLod=1;
    uint32_t minimumSteps=4;
    float lodSmallPixels=8,lodFullPixels=96;
    uint32_t sortBackToFront=1; // per-emitter centre-depth ordering, not exact OIT
    uint32_t depthAware=0; // requires detached current-frame depth texture at draw
    uint32_t shadowSteps=4; // 0 disables self-shadowing
    float shadowStrength=1,anisotropy=0,ambient=.35f;
    float directIntensity=.65f;
    uint32_t sparseTexture=1; // automatically fall back to dense if bricks cost more
    std::shared_ptr<const ParticleVolumeTexture> texture;
    float boundScale()const{
        const float m=std::max(axes.x,std::max(axes.y,axes.z));
        if(shape==VolumetricParticleShape::Box)return std::sqrt(axes.x*axes.x+axes.y*axes.y+axes.z*axes.z);
        if(shape==VolumetricParticleShape::Capsule)return m+axes.y;
        return m;
    }
    bool valid()const;
};
bool validParticleVolumeTexturePath(const std::string& path);
}
