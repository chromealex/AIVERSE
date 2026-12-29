// Seeded cosmetic geometry in metres. Not a deterministic collision shape.
// Reuse one model per variant; existing Renderer3D owns upload, culling and LOD.
#pragma once
#include "engine/world/TerraWeaveRocks.h"
#include "engine/render/Model.h"
#include <map>
#include <memory>
#include <cmath>

namespace nemi::terraweave {
enum class RockShape : uint8_t { Rounded, Boulder, Slab, Shard };
struct RockProfile {
    RockShape shape=RockShape::Boulder;
    int32_t widthCm=240,heightCm=190,depthCm=210;
    uint32_t weatheringPermille=400;
    int32_t textureRepeatCm=200;
};
// Made in engine/fledge/rock_model.fdg: three levels, textures from the side that each triangle looks to most.
std::unique_ptr<render::Model> makeRockModel(const RockProfile& profile,uint64_t seed);
struct RockPose {render::float3 position;float scale=1,yawRadians=0;};
// Provide a local render origin to preserve precision in large worlds.
RockPose rockPose(const render::Model& model,const RockInstance& at,int64_t originXcm=0,int64_t originZcm=0);
} // namespace nemi::terraweave
