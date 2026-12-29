#pragma once
// Bridge stealth-senses perception (mechanics/Senses.h) into action-bot input (bots/ActionBotCommon.h).
// Senses decides WHAT an observer knows (awareness, last known position, visible this tick); the owner adds
// only what the observer can actually see of a visible target (team, velocity, facing, guard, telegraphed attack).
// Pure function: no state, deterministic order (ascending target id), no RNG.
#include "ActionBotCommon.h"
#include "engine/mechanics/Senses.h"
#include "engine/toolkit/fledge/Sightings.h"
#include <optional>
#include <span>
#include <vector>

namespace nemi::lib::bots {

// Observable facts about one target, supplied by the authoritative owner.
struct TargetFacts {
    int64_t team=0;
    Vec3 position{},velocity{};   // current pose; used only while the target is visible this tick
    Real yaw{};
    bool guarding=false,vulnerable=false;
    int64_t healthMilli=1000;
    MeleeThreat threat{};
};

struct PerceptionFilter {
    // Minimum awareness for a remembered (not visible) target to stay in the bot's list at its last known position.
    mechanics::Awareness rememberFrom=mechanics::Awareness::Searching;
    // Minimum awareness for a visible target to be engageable (visible=true for the bot).
    mechanics::Awareness engageFrom=mechanics::Awareness::Alert;
};

// facts(targetId) -> std::optional<TargetFacts>; nullopt drops the target (despawned, dead, friendly, ...).
// Only records of `observer` are used; anonymous disturbances (target 0) are skipped: use searchGoal() for them.
template<class FactsFn>
std::vector<PerceivedTarget> perceivedFromSenses(std::span<const mechanics::PerceivedTarget> perceived,int64_t observer,
                                                 FactsFn&& facts,const PerceptionFilter& filter={}){
    std::vector<fledge::AwareOf> list;
    list.reserve(perceived.size());
    for(const auto& p:perceived)list.push_back({p.observer,p.target,int32_t(p.level),p.visibleNow});
    // What the owner says about each target that the rules (engine/fledge/sightings.fdg) ask for.
    struct Told {
        std::span<const mechanics::PerceivedTarget> perceived;
        std::remove_reference_t<FactsFn>& facts;
        std::vector<std::optional<TargetFacts>> found;
    } told{perceived,facts,std::vector<std::optional<TargetFacts>>(perceived.size())};
    const auto ask=[](void* to,int32_t i)->bool{
        auto& t=*static_cast<Told*>(to);
        t.found[size_t(i)]=t.facts(t.perceived[size_t(i)].target);
        return t.found[size_t(i)].has_value();
    };
    std::vector<PerceivedTarget> out;
    for(const int32_t which:fledge::tellBot(list,observer,int32_t(filter.rememberFrom),int32_t(filter.engageFrom),ask,&told)){
        const auto& p=perceived[size_t(which/2)];
        const auto& f=told.found[size_t(which/2)];
        PerceivedTarget t;
        t.id=p.target;t.team=f->team;t.visible=which%2!=0;
        if(t.visible){
            t.position=f->position;t.velocity=f->velocity;t.yaw=f->yaw;
            t.guarding=f->guarding;t.vulnerable=f->vulnerable;t.healthMilli=f->healthMilli;t.threat=f->threat;
        }else{
            t.position=p.lastKnown; // remembered: never shot at or locked (ActionBotCommon contract)
        }
        out.push_back(t);
    }
    return out;
}

} // namespace nemi::lib::bots
