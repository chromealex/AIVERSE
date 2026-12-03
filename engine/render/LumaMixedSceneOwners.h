// Explicit, borrowed per-view scene owner plan. No scene/mesh/allocator ownership.
#pragma once
#include "engine/render/GeometryClipmapDrawData.h"
#include <cstddef>
#include <functional>
#include <span>

namespace aiverse::render {
class Renderer3D;
class LumaMixedCasterRoster;

enum class LumaMixedSceneOwnerRoute { ModelDraw, Explicit, NonCaster, CheckedGeometry };
struct LumaMixedSceneOwner {
    const void* identity=nullptr;
    LumaMixedSceneOwnerRoute route=LumaMixedSceneOwnerRoute::ModelDraw;
    // The existing ordinary submission. Use the supplied renderer/rebase.
    std::function<void(Renderer3D&,GeometryClipmapRenderOriginCm)> submit;
    // Pure certificate: same actual owner generation/visibility/geometry,
    // immutable through publication. For NonCaster also certifies no caster.
    std::function<bool()> current;
    // Explicit route only: consume exact disjoint receipts prepared by
    // submit(), using appendCpuOwner/appendClusterOwner. No second draw/walk,
    // no beginDisjointOwner (the transaction already claimed this identity).
    std::function<bool(LumaMixedCasterRoster&)> append;
    // Composite geometry owner: use the actual checked draw instead of
    // submit(), exactly once, including on refusal. May claim disjoint
    // child GeometryScenes; must never replay ordinary submission.
    std::function<bool(Renderer3D&,GeometryClipmapRenderOriginCm,LumaMixedCasterRoster&)> submitChecked;
    // Optional single authoritative cut-surface/volume cohort proof.
    // Called at the same actual terrain suppression/publication barrier.
    std::function<bool(uint64_t surfaceEpoch,uint64_t soilRevision)> surfaceGroupCurrent;
};

// Validate the complete shape before any raster submission. At most 64
// named owners, including WorldScene, masked terrain and optional GeometryScene.
// A malformed plan submits nothing (caller may use its normal scene route).
inline bool lumaMixedSceneOwnerPlanValid(const void* world,const void* terrain,
        const void* geometry,std::span<const LumaMixedSceneOwner> owners) noexcept {
    if(!world||!terrain||world==terrain||(geometry&&(geometry==world||geometry==terrain))||
       owners.size()>std::size_t(geometry?61:62))return false;
    for(std::size_t i=0;i<owners.size();++i){
        const auto& o=owners[i];
        if(!o.identity||o.identity==world||o.identity==terrain||o.identity==geometry||
           !o.submit||!o.current)return false;
        switch(o.route){
        case LumaMixedSceneOwnerRoute::ModelDraw:
        case LumaMixedSceneOwnerRoute::NonCaster:
            if(o.append||o.submitChecked||o.surfaceGroupCurrent)return false;
            break;
        case LumaMixedSceneOwnerRoute::Explicit:
            if(!o.append||o.submitChecked||o.surfaceGroupCurrent)return false;
            break;
        case LumaMixedSceneOwnerRoute::CheckedGeometry:
            if(o.append||!o.submitChecked)return false;
            break;
        default:return false;
        }
        for(std::size_t j=0;j<i;++j)if(owners[j].identity==o.identity)return false;
    }
    return true;
}

// A nonzero surface epoch cannot be certified by the legacy scope boolean
// alone. Exactly one named checked geometry owner must prove that the real
// cut terrain and volume cohort are current and disjoint. No duplicate rims.
inline bool lumaMixedSceneSurfaceGroupCurrent(std::span<const LumaMixedSceneOwner> owners,
        uint64_t epoch,uint64_t soil)noexcept{
    try{
        size_t count=0;
        for(const auto& owner:owners)if(owner.surfaceGroupCurrent){
            if(!epoch||owner.route!=LumaMixedSceneOwnerRoute::CheckedGeometry||
               ++count!=1||!owner.current||!owner.current()||
               !owner.surfaceGroupCurrent(epoch,soil))return false;
        }
        return count==(epoch?1u:0u);
    }catch(...){return false;}
}

// The additional certificate covers all embedded providers in WorldScene
// and terrain, the GeometryScene source generation and any absent owners.
// It is mandatory even for an empty named list. No inference from counts.
inline bool lumaMixedSceneOwnersCurrent(std::span<const LumaMixedSceneOwner> owners,
        const std::function<bool()>& remaining) noexcept {
    try{
        if(!remaining||!remaining())return false;
        for(const auto& o:owners)if(!o.current||!o.current())return false;
        return true;
    }catch(...){return false;}
}
} // namespace aiverse::render
