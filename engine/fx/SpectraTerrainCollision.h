// Particles on a ground that a game knows by its height (engine/fledge/fx_surroundings.fdg, `hit_ground`). The radius is measured along `up`.
#pragma once
#include "SpectraSceneCollision.h"
namespace nemi::fx {
struct TerrainCollisionSample {
    float clearance=0;
    render::float3 up{0,1,0};
};
using TerrainCollisionSampler=std::function<bool(render::float3,TerrainCollisionSample&)>;
SceneCollisionRegistry::Sweep makeTerrainSweep(TerrainCollisionSampler sampler,float stepMetres=0.25f);
}
