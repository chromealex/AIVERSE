#include "engine/mechanics/fledge/Portals.h"
#include "engine/core/Fixed.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;
#define BOTH(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define ROW(x) items(std::span(x))
#define DOORS(s) ROW((s).words), ROW((s).numbers)

template <class S> bool soundDoors(const DoorRows<S>& doors) { return BOTH(portals_sound)(items(doors.words), items(doors.numbers)); }
template <class S> bool soundOneDoor(const DoorWords& words, const DoorNumbers<S>& numbers) { return BOTH(portals_sound_door)(ROW(words), ROW(numbers)); }
template <class S> void intoDoor(const DoorNumbers<S>& door, std::span<S, 3> v) { BOTH(portals_into)(ROW(door), items(v)); }
template <class S> void outOfDoor(const DoorNumbers<S>& door, std::span<S, 3> v) { BOTH(portals_out_of)(ROW(door), items(v)); }
template <class S> void turnThrough(const std::array<S, 24>& doors, std::span<S, 3> v) { BOTH(portals_turned)(ROW(doors), items(v)); }
template <class S> void moveThrough(const std::array<S, 24>& doors, std::span<S, 3> v) { BOTH(portals_moved)(ROW(doors), items(v)); }
template <class S> bool hitDoor(const DoorNumbers<S>& door, std::span<S, 6> ends) { return BOTH(portals_hit)(ROW(door), items(ends)); }
template <class S>
int32_t crossDoors(const DoorRows<S>& doors, const DoorSteps& t, std::span<const int64_t> ids, std::span<const S> before, std::span<const S> now, std::span<int64_t> waits, int32_t& waiting,
                   std::span<int32_t> through, std::span<S> after) {
    const SmallMemory memory;
    return BOTH(portals_cross)(items(doors.words), items(doors.numbers), t.last, t.tick, t.pause, items(ids), items(before), items(now), items(waits), waiting, items(through), items(after), items(std::span(&waiting, 1)));
}
template <class S> bool beyondSeam(const SeamRows<S>& seam, std::span<S, 6> at) { return BOTH(portals_beyond)(DOORS(seam), items(at)); }
template <class S> bool passSeam(const SeamRows<S>& seam, std::span<S, 16> body, int32_t kind, uint32_t tick, std::array<int64_t, 2>& spent, SeamWorld<S>* world) {
    return BOTH(portals_pass)(DOORS(seam), items(body), kind, tick, ROW(spent), world != nullptr, world ? ROW(world->ask) : items(body), {world ? world->loaded : nullptr, world ? world->world : nullptr});
}
template <class S> bool wayOfSeam(const SeamRows<S>& seam, std::array<int64_t, 2> link, std::array<S, 2> costs, std::span<S, 6> ends, SeamWorld<S>& world) {
    return BOTH(portals_way)(DOORS(seam), ROW(link), ROW(costs), items(ends), ROW(world.ask), {world.loaded, world.world});
}
template <class S> bool seenBeyond(const SeamRows<S>& seam, std::span<S, 6> at, const std::array<S, 6>& ends, SeamWorld<S>& world) {
    return BOTH(portals_seen)(DOORS(seam), items(at), ROW(ends), ROW(world.ask), {world.loaded, world.world});
}

template <class S> bool soundParallaxView(const std::array<S, 6>& view) { return BOTH(parallax_sound_view)(ROW(view)); }
template <class S> bool soundParallaxLimits(const std::array<S, 4>& limits) { return BOTH(parallax_sound_limits)(ROW(limits)); }
template <class S> bool previewPlacement(const CarriedWords& words, const std::array<S, 4>& numbers, int64_t id, const std::array<S, 20>& n, std::array<S, 7>& out) {
    return BOTH(parallax_preview)(ROW(words), ROW(numbers), id, ROW(n), ROW(out));
}
template <class S> ParallaxVerdict reviewPlacement(const CarriedWords& words, const std::array<S, 4>& numbers, int64_t id, const std::array<S, 20>& n, std::array<S, 7>& out, S gap, ParallaxWorld<S>& world) {
    int64_t support = -1;
    const auto reason = BOTH(parallax_review)(ROW(words), ROW(numbers), id, ROW(n), ROW(out), value(gap), ROW(world.ask), {world.look, world.world}, items(std::span(&support, 1)));
    return {reason, support};
}
template <class S> bool makeDenser(const CarriedWords& words, std::array<S, 4>& numbers, S scale) { return BOTH(parallax_denser)(ROW(words), ROW(numbers), value(scale)); }

#define BOTH_KINDS(S)                                                                                                                                                                       \
    template bool soundDoors(const DoorRows<S>&);                                                                                                                                           \
    template bool soundOneDoor(const DoorWords&, const DoorNumbers<S>&);                                                                                                                    \
    template void intoDoor(const DoorNumbers<S>&, std::span<S, 3>);                                                                                                                         \
    template void outOfDoor(const DoorNumbers<S>&, std::span<S, 3>);                                                                                                                        \
    template void turnThrough(const std::array<S, 24>&, std::span<S, 3>);                                                                                                                   \
    template void moveThrough(const std::array<S, 24>&, std::span<S, 3>);                                                                                                                   \
    template bool hitDoor(const DoorNumbers<S>&, std::span<S, 6>);                                                                                                                          \
    template int32_t crossDoors(const DoorRows<S>&, const DoorSteps&, std::span<const int64_t>, std::span<const S>, std::span<const S>, std::span<int64_t>, int32_t&, std::span<int32_t>, std::span<S>); \
    template bool beyondSeam(const SeamRows<S>&, std::span<S, 6>);                                                                                                                          \
    template bool passSeam(const SeamRows<S>&, std::span<S, 16>, int32_t, uint32_t, std::array<int64_t, 2>&, SeamWorld<S>*);                                                               \
    template bool wayOfSeam(const SeamRows<S>&, std::array<int64_t, 2>, std::array<S, 2>, std::span<S, 6>, SeamWorld<S>&);                                                                 \
    template bool seenBeyond(const SeamRows<S>&, std::span<S, 6>, const std::array<S, 6>&, SeamWorld<S>&);                                                                                  \
    template bool soundParallaxView(const std::array<S, 6>&);                                                                                                                               \
    template bool soundParallaxLimits(const std::array<S, 4>&);                                                                                                                             \
    template bool previewPlacement(const CarriedWords&, const std::array<S, 4>&, int64_t, const std::array<S, 20>&, std::array<S, 7>&);                                                    \
    template ParallaxVerdict reviewPlacement(const CarriedWords&, const std::array<S, 4>&, int64_t, const std::array<S, 20>&, std::array<S, 7>&, S, ParallaxWorld<S>&);                    \
    template bool makeDenser(const CarriedWords&, std::array<S, 4>&, S);
BOTH_KINDS(Fixed)
BOTH_KINDS(FloatReal)

bool soundRewind(const RewindRules& rules) { return nemi_fdg_rewind_sound_rules(ROW(rules)); }
bool recordRewindWords(const RewindRules& rules, RewindWords& s, uint32_t tick, size_t size) { return nemi_fdg_rewind_record(ROW(rules), ROW(s), tick, int64_t(size)); }
bool dropsRewind(const RewindRules& rules, RewindWords& s, uint32_t oldest, size_t size) { return nemi_fdg_rewind_drops(ROW(rules), ROW(s), oldest, int64_t(size)); }
int64_t rewindCost(RewindWords& s, uint32_t to) { return nemi_fdg_rewind_back(ROW(s), to); }
void writePieceSample(const std::array<int64_t, 4>& words, std::span<uint8_t, 18> out) { nemi_fdg_rewind_write(ROW(words), items(out)); }
bool readPieceSample(std::span<const uint8_t> from, std::array<int64_t, 4>& words) { return nemi_fdg_rewind_read(items(from), ROW(words)); }
bool soundPieceHistory(uint32_t window, const RewindWords& s, size_t many, uint32_t first, uint32_t newest) {
    return nemi_fdg_rewind_sound_history(window, ROW(s), int32_t(std::min<size_t>(many, INT32_MAX)), first, newest);
}
bool inPieceWindow(uint32_t window, uint32_t sample, uint32_t now) { return nemi_fdg_rewind_in_window(window, sample, now); }
PieceVerdict restoresPiece(const std::array<int64_t, 9>& facts, std::span<const int64_t> debris, bool (*ask)(void*, int32_t, int32_t), void* owner) {
    int32_t which = -1;
    const auto reason = nemi_fdg_rewind_restores(ROW(facts), items(debris), {ask, owner}, items(std::span(&which, 1)));
    return {reason, which};
}

} // namespace nemi::fledge
