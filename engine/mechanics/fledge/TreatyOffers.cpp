#include "engine/mechanics/fledge/TreatyOffers.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {

using namespace detail;

bool weighTreaties(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, EncounterWords names, const TreatySides& sides, std::span<const OfferedTreaty> offers, uint64_t budget,
                   bool (*allowed)(void*, int32_t), void* owner, std::vector<TreatyWorths>& out) {
    static_assert(sizeof(OfferedTreaty) == sizeof(::TreatyOffer));
    const ThreadMemory memory;
    out = copiedAs<TreatyWorths>(nemi_fdg_treaty_offers(items(w.pairs), items(w.factions), items(r.rules), r.truce, r.shared, r.war, items(facts), items(names), sides.from, sides.to, sides.leastFirst, sides.leastSecond,
                                                        items(offers), budget, {allowed, owner}));
    return out.empty() || out.front().place >= 0;
}

} // namespace nemi::fledge
