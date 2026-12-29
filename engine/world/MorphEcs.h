// MORPH: deterministic deformable constraint graph, not an alternative Box3D.
// Quantized displacements are owned by ECS; render meshes/physics consume them.
// In Fledge: engine/fledge/morph.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>

namespace nemi::morph {
using I=std::int64_t;
inline constexpr I kPositionLimit=1000000,kForceLimit=1000000;
inline constexpr std::size_t kMaxNodes=4096,kMaxSprings=16384,kMaxForces=8192;
// Position and rest are quantized relative to the owning rigid body's local frame.
struct Node {
    I x=0,y=0,z=0,vx=0,vy=0,vz=0;
    I restX=0,restY=0,restZ=0;
    I drag=100; // per-mille velocity damping, [0..1000]
    bool anchored=false,enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Spring {
    Entity a=kNullEntity,b=kNullEntity;
    I restDx=0,restDy=0,restDz=0; // target b-a offset
    I stiffness=400;              // [0..1000] correction/tick
    bool enabled=true;
};
struct Force {
    Entity node=kNullEntity;
    I x=0,y=0,z=0; // per-tick authored impulse, not a physics force
    bool enabled=true;
};
// One-shot host contact impulse. Unlike Force it is consumed exactly once
// on its scheduled tick, including under COW rollback and save/replay.
// The authoritative host quantizes external Box3D input before enqueueing.
struct Impact {
    I x=0,y=0,z=0;
    std::uint32_t applyTick=UINT32_MAX;
    bool pending=false;
};
inline void io(Archive& a,Node& n){
    a(n.x,n.y,n.z,n.vx,n.vy,n.vz,n.restX,n.restY,n.restZ,
      n.drag,n.anchored,n.enabled,n.sampledTick);
    if(!a.writing() &&
       (n.drag<0||n.drag>1000||
        n.x< -kPositionLimit||n.x>kPositionLimit||
        n.y< -kPositionLimit||n.y>kPositionLimit||
        n.z< -kPositionLimit||n.z>kPositionLimit||
        n.vx< -kForceLimit||n.vx>kForceLimit||
        n.vy< -kForceLimit||n.vy>kForceLimit||
        n.vz< -kForceLimit||n.vz>kForceLimit||
        n.restX< -kPositionLimit||n.restX>kPositionLimit||
        n.restY< -kPositionLimit||n.restY>kPositionLimit||
        n.restZ< -kPositionLimit||n.restZ>kPositionLimit))a.fail();
}
inline void io(Archive& a,Spring& s){
    a(s.a,s.b,s.restDx,s.restDy,s.restDz,s.stiffness,s.enabled);
    if(!a.writing()&&(s.stiffness<0||s.stiffness>1000||
        s.restDx< -kPositionLimit||s.restDx>kPositionLimit||
        s.restDy< -kPositionLimit||s.restDy>kPositionLimit||
        s.restDz< -kPositionLimit||s.restDz>kPositionLimit))a.fail();
}
inline void io(Archive& a,Force& f){
    a(f.node,f.x,f.y,f.z,f.enabled);
    if(!a.writing()&&(f.x< -kForceLimit||f.x>kForceLimit||
        f.y< -kForceLimit||f.y>kForceLimit||
        f.z< -kForceLimit||f.z>kForceLimit))a.fail();
}
inline bool valid(const Impact& i){
    return i.x>=-kForceLimit&&i.x<=kForceLimit&&
           i.y>=-kForceLimit&&i.y<=kForceLimit&&
           i.z>=-kForceLimit&&i.z<=kForceLimit;
}
inline void io(Archive& a,Impact& i){
    a(i.x,i.y,i.z,i.applyTick,i.pending);
    if(!a.writing()&&!valid(i))a.fail();
}
// Enqueue on the ECS owner thread after a physics contact barrier.
// Multiple contacts on a node/tick are merged with saturation, not lost.
// Callers must supply only validated, authoritative replayable inputs.
inline bool enqueueImpact(World& world,Entity node,std::uint32_t tick,
                          I dx,I dy,I dz){
    if(!world.alive(node)||!world.has<Node>(node)||
       !valid(Impact{dx,dy,dz,tick,true}))return false;
    Impact next;
    if(const auto* previous=static_cast<const World&>(world).tryGetConst<Impact>(node))
        next=*previous;
    if(next.pending && next.applyTick!=tick)return false;
    if(!next.pending){
        next={0,0,0,tick,true};
    }
    next.x=std::clamp(next.x+dx,-kForceLimit,kForceLimit);
    next.y=std::clamp(next.y+dy,-kForceLimit,kForceLimit);
    next.z=std::clamp(next.z+dz,-kForceLimit,kForceLimit);
    if(!world.has<Impact>(node))world.add<Impact>(node,next);
    else world.get<Impact>(node)=next;
    return true;
}
inline I limit(I n,I bound){return std::clamp(n,-bound,bound);}
inline bool valid(const Node& n){
    return n.drag>=0&&n.drag<=1000&&
           n.x>=-kPositionLimit&&n.x<=kPositionLimit&&
           n.y>=-kPositionLimit&&n.y<=kPositionLimit&&
           n.z>=-kPositionLimit&&n.z<=kPositionLimit&&
           n.restX>=-kPositionLimit&&n.restX<=kPositionLimit&&
           n.restY>=-kPositionLimit&&n.restY<=kPositionLimit&&
           n.restZ>=-kPositionLimit&&n.restZ<=kPositionLimit&&
           n.vx>=-kForceLimit&&n.vx<=kForceLimit&&
           n.vy>=-kForceLimit&&n.vy<=kForceLimit&&
           n.vz>=-kForceLimit&&n.vz<=kForceLimit;
}
inline bool valid(const Spring& s){
    return s.stiffness>=0&&s.stiffness<=1000&&
           s.restDx>=-kPositionLimit&&s.restDx<=kPositionLimit&&
           s.restDy>=-kPositionLimit&&s.restDy<=kPositionLimit&&
           s.restDz>=-kPositionLimit&&s.restDz<=kPositionLimit;
}
inline bool valid(const Force& f){
    return f.x>=-kForceLimit&&f.x<=kForceLimit&&
           f.y>=-kForceLimit&&f.y<=kForceLimit&&
           f.z>=-kForceLimit&&f.z<=kForceLimit;
}
// All calculations are staged. Writes to the native pools occur only on success.
// Graph edges hold full Entity generations; a stale link never rejoins a new node.
// A pure owner load resolver returns a staged continuous impulse in node
// units per tick, or nullopt on invalid input. It must not change the World.
using LoadOf=std::function<std::optional<std::array<I,3>>(const World&,Entity,const Node&)>;
bool advanceWithLoad(World& world,std::uint32_t tick,const LoadOf& load);
inline bool advance(World& world,std::uint32_t tick){return advanceWithLoad(world,tick,{});}
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Node>("morph.node",1);
    sim.registerPersistentComponent<Spring>("morph.spring",1);
    sim.registerPersistentComponent<Force>("morph.force",1);
    sim.registerPersistentComponent<Impact>("morph.impact",1);
}
inline void install(Simulation& sim,std::string name="morph.constraints"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Spring, Force>()
        .write<Node, Impact>().stage("morph"),[](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::morph
