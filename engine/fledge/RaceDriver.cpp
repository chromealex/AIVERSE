#include "RaceDriver.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

namespace {
template <class T> Items seen(EncounterMemory m) { return {m.data, m.words * 8 / sizeof(T), sizeof(T)}; }
}

#define CALL(name) pick<S>(nemi_fdg_race_driver_##name, nemi_fdg_race_driver_##name##_float)
#define TRACK(t) items((t).points), items((t).distances), items((t).bends), value((t).length)

template <class S> bool soundRaceDriver(const RaceDriverRules<S>& r) { return CALL(sound)(items(r.numbers), r.skill, r.band); }
template <class S> bool measureTrack(std::span<const S> points, std::span<S> far, std::span<S> bends, std::span<S, 1> length) {
    return CALL(measure)(items(points), items(far), items(bends), items(length));
}
template <class S> S alongTrack(const RaceTrack<S>& t, S x, S z, int32_t& part, int32_t window) {
    const auto far = CALL(along)(TRACK(t), value(x), value(z), items(std::span<int32_t, 1>(&part, 1)), window);
    S out;
    static_assert(sizeof(far) == sizeof(S));
    std::memcpy(static_cast<void*>(&out), &far, sizeof(S));
    return out;
}
template <class S> void placeOnTrack(const RaceTrack<S>& t, S far, std::span<S, 5> out) { CALL(place)(TRACK(t), value(far), items(out)); }
template <class S> int32_t driveRace(const RaceDriverRules<S>& r, const RaceTrack<S>& t, std::span<int64_t, 3> state, std::span<S, 2> lane, const RaceDriverCar<S>& car, std::span<S, 7> out) {
    const SmallMemory memory;
    return CALL(drive)(items(r.numbers), r.skill, r.band, TRACK(t), items(state), items(lane), items(car.car), car.place, car.racers, seen<int64_t>(car.others), seen<S>(car.others), items(out));
}

#define BOTH(S) \
    template bool soundRaceDriver(const RaceDriverRules<S>&); \
    template bool measureTrack(std::span<const S>, std::span<S>, std::span<S>, std::span<S, 1>); \
    template S alongTrack(const RaceTrack<S>&, S, S, int32_t&, int32_t); \
    template void placeOnTrack(const RaceTrack<S>&, S, std::span<S, 5>); \
    template int32_t driveRace(const RaceDriverRules<S>&, const RaceTrack<S>&, std::span<int64_t, 3>, std::span<S, 2>, const RaceDriverCar<S>&, std::span<S, 7>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
