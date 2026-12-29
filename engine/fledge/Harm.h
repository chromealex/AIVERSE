// Buildings of boxes that break, and wounds and illnesses, in Fledge (structures.fdg and wounds.fdg, which say what each number is).
// Pieces, rubble and hits are the structs of the caller, which Fledge reads and writes where they lie.
#pragma once
#include "Encounters.h"

namespace nemi::fledge {

struct WoundRules {
    EncounterWords kinds, illnesses;
    uint64_t seed = 0;
};
bool soundWounds(const WoundRules& r);
bool healthChance(uint64_t seed, uint32_t tick, int64_t body, int64_t what, int64_t millionths);
// These write what they give to `out`.
void stepWounds(const WoundRules& r, EncounterWords bodies, uint32_t tick, EncounterMemory fresh, EncounterWords helps, EncounterMemory touches, EncounterRow& out);

struct BuildingEnds {
    int64_t next = 0, nextRubble = 0, rubble = 0, most = 0, mostRubble = 0;
};
template <class S> bool soundBox(std::span<const S, 6> box);
template <class S> bool soundPiece(EncounterMemory piece);
template <class S> bool soundBuilding(EncounterMemory pieces, EncounterMemory rubble, int64_t next, int64_t nextRubble);
template <class S> bool soundBuildingRules(std::span<const S, 5> rules, int64_t pieces, int64_t rubble);
template <class S> bool boxesTouch(std::span<const S, 6> a, std::span<const S, 6> b, S near);
template <class S> S boxGap(std::span<const S, 6> box, std::span<const S, 3> at);
template <class S> void heldPieces(EncounterMemory pieces, S near, std::span<uint8_t> marks);
// `sources`: 1 for a piece that holds by itself, 2 for one that passes support on.
void heldPieces(std::span<const uint8_t> sources, void* owner, bool (*touches)(void*, int32_t, int32_t), std::span<uint8_t> marks);
template <class S> void partOfBox(std::span<const S, 6> box, std::span<const int32_t, 3> at, std::span<const int32_t, 3> of, std::span<S, 6> out);
template <class S> void strikeBuilding(EncounterMemory pieces, EncounterMemory hits, const BuildingEnds& ends, EncounterRow& out);
template <class S> void rubbleFalls(std::span<const S, 5> rules, S dt, uint32_t tick, uint32_t lasts, EncounterMemory rubble, EncounterRow& out);

} // namespace nemi::fledge
