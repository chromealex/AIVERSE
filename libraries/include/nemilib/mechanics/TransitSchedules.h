#pragma once
#include "engine/mechanics/Namespace.h"
// transit-schedules: public transport and goods flows over a stop graph (buses, trams, metro, ferries, freight).
// - Lines: ordered stops with travel ticks between them, a fleet size and a headway; departures are generated from
//   the timetable (first departure + k * headway), vehicles have capacity.
// - Journeys: aggregated demand (origin stop, destination stop, passengers or cargo units per day) is assigned to the
//   fastest route with transfers by a deterministic earliest-arrival search over the timetable (RAPTOR-like, bounded
//   transfers), with a walking/transfer penalty.
// - Simulation: per tick, vehicles board waiting groups up to capacity in FIFO order, unload at destinations or
//   transfer stops; overloaded stops are reported (congestion diagnostics: waiting count, average wait, load factor).
// Integer ticks, ascending ids; record kind 215 (TransitState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Society.h"
namespace nemi::lib::mechanics {
struct TransitLine {int64_t id=0;std::vector<int64_t> stops;std::vector<uint32_t> travel;uint32_t firstDeparture=0,headway=600,lastDeparture=UINT32_MAX;int64_t capacity=60;bool loop=false;};
struct TransitNetwork {std::map<int64_t,TransitLine> lines;std::set<int64_t> stops;uint32_t transferTicks=60;uint32_t maxTransfers=3;};
struct TransitDemand {int64_t id=0,from=0,to=0,units=0;uint32_t spawnEvery=60;};          // units per spawn
struct Leg {int64_t line=0,board=0,alight=0;};
struct TransitRoute {std::vector<Leg> legs;uint32_t arrival=0;};
struct WaitingGroup {int64_t demand=0,units=0;uint32_t since=0;std::size_t leg=0;};        // leg index into the demand's route
struct TransitVehicle {int64_t line=0;uint32_t departure=0;std::size_t stopIndex=0;uint32_t nextArrival=0;std::vector<WaitingGroup> onboard{};};
struct TransitState {std::map<int64_t,std::vector<WaitingGroup>> waiting;std::map<std::pair<int64_t,uint32_t>,TransitVehicle> vehicles;std::map<int64_t,TransitRoute> routes;
    int64_t delivered=0,totalWait=0;uint32_t lastTick=0;bool initialized=false;};
struct StopLoad {int64_t stop=0,waiting=0;uint32_t oldest=0;};
struct TransitReport {std::vector<StopLoad> stops;int64_t delivered=0,boarded=0,leftBehind=0;std::map<int64_t,int64_t> lineLoadMilli;};

namespace detail_transit {
inline fledge::TransitRows rows(fledge::LifeRoom& room,const TransitNetwork& n){
    fledge::TransitRows out(room);out.change=n.transferTicks;out.most=n.maxTransfers;out.known.assign(n.stops.begin(),n.stops.end());auto* w=fledge::rowEnd(out.lines,8*n.lines.size());
    for(const auto& [id,l]:n.lines){const auto from=int64_t(out.stops.size());const bool fits=l.travel.size()+1==l.stops.size();
        out.stops.insert(out.stops.end(),l.stops.begin(),l.stops.end());auto* t=fledge::rowEnd(out.travel,l.stops.size());if(fits)for(const auto x:l.travel)*t++=x;
        fledge::rowWrite(w,id,from,int64_t(out.stops.size()),l.firstDeparture,l.headway,l.lastDeparture,l.capacity,id!=l.id||!fits);}
    return out;
}
inline void legs(std::vector<Leg>& to,fledge::LifeWords w){to.reserve(w.size()/3);for(std::size_t i=0;i<w.size();i+=3)to.push_back({w[i],w[i+1],w[i+2]});}
}
inline bool valid(const TransitNetwork& n){fledge::LifeRoom room;return fledge::soundTransit(detail_transit::rows(room,n));}
// Earliest-arrival route with up to maxTransfers changes. The rules are in engine/fledge/transit.fdg.
inline std::optional<TransitRoute> planTransit(const TransitNetwork& n,int64_t from,int64_t to,uint32_t time){
    fledge::LifeRoom room;const auto way=fledge::transitWay(detail_transit::rows(room,n),from,to,time);std::optional<TransitRoute> out;if(way.empty())return out;
    out.emplace().arrival=uint32_t(way[0]);detail_transit::legs(out->legs,fledge::LifeWords(way).subspan(1));return out;
}
inline std::optional<TransitReport> stepTransit(const TransitNetwork& n,std::span<const TransitDemand> demand,TransitState& state,uint32_t tick){
    std::optional<TransitReport> report;if(!policyTickOk(state.initialized,state.lastTick,tick))return report;
    fledge::LifeRoom room;const auto net=detail_transit::rows(room,n);fledge::TransitNow now(room);auto& wishes=room.row();
    for(const auto& [stop,list]:state.waiting){auto* w=fledge::rowEnd(now.groups,5*list.size());for(const auto& g:list)fledge::rowWrite(w,stop,g.demand,g.units,g.since,int64_t(g.leg));}
    {auto* w=fledge::rowEnd(now.vehicles,6*state.vehicles.size());
        for(const auto& [key,v]:state.vehicles){const auto from=int64_t(now.riders.size()/4);auto* to=fledge::rowEnd(now.riders,4*v.onboard.size());for(const auto& g:v.onboard)fledge::rowWrite(to,g.demand,g.units,g.since,int64_t(g.leg));
            fledge::rowWrite(w,key.first,key.second,int64_t(v.stopIndex),v.nextArrival,from,int64_t(now.riders.size()/4));}}
    {auto* w=fledge::rowEnd(now.routes,3*state.routes.size());
        for(const auto& [id,r]:state.routes){const auto from=int64_t(now.legs.size()/3);auto* to=fledge::rowEnd(now.legs,3*r.legs.size());for(const auto& l:r.legs)fledge::rowWrite(to,l.line,l.board,l.alight);fledge::rowWrite(w,id,from,int64_t(now.legs.size()/3));}}
    {auto* w=fledge::rowEnd(wishes,5*demand.size());for(const auto& d:demand)fledge::rowWrite(w,d.id,d.from,d.to,d.units,d.spawnEvery);}
    fledge::SocietyRow out;std::array<int32_t,8> sizes{};std::array<int64_t,4> sums{};
    if(!fledge::stepTransitRows(net,now,wishes,tick,out,sizes,sums))return report;
    const auto groups=out.part(sizes[0]),vehicles=out.part(sizes[1]),riders=out.part(sizes[2]),routes=out.part(sizes[3]),legs=out.part(sizes[4]),stops=out.part(sizes[5]),lines=out.part(sizes[6]);
    auto& r=report.emplace();r.delivered=sums[0];r.boarded=sums[1];r.leftBehind=sums[2];state.delivered+=sums[0];state.totalWait+=sums[3];
    const auto group=[](const int64_t* g){return WaitingGroup{g[0],g[1],uint32_t(g[2]),std::size_t(g[3])};};
    if(!std::ranges::equal(groups,now.groups)){auto it=state.waiting.begin();
        for(std::size_t i=0;i<groups.size();){const auto stop=groups[i];while(it!=state.waiting.end()&&it->first<stop)it=state.waiting.erase(it);
            if(it==state.waiting.end()||it->first!=stop)it=state.waiting.emplace_hint(it,stop,std::vector<WaitingGroup>{});
            auto& list=it->second;list.clear();for(;i<groups.size()&&groups[i]==stop;i+=5)list.push_back(group(&groups[i+1]));++it;}
        state.waiting.erase(it,state.waiting.end());}
    if(!std::ranges::equal(vehicles,now.vehicles)||!std::ranges::equal(riders,now.riders)){auto it=state.vehicles.begin();
        for(std::size_t i=0;i<vehicles.size();i+=6){const auto* w=&vehicles[i];const std::pair<int64_t,uint32_t> key{w[0],uint32_t(w[1])};while(it!=state.vehicles.end()&&it->first<key)it=state.vehicles.erase(it);
            if(it==state.vehicles.end()||it->first!=key)it=state.vehicles.emplace_hint(it,key,TransitVehicle{key.first,key.second});
            auto& v=it->second;v.stopIndex=std::size_t(w[2]);v.nextArrival=uint32_t(w[3]);v.onboard.clear();for(auto k=w[4];k<w[5];++k)v.onboard.push_back(group(&riders[std::size_t(4*k)]));++it;}
        state.vehicles.erase(it,state.vehicles.end());}
    for(std::size_t i=0;i<routes.size();i+=4){auto& route=state.routes[routes[i]];route.arrival=uint32_t(routes[i+3]);detail_transit::legs(route.legs,legs.subspan(std::size_t(3*routes[i+1]),std::size_t(3*(routes[i+2]-routes[i+1]))));}
    r.stops.reserve(stops.size()/3);for(std::size_t i=0;i<stops.size();i+=3)r.stops.push_back({stops[i],stops[i+1],uint32_t(stops[i+2])});
    for(std::size_t i=0;i<lines.size();i+=2)r.lineLoadMilli.emplace_hint(r.lineLoadMilli.end(),lines[i],lines[i+1]);
    state.lastTick=tick;state.initialized=true;return report;
}
inline void io(Archive& a,Leg& l){a(l.line,l.board,l.alight);}
inline void io(Archive& a,TransitRoute& r){a(r.legs,r.arrival);}
inline void io(Archive& a,WaitingGroup& g){uint64_t leg=g.leg;a(g.demand,g.units,g.since,leg);g.leg=std::size_t(leg);}
inline void io(Archive& a,TransitVehicle& v){uint64_t i=v.stopIndex;a(v.line,v.departure,i,v.nextArrival,v.onboard);v.stopIndex=std::size_t(i);}
inline void io(Archive& a,TransitState& s){a(s.waiting,s.vehicles,s.routes,s.delivered,s.totalWait,s.lastTick,s.initialized);}
inline uint16_t stateKind(const TransitState&){return 215;}
inline bool valid(const TransitState& s){for(auto& [k,q]:s.waiting)for(auto& g:q){auto r=s.routes.find(g.demand);if(r==s.routes.end()||g.leg>=r->second.legs.size()||g.units<=0)return false;}
    for(auto& [k,v]:s.vehicles)for(auto& g:v.onboard){auto r=s.routes.find(g.demand);if(r==s.routes.end()||g.leg>=r->second.legs.size())return false;}return true;}
}
