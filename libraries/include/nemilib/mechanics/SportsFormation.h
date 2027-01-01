#pragma once
#include "engine/mechanics/Namespace.h"
// sports-rules: role-based team formations. Slots are authored in the attacking frame (x forward toward the
// opponent goal, y to the left of that direction) as fractions of the half-field (-1..1), with offsets used while
// the team attacks or defends and a pull toward the ball. sportsSlotTarget converts a slot to a field position;
// sportsAssignSlots keeps previous assignments stable and fills free slots by role preference, then distance.
#include "SportsRules.h"
namespace nemi::lib::mechanics {
inline constexpr std::size_t kSportsMaxSlots=32;
enum class SportsRole:uint8_t{Keeper,Defender,Midfielder,Forward};
enum class SportsTeamPhase:uint8_t{Attack,Defend,Neutral};
struct SportsSlot{int64_t id=0;SportsRole role=SportsRole::Midfielder;Vec2 base{},attack{},defend{};Real ballPull{};};
struct SportsFormation{int64_t id=0;std::vector<SportsSlot> slots;};   // ascending slot ids
struct SportsSlotPlayer{int64_t id=0;SportsRole role=SportsRole::Midfielder;Vec2 position{};};

// The rules are in engine/fledge/sports_team.fdg.
namespace sportsDetail {
inline std::array<Real,7> real(const SportsSlot& s){return {s.base.x,s.base.y,s.attack.x,s.attack.y,s.defend.x,s.defend.y,s.ballPull};}
inline void slots(fledge::LifeRow& row,std::vector<Real>& places,const SportsFormation& f){
    auto* w=fledge::rowEnd(row,2*f.slots.size());auto* n=fledge::rowEnd(places,7*f.slots.size());
    for(const auto& s:f.slots){fledge::rowWrite(w,s.id,int64_t(s.role));fledge::rowWrite(n,s.base.x,s.base.y,s.attack.x,s.attack.y,s.defend.x,s.defend.y,s.ballPull);}
}
inline void pairs(fledge::LifeRow& row,const std::map<int64_t,int64_t>& m){auto* w=fledge::rowEnd(row,2*m.size());for(const auto& [a,b]:m)fledge::rowWrite(w,a,b);}
inline void mates(fledge::LifeRow& row,std::span<const SportsSlotPlayer> players){auto* w=fledge::rowEnd(row,2*players.size());for(const auto& p:players)fledge::rowWrite(w,p.id,int64_t(p.role));}
}
inline bool valid(const SportsFormation& f){fledge::LifeRoom room;sportsDetail::Places numbers;auto& row=room.row();auto& places=numbers.row();sportsDetail::slots(row,places,f);return fledge::soundTeam<Real>(f.id,row,places);}
// attackDirection: +1 / -1 from sportsAttackDirection. The ball pull moves the slot by ballPull * (ball - slot).
inline Vec2 sportsSlotTarget(const SportsField& field,const SportsSlot& slot,int attackDirection,SportsTeamPhase phase,Vec2 ball){
    const auto at=fledge::teamTarget<Real>(sportsDetail::real(field),sportsDetail::real(slot),attackDirection,int32_t(phase),ball.x,ball.y);return {at[0],at[1]};
}
// slot id -> player id. Previous assignments survive while both exist; free slots (ascending id) take the
// unassigned player with the slot's role, then any role, nearest to the slot's base target, then smaller id.
inline std::map<int64_t,int64_t> sportsAssignSlots(const SportsField& field,const SportsFormation& f,int attackDirection,std::span<const SportsSlotPlayer> players,const std::map<int64_t,int64_t>& previous={}){
    fledge::LifeRoom room;sportsDetail::Places numbers;auto &slots=room.row(),&mates=room.row(),&held=room.row();auto &places=numbers.row(),&at=numbers.row();std::vector<int32_t> who;
    sportsDetail::slots(slots,places,f);sportsDetail::mates(mates,players);sportsDetail::pairs(held,previous);{auto* n=fledge::rowEnd(at,2*players.size());for(const auto& p:players)fledge::rowWrite(n,p.position.x,p.position.y);}
    fledge::teamAssigned<Real>(sportsDetail::real(field),slots,places,attackDirection,mates,at,held,who);
    std::map<int64_t,int64_t> out;for(std::size_t i=0;i<who.size();++i)if(who[i]>=0)out.emplace_hint(out.end(),f.slots[i].id,players[std::size_t(who[i])].id);return out;
}
}
