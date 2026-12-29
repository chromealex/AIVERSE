#pragma once
#include "engine/core/Archive.h"
#include "engine/mechanics/fledge/Items.h"
#include "engine/toolkit/Tags.h"
#include <array>
#include <cstdint>
#include <cstddef>
#include <optional>
#include <span>

namespace nemi::lib::systems {

// The host resolves names to masks and validates ownership at the command barrier.
// Item tags and reward tags are separate domains. Zero group means no exclusion.
struct OathRule {
    uint32_t id=0, exclusiveGroup=0, durationTicks=0;
    TagQuery entry{};
    uint64_t forbiddenEquip=0, forbiddenUse=0, rewardTags=0;
    uint32_t breachEffect=0;
};

struct OathBinding {
    uint32_t id=0, exclusiveGroup=0, acceptedAt=0, expiresAt=0;
    uint64_t forbiddenEquip=0, forbiddenUse=0, rewardTags=0;
    uint32_t breachEffect=0;
};

// One optional ECS component per bearer. Freeze the accepted terms so a data
// refresh cannot silently change the meaning of an already accepted promise.
struct OathState {
    static constexpr size_t kCapacity=4;
    std::array<OathBinding,kCapacity> active{};
    uint8_t count=0;
    uint32_t lastTick=0;
    bool settled=false;
};

enum class OathAction : uint8_t { Equip, Use };
enum class OathOutcome : uint8_t { Attempt, Committed, Forced };
struct OathEvent {
    OathAction action;
    OathOutcome outcome;
    uint64_t itemTags;
};
enum class OathEnd : uint8_t { Expired, Broken, Cancelled };
struct OathTermination {
    uint32_t id=0;
    OathEnd reason=OathEnd::Expired;
    uint32_t consequence=0;
};
struct OathChanges {
    std::array<OathTermination,OathState::kCapacity> ended{};
    uint8_t count=0;
};

// The rules are in engine/fledge/oaths.fdg, which reads these structs as they lie.
static_assert(sizeof(OathBinding)==48 && offsetof(OathBinding,forbiddenEquip)==16 && offsetof(OathBinding,breachEffect)==40);
static_assert(sizeof(OathRule)==72 && offsetof(OathRule,entry)==16 && offsetof(OathRule,forbiddenEquip)==40 && offsetof(OathRule,breachEffect)==64);
static_assert(sizeof(OathEvent)==16 && offsetof(OathEvent,outcome)==1 && offsetof(OathEvent,itemTags)==8);
static_assert(sizeof(OathTermination)==12 && offsetof(OathTermination,consequence)==8);
namespace oathDetail {
template<size_t N,class T> std::span<const uint32_t,N> words(const T& from) {return std::span<const uint32_t,N>(reinterpret_cast<const uint32_t*>(&from),N);}
template<size_t N,class T> std::span<uint32_t,N> room(T& to) {return std::span<uint32_t,N>(reinterpret_cast<uint32_t*>(&to),N);}
// -1 before the first settlement; -2, which is refused, if there was a tick without one.
inline int64_t last(const OathState& s) {return s.settled?int64_t(s.lastTick):s.lastTick?-2:-1;}
}

// GPU-TWIN: exempt — bounded per-command lifecycle and archive validation.
// SIMD: exempt — up to four ordered obligations per command, no bulk pass.
inline bool validOaths(const OathState& state) {
    return fledge::soundOaths(oathDetail::words<48>(state.active),state.count,oathDetail::last(state));
}

inline void io(Archive& a,OathState& state) {
    uint8_t schema=1;
    auto next=a.writing()?state:OathState{};
    a(schema,next.settled,next.lastTick,next.count);
    if(!a.ok() || schema!=1 || next.count>next.active.size()){a.fail();return;}
    for(size_t i=0;i<next.count;++i) {
        auto& row=next.active[i];
        a(row.id,row.exclusiveGroup,row.acceptedAt,row.expiresAt,row.forbiddenEquip,
          row.forbiddenUse,row.rewardTags,row.breachEffect);
    }
    if(!a.ok() || !validOaths(next)){a.fail();return;}
    if(!a.writing())state=next;
}

// Accept in command order before the event barrier. An occupied exclusion
// group becomes available on the tick after its previous obligation ends.
[[nodiscard]] inline bool acceptOath(OathState& state,const OathRule& rule,uint32_t tick,
                                     uint64_t bearerTags,uint64_t equippedTags) {
    if(!fledge::makeOath(oathDetail::room<48>(state.active),state.count,oathDetail::last(state),oathDetail::words<18>(rule),tick,bearerTags,equippedTags))return false;
    ++state.count;
    return true;
}

// The authoritative inventory owner supplies one complete event batch per tick.
// The half-open lifetime takes precedence over breach, then voluntary cancellation.
// Only returned termination records can issue consequences at the next barrier.
[[nodiscard]] inline std::optional<OathChanges> settleOaths(
    OathState& state,uint32_t tick,std::span<const OathEvent> events,uint32_t cancelId=0) {
    std::optional<OathChanges> changes(std::in_place);
    const auto ended=fledge::settleOathRows(oathDetail::room<48>(state.active),state.count,oathDetail::last(state),tick,
        {reinterpret_cast<const uint32_t*>(events.data()),events.size()*4},cancelId,oathDetail::room<12>(changes->ended));
    if(ended<0)return {};
    changes->count=uint8_t(ended);
    state.count=uint8_t(state.count-ended);
    state.lastTick=tick;
    state.settled=true;
    return changes;
}

// Derive the contribution after settlement. Never clear a shared flag on
// removal: other oaths and external effects may grant the same capability.
inline uint64_t oathRewardTags(const OathState& state) {
    return fledge::oathGives(oathDetail::words<48>(state.active),state.count,oathDetail::last(state));
}

} // namespace nemi::lib::systems
