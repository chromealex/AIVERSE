#pragma once
// Things with rolled properties, elements that react and promises: rows of numbers for items.fdg and oaths.fdg, which say what stands where.
#include "engine/fledge/SmallRows.h"
#include "engine/mechanics/fledge/Life.h"
#include "engine/mechanics/fledge/Society.h"

namespace nemi::fledge {

bool soundItems(LifeWords affixes, LifeWords bases, LifeWords gems, int64_t version);

// One thing. `affixes` has at least the kinds it has, `of` how many it has, the most prefixes and suffixes, then where they are there, or -1.
// `rolled` and `of` have room for those to come.
struct ItemRows {
    std::span<int64_t> affixes, rolled, gems;
    std::span<int32_t> of;
};
bool soundItem(ItemRows& item);
bool addToItem(ItemRows& item, int64_t level, int64_t slots, bool prefix, uint64_t seed);
void rollItemRows(ItemRows& item, int64_t level, int64_t slots, int32_t prefixes, int32_t suffixes, uint64_t seed);
void rerollItem(ItemRows& item, uint64_t seed);
void migrateItemRows(ItemRows& item, LifeWords renamed, LifeWords gone, LifeWords scaled);
int32_t itemSums(ItemRows& item, LifeWords always, std::span<int64_t> sums);

bool soundElements(LifeWords elements, LifeWords reactions);
bool hitElements(LifeWords elements, LifeWords reactions, LifeWords auras, int64_t tick, LifeWords hits, SocietyRow& out, std::span<int32_t, 3> sizes);

// Promises as the structs lie, in words of 32 bits; `last` is -1 before the first settlement.
using OathWords = std::span<uint32_t, 48>;
using OathRead = std::span<const uint32_t, 48>;
bool soundOaths(OathRead oaths, int32_t many, int64_t last);
bool makeOath(OathWords oaths, int32_t many, int64_t last, std::span<const uint32_t, 18> rule, uint32_t tick, const uint64_t& bearer, const uint64_t& wears);
int32_t settleOathRows(OathWords oaths, int32_t many, int64_t last, uint32_t tick, std::span<const uint32_t> events, uint32_t cancel, std::span<uint32_t, 12> ended);
uint64_t oathGives(OathRead oaths, int32_t many, int64_t last);

} // namespace nemi::fledge
