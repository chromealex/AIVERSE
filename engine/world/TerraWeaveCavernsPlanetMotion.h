#pragma once
// Shared deterministic motion intent. PHYSIS is the only gravity authority;
// existing locomotion policy/motor remains the sole velocity/position owner.
#include "engine/world/TerraWeaveCavernsPlanetQueries.h"
#include "engine/world/TerraWeaveCavernsPlanetRegionSet.h"
#include "engine/mechanics/Locomotion.h"
#include "CaveEcsSteering.h"

namespace nemi::terraweave::caverns {
struct CavePlanetMotionBasis {
    Vec3 right{},up{},back{},acceleration{};
    Real magnitude{};
    bool groundedCompatible=false;
    Vec3 toLocal(Vec3 v)const{return {v.dot(right),v.dot(up),v.dot(back)};}
    Vec3 toSimulation(Vec3 v)const{return right*v.x+up*v.y+back*v.z;}
};
// Right, up and back for somebody whom `acceleration` draws down (engine/fledge/cave_planet.fdg).
CavePlanetMotionBasis cavePlanetMotionBasis(Vec3 acceleration,Vec3 east,Vec3 south);
// Sample at the real position, without centimetre snapping. Chart east
// provides a stable heading reference; chart south handles its pole.
inline CavePlanetMotionBasis cavePlanetMotionBasis(const CavePlanetFrame& frame,
        const World& ecs,Vec3 simulationPosition){
    (void)frame.fromSimulation(simulationPosition);
    return cavePlanetMotionBasis(physis::gravityAt(ecs,simulationPosition),frame.east(),frame.south());
}
// Existing Fixed locomotion policy in an arbitrary support frame. State
// velocity remains in simulation coordinates between ticks; contacts and
// position integration remain the existing motor's responsibility.
inline std::optional<lib::mechanics::MotionResult> stepCavePlanetMotion(
        const CavePlanetMotionBasis& basis,const lib::mechanics::MotionConfig& config,
        lib::mechanics::MotionState& state,lib::mechanics::MotionInput input,
        uint32_t tick,Real dt){
    if(!basis.groundedCompatible)return {};
    auto local=state;local.velocity=basis.toLocal(state.velocity);
    auto cfg=config;cfg.gravity=basis.magnitude;
    auto result=lib::mechanics::stepMotion(cfg,local,input,tick,dt);
    if(!result)return {};
    local.velocity=basis.toSimulation(local.velocity);result->velocity=local.velocity;
    state=local;return result;
}
struct CavePlanetMotorIntent {
    uint64_t regionId=0,sourceRevision=0,environmentRevision=0;
    uint32_t tick=0;
    Vec3 simulationDirection{},simulationDestination{};
    uint32_t speedCmPerTick=0;
    CaveTraversal traversal=CaveTraversal::Ground;
    CavePlanetMotionBasis basis;
};
using CavePlanetMotionAdmission=std::function<bool(const World&,uint64_t)>;
// Converts the EXISTING ECS steering request; does not register another
// route follower or write Transform. Ground graph routes use the shared
// oriented SDF provider; native 2.5D NavMesh retains its chart-Y restriction.
inline std::optional<CavePlanetMotorIntent> cavePlanetMotorIntent(
        const World& ecs,Entity entity,uint64_t regionId,const CavePlanetFrame& frame,
        const CaveNavigationDataProvider& provider,Vec3 simulationPosition,uint32_t tick,
        const CavePlanetMotionAdmission& admitted){
    const auto* entry=findPlanetCaveRegion(ecs,regionId);
    if(!entry||!admitted||provider.scopeId()!=regionId||nav::caveRouteScope(ecs,entity)!=regionId||!sameCavePlanetAnchor(entry->region.anchor,frame.anchor())||
       entry->authority.volume.sourceRevision!=provider.revision()||!admitted(ecs,regionId))return {};
    const auto* request=nav::caveMotorRequest(ecs,entity,provider);
    if(!request)return {};
    try{
        const auto* route=ecs.tryGetConst<nav::CaveRouteFollower>(entity);
        const auto start=CavePlanetFrame::centimetres(frame.fromSimulation(simulationPosition));
        if(!route||!provider.canTraverse(start,request->destination,route->agent))return {};
        CavePlanetMotorIntent out;
        out.regionId=regionId;out.sourceRevision=request->sourceRevision;
        out.environmentRevision=request->environmentRevision;out.tick=tick;
        out.basis=cavePlanetMotionBasis(frame,ecs,simulationPosition);
        out.traversal=request->traversal;out.speedCmPerTick=request->maxSpeedCmPerTick;
        out.simulationDestination=frame.toSimulation(CavePlanetFrame::metres(request->destination));
        auto delta=out.simulationDestination-simulationPosition;
        if(out.traversal==CaveTraversal::Ground){
            if(!out.basis.groundedCompatible)return {};
            delta=delta-out.basis.up*delta.dot(out.basis.up);
        }
        out.simulationDirection=fxNormalize(delta);return out;
    }catch(const std::exception&){return {};}
}
} // namespace nemi::terraweave::caverns
