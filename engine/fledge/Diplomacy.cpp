#include "Diplomacy.h"
#include "Call.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::SmallMemory;

namespace {
template <class T> Items seen(EncounterMemory m) { return {m.data, m.words * 8 / sizeof(T), sizeof(T)}; }
template <class List> void keep(EncounterRow& out, const List& list) { out.assign(list.ptr, list.ptr + list.len); }
}

#define WORLD(w, r) items((w).pairs), items((w).factions), items((r).rules), (r).truce, (r).shared, (r).war

int64_t factionRelation(const TreatyWorld& w, const TreatyRules& r, int64_t a, int64_t b) {
    const SmallMemory memory;
    return nemi_fdg_diplomacy_relation(WORLD(w, r), a, b);
}
int64_t dealWorth(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, int64_t from, int64_t to, EncounterWords things, EncounterWords treaties, int64_t turns) {
    const SmallMemory memory;
    return nemi_fdg_diplomacy_worth(WORLD(w, r), items(facts), from, to, items(things), items(treaties), turns);
}
void stepTreaties(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, EncounterWords commands, uint32_t turn, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, nemi_fdg_diplomacy_step(WORLD(w, r), items(facts), items(commands), turn));
}
void adviseFaction(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, int64_t own, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, nemi_fdg_diplomacy_advise(WORLD(w, r), items(facts), own));
}

int32_t chooseAct(uint64_t knows, EncounterMemory options, int64_t budget) {
    const SmallMemory memory;
    return nemi_fdg_choices_act(knows, seen<uint64_t>(options), seen<int32_t>(options), budget);
}
Agreement chooseOffer(EncounterMemory parties, std::span<const uint64_t> offers, EncounterMemory worth, int64_t budget) {
    const SmallMemory memory;
    int64_t out[3];
    nemi_fdg_choices_agree(seen<uint64_t>(parties), seen<int32_t>(parties), items(offers), seen<uint64_t>(worth), seen<int32_t>(worth), budget, items(std::span<int64_t, 3>(out)));
    return {out[0], out[1], out[2]};
}

} // namespace nemi::fledge
