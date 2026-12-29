#pragma once
// ECS route intent + execution for any AI-controlled native entity.
// Uses existing building room/nav route solver, common authoritative
// command queues and the project's collision-checked movement owner.
// No fake movement/teleport, game module, or new pathfinding algorithm.
#include "engine/buildings/BuildingRules.h"
#include "engine/buildings/BuildingWorldRuntime.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace nemi::building {
enum class BuildingAgentPhase:uint8_t {
    Idle,ApproachEntrance,OpenEntrance,Enter,Plan,Walk,Stairs,
    ApproachLift,CallLift,BoardLift,SelectFloor,Riding,ExitLift,FinishExit,
    Arrived,Blocked
};
struct BuildingAgentRoute {
    uint64_t sceneId=0;
    std::string room,goal,entrance,nextRoom;
    BuildingAgentPhase phase=BuildingAgentPhase::Idle;
    std::vector<Vec3> path;
    uint32_t waypoint=0,sequence=0,nextRequestTick=0;
    uint64_t navRevision=0;
    uint32_t feature=0,fromFloor=0,toFloor=0;
    Vec3 approach{},board{},exit{};
    std::string error;
};
inline void io(Archive& a,BuildingAgentRoute& r){
    a(r.sceneId,r.room,r.goal,r.entrance,r.nextRoom,r.phase,r.path,
      r.waypoint,r.sequence,r.nextRequestTick,r.navRevision,r.feature,
      r.fromFloor,r.toFloor,r.approach,r.board,r.exit,r.error);
    if(r.phase>BuildingAgentPhase::Blocked||r.path.size()>4096||r.waypoint>r.path.size()||
       r.room.size()>128||r.goal.size()>128||r.entrance.size()>128||r.nextRoom.size()>128||
       r.error.size()>256||r.fromFloor>=8||r.toFloor>=8)a.fail();
}
enum class BuildingAgentMoveKind:uint8_t { Ground,Stair,LiftThreshold };
enum class BuildingAgentMoveResult:uint8_t { Moving,Reached,Blocked };
struct BuildingAgentMotor {
    // Issue a target to the real ECS movement system or run its bounded
    // swept motor. Reached is checked against actual Transform position.
    std::function<BuildingAgentMoveResult(Simulation&,Entity,Vec3,BuildingAgentMoveKind)> move;
    std::function<void(Simulation&,Entity)> stop;
};

enum class BuildingAuthoredAgentPhase:uint8_t {
    Approach,Wait,Enter,Ride,Exit,FinishExit,WalkGoal,Arrived,Blocked
};
struct BuildingAuthoredAgentRoute {
    uint64_t sceneId=0;
    uint32_t fromFloor=0,toFloor=0;
    Vec3 fromLanding{},cabinEntry{},toLanding{},goal{};
    BuildingAuthoredAgentPhase phase=BuildingAuthoredAgentPhase::Approach;
    std::vector<Vec3> path;
    uint32_t waypoint=0;
    uint64_t navRevision=0,epoch=0;
    world::Bounds crossingFrom{};
    Vec3 crossingTarget{};
    bool crossing=false;
    std::string error;
};
inline void io(Archive& ar,BuildingAuthoredAgentRoute& r){
    ar(r.sceneId,r.fromFloor,r.toFloor,r.fromLanding,r.cabinEntry,r.toLanding,r.goal,
       r.phase,r.path,r.waypoint,r.navRevision,r.epoch,r.crossingFrom.min,r.crossingFrom.max,
       r.crossingTarget,r.crossing,r.error);
    if(!r.sceneId||r.fromFloor>=8||r.toFloor>=8||r.fromFloor==r.toFloor||
       r.phase>BuildingAuthoredAgentPhase::Blocked||r.path.size()>4096||
       r.waypoint>r.path.size()||r.error.size()>256)ar.fail();
}

inline bool assignBuildingAgentGoal(World& ecs,Entity actor,uint64_t sceneId,
        std::string room,std::string goal,std::string entrance={}){
    if(!ecs.alive(actor)||ecs.has<BuildingAuthoredAgentRoute>(actor)||!sceneId||goal.empty()||goal.size()>128||room.size()>128||
       entrance.size()>128||(room.empty()&&entrance.empty()))return false;
    const auto* rider=ecs.tryGetConst<BuildingLiftPassenger>(actor);
    if(rider&&rider->attached)return false; // never cancel/replace in transit
    BuildingAgentRoute next;next.sceneId=sceneId;next.room=std::move(room);
    next.goal=std::move(goal);next.entrance=std::move(entrance);
    if(auto* old=ecs.tryGet<BuildingAgentRoute>(actor)){
        next.sequence=old->sequence;*old=std::move(next);
        old->phase=old->entrance.empty()?BuildingAgentPhase::Plan:BuildingAgentPhase::ApproachEntrance;
    }else{
        next.phase=next.entrance.empty()?BuildingAgentPhase::Plan:BuildingAgentPhase::ApproachEntrance;
        ecs.add<BuildingAgentRoute>(actor,std::move(next));
    }
    return true;
}
template<class Ecs>
bool buildingAgentAt(const Ecs& ecs,Entity e,Vec3 target){
    const auto* t=ecs.template tryGetConst<Transform>(e);
    if(!t)return false;
    return rules::standsAt(t->pos,target,Real::fromRatio(1,5),Real::fromRatio(3,10));
}

// The steps are in engine/fledge/house_walker.fdg; here is what they ask for. The types are those of the game or of a test.
template<class Sim,class Runtime,class Motor>
void advanceBuildingAgent(Sim& sim,Runtime& runtime,Entity e,BuildingAgentRoute& route,const Motor& motor){
    auto& ecs=sim.world();
    const auto* owner=ecs.template tryGetConst<Owner>(e);
    if(!owner||!owner->player||!ecs.template tryGetConst<Transform>(e))return;
    const uint8_t player=owner->player;
    if(route.phase==BuildingAgentPhase::Idle||route.phase==BuildingAgentPhase::Arrived||
       route.phase==BuildingAgentPhase::Blocked)return;
    if(!runtime.ready()||runtime.status(route.sceneId)!=Runtime::Status::Active){
        motor.stop(sim,e);return;
    }
    rules::Row row{int64_t(route.phase),route.waypoint,int64_t(route.path.size()),route.sequence,route.nextRequestTick,int64_t(sim.tick()),0};
    std::optional<Command> command;
    BuildingNavRoute plan;
    const auto place=[&](int32_t p)->std::optional<Vec3>{
        switch(p){
        case rules::PlaceApproach:return route.approach;
        case rules::PlaceBoard:return route.board;
        case rules::PlaceExit:return route.exit;
        case rules::PlaceFoot:return plan.steps.front().from;
        case rules::PlaceEnd:return plan.steps.front().to;
        default:return route.path[size_t(p-rules::PlaceWay)];
        }
    };
    const auto ask=[&](int32_t what,int32_t a,int32_t b)->int64_t{
        switch(what){
        case rules::AskStop:motor.stop(sim,e);return 1;
        case rules::AskMove:{
            const Vec3 target=*place(a);
            if(buildingAgentAt(ecs,e,target)){motor.stop(sim,e);return 1;}
            const auto result=motor.move(sim,e,target,BuildingAgentMoveKind(b));
            if(result==BuildingAgentMoveResult::Blocked)return 2;
            if(result!=BuildingAgentMoveResult::Reached||!buildingAgentAt(ecs,e,target))return 0;
            motor.stop(sim,e);return 1;
        }
        case rules::AskDoor:{
            typename Runtime::AgentEntrance door;
            if(!runtime.agentEntrance(route.sceneId,route.entrance,door))return 0;
            route.approach=door.outside;route.board=door.inside;route.room=door.room;return 1;
        }
        case rules::AskPasses:return runtime.canTraverse(route.sceneId,route.entrance);
        case rules::AskMake:{
            constexpr BuildingLiftCommandKind kinds[]={BuildingLiftCommandKind::Call,BuildingLiftCommandKind::Call,BuildingLiftCommandKind::Board,
                BuildingLiftCommandKind::SelectFloor,BuildingLiftCommandKind::Exit};
            command=a==rules::OrderDoor?runtime.makeCommand(route.sceneId,route.entrance,e,player,true):
                runtime.makeLiftCommand(route.sceneId,route.feature,b?route.toFloor:route.fromFloor,e,player,kinds[a]);
            return command.has_value();
        }
        case rules::AskSend:
            command->seq=uint32_t(row[3]);
            (void)runtime.enqueueAgentCommand(std::move(*command));return 1;
        case rules::AskRider:{
            const auto* p=ecs.template tryGetConst<BuildingLiftPassenger>(e);
            return p&&p->attached&&p->sceneId==route.sceneId&&p->liftFeature==route.feature;
        }
        case rules::AskReady:return runtime.canBoardLift(route.sceneId,route.feature,a?route.toFloor:route.fromFloor);
        case rules::AskHome:return route.room==route.goal;
        case rules::AskPlan:
            plan=runtime.route(route.sceneId,route.room,route.goal);
            if(!plan.reachable||plan.steps.empty()){route.error=plan.error.substr(0,256);return -1;}
            route.nextRoom=plan.steps.front().toRoom;
            route.error.clear();route.navRevision=plan.navRevision;
            return int64_t(plan.steps.front().action);
        case rules::AskLift:{
            typename Runtime::AgentLiftAccess access;
            if(!runtime.agentLiftAccess(route.sceneId,plan.steps.front(),access))return 0;
            route.feature=access.feature;route.fromFloor=access.fromFloor;route.toFloor=access.toFloor;
            route.approach=access.approach;route.board=access.board;route.exit=access.exit;return 1;
        }
        case rules::AskPath:{
            const auto to=place(a);if(!to)return 0;
            route.path.clear();
            const auto* t=ecs.template tryGetConst<Transform>(e);
            return t&&runtime.agentPath(route.sceneId,t->pos,*to,route.path,route.navRevision)&&route.path.size()<=4096?int64_t(route.path.size()):0;
        }
        case rules::AskStairs:return plan.steps.front().from?int64_t(plan.steps.front().corridor.size()):0;
        case rules::AskClimb:{
            // Both approach and tread motion use real motor clearance.
            const auto& steps=plan.steps.front().corridor;
            route.path.insert(route.path.end(),steps.begin(),steps.end());return int64_t(route.path.size());
        }
        case rules::AskSame:return runtime.agentNavRevision(route.sceneId)==route.navRevision;
        case rules::AskInside:route.room=route.nextRoom;return 1;
        default:return 0;
        }
    };
    rules::stepWalker(row,rules::asker(ask));
    route.phase=BuildingAgentPhase(row[0]);route.waypoint=uint32_t(row[1]);
    route.sequence=uint32_t(row[3]);route.nextRequestTick=uint32_t(row[4]);
    if(row[6])route.error=rules::walkerFault(row[6]);
}

// Imported lift action adapter for the SAME BuildingAgentMotor. Explicit
// landing and cabin targets are authored by the existing navigation owner.
// No synthetic room graph, new motor, or direct Transform writes.
// Single live collider lease for the current supported-landing exit API.
using BuildingAuthoredExitLease=std::function<std::optional<std::pair<uint32_t,uint64_t>>(Simulation&,Entity)>;

// Explicitly release a completed or safely cancelled intent. A threshold
// crossing or attached rider may never be abandoned by changing its goal.
inline bool clearAuthoredBuildingAgentGoal(World& ecs,BuildingWorldRuntime& rt,Entity actor){
    if(!ecs.alive(actor)||!rt.ready())return false;
    const auto* route=ecs.tryGetConst<BuildingAuthoredAgentRoute>(actor);
    if(!route||route->crossing||rt.authoredActorRiding(route->sceneId,actor))return false;
    if(rt.hasAuthoredTrip(route->sceneId,actor)&&
       !rt.cancelAuthoredTrip(route->sceneId,actor))return false;
    ecs.remove<BuildingAuthoredAgentRoute>(actor);return true;
}
inline bool assignAuthoredBuildingAgentGoal(World& ecs,BuildingWorldRuntime& rt,Entity actor,
        uint64_t scene,uint32_t from,uint32_t to,Vec3 landing,Vec3 cabin,Vec3 exit,Vec3 goal){
    if(!ecs.alive(actor)||ecs.has<BuildingAuthoredAgentRoute>(actor)||
       ecs.has<BuildingAgentRoute>(actor))return false;
    const auto* t=ecs.tryGetConst<Transform>(actor);
    const auto* rider=ecs.tryGetConst<BuildingLiftPassenger>(actor);
    if(!t||(rider&&rider->attached))return false;
    BuildingWorldRuntime::AuthoredTripPlan plan;
    if(!rt.planAuthoredTrip(scene,from,to,t->pos,landing,exit,goal,plan)||
       plan.walkToLanding.empty()||plan.walkToLanding.size()>4096)return false;
    BuildingAuthoredAgentRoute r;
    r.sceneId=scene;r.fromFloor=from;r.toFloor=to;
    r.fromLanding=landing;r.cabinEntry=cabin;r.toLanding=exit;r.goal=goal;
    r.path=std::move(plan.walkToLanding);r.navRevision=plan.navRevision;r.epoch=rt.commandEpoch();
    ecs.add<BuildingAuthoredAgentRoute>(actor,std::move(r));return true;
}
// The steps are in engine/fledge/house_rider.fdg.
template<class Sim,class Runtime,class Motor,class Lease>
void advanceAuthoredBuildingAgent(Sim& sim,Runtime& rt,Entity actor,BuildingAuthoredAgentRoute& r,const Motor& motor,const Lease& lease){
    using Phase=BuildingAuthoredAgentPhase;
    auto& ecs=sim.world();
    if(!motor.move||!motor.stop||!lease||!ecs.alive(actor)||r.phase==Phase::Arrived||r.phase==Phase::Blocked)return;
    if(!rt.ready()||rt.status(r.sceneId)!=Runtime::Status::Active){motor.stop(sim,actor);return;}
    rules::Row row{int64_t(r.phase),r.waypoint,int64_t(r.path.size()),int64_t(r.navRevision),int64_t(r.epoch),r.crossing,0};
    const Real near=Real::fromRatio(5,1000);
    std::optional<world::Bounds> body;
    Vec3 from{},sill{};
    const auto position=[&]()->std::optional<Vec3>{
        const auto* t=ecs.template tryGetConst<Transform>(actor);
        return t?std::optional<Vec3>(t->pos):std::nullopt;
    };
    const auto place=[&](int32_t p)->Vec3{
        switch(p){
        case rules::RideLanding:return r.fromLanding;
        case rules::RideCabin:return r.cabinEntry;
        case rules::RideOutside:return r.toLanding;
        case rules::RideGoal:return r.goal;
        case rules::RideSill:return r.crossingTarget;
        default:return r.path[size_t(p-rules::RideWay)];
        }
    };
    // The motor may stop within its arrival tolerance: over the sill straight, not aslant, and never by moving the Transform.
    const auto over=[&](int32_t way){Vec3 to=sill;if(way==1)to.x=from.x;if(way==2)to.z=from.z;return to;};
    const auto ask=[&](int32_t what,int32_t a,int32_t b)->int64_t{
        switch(what){
        case rules::RideStop:motor.stop(sim,actor);return 1;
        case rules::RideIsAt:{const auto p=position();return p&&rules::standsAt(*p,place(a),near,near);}
        case rules::RideMove:return motor.move(sim,actor,place(a),BuildingAgentMoveKind(b))!=BuildingAgentMoveResult::Blocked;
        case rules::RidePath:{
            const auto p=position();std::vector<Vec3> next;uint64_t revision=0;
            if(!p||!rt.agentPath(r.sceneId,*p,place(a),next,revision)||next.empty()||next.size()>4096)return 0;
            r.path=std::move(next);row[3]=int64_t(revision);return int64_t(r.path.size());
        }
        case rules::RideSoil:return int64_t(rt.agentNavRevision(r.sceneId));
        case rules::RideNow:return int64_t(rt.commandEpoch());
        case rules::RideRider:return rt.authoredActorRiding(r.sceneId,actor);
        case rules::RideReady:return rt.authoredLandingReady(r.sceneId,a?r.toFloor:r.fromFloor);
        case rules::RideTrip:return int64_t(rt.authoredTripPhase(r.sceneId,actor));
        case rules::RideAskTrip:(void)rt.enqueueAuthoredTrip(r.sceneId,actor,r.fromFloor,r.toFloor);return 1;
        case rules::RideBody:{
            const auto p=position();body=rt.authoredActorBounds(r.sceneId,actor);
            if(!p||!body)return 0;
            from=*p;sill=place(a);sill.y=p->y;return 1; // horizontal, preserve motor feet offset
        }
        case rules::RideFits:{
            const auto d=over(a)-from;
            return rt.validateAuthoredMotorPassage(r.sceneId,b?r.fromFloor:r.toFloor,*body,world::Bounds{body->min+d,body->max+d},b!=0);
        }
        case rules::RideNear:return fxAbs(a?sill.z-from.z:sill.x-from.x)<=near;
        case rules::RideCross:r.crossingFrom=*body;r.crossingTarget=over(a);return 1;
        case rules::RideBoard:return rt.boardAuthoredLift(r.sceneId,actor);
        case rules::RideFloor:(void)rt.requestAuthoredLiftDestination(r.sceneId,actor,r.toFloor);return 1;
        case rules::RideExit:{
            const auto live=lease(sim,actor);
            return live&&rt.exitAuthoredLift(r.sceneId,actor,r.toFloor,r.crossingFrom,live->first,live->second);
        }
        default:return 0;
        }
    };
    rules::stepRider(row,rules::asker(ask));
    r.phase=Phase(row[0]);r.waypoint=uint32_t(row[1]);r.navRevision=uint64_t(row[3]);r.epoch=uint64_t(row[4]);r.crossing=row[5]!=0;
    if(!row[2])r.path.clear();
    if(row[6])r.error=rules::riderFault(row[6]);
}
inline bool installAuthoredBuildingAgentNavigation(Simulation& sim,
         std::weak_ptr<BuildingWorldRuntime> runtime,BuildingAgentMotor motor,
         BuildingAuthoredExitLease lease,size_t agentsPerTick=256, SystemAccess callbackAccess = {}){
    if(sim.setupComplete()||runtime.expired()||!motor.move||!motor.stop||!lease||
       !agentsPerTick||agentsPerTick>4096)return false;
    sim.registerPersistentComponent<BuildingAuthoredAgentRoute>("building.ai.authored-route",1);
    sim.addSystem(SystemAccess::named("building.ai.authored-routes")
        .write<BuildingAuthoredAgentRoute>().include(BuildingCirculationEcsScene<Transform>::advanceAccess())
        .writeResource<BuildingAuthoredLiftWorldCheckpoints>().changesStructure().include(callbackAccess),[runtime,motor=std::move(motor),lease=std::move(lease),agentsPerTick](Simulation& current){
        auto active=runtime.lock();if(!active)return;
        auto& ecs=current.world();
        std::vector<Entity> actors;
        ecs.eachExistingConst<BuildingAuthoredAgentRoute>([&](Entity e,const BuildingAuthoredAgentRoute& r){
            if(ecs.alive(e)&&r.phase!=BuildingAuthoredAgentPhase::Arrived&&r.phase!=BuildingAuthoredAgentPhase::Blocked)
                actors.push_back(e);
        });
        std::sort(actors.begin(),actors.end(),[](Entity a,Entity b){return a.packed()<b.packed();});
        if(actors.empty())return;
        const auto count=std::min(agentsPerTick,actors.size());
        const auto start=size_t((uint64_t(current.tick())*count)%actors.size());
        for(size_t i=0;i<count;++i){
            const auto actor=actors[(start+i)%actors.size()];
            if(auto* r=ecs.tryGet<BuildingAuthoredAgentRoute>(actor))
                advanceAuthoredBuildingAgent(current,*active,actor,*r,motor,lease);
        }
    });
    return true;
}

// Install once during GameModule::setup, before its existing locomotion
// and physical integration systems. The BuildingWorldRuntime fixed tick
// runs later, after the authoritative motion owner.
inline bool installBuildingAgentNavigation(Simulation& sim,
         std::weak_ptr<BuildingWorldRuntime> runtime,BuildingAgentMotor motor,
         size_t agentsPerTick=256, SystemAccess callbackAccess = {}){
    if(sim.setupComplete()||runtime.expired()||!motor.move||!motor.stop||!agentsPerTick)return false;
    sim.registerPersistentComponent<BuildingAgentRoute>("building.ai.route",1);
    sim.addSystem(SystemAccess::named("building.ai.routes")
        .read<Owner, Transform, BuildingLiftPassenger>().write<BuildingAgentRoute>()
        .hasOrderedEffects().include(callbackAccess),[runtime,motor=std::move(motor),agentsPerTick](Simulation& current){
        auto active=runtime.lock();if(!active)return;
        auto& ecs=current.world();
        std::vector<Entity> actors;
        ecs.eachExistingConst<BuildingAgentRoute>([&](Entity e,const BuildingAgentRoute& route){
            if(ecs.alive(e)&&route.phase!=BuildingAgentPhase::Idle&&
               route.phase!=BuildingAgentPhase::Arrived&&route.phase!=BuildingAgentPhase::Blocked)
                actors.push_back(e);
        });
        std::sort(actors.begin(),actors.end(),[](Entity a,Entity b){return a.packed()<b.packed();});
        if(actors.empty())return;
        const size_t budget=std::min(agentsPerTick,actors.size());
        const size_t start=size_t((uint64_t(current.tick())*budget)%actors.size());
        for(size_t i=0;i<budget;++i){
            const auto actor=actors[(start+i)%actors.size()];
            if(auto* route=ecs.tryGet<BuildingAgentRoute>(actor))
                advanceBuildingAgent(current,*active,actor,*route,motor);
        }
    });
    return true;
}
}
