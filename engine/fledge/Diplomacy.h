// Relations, treaties and deals between factions, and what a machine chooses of offers, in Fledge (diplomacy.fdg and ai_choices.fdg, which say
// what each number is).
#pragma once
#include "Encounters.h"

namespace nemi::fledge {

struct TreatyRules {
    EncounterWords rules;
    int64_t truce = 0, shared = 0, war = 0;
};
struct TreatyWorld {
    EncounterWords pairs, factions;
};
int64_t factionRelation(const TreatyWorld& w, const TreatyRules& r, int64_t a, int64_t b);
int64_t dealWorth(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, int64_t from, int64_t to, EncounterWords items, EncounterWords treaties, int64_t turns);
// These write what they give to `out`.
void stepTreaties(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, EncounterWords commands, uint32_t turn, EncounterRow& out);
void adviseFaction(const TreatyWorld& w, const TreatyRules& r, EncounterWords facts, int64_t own, EncounterRow& out);

// Places in the lists, -1 for none and -2 if something is not sound.
int32_t chooseAct(uint64_t knows, EncounterMemory options, int64_t budget);
struct Agreement {
    int64_t offer = -2, gain = 0, sum = 0;
};
Agreement chooseOffer(EncounterMemory parties, std::span<const uint64_t> offers, EncounterMemory worth, int64_t budget);

} // namespace nemi::fledge
