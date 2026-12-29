#pragma once
#include "engine/mechanics/Namespace.h"
// utility-networks: pressure-driven fluid networks and heat exchange between rooms, next to ColonyPower.h (electric and
// simple fluid balance) and production-networks (item transport).
// - Fluid: nodes are sources (fixed pressure head, max output), sinks (demand per tick), tanks (capacity, level; pressure
//   rises with fill) and junctions; pipes have conductance and a flow cap, pumps add head along a pipe, valves close it.
//   Each tick: junction pressures relax for a fixed number of Gauss-Seidel sweeps, pipe flows follow the pressure
//   difference (clamped), then volumes move with exact conservation (sources pay what leaves them, sinks receive at most
//   their demand, tanks never go negative or overflow; the rest is reported as shortfall/spill).
// - Heat: rooms with heat capacity and temperature, links with conductance (walls, doors open/closed), an outdoor
//   boundary, heaters/coolers with power and an optional thermostat target. Explicit integration with symmetric
//   exchanges (energy conserved up to the outdoor boundary and devices), clamped for stability.
// Integer milli units; ascending ids; record kinds 211 (FluidState) and 212 (HeatState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Life.h"
namespace nemi::lib::mechanics {
enum class FluidNodeKind:uint8_t {Source,Sink,Tank,Junction};
struct FluidNode {int64_t id=0;FluidNodeKind kind=FluidNodeKind::Junction;int64_t head=0,maxOutput=0,demand=0,capacity=0,elevation=0;};   // pressures/volumes in milli
struct FluidPipe {int64_t id=0,a=0,b=0;int64_t conductanceMilli=1000,maxFlow=1000,pumpHead=0;bool open=true;};   // pump pushes a -> b
struct FluidNetwork {std::map<int64_t,FluidNode> nodes;std::map<int64_t,FluidPipe> pipes;uint32_t sweeps=16;};
struct FluidState {std::map<int64_t,int64_t> tankLevel,pressure;std::map<int64_t,bool> valves;uint32_t lastTick=0;bool initialized=false;};   // valves override pipe.open
struct FluidReport {std::map<int64_t,int64_t> flow,delivered,shortfall,spilled,pressure;};
namespace detail_utility {
// Rows of ids that rise, for looking them up: mostly they count from 1.
inline int64_t rowOf(std::span<const int64_t> rows,std::size_t step,int64_t id){
    const std::size_t many=rows.size()/step;if(id>0&&std::size_t(id)<=many&&rows[step*(std::size_t(id)-1)]==id)return id-1;
    std::size_t low=0,high=many;while(low<high){const auto middle=(low+high)/2;if(rows[step*middle]<id)low=middle+1;else high=middle;}
    return low<many&&rows[step*low]==id?int64_t(low):-1;
}
// Nodes and pipes as pipes.fdg takes them; `ids` are those of the nodes.
inline bool rows(const FluidNetwork& n,const FluidState* s,fledge::LifeRow& ids,fledge::LifeRow& nodes,fledge::LifeRow& pipes){
    if(n.nodes.size()>kPolicyMaxObjects||n.pipes.size()>kPolicyMaxObjects)return false;
    for(const auto& [id,x]:n.nodes){
        if(id!=x.id||id<=0)return false;
        int64_t level=0,pressure=0,had=0;
        if(s&&x.kind==FluidNodeKind::Tank){if(auto it=s->tankLevel.find(id);it!=s->tankLevel.end())level=it->second;}
        else if(s&&x.kind==FluidNodeKind::Junction)if(auto it=s->pressure.find(id);it!=s->pressure.end()){pressure=it->second;had=1;}
        ids.push_back(id);nodes.insert(nodes.end(),{int64_t(x.kind),x.head,x.maxOutput,x.demand,x.capacity,x.elevation,level,pressure,had});
    }
    for(const auto& [id,p]:n.pipes){
        if(id!=p.id||id<=0)return false;
        bool open=p.open;if(s)if(auto v=s->valves.find(id);v!=s->valves.end())open=v->second;
        pipes.insert(pipes.end(),{rowOf(ids,1,p.a),rowOf(ids,1,p.b),p.conductanceMilli,p.maxFlow,p.pumpHead,int64_t(open),0});
    }
    return true;
}
}
// The rules are in engine/fledge/pipes.fdg.
inline bool valid(const FluidNetwork& n){
    fledge::LifeRoom room;auto &ids=room.row(),&nodes=room.row(),&pipes=room.row();
    return detail_utility::rows(n,nullptr,ids,nodes,pipes)&&fledge::soundPipes(n.sweeps,nodes,pipes);
}
inline int64_t nodePressure(const FluidNetwork& n,const FluidState& s,const FluidNode& x){
    switch(x.kind){case FluidNodeKind::Source:return x.head+x.elevation;
    case FluidNodeKind::Tank:{auto it=s.tankLevel.find(x.id);int64_t lvl=it==s.tankLevel.end()?0:it->second;return x.head*lvl/x.capacity+x.elevation;}
    case FluidNodeKind::Sink:return x.elevation;default:{auto it=s.pressure.find(x.id);return it==s.pressure.end()?x.elevation:it->second;}}
    (void)n;
}
inline std::optional<FluidReport> stepFluid(const FluidNetwork& n,FluidState& state,uint32_t tick){
    std::optional<FluidReport> out;
    if(!policyTickOk(state.initialized,state.lastTick,tick))return out;
    fledge::LifeRoom room;auto &ids=room.row(),&nodes=room.row(),&pipes=room.row(),&told=room.row();
    if(!detail_utility::rows(n,&state,ids,nodes,pipes))return out;
    for(const auto& [id,l]:state.tankLevel){(void)l;auto it=n.nodes.find(id);if(it==n.nodes.end()||it->second.kind!=FluidNodeKind::Tank)return out;}
    if(!fledge::flowPipes(n.sweeps,nodes,pipes,told))return out;
    auto& r=out.emplace();state.initialized=true;state.lastTick=tick;
    const auto add=[](std::map<int64_t,int64_t>& to,int64_t id,int64_t v){to.emplace_hint(to.end(),id,v);};
    const int64_t* p=pipes.data();for(const auto& [id,x]:n.pipes){(void)x;add(r.flow,id,p[6]);p+=7;}
    const int64_t *x=nodes.data(),*t=told.data();
    auto level=state.tankLevel.begin();auto pressure=state.pressure.begin();
    for(const auto id:ids){
        add(r.pressure,id,x[7]);if(t[2])add(r.spilled,id,t[2]);
        if(x[0]==int64_t(FluidNodeKind::Sink)){add(r.delivered,id,t[0]);add(r.shortfall,id,t[1]);}
        else if(x[0]==int64_t(FluidNodeKind::Tank)){
            while(level!=state.tankLevel.end()&&level->first<id)++level;
            const bool had=level!=state.tankLevel.end()&&level->first==id;
            if(!x[6]){if(had)level=state.tankLevel.erase(level);}
            else if(had)level->second=x[6];
            else level=state.tankLevel.emplace_hint(level,id,x[6]);
        }else if(x[0]==int64_t(FluidNodeKind::Junction)){
            while(pressure!=state.pressure.end()&&pressure->first<id)++pressure;
            if(pressure!=state.pressure.end()&&pressure->first==id)pressure->second=x[7];else pressure=state.pressure.emplace_hint(pressure,id,x[7]);
        }
        x+=9;t+=3;
    }
    return out;
}
inline void io(Archive& a,FluidState& s){a(s.tankLevel,s.pressure,s.valves,s.lastTick,s.initialized);}
inline uint16_t stateKind(const FluidState&){return 211;}
inline bool valid(const FluidState& s){for(auto& [id,l]:s.tankLevel)if(id<=0||l<0)return false;return policyPositiveKeys(s.pressure)&&policyPositiveKeys(s.valves);}

// ---- Heat.
struct HeatRoom {int64_t id=0;int64_t capacity=1000;};                         // energy (milli) per milli-degree
struct HeatLink {int64_t id=0,a=0,b=0;int64_t conductance=10;bool open=true;int64_t openConductance=0;};   // b = 0: outdoors; openConductance used when a door link is open
struct HeatDevice {int64_t id=0,room=0;int64_t power=0;int64_t target=INT64_MIN;};   // power >0 heats, <0 cools (energy per tick); target: thermostat in milli-degrees
struct HeatNetwork {std::map<int64_t,HeatRoom> rooms;std::map<int64_t,HeatLink> links;std::map<int64_t,HeatDevice> devices;};
struct HeatState {std::map<int64_t,int64_t> temperature;std::map<int64_t,bool> doorOpen;std::map<int64_t,bool> deviceOn;uint32_t lastTick=0;bool initialized=false;};
struct HeatReport {std::map<int64_t,int64_t> temperature,deviceEnergy;int64_t outdoorExchange=0;};
namespace detail_utility {
struct HeatRows {fledge::LifeRow &ids,&rooms,&walls,&devices;explicit HeatRows(fledge::LifeRoom& r):ids(r.row()),rooms(r.row()),walls(r.row()),devices(r.row()){}};
inline bool rows(const HeatNetwork& n,const HeatState* s,int64_t outdoor,HeatRows& to){
    for(const auto& [id,r]:n.rooms){
        if(id!=r.id||id<=0)return false;
        int64_t warm=outdoor;if(s)if(auto it=s->temperature.find(id);it!=s->temperature.end())warm=it->second;
        to.ids.push_back(id);to.rooms.insert(to.rooms.end(),{r.capacity,warm});
    }
    for(const auto& [id,l]:n.links){
        if(id!=l.id||id<=0)return false;
        bool open=l.open;if(s&&!s->doorOpen.empty())if(auto it=s->doorOpen.find(id);it!=s->doorOpen.end())open=it->second;
        const auto b=l.b?rowOf(to.ids,1,l.b):-1;
        to.walls.insert(to.walls.end(),{rowOf(to.ids,1,l.a),l.b&&b<0?-2:b,l.conductance,l.openConductance,int64_t(open)});
    }
    for(const auto& [id,d]:n.devices){
        if(id!=d.id||id<=0)return false;
        bool on=true;if(s&&!s->deviceOn.empty())if(auto it=s->deviceOn.find(id);it!=s->deviceOn.end())on=it->second;
        to.devices.insert(to.devices.end(),{rowOf(to.ids,1,d.room),d.power,int64_t(d.target!=INT64_MIN),d.target,int64_t(on),0});
    }
    return true;
}
}
inline bool valid(const HeatNetwork& n){fledge::LifeRoom room;detail_utility::HeatRows h(room);return detail_utility::rows(n,nullptr,0,h)&&fledge::soundRooms(h.rooms,h.walls,h.devices);}
inline std::optional<HeatReport> stepHeat(const HeatNetwork& n,HeatState& state,uint32_t tick,int64_t outdoorMilli){
    std::optional<HeatReport> out;
    if(!policyTickOk(state.initialized,state.lastTick,tick))return out;
    fledge::LifeRoom room;detail_utility::HeatRows h(room);int64_t gone=0;
    if(!detail_utility::rows(n,&state,outdoorMilli,h)||!fledge::warmRooms(h.rooms,h.walls,h.devices,outdoorMilli,gone))return out;
    auto& r=out.emplace();r.outdoorExchange=gone;state.initialized=true;state.lastTick=tick;
    const int64_t* d=h.devices.data();for(const auto& [id,x]:n.devices){(void)x;if(d[5])r.deviceEnergy.emplace_hint(r.deviceEnergy.end(),id,d[1]);d+=6;}
    const int64_t* t=h.rooms.data()+1;auto it=state.temperature.begin();
    for(const auto id:h.ids){
        r.temperature.emplace_hint(r.temperature.end(),id,*t);
        while(it!=state.temperature.end()&&it->first<id)++it;
        if(it!=state.temperature.end()&&it->first==id)it->second=*t;else it=state.temperature.emplace_hint(it,id,*t);
        t+=2;
    }
    return out;
}
inline void io(Archive& a,HeatState& s){a(s.temperature,s.doorOpen,s.deviceOn,s.lastTick,s.initialized);}
inline uint16_t stateKind(const HeatState&){return 212;}
inline bool valid(const HeatState& s){return policyPositiveKeys(s.temperature)&&policyPositiveKeys(s.doorOpen)&&policyPositiveKeys(s.deviceOn);}
}
