#pragma once
#include "engine/bots/Config.h"
#include "engine/bots/Navigation.h"
#include "engine/bots/NavMesh.h"
#include "engine/bots/fledge/BotMind.h"
#include "engine/actor/ActorModule.h"
#include <vector>
namespace nemi::lib::bots {
enum class ActorDecision : uint8_t {Idle,Patrol,Investigate,Engage,Reload,Retreat,Zone,Blocked};
struct ActorConfig {
    uint32_t reactionTicks=12,memoryTicks=180,sensorTicks=6,navigationBudget=2048;
    Real sightRange=80_fx,halfFov=Real::fromRatio(1,5),turnPerTick=Real::fromRatio(1,60);
    Real aimTolerance=Real::fromRatio(1,200),aimError=Real::fromRatio(1,2000);
    Real preferredRange=15_fx,arrivalRadius=1_fx;
    int32_t retreatHealth=25,strafe=250;
};
namespace botDetail {
inline void given(const ActorConfig& c,fledge::BotWords& w,fledge::BotNumbers& n){
    w.reaction=c.reactionTicks;w.memory=c.memoryTicks;w.sensor=c.sensorTicks;w.ways=c.navigationBudget;w.fleesAt=c.retreatHealth;w.strafe=c.strafe;
    n.sight=c.sightRange;n.halfView=c.halfFov;n.turn=c.turnPerTick;n.aimNear=c.aimTolerance;n.aimError=c.aimError;n.likes=c.preferredRange;n.arrived=c.arrivalRadius;
}
}
inline bool valid(const ActorConfig& c){fledge::BotWords w;fledge::BotNumbers n;botDetail::given(c,w,n);return fledge::soundBotRules(w,n);}
inline ActorConfig combatantConfig(const Json& j) {
    keys(j,{"preset","navigationBudget","reactionTicks","memoryTicks","sensorTicks","sightRange","halfFov","turnPerTick","aimTolerance","aimError","preferredRange","arrivalRadius","retreatHealth","strafe"});
    ActorConfig c;auto p=preset(j);
    if(p=="easy"){c.reactionTicks=30;c.turnPerTick=Real::fromRatio(1,120);c.aimError=Real::fromRatio(1,500);c.strafe=0;}
    else if(p=="hard"){c.reactionTicks=6;c.sensorTicks=3;c.turnPerTick=Real::fromRatio(1,40);c.aimError={};c.strafe=400;}
    else if(p=="guard"){c.preferredRange=30_fx;c.strafe=0;c.retreatHealth=40;}
    else if(p=="rusher"){c.preferredRange=5_fx;c.strafe=150;c.retreatHealth=10;}
    else if(p=="survivor"){c.preferredRange=25_fx;c.retreatHealth=60;}
    else if(p!="normal")throw JsonError("bots.preset: unknown combatant preset '"+p+"'");
    c.navigationBudget=uint32_t(integer(j,"navigationBudget",c.navigationBudget,16,8192));
    c.reactionTicks=uint32_t(integer(j,"reactionTicks",c.reactionTicks,0,3600));
    c.memoryTicks=uint32_t(integer(j,"memoryTicks",c.memoryTicks,0,36000));c.sensorTicks=uint32_t(integer(j,"sensorTicks",c.sensorTicks,1,3600));
    c.sightRange=number(j,"sightRange",c.sightRange,1_fx,10000_fx);c.halfFov=number(j,"halfFov",c.halfFov,Real::fromRatio(1,360),Real::fromRatio(1,2));
    c.turnPerTick=number(j,"turnPerTick",c.turnPerTick,fromQ16(1),Real::fromRatio(1,2));
    c.aimTolerance=number(j,"aimTolerance",c.aimTolerance,Real{},Real::fromRatio(1,8));
    c.aimError=number(j,"aimError",c.aimError,Real{},Real::fromRatio(1,8));
    c.preferredRange=number(j,"preferredRange",c.preferredRange,1_fx,10000_fx);c.arrivalRadius=number(j,"arrivalRadius",c.arrivalRadius,Real::fromRatio(1,10),10_fx);
    c.retreatHealth=int32_t(integer(j,"retreatHealth",c.retreatHealth,0,100));c.strafe=int32_t(integer(j,"strafe",c.strafe,0,1000));return c;
}
struct ActorState {
    uint8_t slot=0,target=0;uint32_t life=0,targetLife=0,lastTick=0,lastSensor=0,acquired=0,lastSeen=0,sequence=0;
    bool initialized=false;Vec3 lastKnown{};uint32_t patrol=0;ActorDecision decision=ActorDecision::Idle;
};
namespace botDetail {
inline void given(const ActorState& s,fledge::BotWords& w,fledge::BotNumbers& n){
    w.slot=s.slot;w.target=s.target;w.life=s.life;w.targetLife=s.targetLife;w.lastTick=s.lastTick;w.lastSensor=s.lastSensor;w.acquired=s.acquired;w.lastSeen=s.lastSeen;
    w.sequence=s.sequence;w.begun=s.initialized;w.patrol=s.patrol;w.decision=int64_t(s.decision);n.known=s.lastKnown;
}
inline ActorState remembered(const fledge::BotWords& w,const fledge::BotNumbers& n){
    return {uint8_t(w.slot),uint8_t(w.target),uint32_t(w.life),uint32_t(w.targetLife),uint32_t(w.lastTick),uint32_t(w.lastSensor),uint32_t(w.acquired),uint32_t(w.lastSeen),
        uint32_t(w.sequence),w.begun!=0,n.known,uint32_t(w.patrol),ActorDecision(w.decision)};
}
}
inline bool valid(const ActorState& s){fledge::BotWords w;fledge::BotNumbers n;botDetail::given(s,w,n);return fledge::soundBotState(w,n);}
template<class C> Vec3 eye(const C& a,const actor::MotorConfig& c){return a.pos+Vec3{{},actor::stanceHeight(a,c)-Real::fromRatio(1,10),{}};}
template<class C> Vec3 center(const C& a,const actor::MotorConfig& c){return a.pos+Vec3{{},actor::stanceHeight(a,c)/2,{}};}
// Run once before the authoritative simulation step; return one ordinary input Command.
// State is explicit: save it alongside Simulation, or through a game-owned NativeState record.
inline std::optional<Command> combatantCommand(Simulation& sim,const actor::ActorHost& module,uint8_t slot,const ActorConfig& c,const Waypoints& nodes,ActorState& state,std::optional<Vec3> objective={},const NavMesh* navigation=nullptr) {
    const Simulation& view=sim;if(!slot||slot>module.characterCount(view)||!valid(nodes)||sim.result()!=0)return {};
    const auto& cfg=module.config();
    // Everybody in slot order; the bot thinks about them in Fledge (bot_mind.fdg).
    std::vector<fledge::BotPerson> who;std::vector<fledge::BotPlace> at;who.reserve(module.characterCount(view));at.reserve(who.capacity());
    std::optional<actor::ConstCharacterRef> self;
    module.forEachCharacter(view,[&](actor::ConstCharacterRef a){
        who.push_back({a.slot,a.team,a.life,a.health});at.push_back({a.pos,actor::stanceHeight(a,cfg.motor)});if(who.size()==slot)self.emplace(a);
    });
    fledge::BotWords w;fledge::BotNumbers n;botDetail::given(c,w,n);botDetail::given(state,w,n);
    const auto& weapon=self->weaponIndex<cfg.weapons.size()?cfg.weapons[self->weaponIndex]:cfg.weapon;
    w.lastSequence=self->lastSequence;w.ammo=self->ammo;w.reserve=self->reserve;w.reloadsUntil=self->reloadUntil;w.switchesUntil=self->switchUntil;w.nextFire=self->nextFire;
    w.fireHeld=self->fireHeld;w.blindUntil=self->blindUntil;w.automatic=weapon.automatic;w.tick=sim.tick();w.hasGoal=objective.has_value();
    w.hasMesh=navigation&&!navigation->polygons.empty();
    n.goal=objective.value_or(Vec3{});n.yaw=self->yaw;n.pitch=self->pitch;n.range=weapon.range;n.radius=cfg.motor.radius;n.height=cfg.motor.height;
    if(cfg.lastStanding){   // phased last-standing zone: head for the announced circle when outside 90 % of it
        const auto zone=module.lastStandingView(sim,slot);
        if(zone.enabled){w.zone=1;n.middle={zone.target.center.x,self->pos.y,zone.target.center.y};n.zoneRadius=zone.target.radius;}
    }else if(cfg.mode=="lastStanding"){w.zone=2;w.zoneStart=cfg.zoneStart;w.zoneTime=cfg.zoneDuration;n.middle=cfg.zoneCenter;n.zoneRadius=cfg.zoneRadius;n.zoneEnd=cfg.zoneEndRadius;}
    n.arrivedWay=navigation?fxMin(navigation->config.cellSize/8,Real::fromRatio(1,10)):c.arrivalRadius;
    std::vector<Vec3> points;std::vector<uint8_t> cover;for(const auto& node:nodes){points.push_back(node.point);cover.push_back(node.cover);}

    struct Asked {
        fledge::BotNumbers& n;const actor::ActorHost& module;const Waypoints& nodes;const NavMesh* navigation;Vec3 here;uint8_t slot;std::optional<size_t> room;
        bool answer(int32_t kind,int64_t number){
            if(kind==fledge::BotSweep)return module.collision().cast(n.from,n.way,n.half).hit;
            if(kind==fledge::BotStep){
                const auto next=navigation?navStep(*navigation,module.collision(),here,n.from,size_t(number)):waypointStep(module.collision(),nodes,here,n.from,n.radius,n.height,size_t(number));
                if(next)n.from=*next;
                return next.has_value();
            }
            if(!room)room=navPolygonAt(*navigation,here);
            if(!room)return false;
            const auto component=navigation->polygons[*room].component;
            if(component>=navigation->components.size()||navigation->components[component].empty())return false;
            const auto& choices=navigation->components[component];
            n.from=navigation->polygons[choices[(size_t(slot)*997+size_t(number)*67)%choices.size()]].center;return true;
        }
    } asked{n,module,nodes,navigation,self->pos,slot,{}};
    if(!fledge::botThinks(w,n,who,at,slot-1,points,cover,[](void* own,int32_t kind,int64_t number){return static_cast<Asked*>(own)->answer(kind,number);},&asked))return {};
    state=botDetail::remembered(w,n);
    actor::Input input;input.yaw=n.yaw;input.pitch=n.pitch;input.viewTick=sim.tick();input.sequence=state.sequence;
    input.forward=int32_t(w.ahead);input.right=int32_t(w.aside);input.buttons=uint32_t(w.keys);
    return actor::command(slot,input);
}
}
