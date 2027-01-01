// The C++ side of items.fdg and oaths.fdg.
#include "engine/mechanics/fledge/Items.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

Items list(LifeWords row) { return items(row); }
Items words(const uint64_t& tags) { return items(std::span(reinterpret_cast<const uint32_t*>(&tags), 2)); }

#define THING items(item.affixes), items(item.rolled), items(item.of), items(item.gems)

} // namespace

bool soundItems(LifeWords affixes, LifeWords bases, LifeWords gems, int64_t version) { return nemi_fdg_items_sound(list(affixes), list(bases), list(gems), version); }
bool soundItem(ItemRows& item) { return nemi_fdg_items_fine(THING); }
bool addToItem(ItemRows& item, int64_t level, int64_t slots, bool prefix, uint64_t seed) {
    const SmallMemory memory; // for the generator
    return nemi_fdg_items_add(THING, level, slots, prefix, seed);
}
void rollItemRows(ItemRows& item, int64_t level, int64_t slots, int32_t prefixes, int32_t suffixes, uint64_t seed) {
    const SmallMemory memory;
    nemi_fdg_items_roll(THING, level, slots, prefixes, suffixes, seed);
}
void rerollItem(ItemRows& item, uint64_t seed) {
    const SmallMemory memory;
    nemi_fdg_items_reroll(THING, seed);
}
void migrateItemRows(ItemRows& item, LifeWords renamed, LifeWords gone, LifeWords scaled) { nemi_fdg_items_migrate(THING, list(renamed), list(gone), list(scaled)); }
int32_t itemSums(ItemRows& item, LifeWords always, std::span<int64_t> sums) { return nemi_fdg_items_stats(THING, list(always), items(sums)); }

bool soundElements(LifeWords elements, LifeWords reactions) { return nemi_fdg_items_sound_elements(list(elements), list(reactions)); }
bool hitElements(LifeWords elements, LifeWords reactions, LifeWords auras, int64_t tick, LifeWords hits, SocietyRow& out, std::span<int32_t, 3> sizes) {
    const fl_arr_long all = nemi_fdg_items_hit(list(elements), list(reactions), list(auras), tick, list(hits), items(sizes));
    out.take({all.ptr, size_t(all.len)});
    return sizes[1] != 0;
}

bool soundOaths(OathRead oaths, int32_t many, int64_t last) { return nemi_fdg_oaths_sound(items(oaths), many, last); }
bool makeOath(OathWords oaths, int32_t many, int64_t last, std::span<const uint32_t, 18> rule, uint32_t tick, const uint64_t& bearer, const uint64_t& wears) {
    return nemi_fdg_oaths_accept(items(oaths), many, last, items(rule), tick, words(bearer), words(wears));
}
int32_t settleOathRows(OathWords oaths, int32_t many, int64_t last, uint32_t tick, std::span<const uint32_t> events, uint32_t cancel, std::span<uint32_t, 12> ended) {
    return nemi_fdg_oaths_settle(items(oaths), many, last, tick, items(events), cancel, items(ended));
}
uint64_t oathGives(OathRead oaths, int32_t many, int64_t last) { return uint64_t(nemi_fdg_oaths_gives(items(oaths), many, last)); }

} // namespace nemi::fledge
