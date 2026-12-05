#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::lib {

// Own knowledge is read from SOCIETY; relationship observations and action
// admission come from existing owners. No independent social graph or memory.
struct AiSocialOption {
    std::uint64_t id{}, requiredTopics{};
    std::int32_t observedTrust{}, minimumTrust{}, priority{};
    bool eligible{};
};
struct AiSocialChoice {bool valid{};std::uint64_t action{};};
inline AiSocialChoice chooseSocialAction(std::uint64_t ownKnowledge,
    std::span<const AiSocialOption> options,std::size_t budget) {
    if (!budget || budget>4096 || options.size()>budget) return {};
    std::vector<AiSocialOption> sorted(options.begin(),options.end());
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a.id<b.id;});
    const AiSocialOption* best=nullptr;
    std::uint64_t previous=0;
    for (const auto& a:sorted) {
        if (a.id<=previous || a.observedTrust<0 || a.observedTrust>1000 ||
            a.minimumTrust<0 || a.minimumTrust>1000 ||
            a.priority < -1000000 || a.priority > 1000000) return {};
        previous=a.id;
        if (!a.eligible || a.observedTrust<a.minimumTrust ||
            (ownKnowledge&a.requiredTopics)!=a.requiredTopics) continue;
        if (!best || a.priority>best->priority) best=&a;
    }
    return {true,best?best->id:0};
}

// Multi-party negotiation ranks owner-valued offers, not treaties or wallets.
// Every required participant must meet its reservation utility. The canonical
// diplomacy/economy command owner still validates and commits agreements.
struct AiNegotiatingParty {std::uint64_t id{};std::int32_t minimumUtility{};};
struct AiPartyUtility {std::uint64_t party{};std::int32_t value{};};
struct AiNegotiationOffer {std::uint64_t id{};std::vector<AiPartyUtility> utilities;};
struct AiNegotiationChoice {bool valid{};std::uint64_t offer{};std::int64_t minimumSurplus{},totalSurplus{};};
inline AiNegotiationChoice chooseNegotiation(std::span<const AiNegotiatingParty> parties,
    std::span<const AiNegotiationOffer> offers,std::size_t budget) {
    if (parties.size()<2 || parties.size()>32 || !budget || budget>65536 ||
        offers.size()>1024 || offers.size()>budget/parties.size()) return {};
    const auto bounded=[](std::int32_t x){return x>=-1000000 && x<=1000000;};
    std::vector<AiNegotiatingParty> required(parties.begin(),parties.end());
    std::sort(required.begin(),required.end(),[](auto a,auto b){return a.id<b.id;});
    std::uint64_t previous=0;
    for (const auto& p:required) {
        if (p.id<=previous || !bounded(p.minimumUtility)) return {};
        previous=p.id;
    }
    std::vector<const AiNegotiationOffer*> sorted;
    sorted.reserve(offers.size());
    for (const auto& offer:offers) {
        if (!offer.id || offer.utilities.size()!=required.size()) return {};
        sorted.push_back(&offer);
    }
    std::sort(sorted.begin(),sorted.end(),[](auto a,auto b){return a->id<b->id;});
    AiNegotiationChoice out{true,0,0,0};
    previous=0;
    for (const auto* offer:sorted) {
        if (offer->id<=previous) return {};
        previous=offer->id;
        auto values=offer->utilities;
        std::sort(values.begin(),values.end(),[](auto a,auto b){return a.party<b.party;});
        std::int64_t minimum=2000001,total=0;
        for (std::size_t i=0;i<required.size();++i) {
            if (values[i].party!=required[i].id || !bounded(values[i].value)) return {};
            const auto surplus=std::int64_t(values[i].value)-required[i].minimumUtility;
            minimum=std::min(minimum,surplus);total+=surplus;
        }
        if (minimum<0) continue;
        if (!out.offer || minimum>out.minimumSurplus ||
            (minimum==out.minimumSurplus && total>out.totalSurplus))
            out={true,offer->id,minimum,total};
    }
    return out;
}

} // namespace aiverse::lib
