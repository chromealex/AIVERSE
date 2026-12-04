#pragma once
#include "engine/mechanics/AiSocialPolicy.h"
#include "engine/mechanics/Diplomacy.h"

namespace aiverse::lib {

// Bilateral symmetric treaty proposals only. No goods, recurring payments,
// vassalage, declaration of war, forced acceptance or separate diplomacy state.
struct AiTreatyOffer {
    std::uint64_t id{};
    std::int64_t from{},to{};
    mechanics::Treaty treaty{};
    bool operator==(const AiTreatyOffer&) const=default;
};
struct AiTreatyQuotes {
    std::vector<AiNegotiatingParty> parties;
    std::vector<AiNegotiationOffer> offers;
};
namespace ai_treaty_detail {
inline bool symmetricTreaty(mechanics::Treaty t) {
    using T=mechanics::Treaty;
    return t==T::Peace||t==T::NonAggression||t==T::OpenBorders||
        t==T::TradePact||t==T::Alliance;
}
// The existing utility policy uses signed arithmetic. Bound the exact
// inputs it reads before invoking it; reject unsupported large snapshots.
inline bool validSnapshot(const mechanics::DiplomacyState& s,
    const mechanics::DiplomacyConfig& c,
    const std::map<std::int64_t,mechanics::FactionFacts>& facts) {
    if (s.factions.size()>64 || s.pairs.size()>2016 ||
        !mechanics::valid(s) || facts.size()>64 ||
        c.sharedEnemyBonus < -1000 || c.sharedEnemyBonus > 1000 ||
        c.warRelation < -1000 || c.warRelation > 1000) return false;
    for (const auto& [key,f]:facts)
        if (!s.factions.contains(key)||f.id!=key||f.military<0||f.military>1000000) return false;
    for (const auto& [key,p]:s.pairs) {
        (void)key;
        if (p.modifiers.size()>128||p.treaties.size()>7) return false;
        for (const auto& m:p.modifiers)
            if (m.value < -1000000 || m.value > 1000000) return false;
    }
    return true;
}
inline mechanics::Deal deal(const AiTreatyOffer& offer,bool reverse=false) {
    return {reverse?offer.to:offer.from,reverse?offer.from:offer.to,{}, {offer.treaty},false};
}
} // namespace ai_treaty_detail

// The canonical command owner supplies the same authorized offer scope and
// current facts for both parties. Human consent is deliberately outside this
// autonomous adapter. Missing facts never imply consent.
template<class Authorize>
std::optional<AiTreatyQuotes> quoteAiTreaties(
    const mechanics::DiplomacyState& state,const mechanics::DiplomacyConfig& config,
    const std::map<std::int64_t,mechanics::FactionFacts>& facts,
    std::int64_t from,std::int64_t to,std::int32_t fromMinimum,std::int32_t toMinimum,
    std::span<const AiTreatyOffer> offers,std::size_t budget,Authorize authorize) {
    using namespace ai_treaty_detail;
    using T=mechanics::Treaty;
    if (from<=0||to<=0||from==to||!state.factions.contains(from)||!state.factions.contains(to)||
        !facts.contains(from)||!facts.contains(to)||!facts.at(from).ai||!facts.at(to).ai||
        fromMinimum<0||fromMinimum>1000000||toMinimum<0||toMinimum>1000000||
        !budget||budget>65536||offers.size()>1024||offers.size()>budget/2||
        !validSnapshot(state,config,facts)) return {};
    std::vector<AiTreatyOffer> ordered(offers.begin(),offers.end());
    std::sort(ordered.begin(),ordered.end(),[](auto a,auto b){return a.id<b.id;});
    std::uint64_t previous=0;
    for (const auto& offer:ordered) {
        if (offer.id<=previous||offer.from!=from||offer.to!=to||
            !symmetricTreaty(offer.treaty)||!config.rules.contains(offer.treaty)) return {};
        previous=offer.id;
    }
    AiTreatyQuotes out{{{static_cast<std::uint64_t>(from),fromMinimum},
                        {static_cast<std::uint64_t>(to),toMinimum}},{}};
    const auto pair=state.pairs.find(mechanics::pairKey(from,to));
    const bool war=mechanics::atWar(state,from,to);
    const std::map<std::int64_t,std::int64_t> noResources;
    for (const auto& offer:ordered) {
        if ((offer.treaty==T::Peace)!=war ||
            (pair!=state.pairs.end()&&pair->second.treaties.contains(offer.treaty)) ||
            !authorize(offer)) continue;
        const auto lhs=mechanics::dealUtility(state,config,deal(offer,true),facts,noResources);
        const auto rhs=mechanics::dealUtility(state,config,deal(offer),facts,noResources);
        // Existing owner returns a large negative sentinel for prohibited terms.
        if (lhs<fromMinimum||rhs<toMinimum) continue;
        if (lhs>1000000||rhs>1000000) return {};
        out.offers.push_back({offer.id,{{static_cast<std::uint64_t>(from),static_cast<std::int32_t>(lhs)},
                                      {static_cast<std::uint64_t>(to),static_cast<std::int32_t>(rhs)}}});
    }
    return out;
}

// At the diplomacy owner's exclusive turn boundary, resolve the exact live
// offer, re-quote it using live facts and permission, then submit an ordinary
// Propose command to the existing stepDiplomacy batch. This function never
// steps a second clock or signs anything itself. Revalidate after intervening
// commands; the caller owns the offer revision and actual accepted receipt.
template<class Authorize>
std::optional<mechanics::DiploCommand> prepareAiTreatyCommand(
    const mechanics::DiplomacyState& state,const mechanics::DiplomacyConfig& config,
    const std::map<std::int64_t,mechanics::FactionFacts>& facts,
    const AiTreatyOffer& expected,const AiTreatyOffer& live,
    std::uint64_t expectedRevision,std::uint64_t currentRevision,
    std::uint32_t turn,std::int32_t fromMinimum,std::int32_t toMinimum,Authorize authorize) {
    if (expected!=live||expectedRevision!=currentRevision||
        (state.initialized&&turn<=state.turn)||
        (live.treaty==mechanics::Treaty::Peace&&turn>UINT32_MAX-config.truceTurns)) return {};
    const auto quotes=quoteAiTreaties(state,config,facts,live.from,live.to,fromMinimum,toMinimum,
        std::span<const AiTreatyOffer>(&live,1),2,authorize);
    if (!quotes||quotes->offers.size()!=1) return {};
    mechanics::DiploCommand cmd;
    cmd.kind=mechanics::DiploCommand::Propose;
    cmd.deal=ai_treaty_detail::deal(live);
    cmd.forceAccept=false;
    return cmd;
}

} // namespace aiverse::lib
