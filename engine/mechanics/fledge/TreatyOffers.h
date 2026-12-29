#pragma once
// Treaties that machines offer each other: treaty_offers.fdg.
#include "engine/fledge/Diplomacy.h"

namespace nemi::fledge {

struct OfferedTreaty {
    uint64_t id;
    int64_t from, to, treaty;
};
struct TreatyWorths {
    int32_t place, first, second;
};
struct TreatySides {
    int64_t from, to, leastFirst, leastSecond;
};
// False if something is not sound. `names`: the ids that the facts carry themselves.
bool weighTreaties(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, EncounterWords names, const TreatySides& sides, std::span<const OfferedTreaty> offers, uint64_t budget,
                   bool (*allowed)(void*, int32_t), void* owner, std::vector<TreatyWorths>& out);

} // namespace nemi::fledge
