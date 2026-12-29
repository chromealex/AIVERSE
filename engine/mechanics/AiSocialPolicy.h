#pragma once
#include "engine/fledge/Diplomacy.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::lib {

// Own knowledge is read from SOCIETY; relationship observations and action
// admission come from existing owners. No independent social graph or memory.
struct AiSocialOption {
    std::uint64_t id{}, requiredTopics{};
    std::int32_t observedTrust{}, minimumTrust{}, priority{};
    bool eligible{};
};
struct AiSocialChoice {bool valid{};std::uint64_t action{};};
// Fledge reads these in place.
static_assert(sizeof(AiSocialOption)==32&&offsetof(AiSocialOption,observedTrust)==16&&offsetof(AiSocialOption,eligible)==28);
inline AiSocialChoice chooseSocialAction(std::uint64_t ownKnowledge,
    std::span<const AiSocialOption> options,std::size_t budget) {
    const auto best=fledge::chooseAct(ownKnowledge,fledge::memoryOf(options),std::int64_t(std::min<std::size_t>(budget,4097)));
    if (best==-2) return {};
    return {true,best<0?0:options[std::size_t(best)].id};
}

// Multi-party negotiation ranks owner-valued offers, not treaties or wallets.
// Every required participant must meet its reservation utility. The canonical
// diplomacy/economy command owner still validates and commits agreements.
struct AiNegotiatingParty {std::uint64_t id{};std::int32_t minimumUtility{};};
struct AiPartyUtility {std::uint64_t party{};std::int32_t value{};};
struct AiNegotiationOffer {std::uint64_t id{};std::vector<AiPartyUtility> utilities;};
struct AiNegotiationChoice {bool valid{};std::uint64_t offer{};std::int64_t minimumSurplus{},totalSurplus{};};
static_assert(sizeof(AiNegotiatingParty)==16&&offsetof(AiNegotiatingParty,minimumUtility)==8&&sizeof(AiPartyUtility)==16&&offsetof(AiPartyUtility,value)==8);
inline AiNegotiationChoice chooseNegotiation(std::span<const AiNegotiatingParty> parties,
    std::span<const AiNegotiationOffer> offers,std::size_t budget) {
    if (parties.size()<2||parties.size()>32||offers.size()>1024) return {};
    std::vector<std::uint64_t> ids;std::vector<AiPartyUtility> worth;
    ids.reserve(offers.size());worth.reserve(offers.size()*parties.size());
    for (const auto& offer:offers) {
        if (offer.utilities.size()!=parties.size()) return {};
        ids.push_back(offer.id);worth.insert(worth.end(),offer.utilities.begin(),offer.utilities.end());
    }
    const auto told=fledge::chooseOffer(fledge::memoryOf(parties),ids,fledge::memoryOf(worth),std::int64_t(std::min<std::size_t>(budget,65537)));
    if (told.offer==-2) return {};
    return {true,told.offer<0?0:ids[std::size_t(told.offer)],told.gain,told.sum};
}

} // namespace nemi::lib
