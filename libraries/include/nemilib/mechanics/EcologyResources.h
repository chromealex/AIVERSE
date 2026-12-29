#pragma once
#include "engine/mechanics/Namespace.h"
// survival-ecology: renewable resource nodes (berry bushes, trees, fish, grass). Harvests are applied first,
// sorted by (node, requester) and clamped to the amount left; a node that reaches 0 is depleted and waits
// regrowDelayTicks before it regrows. Every node regrows on ticks divisible by its periodTicks by
// regrowPerPeriod scaled by the weather growth factor (milli accumulators keep fractions). Integer only.
#include "engine/mechanics/fledge/Life.h"
#include <cstddef>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr int64_t kEcologyResourceLimit=1000000000000;
struct EcologyResourceNode {
    int64_t id=0,resource=0,region=0,amount=0,capacity=0,regrowPerPeriod=0,periodTicks=60,regrowDelayTicks=0;
    int64_t carry=0,depletedAt=-1;               // milli remainder; tick of depletion (-1 = not depleted)
    bool operator==(const EcologyResourceNode&)const=default;
};
struct EcologyResourceState {std::map<int64_t,EcologyResourceNode> nodes;int64_t lastTick=0;bool initialized=false;}; // record kind 109
struct EcologyResourceHarvest {int64_t node=0,requester=0,amount=0;};
struct EcologyResourceInput {std::vector<EcologyResourceHarvest> harvests;int64_t growthMilli=1000;std::map<int64_t,int64_t> regionGrowthMilli;}; // region factor multiplies the global one
enum class EcologyResourceEventKind:uint8_t {Harvested,Depleted,Regrowing,Full};
struct EcologyResourceEvent {EcologyResourceEventKind kind=EcologyResourceEventKind::Harvested;int64_t node=0,requester=0,value=0;};
struct EcologyResourceReport {std::vector<EcologyResourceEvent> events;std::map<int64_t,int64_t> taken;}; // node -> amount taken this tick

// Fledge reads nodes and harvests in place.
static_assert(sizeof(EcologyResourceNode)==10*sizeof(int64_t)&&offsetof(EcologyResourceNode,depletedAt)==9*sizeof(int64_t)&&sizeof(EcologyResourceHarvest)==3*sizeof(int64_t));
inline bool valid(const EcologyResourceNode& n){return fledge::soundBushes({&n.id,10});}
namespace detail_ecology_resources {
inline bool rows(fledge::LifeRow& to,const EcologyResourceState& s){
    if(s.nodes.size()>1000000||s.lastTick<0)return false;
    to.reserve(10*s.nodes.size());
    for(const auto& [id,n]:s.nodes){if(id!=n.id)return false;to.insert(to.end(),&n.id,&n.id+10);}
    return true;
}
}
inline bool valid(const EcologyResourceState& s){fledge::LifeRoom room;auto& rows=room.row();return detail_ecology_resources::rows(rows,s)&&fledge::soundBushes(rows);}
inline bool ecologyAddResource(EcologyResourceState& s,EcologyResourceNode n){if(!valid(n)||s.nodes.contains(n.id))return false;s.nodes.emplace(n.id,n);return true;}
inline int64_t ecologyResourceAmount(const EcologyResourceState& s,int64_t node){auto it=s.nodes.find(node);return it==s.nodes.end()?0:it->second.amount;}
// The rules are in engine/fledge/ecology.fdg.
inline std::optional<EcologyResourceReport> stepEcologyResources(EcologyResourceState& state,int64_t tick,const EcologyResourceInput& in){
    std::optional<EcologyResourceReport> out;
    if(tick<0||(state.initialized&&tick<=state.lastTick)||in.harvests.size()>1000000)return out;
    fledge::LifeRoom room;auto &nodes=room.row(),&factors=room.row(),&events=room.row();
    if(!detail_ecology_resources::rows(nodes,state))return out;
    for(const auto& [r,f]:in.regionGrowthMilli)factors.insert(factors.end(),{r,f});
    const int64_t* wants=in.harvests.empty()?nullptr:&in.harvests.front().node;
    if(!fledge::growBushes(nodes,tick,{wants,3*in.harvests.size()},factors,in.growthMilli,events))return out;
    const int64_t* at=nodes.data();
    for(auto& [id,n]:state.nodes){(void)id;n.amount=at[3];n.carry=at[8];n.depletedAt=at[9];at+=10;}
    auto& r=out.emplace();r.events.reserve(events.size()/4);
    for(std::size_t i=0;i<events.size();i+=4){
        r.events.push_back({EcologyResourceEventKind(events[i]),events[i+1],events[i+2],events[i+3]});
        if(events[i]==0)r.taken[events[i+1]]+=events[i+3];
    }
    state.lastTick=tick;state.initialized=true;return out;
}
}
