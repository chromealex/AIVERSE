#pragma once
#include <aiverselib/BehaviorData.h>
#include <aiverselib/BehaviorAdaptiveEcs.h>
#include "engine/core/Hash.h"

namespace aiverse::lib {

// Canonical deterministic identity; not a cryptographic signature.
// Native owner pins the exact authored document and legal action vocabulary
// in immutable match setup data, not a mutable filesystem path in a tick.
inline std::uint64_t aiFrozenModelHash(const AiFrozenPolicy& model){
    if(!validFrozenPolicy(model))throw std::invalid_argument("Invalid frozen AI model");
    Hasher h;h.str("aiverse.ai.frozen-model.v1");h.u32(model.version);
    h.u32(static_cast<std::uint32_t>(model.actions.size()));
    for(const auto& action:model.actions){
        h.u32(action.id);
        for(auto weight:action.weights)h.i32(weight);
    }
    return h.value();
}
inline bool sameAiFrozenModel(const AiFrozenPolicy& a,const AiFrozenPolicy& b){
    if(a.version!=b.version||a.actions.size()!=b.actions.size())return false;
    for(std::size_t i=0;i<a.actions.size();++i)
        if(a.actions[i].id!=b.actions[i].id||a.actions[i].weights!=b.actions[i].weights)return false;
    return true;
}
// Call after registerAiAdaptiveComponents, before simulation setup completes.
// One shared immutable model entity can serve multiple agents. Restored saves
// must match exact authored weights, not just the hash. Multiple distinct
// bindings are supported by unique owner-defined validator names.
inline Entity installPinnedAiModel(Simulation& sim,std::string bindingName,
    const Json& authored,std::string expectedHash,std::span<const std::uint32_t> allowedActions){
    if(sim.setupComplete()||bindingName.empty()||bindingName.size()>64||
       bindingName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=std::string::npos)
        throw std::invalid_argument("Invalid or late AI model binding");
    const auto model=readAiModel(authored);
    if(expectedHash!=std::to_string(aiFrozenModelHash(model))||
       allowedActions.size()!=model.actions.size())
        throw std::invalid_argument("AI model identity or action vocabulary differs");
    for(std::size_t i=0;i<allowedActions.size();++i)
        if(allowedActions[i]!=model.actions[i].id)
            throw std::invalid_argument("AI model action vocabulary differs");
    auto& w=sim.world();
    const auto entity=w.create();
    w.add<AiFrozenPolicyComponent>(entity,AiFrozenPolicyComponent{model});
    sim.addPersistentLoadValidator("ai.model.pin."+bindingName,
        [entity,model](const World& world,std::string& reason){
            const auto* restored=world.tryGetConst<AiFrozenPolicyComponent>(entity);
            if(!world.alive(entity)||!restored||!sameAiFrozenModel(restored->policy,model)){
                reason="Pinned AI model differs from match setup";return false;
            }
            return true;
        });
    return entity;
}
} // namespace aiverse::lib
