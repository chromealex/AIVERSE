// Universal ECS presentation integration. The same hierarchy-derived
// ModelDraw is registered and captured; no ECS state or asset is duplicated.
#pragma once
#include "engine/render/EcsStaticModelRender.h"
#include "engine/render/LumaModelDrawCasterSource.h"

namespace aiverse::render {
struct EcsLumaModelDrawResult {
    size_t submitted=0;
    bool casterComplete=false;
};
// Call after SceneHierarchy update, before checked terrain publication.
// Explicitly retained rigid assets only. Caller still certifies other
// caster owners and the coordinate origin used by every presentation path.
// False casterComplete does not cancel the submitted ECS draws.
template<class AssetResolver,class StableKey>
EcsLumaModelDrawResult drawEcsStaticModelsWithLumaCasters(const aiverse::World& world,
        Renderer3D& renderer,AssetResolver&& resolve,StableKey&& stableKey,
        std::vector<GeometryClipmapLumaSceneCaster>& casters,size_t limit,
        aiverse::Vec3 renderOrigin={}) {
    EcsLumaModelDrawResult result;
    result.casterComplete=captureLumaRigidModelDraws(renderer,[&]{
        result.submitted=drawEcsStaticModels(world,renderer,
            std::forward<AssetResolver>(resolve),std::forward<StableKey>(stableKey),renderOrigin);
    },casters,limit);
    return result;
}
} // namespace aiverse::render
