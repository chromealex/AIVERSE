#pragma once
// Squad/team roles (action-bots): deterministic role assignment (attacker/defender/support/flanker) from the
// objective stance and team composition with stable tie-breaks and hysteresis, plus simple formation slots.
// Orders are goals for each member's own controller/navigation (melee or shooter bot, unit move command, ...);
// the squad policy never moves anybody itself. The rules are in engine/fledge/squads.fdg.
#include "ObjectivePolicy.h"
#include <array>
namespace nemi::lib::bots {
enum class SquadRole:uint8_t {Attacker,Defender,Support,Flanker};
inline constexpr std::size_t kSquadRoles=4,kSquadMaxMembers=256;
inline constexpr uint8_t roleBit(SquadRole r){return uint8_t(1u<<uint8_t(r));}
inline constexpr uint8_t kAllRoles=0xF;
enum class FormationShape:uint8_t {Line,Wedge,Column,Ring};
struct SquadConfig {
    std::array<int64_t,kSquadRoles> offense{450,150,200,200},defense{200,500,200,100}; // role weights by SquadRole index
    uint32_t intervalTicks=60;           // periodic reassignment; composition changes reassign immediately
    Real spacing=2_fx,supportDistance=6_fx,flankDistance=10_fx,defendRadius=4_fx;
    FormationShape attackShape=FormationShape::Wedge;
};
// roles: bitmask of roles this member may take (roleBit); members without a capable candidate fill remaining slots.
struct SquadMember {int64_t id=0;Vec3 position{};uint8_t roles=kAllRoles;bool alive=true;};
struct RoleSlot {int64_t id=0;SquadRole role=SquadRole::Attacker;};
// Persisted squad memory (mechanics::save record kind 58). roles sorted by member id; heading = unit X/Z towards the objective at assignment.
struct SquadState {uint64_t composition=0;uint32_t lastAssign=0,lastTick=0;Vec2 heading{};bool initialized=false;std::vector<RoleSlot> roles;};
struct RoleOrder {int64_t id=0;SquadRole role=SquadRole::Attacker;uint32_t slot=0;Vec3 goal{};};
struct SquadPlan {bool reassigned=false;std::array<uint32_t,kSquadRoles> counts{};std::vector<RoleOrder> orders;}; // orders sorted by id

namespace squadDetail {
inline fledge::SquadLaws<Real> laws(const SquadConfig& c){
    return {{c.offense[0],c.offense[1],c.offense[2],c.offense[3],c.defense[0],c.defense[1],c.defense[2],c.defense[3],c.intervalTicks,int64_t(c.attackShape)},{c.spacing,c.supportDistance,c.flankDistance,c.defendRadius}};
}
inline std::array<int64_t,4> memory(const SquadState& s){return {int64_t(s.composition),s.lastAssign,s.lastTick,s.initialized};}
inline void roles(fledge::LifeRow& row,const SquadState& s){auto* w=fledge::rowEnd(row,2*s.roles.size());for(const auto& r:s.roles)fledge::rowWrite(w,r.id,int64_t(r.role));}
}
inline bool valid(const SquadConfig& c){return fledge::soundSquadLaws(squadDetail::laws(c));}
inline bool valid(const SquadState& s){
    fledge::LifeRoom room;auto& roles=room.row();squadDetail::roles(roles,s);
    return fledge::soundSquadMemory<Real>(squadDetail::memory(s),roles,std::array<Real,2>{s.heading.x,s.heading.y});
}
// Largest-remainder split of n members over the weights; leftovers go to the largest remainder, then lower role index.
inline std::optional<std::array<uint32_t,kSquadRoles>> roleCounts(const std::array<int64_t,kSquadRoles>& weights,uint32_t n){
    std::array<int32_t,kSquadRoles> many{};if(!fledge::squadCounts(weights,n,many))return std::nullopt;
    return std::array<uint32_t,kSquadRoles>{uint32_t(many[0]),uint32_t(many[1]),uint32_t(many[2]),uint32_t(many[3])};
}
// Local slot offsets (x = right, y = forward) for count members; deterministic, index 0 leads.
inline std::vector<Vec2> formationOffsets(FormationShape shape,uint32_t count,Real spacing){
    static_assert(sizeof(Vec2)==2*sizeof(Real));std::vector<Vec2> out(count);
    fledge::squadShape<Real>(int32_t(shape),spacing,{reinterpret_cast<Real*>(out.data()),2*std::size_t(count)});
    return out;
}

// Once per squad per tick. Reassigns on the first call, whenever the alive composition (ids, role masks, stance)
// changes, and every intervalTicks; otherwise keeps the stored roles so goals stay stable. On reassignment roles
// are filled in the order Support, Flanker, Defender, Attacker; each slot takes the unassigned member with the key
// (cannot take the role, keep = 0 same previous role / 1 new or from a role with surplus holders / 2 other,
// squared distance to the role anchor, id), so survivors keep their roles when the counts allow. nullopt: invalid
// input or repeated/backwards tick (state untouched).
inline std::optional<SquadPlan> stepSquad(const SquadConfig& c,SquadState& state,uint32_t tick,Vec3 objective,SquadStance stance,std::span<const SquadMember> members){
    if(members.size()>kSquadMaxMembers)return std::nullopt;
    fledge::LifeRoom room;fledge::LifePlaces<Real> numbers;auto &roles=room.row(),&rows=room.row(),&orders=room.row();auto &places=numbers.row(),&goals=numbers.row();
    squadDetail::roles(roles,state);auto* w=fledge::rowEnd(rows,3*members.size());auto* p=fledge::rowEnd(places,3*members.size());
    for(const auto& m:members){fledge::rowWrite(w,m.id,m.roles,m.alive);fledge::rowWrite(p,m.position.x,m.position.y,m.position.z);}
    const auto most=std::max(members.size(),state.roles.size());fledge::rowEnd(orders,3*most);fledge::rowEnd(goals,3*most);
    auto memory=squadDetail::memory(state);std::array<Real,2> heading{state.heading.x,state.heading.y};std::array<int32_t,5> counts{};
    if(!fledge::stepSquadRows<Real>(squadDetail::laws(c),memory,heading,roles,rows,places,tick,squadDetail::row(objective),int32_t(stance),orders,goals,counts))return std::nullopt;
    std::optional<SquadPlan> out;auto& plan=out.emplace();plan.reassigned=memory[1]==int64_t(tick);for(std::size_t i=0;i<kSquadRoles;++i)plan.counts[i]=uint32_t(counts[i]);
    if(plan.reassigned){state.roles.resize(roles.size()/2);for(std::size_t i=0;i<state.roles.size();++i)state.roles[i]={roles[2*i],SquadRole(roles[2*i+1])};}
    state.composition=uint64_t(memory[0]);state.lastAssign=uint32_t(memory[1]);state.lastTick=tick;state.initialized=true;state.heading={heading[0],heading[1]};
    plan.orders.resize(state.roles.size());auto* o=orders.data();auto* g=goals.data();
    for(auto& x:plan.orders){x={o[0],SquadRole(o[1]),uint32_t(o[2]),{g[0],g[1],g[2]}};o+=3;g+=3;}
    return out;
}
}
