#pragma once
#include "engine/mechanics/Namespace.h"
// JSON definitions of a last-standing match (a rules block, a map block or a standalone file). Distances
// are metres (decimal literals parsed as Fixed without floating point), times are simulation ticks.
// {"bounds":{"min":[-4000,-4000],"max":[4000,4000]},
//  "zone":{"center":[0,0],"radius":5700,"startTick":3600,"centerPull":1,
//          "phases":[{"wait":5400,"shrink":5400,"radius":2800,"damage":1,"interval":30,"center":[0,0]}]},
//  "flight":{"speed":3,"altitude":800,"margin":200,"crossRadius":1500,"doorOpen":150,"exitCarry":0.25},
//  "drop":{"gravity":0.034,"fallSpeed":2,"diveFallSpeed":3,"glideSpeed":1,"diveGlideSpeed":1.5,
//          "chuteFallSpeed":0.2,"chuteSpeed":0.66,"steer":0.05,"autoDeployHeight":150,"minDeployHeight":40,"chuteDelay":0},
//  "bombardment":{"firstTick":9000,"interval":5400,"duration":600,"maxStrikes":0,"radius":150,"warning":150,
//                 "shellInterval":6,"shellsPerVolley":2,"shellRadius":8,"damage":80},
//  "supplyDrops":{"firstTick":7200,"interval":7200,"maxDrops":4,"fall":600,"altitude":300,"lootTable":1,"edgeMargin":20},
//  "standings":{"knockdowns":true,"finishKnocked":true,"friendlyCredit":false},
//  "lobby":{"minPlayers":2,"fillPlayers":100,"maxPlayers":100,"maxWait":1800,"countdown":300,"fillWithBots":true}}
// Only bounds and zone are required. Unknown keys are errors: JsonError("lastStanding.<path>: ...").
#include "engine/mechanics/laststanding/Persistence.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
struct LastStandingRules{
    LastStandingBounds bounds;SafeZoneDef zone;
    std::optional<InsertionFlightDef> flight;SkydiveDef drop;
    std::optional<BombardmentDef> bombardment;std::optional<SupplyDropDef> supplyDrops;
    LastStandingStandingsConfig standings;std::optional<LastStandingLobbyDef> lobby;
};
inline LastStandingRules readLastStanding(const Json& j,const std::string& root="lastStanding"){
    fledge::RuleRows in(j,fledge::RuleFile::LastStanding,root);LastStandingRules r;in.real(r.bounds.min,r.bounds.max);
    auto& z=r.zone;z.bounds=r.bounds;
    z.initial.center=Vec2{(r.bounds.min.x+r.bounds.max.x)/2,(r.bounds.min.y+r.bounds.max.y)/2};z.initial.radius=(r.bounds.max-r.bounds.min).length()/2;
    if(in.next())in.real(z.initial.center);
    in.real(z.initial.radius);in(z.startTick);z.centerPull=1_fx;in.real(z.centerPull);in(z.preDamage,z.preDamageInterval);
    in.list(z.phases,[&](SafeZonePhase& p){
        in(p.waitTicks,p.shrinkTicks);in.real(p.radius);in(p.damage,p.damageInterval);
        if(in.next()){Vec2 at;in.real(at);p.center=at;}
    });
    if(in.next()){InsertionFlightDef d;in.real(d.speed,d.altitude,d.margin,d.crossRadius);in(d.doorOpenTicks);in.real(d.exitCarry);r.flight=d;}
    if(in.next()){
        auto& d=r.drop;in.real(d.gravity,d.fallSpeed,d.diveFallSpeed,d.glideSpeed,d.diveGlideSpeed,d.chuteFallSpeed,d.chuteSpeed,d.steer,d.autoDeployHeight,d.minDeployHeight);
        in(d.chuteDelayTicks);
    }
    if(in.next()){
        BombardmentDef d;in(d.firstTick,d.intervalTicks,d.durationTicks,d.maxStrikes);in.real(d.areaRadius);in(d.warningTicks,d.shellInterval,d.shellsPerVolley);
        in.real(d.shellRadius);in(d.damage);r.bombardment=d;
    }
    if(in.next()){SupplyDropDef d;in(d.firstTick,d.intervalTicks,d.maxDrops,d.fallTicks);in.real(d.altitude);in(d.lootTable);in.real(d.edgeMargin);r.supplyDrops=d;}
    if(in.next())in(r.standings.knockdowns,r.standings.finishKnocked,r.standings.friendlyCredit);
    if(in.next()){LastStandingLobbyDef d;in(d.maxPlayers,d.fillPlayers,d.minPlayers,d.maxWaitTicks,d.countdownTicks,d.fillWithBots);r.lobby=d;}
    if(!valid(r.zone)||(r.flight&&!valid(*r.flight))||!valid(r.drop)||(r.bombardment&&!valid(*r.bombardment))||(r.supplyDrops&&!valid(*r.supplyDrops))||(r.lobby&&!valid(*r.lobby)))
        throw JsonError(root+": definition is out of range");
    return r;
}
// Content hash of the definition JSON for the save envelope (compact dump: key order as in the file).
inline uint64_t lastStandingDataHash(const Json& j){Hasher h;h.str(j.dump(-1));return h.value();}
}
