#pragma once
#include "engine/mechanics/Namespace.h"
// railways: trains on a track graph with block signalling.
// Track segments have a length, a block id and optional station; a block holds at most one train. Trains follow a
// looping route of segments, accelerate and brake with fixed rates, reserve the next block before entering it (path
// signals: a train waits at the signal when the block is reserved), stop at stations on their route for a dwell time
// and report Arrived/Departed so the owner loads and unloads cargo. Deterministic: trains are processed in ascending id; reservations are
// granted to the lowest id first. Fixed math; record kind 213.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/fledge/Perks.h"
#include "engine/fledge/Rails.h"
#include <cstddef>
#include <cstring>
namespace nemi::lib::mechanics {
struct RailSegment {int64_t id=0,block=0,station=0;Real length=10_fx,speedLimit=30_fx;};
struct RailNetwork {std::map<int64_t,RailSegment> segments;};
struct TrainDef {int64_t id=0;std::vector<int64_t> route;Real maxSpeed=25_fx,accel=1_fx,brake=2_fx;uint32_t dwellTicks=120;};
struct TrainState {std::size_t leg=0;Real offset{},speed{};uint32_t dwellUntil=0;int64_t reserved=0;bool stopped=false,waiting=false,served=false;};   // served: station of this leg done
struct RailState {std::map<int64_t,TrainState> trains;std::map<int64_t,int64_t> blockOwner;uint32_t lastTick=0;bool initialized=false;};   // block -> train
enum class RailEventKind:uint8_t {Arrived,Departed,WaitingAtSignal,EnteredBlock};
struct RailEvent {RailEventKind kind{};int64_t train=0,segment=0,station=0;};
struct RailReport {std::vector<RailEvent> events;std::map<int64_t,std::pair<int64_t,Real>> positions;};   // train -> (segment, offset)
// Fledge reads these in place.
static_assert(sizeof(RailSegment)==40&&offsetof(RailSegment,length)==24&&sizeof(Real)==8);
namespace railDetail {
struct Train {int64_t id,first,many,stands;Real speed,faster,slower;};
struct State {int64_t id,leg,until,stands,waits,served;Real at,speed;};
static_assert(sizeof(Train)==56&&sizeof(State)==64);
template<class T> std::span<T> room(std::vector<int64_t>& row,std::size_t n){row.resize(n*sizeof(T)/8);return {reinterpret_cast<T*>(row.data()),n};}
// The network and the trains as rails.fdg takes them.
struct Rows {
    std::vector<int64_t> &tracks,&trains,&route;bool named=true;
    Rows(fledge::PerkRoom& r,const RailNetwork& n,const std::map<int64_t,TrainDef>& t):tracks(r.row()),trains(r.row()),route(r.row()){
        auto to=room<RailSegment>(tracks,n.segments.size()).begin();for(const auto& [id,s]:n.segments){named&=id==s.id;*to++=s;}
        auto at=room<Train>(trains,t.size()).begin();
        for(const auto& [id,d]:t){named&=id==d.id;*at++={id,int64_t(route.size()),int64_t(d.route.size()),d.dwellTicks,d.maxSpeed,d.accel,d.brake};route.insert(route.end(),d.route.begin(),d.route.end());}
    }
    operator fledge::RailRows()const{return {fledge::memoryOf(tracks),fledge::memoryOf(trains),route};}
};
}
inline bool valid(const RailNetwork& n){
    fledge::PerkRoom room;const railDetail::Rows rows(room,n,{});return rows.named&&fledge::soundTracks<Real>(fledge::memoryOf(rows.tracks));
}
inline bool valid(const RailNetwork& n,const std::map<int64_t,TrainDef>& t){fledge::PerkRoom room;const railDetail::Rows rows(room,n,t);return rows.named&&fledge::soundRails<Real>(rows);}
// Place every train at the start of its first segment and reserve that block. Fails when two trains share a block.
inline std::optional<RailState> placeTrains(const RailNetwork& n,const std::map<int64_t,TrainDef>& trains){
    fledge::PerkRoom room;const railDetail::Rows rows(room,n,trains);if(!rows.named)return std::nullopt;
    auto& blocks=room.row();fledge::placedTrains<Real>(rows,blocks);if(!blocks.empty()&&blocks[0]<0)return std::nullopt;
    RailState s;auto b=blocks.begin();for(const auto& [id,d]:trains){(void)d;s.blockOwner[*b]=id;s.trains[id].reserved=*b++;}
    return s;
}
inline std::optional<RailReport> stepRail(const RailNetwork& n,const std::map<int64_t,TrainDef>& trains,RailState& state,uint32_t tick,Real dt){
    std::optional<RailReport> out;
    if(!policyDtOk(dt)||!policyTickOk(state.initialized,state.lastTick,tick))return out;
    fledge::PerkRoom room;const railDetail::Rows rows(room,n,trains);if(!rows.named)return out;
    auto &words=room.row(),&blocks=room.row(),&told=room.row();const auto list=railDetail::room<railDetail::State>(words,state.trains.size());
    auto to=list.begin();for(const auto& [id,t]:state.trains)*to++={id,int64_t(t.leg),t.dwellUntil,t.stopped,t.waiting,t.served,t.offset,t.speed};
    for(const auto& [block,train]:state.blockOwner)fledge::put(blocks,block,train);
    fledge::stepRails<Real>(rows,fledge::memoryOf(words),blocks,tick,dt,told);
    if(told.empty()||told[0]<0)return out;
    auto& r=out.emplace();const int64_t* at=told.data()+1;to=list.begin();
    for(auto& [id,t]:state.trains){
        t.leg=std::size_t(to->leg);t.dwellUntil=uint32_t(to->until);t.stopped=to->stands!=0;t.waiting=to->waits!=0;t.served=to->served!=0;t.offset=to->at;t.speed=to->speed;++to;
        r.positions.emplace_hint(r.positions.end(),id,std::pair{*at++,t.offset});
    }
    r.events.reserve(std::size_t(told[0]));for(auto k=told[0];k>0;--k,at+=4)r.events.push_back({RailEventKind(at[0]),at[1],at[2],at[3]});
    const std::span<const int64_t> own(at,std::size_t(told.data()+told.size()-at));
    if(!std::equal(own.begin(),own.end(),blocks.begin(),blocks.end())){state.blockOwner.clear();for(std::size_t i=0;i<own.size();i+=2)state.blockOwner[own[i]]=own[i+1];}
    state.initialized=true;state.lastTick=tick;return out;
}
inline void io(Archive& a,TrainState& t){uint64_t leg=t.leg;a(leg,t.offset,t.speed,t.dwellUntil,t.reserved,t.stopped,t.waiting,t.served);t.leg=std::size_t(leg);}
inline void io(Archive& a,RailState& s){a(s.trains,s.blockOwner,s.lastTick,s.initialized);}
inline uint16_t stateKind(const RailState&){return 213;}
inline bool valid(const RailState& s){if(!policyPositiveKeys(s.trains)||!policyPositiveKeys(s.blockOwner))return false;for(auto& [b,t]:s.blockOwner)if(!s.trains.contains(t))return false;return true;}
}
