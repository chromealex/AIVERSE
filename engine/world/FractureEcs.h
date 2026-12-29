// FRACTURE: persistent ECS support-graph collapse, not a second physics/damage engine.
// PHYSIS owns environmental stress and its fracture outbox; Box3D/TerraWeave own actual motion.
#pragma once
#include "engine/sim/Simulation.h"
#include "engine/world/WorldProcesses.h"
#include "engine/core/GraphSupportCache.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace nemi::fracture {
inline constexpr std::size_t kMaxMembers=16384;
inline constexpr std::size_t kMaxBonds=65536;
inline constexpr std::int64_t kMaxBondStrength=1000000000;

// Attached to any scene member/entity; enabled topology is an opt-in capability.
// `broken` is set ONLY by the host's authoritative damage/PHYSIS adapter.
// `detached` is a latched authoritative structural outcome. Reattachment is
// an explicit trusted repair transaction, not an automatic graph recomputation.
struct Member {
    bool anchored=false;
    bool broken=false;
    bool detached=false;
};
struct Bond {
    Entity first=kNullEntity,second=kNullEntity;
    std::int64_t strength=1; // authoring units, strictly positive
    std::int64_t damage=0;   // 0..strength; >=strength means severed
    bool enabled=true;
};
enum class Delivery:std::uint8_t {Empty=0,Pending=1,Acknowledged=2};
// Optional durable output on each Member entity. Not the PHYSIS outbox: this
// outbox records a structural SUPPORT LOSS, not the original stress fracture.
struct Collapse {
    std::uint64_t eventKey=0;
    std::uint32_t detachedTick=0;
    Delivery delivery=Delivery::Empty;
};
struct Event {
    Entity entity=kNullEntity;
    std::uint64_t key=0;
    std::uint32_t tick=0;
};

inline void io(Archive& a,Member& v){a(v.anchored,v.broken,v.detached);}
inline void io(Archive& a,Bond& v){
    a(v.first,v.second,v.strength,v.damage,v.enabled);
    if(!a.writing()&&(v.strength<=0||v.strength>kMaxBondStrength||
                       v.damage<0||v.damage>v.strength))a.fail();
}
inline void io(Archive& a,Collapse& v){
    a(v.eventKey,v.detachedTick,v.delivery);
    if(!a.writing()&&(static_cast<std::uint8_t>(v.delivery)>2||
        (v.delivery!=Delivery::Empty&&v.eventKey==0)))a.fail();
}
std::uint64_t collapseEventKey(Entity e,std::uint32_t tick);
inline bool validBond(const Bond& bond){
    return bond.enabled && bond.first!=bond.second &&
           bond.strength>0 && bond.strength<=kMaxBondStrength &&
           bond.damage>=0 && bond.damage<bond.strength;
}

// Caller-owned derived cache. Compare the exact generation-safe membership
// on every invocation, including after rollback or direct edits.
struct SupportCache {
    std::vector<std::int64_t> memberIds;
    lib::SupportGraphCache graph;
};

// In Fledge: engine/fledge/supports.fdg; the C++ side is engine/world/fledge/Fracture.cpp.
// System stage: reads Members/Bonds, writes Member.detached and optional Collapse
// output. No entity creation, no global mutable graph, no RNG or float.
// The host should invoke it after authoritative damage/PHYSIS and before the
// host's durable detach + Box3D processing barrier.
bool advance(World& world,std::uint32_t tick,SupportCache& cache,
             lib::SupportGraphActivity* activity=nullptr);
inline bool advance(World& world,std::uint32_t tick){
    SupportCache cache;
    return advance(world,tick,cache);
}
inline std::vector<Event> pending(const World& world){
    std::vector<Event> events;
    world.eachExistingConst<Collapse>([&](Entity e,const Collapse& c){
        if(world.alive(e)&&world.has<Member>(e)&&
           world.tryGetConst<Member>(e)->detached&&
           c.delivery==Delivery::Pending&&c.eventKey)
            events.push_back({e,c.eventKey,c.detachedTick});
    });
    std::sort(events.begin(),events.end(),[](const Event& a,const Event& b){
        return a.entity.packed()<b.entity.packed();
    });
    return events;
}
// Acknowledge ONLY after recording the physical/terrain consequence durably.
// Wrong generation, key, tick or duplicate confirmation leave ECS unchanged.
inline bool acknowledge(World& world,const Event& event){
    if(!world.alive(event.entity))return false;
    const auto& read=static_cast<const World&>(world);
    const auto* member=read.tryGetConst<Member>(event.entity);
    const auto* box=read.tryGetConst<Collapse>(event.entity);
    if(!member||!member->detached||!box||box->delivery!=Delivery::Pending||
       box->eventKey!=event.key||box->detachedTick!=event.tick)return false;
    world.get<Collapse>(event.entity).delivery=Delivery::Acknowledged;
    return true;
}
// Trusted repair/reconstruction transition. The host must first rebuild
// physical objects, repair relevant Bonds and clear any PHYSIS stress latch.
// Preserve old event identity as a tombstone; the old event cannot be re-acked.
// Reusing a collapsed member inside the original tick is forbidden.
inline bool rearmAfterRepair(World& world,const Event& acknowledged,
                             std::uint32_t currentTick){
    if(!world.alive(acknowledged.entity))return false;
    const World& read=world;
    const auto* member=read.tryGetConst<Member>(acknowledged.entity);
    const auto* box=read.tryGetConst<Collapse>(acknowledged.entity);
    if(!member||!member->detached||!box||
       box->delivery!=Delivery::Acknowledged ||
       box->eventKey!=acknowledged.key ||
       box->detachedTick!=acknowledged.tick ||
       currentTick<=box->detachedTick)return false;
    auto& mutableMember=world.get<Member>(acknowledged.entity);
    mutableMember.detached=false;
    mutableMember.broken=false;
    // Keep `eventKey` and `detachedTick` so old confirmations remain invalid.
    world.get<Collapse>(acknowledged.entity).delivery=Delivery::Empty;
    return true;
}
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Member>("fracture.member",1);
    sim.registerPersistentComponent<Bond>("fracture.bond",1);
    sim.registerPersistentComponent<Collapse>("fracture.collapse",1);
}
inline void install(Simulation& sim,std::string name="fracture.support"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Bond>()
        .write<Member, Collapse>().stage("fracture"),[cache=SupportCache{}](Simulation& s) mutable {
        (void)advance(s.world(),s.tick(),cache);
    });
}
} // namespace nemi::fracture
