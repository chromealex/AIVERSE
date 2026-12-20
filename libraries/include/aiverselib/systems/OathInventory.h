#pragma once
#include "Oath.h"
#include "aiverselib/mechanics/EcsInventorySystems.h"
#include <algorithm>

namespace aiverse::lib::systems {

// Same-tick receipts on the bearer. Inventory remains the only owner of
// item counts. Save at a completed barrier, when no receipt is pending.
struct OathUses {
    struct Receipt { uint64_t id=0,tags=0; bool forced=false; };
    std::array<Receipt,64> pending{};
    uint32_t tick=0;
    uint8_t count=0;
};

// GPU-TWIN: exempt — bounded command receipts and ordered effect dispatch.
// SIMD: exempt — serial barrier joining a maximum of 64 inventory receipts.
inline SystemAccess oathUseAccess() {
    return SystemAccess{}.read<OathState,mechanics::InventoryComponent>().write<OathUses>()
        .writeResource<mechanics::InventoryCommandQueue>().hasOrderedEffects();
}
inline SystemAccess oathSettlementAccess() {
    return SystemAccess{}.write<OathState,OathUses>()
        .readResource<mechanics::InventoryResultQueue>().hasOrderedEffects();
}

// Authorized consumables only. Resolve tags and the reason on the host.
// A transfer, trade, discard or unconfirmed removal is not item use.
[[nodiscard]] inline uint64_t queueOathUse(World& w,Entity bearer,uint32_t tick,
                                          gameplay::ItemStack item,uint64_t tags,bool forced) {
    const auto* state=w.tryGetConst<OathState>(bearer);
    const auto* batch=w.tryGetConst<OathUses>(bearer);
    if(!state || !validOaths(*state) || !batch || batch->count>=batch->pending.size() ||
       (batch->count && tick!=batch->tick) || (state->settled && tick<=state->lastTick) ||
       (state->count && tick<state->active[state->count-1].acceptedAt) ||
       !w.tryGetConst<mechanics::InventoryComponent>(bearer) || item.type<=0 || item.count<=0)return 0;
    const auto id=mechanics::enqueueInventoryAction(w,{0,mechanics::InventoryOperation::Remove,
                                                      bearer,kNullEntity,item});
    if(!id)return 0;
    auto& next=w.get<OathUses>(bearer);
    next.tick=tick;
    next.pending[next.count++]={id,tags,forced};
    return id;
}

// Call immediately after addInventoryTransactionSystem. An absent result
// indicates an incomplete barrier. Retain the receipts until it is complete.
template<class Dispatch>
[[nodiscard]] bool settleOathUses(World& w,Entity bearer,uint32_t tick,Dispatch dispatch,
                                  std::span<const OathEvent> other={},uint32_t cancel=0) {
    const auto* batch=w.tryGetConst<OathUses>(bearer);
    const auto* results=w.resourceConst<mechanics::InventoryResultQueue>();
    if(!batch || !results || !w.tryGetConst<OathState>(bearer) ||
       (batch->count && tick!=batch->tick) || batch->count>batch->pending.size() ||
       other.size()>batch->pending.size()-batch->count)return false;
    std::array<OathEvent,64> events{};
    std::copy(other.begin(),other.end(),events.begin());
    size_t count=other.size();
    for(size_t i=0;i<batch->count;++i) {
        const auto& receipt=batch->pending[i];
        const auto& rows=results->events;
        const auto it=std::lower_bound(rows.begin(),rows.end(),receipt.id,
            [](const auto& event,uint64_t id){return event.id<id;});
        if(it==rows.end() || it->id!=receipt.id || it->source!=bearer ||
           it->operation!=mechanics::InventoryOperation::Remove)return false;
        if(it->decision && !receipt.forced)
            events[count++]={OathAction::Use,OathOutcome::Committed,receipt.tags};
    }
    const auto changes=settleOaths(w.get<OathState>(bearer),tick,{events.data(),count},cancel);
    if(!changes)return false;
    w.get<OathUses>(bearer)={};
    for(size_t i=0;i<changes->count;++i)
        if(changes->ended[i].consequence)dispatch(bearer,changes->ended[i]);
    return true;
}

} // namespace aiverse::lib::systems
