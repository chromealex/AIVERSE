#include "Rails.h"
#include "Call.h"
#include "engine/core/Fixed.h"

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

#define CALL(name) pick<S>(nemi_fdg_rails_##name, nemi_fdg_rails_##name##_float)
#define NET(r) seen<int64_t>((r).tracks), seen<S>((r).tracks), seen<int64_t>((r).trains), seen<S>((r).trains), items((r).route)

template <class S> bool soundTracks(EncounterMemory tracks) { return CALL(sound_tracks)(seen<int64_t>(tracks), seen<S>(tracks)); }
template <class S> bool soundRails(const RailRows& r) { return CALL(sound)(NET(r)); }
template <class S> void placedTrains(const RailRows& r, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(placed)(NET(r)));
}
template <class S> void stepRails(const RailRows& r, EncounterMemory state, EncounterWords blocks, uint32_t tick, S dt, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(step)(NET(r), seen<int64_t>(state), seen<S>(state), items(blocks), int64_t(tick), value(dt)));
}

#define BOTH(S) \
    template bool soundTracks<S>(EncounterMemory); \
    template bool soundRails<S>(const RailRows&); \
    template void placedTrains<S>(const RailRows&, EncounterRow&); \
    template void stepRails(const RailRows&, EncounterMemory, EncounterWords, uint32_t, S, EncounterRow&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
