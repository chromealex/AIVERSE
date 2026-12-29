#pragma once
#include "engine/mechanics/Namespace.h"
// Ammo feeds, charge modes and attachment stat stacking for custom weapon owners.
// Existing actor module ammo/reload/cadence stays authoritative for built-in actor weapons; use these
// policies only for an explicit custom owner and never mirror the same magazine in both places.
// stepFeed/stepCharge are per-tick state machines: exactly one call per weapon per simulation tick,
// strictly increasing ticks (repeated/backwards ticks are rejected without side effects).
// The rules are in engine/fledge/feeds.fdg.
#include "engine/core/Fixed.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/SmallRows.h"
#include "engine/mechanics/fledge/Feeds.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>
namespace nemi::lib::mechanics {

// ---- Ammo feeds ----------------------------------------------------------------------------
// Magazine: whole-magazine reload after reloadTicks (emptyReloadTicks when empty, if nonzero).
// Belt: every shot draws directly from the owner's reserve; no reload. PerShell: after
// reloadStartTicks one round is inserted every shellTicks. Energy: no ammunition.
// Heat (heatPerShot>0) applies to every kind: reaching heatCapacity locks the weapon for at least
// overheatTicks and until heat <= recoverHeat; heat cools by coolPerTick per elapsed tick.
enum class FeedKind:uint8_t {Magazine,Belt,PerShell,Energy};
enum class FeedPhase:uint8_t {Ready,Reloading,Overheated};
struct FeedConfig {
    FeedKind kind=FeedKind::Magazine;
    uint32_t capacity=30,ammoPerShot=1,intervalTicks=0,reloadTicks=120,emptyReloadTicks=0,reloadStartTicks=0,shellTicks=30,spinupTicks=0;
    uint32_t heatPerShot=0,heatCapacity=1000,coolPerTick=10,overheatTicks=60,recoverHeat=0;
    bool autoReload=true,interruptible=true;
};
// nextInsert: completion tick (Magazine) or next shell tick (PerShell) while Reloading.
struct FeedState {uint32_t loaded=0,heat=0,lastTick=0,lastShot=0,phaseStart=0,nextInsert=0,spin=0;FeedPhase phase=FeedPhase::Ready;bool initialized=false,fired=false;};
struct FeedInput {bool fire=false,reload=false,cancel=false;};  // fire is the held trigger level
struct FeedStep {bool fired=false,dry=false,reloadStarted=false,reloadCompleted=false,reloadInterrupted=false,overheated=false,recovered=false;uint32_t consumed=0,loadedAdded=0;};
inline constexpr uint32_t kFeedLimit=100000;
inline bool usesMagazine(FeedKind k){return k==FeedKind::Magazine||k==FeedKind::PerShell;}
// The rules read and write these structs as they lie.
static_assert(sizeof(FeedConfig)==60&&offsetof(FeedConfig,capacity)==4&&offsetof(FeedConfig,recoverHeat)==52&&offsetof(FeedConfig,autoReload)==56&&offsetof(FeedConfig,interruptible)==57);
static_assert(sizeof(FeedState)==32&&offsetof(FeedState,spin)==24&&offsetof(FeedState,phase)==28&&offsetof(FeedState,initialized)==29&&offsetof(FeedState,fired)==30);
namespace feedDetail {
inline fledge::FeedLaws words(const FeedConfig& c){return fledge::inPlace<const uint32_t,15>(c);}
inline std::span<const uint32_t,8> words(const FeedState& s){return fledge::inPlace<const uint32_t,8>(s);}
}
inline bool valid(const FeedConfig& c){return fledge::soundFeed(feedDetail::words(c));}
inline bool valid(const FeedState& s){return fledge::soundFeedState(feedDetail::words(s));}
inline bool compatible(const FeedConfig& c,const FeedState& s){return fledge::feedFits(feedDetail::words(c),feedDetail::words(s));}
inline FeedState makeFeed(const FeedConfig& c){FeedState s;s.loaded=usesMagazine(c.kind)?c.capacity:0;return s;}
// draw(uint32_t requested)->uint32_t takes up to `requested` rounds from the owner's reserve and
// commits that removal atomically; it is called only after validation succeeded, so the step always
// commits. Order per tick: cooling/recovery, reload cancel/interrupt, reload start, reload progress,
// fire. Firing on the tick of a reload request is ignored; firing with rounds left interrupts an
// interruptible reload (magazine progress is lost, inserted shells are kept).
template<class Draw>
std::optional<FeedStep> stepFeed(const FeedConfig& c,FeedState& state,uint32_t tick,FeedInput in,Draw draw){
    std::array<int64_t,9> told{};
    if(!fledge::stepFeedRows(feedDetail::words(c),fledge::inPlace<uint32_t,8>(state),tick,in.fire,in.reload,in.cancel,
        [](void* store,int64_t n){return int64_t(uint32_t((*static_cast<Draw*>(store))(uint32_t(n))));},&draw,told))return {};
    return FeedStep{told[0]!=0,told[1]!=0,told[2]!=0,told[3]!=0,told[4]!=0,told[5]!=0,told[6]!=0,uint32_t(told[7]),uint32_t(told[8])};
}

// ---- Charge modes --------------------------------------------------------------------------
// Hold to charge; release fires with the highest reached tier. Held ticks are capped at maxTicks.
// Releasing before minTicks cancels (or fires tier 0 with fireBelowMin). autoReleaseTicks>0 fires
// automatically; the trigger must then be released before a new charge can start.
struct ChargeTier {uint32_t ticks=0;Real scale=1_fx;};
struct ChargeConfig {uint32_t minTicks=10,maxTicks=60,autoReleaseTicks=0;bool fireBelowMin=false;Real baseScale=1_fx;std::vector<ChargeTier> tiers{{10,1_fx},{35,Real::fromRatio(3,2)},{60,2_fx}};};
struct ChargeState {uint32_t started=0,lastTick=0;bool charging=false,latched=false,initialized=false;};
struct ChargeInput {bool held=false,cancel=false;};
// tier: number of tiers reached (0 = none); fraction: progress from minTicks to maxTicks in [0,1].
struct ChargeRelease {uint32_t heldTicks=0,tier=0;Real fraction{},scale{};bool automatic=false,belowMin=false;};
struct ChargeStep {bool started=false,cancelled=false;std::optional<ChargeRelease> release;};
static_assert(sizeof(ChargeTier)==16&&offsetof(ChargeTier,scale)==8&&sizeof(Real)==8);
static_assert(sizeof(ChargeState)==12&&offsetof(ChargeState,charging)==8&&offsetof(ChargeState,latched)==9&&offsetof(ChargeState,initialized)==10);
namespace feedDetail {
inline fledge::ChargeLaws<Real> laws(const ChargeConfig& c){
    return {{c.minTicks,c.maxTicks,c.autoReleaseTicks,c.fireBelowMin},c.baseScale,{reinterpret_cast<const uint32_t*>(c.tiers.data()),4*c.tiers.size()},{reinterpret_cast<const Real*>(c.tiers.data()),2*c.tiers.size()}};
}
inline ChargeRelease release(const std::array<int64_t,3>& told,const std::array<Real,2>& out,bool automatic){return {uint32_t(told[0]),uint32_t(told[1]),out[0],out[1],automatic,told[2]!=0};}
}
inline bool valid(const ChargeConfig& c){return fledge::soundChargeLaws(feedDetail::laws(c));}
inline bool valid(const ChargeState& s){return fledge::soundChargeState(fledge::inPlace<const uint32_t,3>(s));}
inline ChargeRelease chargeRelease(const ChargeConfig& c,uint32_t held,bool automatic){
    std::array<int64_t,3> told;std::array<Real,2> out;fledge::chargeReleased<Real>(feedDetail::laws(c),held,told,out);return feedDetail::release(told,out,automatic);
}
// held is the trigger level. A release is observed on the first tick held==false (or auto-release).
inline std::optional<ChargeStep> stepCharge(const ChargeConfig& c,ChargeState& state,uint32_t tick,ChargeInput in){
    std::array<int64_t,3> told;std::array<Real,2> got;const auto did=fledge::stepChargeRows<Real>(feedDetail::laws(c),fledge::inPlace<uint32_t,3>(state),tick,in.held,in.cancel,told,got);if(did<0)return {};
    ChargeStep out;out.started=(did&1)!=0;out.cancelled=(did&2)!=0;if(did&4)out.release=feedDetail::release(told,got,(did&8)!=0);return out;
}

// ---- Attachments ---------------------------------------------------------------------------
// Fixed stacking order: base -> every Add (slot id ascending, authored order) -> every Mul (same
// order, sequential Fixed rounding) -> clamp to [minimum, maximum]. Intermediates are clamped to
// +/-1e10 so no input combination overflows. One attachment per frame slot.
enum class StatOp:uint8_t {Add,Mul};
struct StatModifier {int64_t stat=0;StatOp op=StatOp::Add;Real value{};};
struct AttachmentDef {int64_t id=0,slot=0;std::vector<StatModifier> modifiers;};
using AttachmentSet=std::map<int64_t,AttachmentDef>;
struct StatLimit {Real base{},minimum{},maximum{};};
struct WeaponFrame {std::map<int64_t,StatLimit> stats;std::vector<int64_t> slots;};  // slots sorted, unique
struct LoadoutState {std::map<int64_t,int64_t> slots;};                              // slot -> attachment id
namespace feedDetail {
// What the rules read of a weapon: all words in one row and all numbers in another, on the stack if there are not many.
struct Mounts {
    fledge::SmallRows<320> room;fledge::MountRows<Real> rows;
    Mounts(const WeaponFrame& f,const AttachmentSet& defs,const LoadoutState& s,std::size_t results=0){
        std::size_t many=0;for(const auto& [id,d]:defs)many+=d.modifiers.size();
        const auto n=f.stats.size();rows.many={int32_t(n),int32_t(f.slots.size()),int32_t(defs.size()),int32_t(many)};
        rows.words=room.row(n+f.slots.size()+5*defs.size()+2*many+2*s.slots.size());static_assert(sizeof(Real)==8);
        const auto space=room.row(3*n+many+results);rows.numbers={reinterpret_cast<Real*>(space.data()),space.size()};
        auto* w=rows.words.data();auto* v=rows.numbers.data();
        for(const auto& [id,l]:f.stats){*w++=id;fledge::rowWrite(v,l.base,l.minimum,l.maximum);}
        w=std::copy(f.slots.begin(),f.slots.end(),w);auto* c=w+5*defs.size();std::size_t at=0;
        for(const auto& [id,d]:defs){fledge::rowWrite(w,id,d.slot,at,d.modifiers.size(),d.id!=id);at+=d.modifiers.size();for(const auto& m:d.modifiers){fledge::rowWrite(c,m.stat,int64_t(m.op));*v++=m.value;}}
        for(const auto& [slot,id]:s.slots)fledge::rowWrite(c,slot,id);
    }
};
}
inline bool valid(const WeaponFrame& f){return fledge::soundMounts(feedDetail::Mounts(f,{},{}).rows,fledge::MountCheck::Frame);}
inline bool valid(const WeaponFrame& f,const AttachmentSet& defs){return fledge::soundMounts(feedDetail::Mounts(f,defs,{}).rows,fledge::MountCheck::Parts);}
inline bool valid(const LoadoutState& s){fledge::SmallRows<128> room;const auto row=room.row(2*s.slots.size());auto* w=row.data();for(const auto& [slot,id]:s.slots)fledge::rowWrite(w,slot,id);return fledge::soundMounted(row);}
inline bool valid(const WeaponFrame& f,const AttachmentSet& defs,const LoadoutState& s){return fledge::soundMounts(feedDetail::Mounts(f,defs,s).rows,fledge::MountCheck::Mounted);}
// Returns the replaced attachment id (0 when the slot was empty); nullopt leaves the loadout unchanged.
inline std::optional<int64_t> equipAttachment(const WeaponFrame& f,const AttachmentSet& defs,LoadoutState& s,int64_t attachment){
    auto it=defs.find(attachment);if(!valid(f,defs,s)||it==defs.end())return {};
    auto& slot=s.slots[it->second.slot];auto previous=slot;slot=attachment;return previous;
}
inline std::optional<int64_t> removeAttachment(const WeaponFrame& f,const AttachmentSet& defs,LoadoutState& s,int64_t slot){
    if(!valid(f,defs,s))return {};
    auto it=s.slots.find(slot);
    if(it==s.slots.end())return {};
    auto removed=it->second;s.slots.erase(it);return removed;
}
inline std::optional<std::map<int64_t,Real>> resolveStats(const WeaponFrame& f,const AttachmentSet& defs,const LoadoutState& s){
    const feedDetail::Mounts m(f,defs,s,f.stats.size());if(!fledge::mountedStats<Real>(m.rows))return {};
    std::optional<std::map<int64_t,Real>> report;auto& values=report.emplace();const auto out=m.rows.numbers.last(f.stats.size());for(std::size_t i=0;i<out.size();++i)values.emplace_hint(values.end(),m.rows.words[i],out[i]);return report;
}
}
