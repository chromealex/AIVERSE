// Planetary CROWD reservation planner (who gets which place: engine/fledge/crowd_ways.fdg). Movement, pathing, grounding and
// avoidance remain with the existing authoritative host, never this planner.
#pragma once
#include "CrowdEcs.h"
#include "engine/world/CrowdWays.h"
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/sim/CommonComponents.h"
#include <algorithm>
#include <optional>
#include <utility>
#include <vector>

namespace nemi::crowd {
struct SurfaceSlotIntent {
    Entity agent=kNullEntity,slot=kNullEntity;
    Vec3 target{};
    int body=-1;
};
struct SurfaceSlotPlan {
    std::vector<std::pair<Entity,Agent>> agents;
    std::vector<SurfaceSlotIntent> intents;
};
// Eligibility is owner-specific, pure, and read-only. It may reject a
// non-mobile actor, off-map/transit or unsupported movement layer. Slot
// eligibility can check canonical navigation passability/clearance.
template<class Eligible,class AcceptSlot>
inline std::optional<SurfaceSlotPlan> planSurfaceSlots(const World& read,
        const game::Surface& surface,uint32_t tick,
        const Eligible& eligible,const AcceptSlot& acceptSlot){
    if(read.countExisting<Agent>()>kMaxAgents||
       read.countExisting<Slot>()>kMaxSlots||
       read.countExisting<Preference>()>kMaxPreferences)return {};
    namespace wp=lib::worldprocess;
    SurfaceSlotPlan plan;
    read.eachExistingConst<Agent>([&](Entity e,const Agent& a){
        if(read.alive(e))plan.agents.push_back({e,a});
    });
    const auto byId=[](const auto& a,const auto& b){return a.first.packed()<b.first.packed();};
    std::sort(plan.agents.begin(),plan.agents.end(),byId);
    bool all=true,any=false;
    for(const auto& [e,a]:plan.agents){
        (void)e;if(!valid(a))return {};
        all&=a.sampledTick==tick;any|=a.sampledTick==tick;
    }
    if(all){plan.agents.clear();return plan;}
    if(any)return {};
    std::vector<std::pair<Entity,Slot>> found;
    read.eachExistingConst<Slot>([&](Entity e,const Slot& s){
        if(read.alive(e))found.push_back({e,s});
    });
    std::sort(found.begin(),found.end(),byId);
    std::vector<Entity> slots,agents;std::vector<int32_t> slotBodies,bodies;std::vector<wp::SurfaceFrame> available;
    for(const auto& [e,s]:found){
        if(!valid(s))return {};
        const auto* tr=read.tryGetConst<Transform>(e);
        if(!s.enabled||!tr)continue;
        const auto frame=wp::surfaceFrame(&surface,tr->pos);
        if(!frame)continue;
        slots.push_back(e);slotBodies.push_back(frame->body);available.push_back(*frame);
    }
    for(const auto& [e,a]:plan.agents){
        const auto* tr=read.tryGetConst<Transform>(e);
        const auto frame=a.enabled&&tr&&eligible(e)?wp::surfaceFrame(&surface,tr->pos):std::nullopt;
        agents.push_back(e);bodies.push_back(frame?frame->body:-1);
    }
    struct Ask {const AcceptSlot& accept;const std::vector<Entity>& agents;const std::vector<wp::SurfaceFrame>& places;} ask{acceptSlot,agents,available};
    const auto assignment=placesOnGround(read,agents,bodies,slots,slotBodies,&ask,[](void* o,int32_t a,int32_t s){
        const auto& q=*static_cast<const Ask*>(o);return bool(q.accept(q.agents[size_t(a)],q.places[size_t(s)]));
    });
    for(size_t i=0;i<plan.agents.size();++i){
        auto& [e,a]=plan.agents[i];
        a.sampledTick=tick;
        a.allocated=kNullEntity;
        if(assignment[i]<0)continue;
        const auto& slot=available[size_t(assignment[i])];
        a.allocated=slots[size_t(assignment[i])];
        plan.intents.push_back({e,a.allocated,slot.origin,slot.body});
    }
    return plan;
}
inline bool commitSurfaceSlots(World& world,const SurfaceSlotPlan& plan){
    if(plan.agents.empty())return true;
    const World& read=world;
    for(const auto& [e,a]:plan.agents)
        if(!read.alive(e)||!read.has<Agent>(e)||!valid(a))return false;
    if(!world.prepareExistingWrite<Agent>())return false;
    for(const auto& [e,a]:plan.agents)world.get<Agent>(e)=a;
    return true;
}
} // namespace nemi::crowd
