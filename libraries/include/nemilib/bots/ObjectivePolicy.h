#pragma once
// Objective policy hook (action-bots): pick which objective a bot or squad works on from an owner-supplied list.
// ObjectiveInfo is deliberately small so a match/objective owner (capture points, hold zones, payloads, ...)
// can fill it from its own authoritative state; the policy only scores and chooses. Integer scores, stable
// tie-break by smaller id, optional stickiness for the current choice to avoid flip-flopping.
// The rules are in engine/fledge/squads.fdg.
#include "ActionBotCommon.h"
#include "engine/mechanics/fledge/Squads.h"
namespace nemi::lib::bots {
enum class ObjectiveKind:uint8_t {Capture,Hold,Escort,Attack,Defend};
enum class SquadStance:uint8_t {Offense,Defense};
struct ObjectiveInfo {
    int64_t id=0;                       // stable positive id
    ObjectiveKind kind=ObjectiveKind::Capture;
    Vec3 position{};                    // point / zone centre / current payload position
    int64_t owner=0;                    // controlling team (0 neutral); for Escort the team whose payload it is
    int64_t valueMilli=1000;            // owner priority 0..1000000 (e.g. last point, final checkpoint)
    int64_t progressMilli=0;            // this team's progress 0..1000 (capture progress, payload distance)
    uint32_t allies=0,enemies=0;        // visible/authorized presence counts near the objective
    bool active=true;                   // inactive objectives (locked, finished) are never chosen
};
// Score points; distance cost per metre. ownedIdle is usually negative (an uncontested own point needs nobody).
struct ObjectiveWeights {int64_t value=1000,distancePerMetre=20,neutral=200,enemyOwned=300,progress=300,contested=300,threatened=400,ownedIdle=-500,escort=200,stickiness=150;};
struct ObjectiveChoice {int64_t id=0,score=0;SquadStance stance=SquadStance::Offense;};
namespace squadDetail {
inline std::array<int64_t,10> row(const ObjectiveWeights& w){return {w.value,w.distancePerMetre,w.neutral,w.enemyOwned,w.progress,w.contested,w.threatened,w.ownedIdle,w.escort,w.stickiness};}
inline std::array<int64_t,8> row(const ObjectiveInfo& o){return {o.id,int64_t(o.kind),o.owner,o.valueMilli,o.progressMilli,o.allies,o.enemies,o.active};}
inline std::array<Real,3> row(Vec3 p){return {p.x,p.y,p.z};}
}
inline bool valid(const ObjectiveWeights& w){return fledge::soundObjectiveWeights(squadDetail::row(w));}
inline bool valid(const ObjectiveInfo& o){return fledge::soundObjectiveRow<Real>(squadDetail::row(o),squadDetail::row(o.position));}
// Defense: protect what this team holds (own capture/hold point, own payload) or an explicit Defend objective.
inline SquadStance objectiveStance(const ObjectiveInfo& o,int64_t team){return SquadStance(fledge::objectiveHeld(int32_t(o.kind),o.owner,team));}
inline int64_t objectiveScore(const ObjectiveWeights& w,int64_t team,Vec3 from,const ObjectiveInfo& o,int64_t current){
    return fledge::objectivePoints<Real>(squadDetail::row(w),team,squadDetail::row(from),squadDetail::row(o),squadDetail::row(o.position),current);
}
// nullopt: invalid weights/team/objectives (duplicate ids, out-of-range values). id 0: nothing active.
inline std::optional<ObjectiveChoice> chooseObjective(const ObjectiveWeights& w,int64_t team,Vec3 from,std::span<const ObjectiveInfo> objectives,int64_t current=0){
    if(objectives.size()>kBotMaxTargets)return std::nullopt;
    fledge::LifeRoom room;fledge::LifePlaces<Real> numbers;auto& rows=room.row();auto& places=numbers.row();
    auto* a=fledge::rowEnd(rows,8*objectives.size());auto* p=fledge::rowEnd(places,3*objectives.size());
    for(const auto& o:objectives){fledge::rowWrite(a,o.id,int64_t(o.kind),o.owner,o.valueMilli,o.progressMilli,o.allies,o.enemies,o.active);fledge::rowWrite(p,o.position.x,o.position.y,o.position.z);}
    ObjectiveChoice best;const auto i=fledge::bestObjective<Real>(squadDetail::row(w),team,squadDetail::row(from),rows,places,current,best.score);
    if(i<-1)return std::nullopt;
    if(i>=0){best.id=objectives[std::size_t(i)].id;best.stance=objectiveStance(objectives[std::size_t(i)],team);}
    return best;
}
}
