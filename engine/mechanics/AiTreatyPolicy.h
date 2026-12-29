#pragma once
#include "engine/mechanics/AiSocialPolicy.h"
#include "engine/mechanics/Diplomacy.h"
#include "engine/mechanics/fledge/TreatyOffers.h"

namespace nemi::lib {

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
    // Large snapshots are refused before anything is packed.
    if (offers.size()>1024 || state.pairs.size()>2016 || facts.size()>64) return {};
    fledge::PerkRoom room;
    const mechanics::diplomacyDetail::Rows rows(room,state,config,[](const auto&){return true;});
    auto &told=room.row(),&names=room.row();
    for (const auto& [key,f]:facts) {
        fledge::put(told,key,f.military,f.economy,f.territory,f.ai);
        names.push_back(f.id);
    }
    std::vector<fledge::OfferedTreaty> list;
    list.reserve(offers.size());
    for (const auto& o:offers) list.push_back({o.id,o.from,o.to,std::int64_t(o.treaty)});
    struct Ask {std::span<const AiTreatyOffer> offers;Authorize& authorize;} ask{offers,authorize};
    std::vector<fledge::TreatyWorths> worths;
    if (!fledge::weighTreaties(rows.world(),rows,told,names,{from,to,fromMinimum,toMinimum},list,budget,
            [](void* to_,std::int32_t i)->bool{auto& a=*static_cast<Ask*>(to_);return a.authorize(a.offers[std::size_t(i)]);},&ask,worths)) return {};
    AiTreatyQuotes out{{{static_cast<std::uint64_t>(from),fromMinimum},
                        {static_cast<std::uint64_t>(to),toMinimum}},{}};
    for (const auto& w:worths)
        out.offers.push_back({offers[std::size_t(w.place)].id,{{static_cast<std::uint64_t>(from),w.first},{static_cast<std::uint64_t>(to),w.second}}});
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

} // namespace nemi::lib
