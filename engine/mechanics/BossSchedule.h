#pragma once
#include "engine/mechanics/Namespace.h"
// Boss encounter schedule (boss-encounters): timed windows that pick one boss variant per window (weighted,
// optional "not the previous one" or an archetype rotation that shows every archetype once before repeating and
// never the last one twice), personal requests (one per participant per window)
// or one shared request, at most one successful spawn per request, breathers after a win, and the "may this
// participant get ordinary waves now" gate. The owner places the boss and reports spawn / defeat / cancel.
#include "engine/core/Random.h"
#include "engine/fledge/Encounters.h"
#include "engine/fledge/Perks.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kScheduleMaxWindows=64,kScheduleMaxVariants=32,kScheduleMaxParticipants=64;
struct BossVariant {int64_t boss=0;uint32_t weight=1;uint8_t archetype=0;}; // archetype 0: outside the rotation
// A window opens at `start`; unspawned requests are dropped at `end` (no boss after the window). breather: ticks
// without ordinary waves after the participant's boss of this window died. pauseWaves: no waves while it lives.
struct EncounterWindowDef {int64_t id=0;uint32_t start=0,end=0,breather=0;std::vector<BossVariant> variants;bool excludePrevious=false,pauseWaves=true;};
struct ScheduleDef {std::vector<EncounterWindowDef> windows;bool personal=true,rotation=false;uint8_t archetypes=0;}; // archetypes: rotation size (1..8)
struct BossRotation {uint8_t seenMask=0,last=0;};   // persist across matches in the player's profile
struct EncounterRequest {int64_t window=0,participant=0,boss=0,entity=0;uint32_t spawnedAt=0,breatherUntil=0;bool spawned=false,defeated=false,cancelled=false;};
struct ScheduleState {uint32_t next=0,lastTick=0;std::vector<int64_t> selected;std::vector<EncounterRequest> requests;BossRotation rotation;bool initialized=false;};
enum class ScheduleEventKind:uint8_t {WindowOpened,Pending,Expired};
struct ScheduleEvent {ScheduleEventKind kind=ScheduleEventKind::WindowOpened;int64_t window=0,participant=0,boss=0;};
// Fledge works on these in place.
static_assert(sizeof(EncounterRequest)==48&&offsetof(EncounterRequest,entity)==24&&offsetof(EncounterRequest,spawnedAt)==32&&offsetof(EncounterRequest,breatherUntil)==36
    &&offsetof(EncounterRequest,spawned)==40&&offsetof(EncounterRequest,cancelled)==42);
namespace scheduleDetail {
// Rules, windows and their variants as boss_schedule.fdg takes them.
struct Plan {
    std::array<int64_t,3> rules;std::vector<int64_t> &windows,&variants;
    Plan(fledge::PerkRoom& room,const ScheduleDef& d):rules{d.personal,d.rotation,d.archetypes},windows(room.row()),variants(room.row()){}
    Plan(fledge::PerkRoom& room,const ScheduleDef& d,std::span<const EncounterWindowDef> list):Plan(room,d){
        for(const auto& w:list){
            fledge::put(windows,w.id,w.start,w.end,w.breather,w.excludePrevious,w.pauseWaves,int64_t(variants.size()/3),int64_t(w.variants.size()));
            for(const auto& v:w.variants)fledge::put(variants,v.boss,v.weight,v.archetype);
        }
    }
    operator fledge::BossPlan()const{return {rules,windows,variants};}
};
static_assert(sizeof(EncounterWindowDef)%8==0&&offsetof(EncounterWindowDef,id)==0&&offsetof(EncounterWindowDef,breather)==16&&offsetof(EncounterWindowDef,pauseWaves)==offsetof(EncounterWindowDef,excludePrevious)+1);
inline fledge::BossWindows windows(const ScheduleDef& d){return {fledge::memoryOf(d.windows),sizeof(EncounterWindowDef),offsetof(EncounterWindowDef,excludePrevious)};}
struct Chance {
    Random& rng;std::array<int64_t,2> words;
    explicit Chance(Random& r):rng(r),words{std::bit_cast<int64_t>(r.state()),std::bit_cast<int64_t>(r.inc())}{}
    ~Chance(){rng.restore(std::bit_cast<uint64_t>(words[0]),rng.inc());}
};
}
inline bool valid(const ScheduleDef& d){
    if(d.windows.size()>kScheduleMaxWindows)return false;
    fledge::PerkRoom room;return fledge::soundSchedule(scheduleDetail::Plan(room,d,d.windows));
}
inline uint8_t rotationFull(const ScheduleDef& d){return uint8_t((1u<<d.archetypes)-1u);}
inline bool rotationAllows(const ScheduleDef& d,const BossRotation& r,uint8_t archetype){
    const std::array<int64_t,3> rules{d.personal,d.rotation,d.archetypes};return fledge::scheduleAllows(rules,r.seenMask,r.last,archetype);
}
inline void rotationRecord(const ScheduleDef& d,BossRotation& r,uint8_t archetype){
    const std::array<int64_t,3> rules{d.personal,d.rotation,d.archetypes};r.seenMask=uint8_t(fledge::scheduleRecorded(rules,r.seenMask,archetype));
    if(d.rotation&&archetype)r.last=archetype;
}
// Weighted pick among allowed variants; 0 when none is allowed (the window then has no boss). One rng draw at most.
inline int64_t selectBossVariant(const ScheduleDef& d,const EncounterWindowDef& w,BossRotation& r,int64_t previous,Random& rng){
    fledge::PerkRoom room;const scheduleDetail::Plan plan(room,d,{&w,1});scheduleDetail::Chance chance(rng);
    std::array<int64_t,5> state{0,0,0,r.seenMask,r.last};const auto boss=fledge::chooseBoss(plan,state,previous,chance.words);
    r={uint8_t(state[3]),uint8_t(state[4])};return boss;
}
// Once per tick. participants: living, still playing ids in ascending order (personal: each gets a request when a
// window opens; shared: one request with participant 0). Returns WindowOpened (boss 0: none allowed), then one
// Pending per unspawned request (keep trying to place it), then Expired for requests dropped at window end.
inline std::optional<std::vector<ScheduleEvent>> stepSchedule(const ScheduleDef& d,ScheduleState& state,uint32_t tick,std::span<const int64_t> participants,Random& rng){
    if(d.windows.size()>kScheduleMaxWindows)return std::nullopt;
    fledge::PerkRoom room;const scheduleDetail::Plan plan(room,d,d.windows);auto& told=room.row();scheduleDetail::Chance chance(rng);
    std::array<int64_t,5> words{state.next,state.lastTick,state.initialized,state.rotation.seenMask,state.rotation.last};
    fledge::stepSchedule(plan,words,state.selected,fledge::memoryOf(state.requests),tick,participants,chance.words,told);
    if(told.empty()||told[0]<0)return std::nullopt;
    state.next=uint32_t(words[0]);state.lastTick=tick;state.initialized=true;state.rotation={uint8_t(words[3]),uint8_t(words[4])};
    auto at=told.begin()+1;state.selected.insert(state.selected.end(),at,at+told[0]);at+=told[0];
    for(auto n=*at++;n>0;--n,at+=4){EncounterRequest r{at[0],at[1],at[2]};r.cancelled=at[3];state.requests.push_back(r);}
    std::optional<std::vector<ScheduleEvent>> out(std::in_place);out->reserve(std::size_t(told.end()-at)/4);
    for(;at!=told.end();at+=4)out->push_back({ScheduleEventKind(at[0]),at[1],at[2],at[3]});
    return out;
}
inline EncounterRequest* findRequest(ScheduleState& s,int64_t window,int64_t participant){
    const auto i=fledge::findBossRequest(fledge::memoryOf(s.requests),window,participant);return i<0?nullptr:&s.requests[std::size_t(i)];
}
inline bool markBossSpawned(ScheduleState& s,int64_t window,int64_t participant,int64_t entity,uint32_t tick){
    return fledge::bossCame(fledge::memoryOf(s.requests),window,participant,entity,tick);
}
// A kill (not a removal): starts the breather. Cancel (participant left, boss removed) is never a win.
inline bool markBossDefeated(const ScheduleDef& d,ScheduleState& s,int64_t entity,uint32_t tick){
    return fledge::bossWon(scheduleDetail::windows(d),fledge::memoryOf(s.requests),entity,tick);
}
inline uint32_t cancelBossRequests(ScheduleState& s,int64_t participant){return uint32_t(fledge::cancelBosses(fledge::memoryOf(s.requests),participant));}
// Ordinary waves for this participant (0 = everyone in shared mode): none while an own boss is pending in its window
// or alive (pauseWaves), and none during the breather after it died.
inline bool ordinaryWavesAllowed(const ScheduleDef& d,const ScheduleState& s,uint32_t tick,int64_t participant){
    return fledge::usualWaves(scheduleDetail::windows(d),fledge::memoryOf(s.requests),tick,participant);
}
inline uint32_t bossesDefeated(const ScheduleState& s,int64_t participant){return uint32_t(fledge::bossWins(fledge::memoryOf(s.requests),participant));}
}
