#pragma once
#include "engine/game/Native.h"
#include <aiverselib/BehaviorGameInteractions.h>

namespace ai_gather_demo {
using namespace aiverse;
using namespace aiverse::lib;

// One canonical reservation book for this project's explicitly allocated slots.
// The lease scope is an index over this book, not another capacity owner.
struct GatherBook {systems::ReservationBook book;};
inline void io(Archive& a,GatherBook& b){
    auto& rows=b.book.tickets;
    if(a.writing()&&rows.size()>256){a.fail();return;}
    std::uint32_t count=static_cast<std::uint32_t>(rows.size());a(count);
    if(!a.ok()||count>256){a.fail();return;}
    if(!a.writing())rows.clear();
    auto transfer=[&](std::int64_t& ticket,std::int64_t& owner,std::int64_t& key){
        a(ticket,owner,key);
        if(ticket<=0||owner<=0||key<=0)a.fail();
    };
    if(a.writing()){
        for(const auto& [id,r]:rows){
            if(r.amounts.size()!=1||r.amounts.begin()->second!=1){a.fail();return;}
            auto ticket=id,owner=r.owner,key=r.amounts.begin()->first;transfer(ticket,owner,key);
        }
    }else{
        std::int64_t previous=0;
        for(std::uint32_t i=0;i<count&&a.ok();++i){
            std::int64_t ticket=0,owner=0,key=0;transfer(ticket,owner,key);
            if(!a.ok()||ticket<=previous){a.fail();return;}
            rows.emplace(ticket,systems::Reservation{owner,{{key,1}}});previous=ticket;
        }
    }
}
struct GatherProgress {
    systems::PerceptionMemory memory;
    std::uint64_t revision{1};
    std::uint32_t accepted{},delivered{},retryAt{},candidateTick{UINT32_MAX};
    Entity slot{kNullEntity},object{kNullEntity};
    std::int64_t key{};
    bool inFlight{};
};
inline void io(Archive& a,GatherProgress& p){
    a(p.revision,p.accepted,p.delivered,p.retryAt,p.candidateTick,p.slot,p.object,p.key,p.inFlight);
    if(!p.revision||p.delivered>p.accepted||
       (p.key>0)!=p.slot.valid()||(p.key>0)!=p.object.valid()||p.key<0){a.fail();return;}
    auto& rows=p.memory.known;
    if(a.writing()&&rows.size()>16){a.fail();return;}
    std::uint32_t count=static_cast<std::uint32_t>(rows.size());a(count);
    if(!a.ok()||count>16){a.fail();return;}
    if(!a.writing())rows.clear();
    const auto transfer=[&](systems::Observation& o){
        a(o.entity,o.x,o.y,o.z,o.threat,o.seenAt);
        if(o.entity<=0||o.threat<0)a.fail();
    };
    if(a.writing()){
        for(const auto& [id,row]:rows){auto o=row;if(id!=o.entity){a.fail();return;}transfer(o);}
    }else{
        std::int64_t previous=0;
        for(std::uint32_t i=0;i<count&&a.ok();++i){
            systems::Observation o;transfer(o);
            if(!a.ok()||o.entity<=previous){a.fail();return;}
            rows.emplace(o.entity,o);previous=o.entity;
        }
    }
}
}
std::unique_ptr<aiverse::game::NativeModule> createAiGatherLab();
