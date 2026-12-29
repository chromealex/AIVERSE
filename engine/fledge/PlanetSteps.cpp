#include "engine/fledge/PlanetSteps.h"
#include "engine/fledge/Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using namespace detail;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

int32_t heightCm(int32_t height) { return int32_t(nemi_fdg_step_cm(height)); }
int32_t bankWish(int32_t before, int32_t roseCm, int32_t sankCm) { return int32_t(nemi_fdg_step_wish(before, roseCm, sankCm)); }
int32_t bankSteps(int32_t wish, int32_t low, int32_t high, int32_t floor, int32_t roof) { return int32_t(nemi_fdg_step_bank(wish, low, high, floor, roof)); }

template <class S> bool soundGap(S most) { return CALL(step_gap)(value(most)); }
template <class S> Footing footing(std::span<const S> gaps, S most, uint32_t least) { return Footing(CALL(step_footing)(items(gaps), value(most), least)); }

template <class S> bool standsIn(std::span<const S, 15> is, std::span<const S, 12> frame) { return CALL(step_stands)(items(is), items(frame)); }
template <class S> bool soundWay(std::span<const S, 3> ahead, S least) { return CALL(step_way)(items(ahead), value(least)); }
template <class S> int32_t upright(std::span<const S, 3> pull, std::span<const S, 9> frame, std::span<const S, 3> ahead, S least, std::span<S, 7> out) {
    return CALL(step_upright)(items(pull), items(frame), items(ahead), value(least), items(out));
}
template <class S> bool grounded(S high, S ground) { return CALL(step_grounded)(value(high), value(ground)); }
template <class S> bool fieldFits(S radius, int64_t wide, int64_t cell, int64_t deep) { return CALL(step_field)(value(radius), wide, cell, deep); }

template <class S> bool soundReach(S reach) { return CALL(step_reach)(value(reach)); }
template <class S> bool soundPlace(std::span<const S, 3> place) { return CALL(step_place)(items(place)); }
template <class S> int32_t nearWires(std::span<const S, 3> from, std::span<const S> places, std::span<const int64_t> ids, S reach, std::span<int32_t> which, std::span<S> far) {
    ThreadMemory memory;
    return CALL(step_wires)(items(from), items(places), items(ids), value(reach), int32_t(which.size()), items(which), items(far));
}

template <class S> bool soundAir(std::span<const S, 4> parts, S snow) { return CALL(step_air)(items(parts), value(snow)); }
template <class S> bool soundDistance(S far) { return CALL(step_distance)(value(far)); }
template <class S> uint32_t plantsDrink(uint32_t water, S wet) { return uint32_t(CALL(step_drinks)(water, value(wet))); }

bool usedUp(uint32_t fell, uint32_t moved, uint32_t woodMade, uint32_t woodSeen, uint64_t woodLeft, uint32_t now) {
    return nemi_fdg_step_used(fell, moved, woodMade, woodSeen, int64_t(woodLeft), now);
}
bool keyRows(std::span<const int64_t> ids, std::span<const int64_t> among, std::span<int32_t> out) {
    ThreadMemory memory;
    return nemi_fdg_step_rows(items(ids), items(among), items(out));
}

#define BOTH(S) \
    template bool soundGap(S); \
    template Footing footing(std::span<const S>, S, uint32_t); \
    template bool standsIn(std::span<const S, 15>, std::span<const S, 12>); \
    template bool soundWay(std::span<const S, 3>, S); \
    template int32_t upright(std::span<const S, 3>, std::span<const S, 9>, std::span<const S, 3>, S, std::span<S, 7>); \
    template bool grounded(S, S); \
    template bool fieldFits(S, int64_t, int64_t, int64_t); \
    template bool soundReach(S); \
    template bool soundPlace(std::span<const S, 3>); \
    template int32_t nearWires(std::span<const S, 3>, std::span<const S>, std::span<const int64_t>, S, std::span<int32_t>, std::span<S>); \
    template bool soundAir(std::span<const S, 4>, S); \
    template bool soundDistance(S); \
    template uint32_t plantsDrink(uint32_t, S);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
