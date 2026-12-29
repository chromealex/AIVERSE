// Strict native model-frame binding for planetary MORPH. No render or
// physics dependency; reuse the existing persistent GravityBinding units.
#pragma once
#include "engine/fledge/PlanetSteps.h"
#include <array>
#include "engine/world/MorphPhysisGravity.h"
#include <string_view>

namespace nemi::morph {
struct PlanetModelFrame {
    Entity owner=kNullEntity;
    lib::worldprocess::SurfaceFrame frame{};
    int32_t unitsPerMetre=0;
};
inline std::optional<PlanetModelFrame> resolvePlanetModelFrame(
        const World& world,const game::Surface& surface,Entity owner,
        std::string_view body,int32_t unitsPerMetre){
    if(!world.alive(owner)||body.empty()||unitsPerMetre<1||unitsPerMetre>1000000)return {};
    const auto* wt=world.tryGetConst<WorldTransform>(owner);
    if(!wt)return {}; // legacy chart axes may be skewed; not a rigid model frame
    const auto frame=gravity_detail::ownerFrame(world,&surface,owner);
    if(!frame||surface.bodies[size_t(frame->body)].id!=body)return {};
    // Full affine is the canonical render transform. Reject scaled/sheared
    // hierarchy and inconsistent translation, not merely the TRS summary.
    std::array<Real,15> is{wt->scale.x,wt->scale.y,wt->scale.z};
    for(int row=0;row<3;++row)for(int col=0;col<4;++col)is[size_t(3+4*row+col)]=wt->affine.at(row,col);
    const std::array<Real,12> wanted{frame->east.x,frame->east.y,frame->east.z,frame->up.x,frame->up.y,frame->up.z,
        frame->south.x,frame->south.y,frame->south.z,frame->origin.x,frame->origin.y,frame->origin.z};
    if(!fledge::standsIn<Real>(is,wanted))return {};
    return PlanetModelFrame{owner,*frame,unitsPerMetre};
}
inline bool planetModelNodeCurrent(const World& world,const PlanetModelFrame& frame,
                                   Entity node,uint32_t completedTick){
    if(completedTick==UINT32_MAX||!world.alive(node))return false;
    const auto* n=world.tryGetConst<Node>(node);
    const auto* binding=world.tryGetConst<GravityBinding>(node);
    return n&&n->enabled&&valid(*n)&&n->sampledTick==completedTick&&
        binding&&binding->enabled&&valid(*binding)&&binding->frameOwner==frame.owner&&
        binding->unitsPerMetre==frame.unitsPerMetre;
}
} // namespace nemi::morph
