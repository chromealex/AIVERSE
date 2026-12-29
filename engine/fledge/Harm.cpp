#include "Harm.h"
#include "Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

namespace {
template <class T> Items seen(EncounterMemory m) { return {m.data, int64_t(m.words * 8 / sizeof(T)), sizeof(T)}; }
template <class List> void keep(EncounterRow& out, const List& list) { out.assign(list.ptr, list.ptr + list.len); }
}

#define CALL(name) pick<S>(nemi_fdg_structures_##name, nemi_fdg_structures_##name##_float)
#define PIECES(p) seen<int64_t>(p), seen<S>(p), seen<int32_t>(p)

bool soundWounds(const WoundRules& r) { return nemi_fdg_wounds_sound(items(r.kinds), items(r.illnesses)); }
bool healthChance(uint64_t seed, uint32_t tick, int64_t body, int64_t what, int64_t millionths) {
    return nemi_fdg_wounds_happens(std::bit_cast<int64_t>(seed), tick, body, what, millionths);
}
void stepWounds(const WoundRules& r, EncounterWords bodies, uint32_t tick, EncounterMemory fresh, EncounterWords helps, EncounterMemory touches, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, nemi_fdg_wounds_step(items(r.kinds), items(r.illnesses), std::bit_cast<int64_t>(r.seed), items(bodies), tick, seen<int64_t>(fresh), items(helps), seen<int64_t>(touches)));
}

void heldPieces(std::span<const uint8_t> sources, void* owner, bool (*touches)(void*, int32_t, int32_t), std::span<uint8_t> marks) {
    const SmallMemory memory;
    nemi_fdg_structures_held_by(items(sources), {touches, owner}, items(marks));
}
template <class S> bool soundBox(std::span<const S, 6> box) { return CALL(sound_box)(items(box)); }
template <class S> bool soundPiece(EncounterMemory piece) { return CALL(sound_piece)(PIECES(piece)); }
template <class S> bool soundBuilding(EncounterMemory pieces, EncounterMemory rubble, int64_t next, int64_t nextRubble) {
    return CALL(sound)(PIECES(pieces), seen<int64_t>(rubble), seen<S>(rubble), next, nextRubble);
}
template <class S> bool soundBuildingRules(std::span<const S, 5> rules, int64_t pieces, int64_t rubble) { return CALL(sound_rules)(items(rules), pieces, rubble); }
template <class S> bool boxesTouch(std::span<const S, 6> a, std::span<const S, 6> b, S near) { return CALL(touch)(items(a), items(b), value(near)); }
template <class S> S boxGap(std::span<const S, 6> box, std::span<const S, 3> at) {
    const auto far = CALL(gap)(items(box), items(at));
    S out;
    static_assert(sizeof(far) == sizeof(S));
    std::memcpy(static_cast<void*>(&out), &far, sizeof(S));
    return out;
}
template <class S> void heldPieces(EncounterMemory pieces, S near, std::span<uint8_t> marks) {
    const SmallMemory memory;
    CALL(held)(seen<S>(pieces), seen<int32_t>(pieces), value(near), items(marks));
}
template <class S> void partOfBox(std::span<const S, 6> box, std::span<const int32_t, 3> at, std::span<const int32_t, 3> of, std::span<S, 6> out) {
    const SmallMemory memory;
    CALL(part)(items(box), at[0], at[1], at[2], of[0], of[1], of[2], items(out));
}
template <class S> void strikeBuilding(EncounterMemory pieces, EncounterMemory hits, const BuildingEnds& ends, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(strike)(PIECES(pieces), seen<int64_t>(hits), seen<S>(hits), ends.next, ends.nextRubble, ends.rubble, ends.most, ends.mostRubble));
}
template <class S> void rubbleFalls(std::span<const S, 5> rules, S dt, uint32_t tick, uint32_t lasts, EncounterMemory rubble, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(fall)(items(rules), value(dt), int64_t(tick), int64_t(lasts), seen<S>(rubble), seen<uint32_t>(rubble), seen<uint8_t>(rubble)));
}

#define BOTH(S) \
    template bool soundBox(std::span<const S, 6>); \
    template bool soundPiece<S>(EncounterMemory); \
    template bool soundBuilding<S>(EncounterMemory, EncounterMemory, int64_t, int64_t); \
    template bool soundBuildingRules(std::span<const S, 5>, int64_t, int64_t); \
    template bool boxesTouch(std::span<const S, 6>, std::span<const S, 6>, S); \
    template S boxGap(std::span<const S, 6>, std::span<const S, 3>); \
    template void heldPieces(EncounterMemory, S, std::span<uint8_t>); \
    template void partOfBox(std::span<const S, 6>, std::span<const int32_t, 3>, std::span<const int32_t, 3>, std::span<S, 6>); \
    template void strikeBuilding<S>(EncounterMemory, EncounterMemory, const BuildingEnds&, EncounterRow&); \
    template void rubbleFalls(std::span<const S, 5>, S, uint32_t, uint32_t, EncounterMemory, EncounterRow&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
