#include "VehicleCare.h"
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
template <class List> void keep(EncounterRow& out, const List& list) { out.assign(list.ptr, list.ptr + list.len); }
}

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define ZONES(z) seen<int64_t>((z).zones.all), seen<S>((z).zones.all), seen<uint8_t>((z).zones.all), (z).zones.step, items((z).loses), items((z).left)
#define SEATS(s) seen<int64_t>((s).seats.all), seen<S>((s).seats.all), seen<uint8_t>((s).seats.all), (s).seats.step, items((s).many), items((s).outs)

template <class S> bool soundHarm(const HarmZones<S>& z) { return CALL(harm_sound)(ZONES(z)); }
template <class S> int32_t harmZone(const EncounterList& zones, std::span<const S, 3> at) {
    return CALL(harm_at)(seen<int64_t>(zones.all), seen<S>(zones.all), zones.step, value(at[0]), value(at[1]), value(at[2]));
}
template <class S> void harmLeft(const HarmZones<S>& z, EncounterWords health, bool disabled, std::span<S, 5> out) { CALL(harm_left)(ZONES(z), items(health), disabled, items(out)); }
template <class S> void stepHarm(const HarmZones<S>& z, std::span<int64_t> health, std::span<int64_t, 2> state, EncounterMemory harm, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(harm_step)(ZONES(z), items(health), items(state), seen<int64_t>(harm), seen<S>(harm)));
}
template <class S> void toVehicle(std::span<const S, 4> p, std::span<const S, 3> at, std::span<S, 3> out) { CALL(harm_local)(value(p[0]), value(p[1]), value(p[2]), value(p[3]), items(at), items(out)); }
template <class S> void fromVehicle(std::span<const S, 4> p, std::span<const S, 3> at, std::span<S, 3> out) { CALL(harm_world)(value(p[0]), value(p[1]), value(p[2]), value(p[3]), items(at), items(out)); }

template <class S> bool soundSeats(const SeatRows<S>& s, S quickIn, S quickOut) { return CALL(seats_sound)(SEATS(s), value(quickIn), value(quickOut)); }
template <class S> void stepSeats(const SeatRows<S>& s, std::span<const S, 7> vehicle, std::span<int64_t> who, std::span<int64_t, 3> state, EncounterMemory asks, std::span<S, 3> point, void* owner,
                                  bool (*free)(void*, int64_t), std::span<S> places, EncounterRow& out) {
    const SmallMemory memory;
    keep(out, CALL(seats_step)(SEATS(s), items(vehicle), items(who), items(state), seen<int64_t>(asks), seen<S>(asks), seen<uint8_t>(asks), items(point), fl_fn_long__bool{free, owner}, items(places)));
}

std::string roadNames() { return detail::text(nemi_fdg_roads_names()); }
template <class S> void usualRoads(std::span<S> gripAndRolling) { CALL(roads_usual)(items(gripAndRolling)); }
template <class S> bool soundRoads(const EncounterList& roads, int32_t grip, const std::vector<std::string>& names) {
    const SmallMemory memory;
    detail::GivenTexts list(names);
    return CALL(roads_sound)(seen<int64_t>(roads.all), seen<S>(roads.all), roads.step, grip, list);
}
int32_t foundRoad(const EncounterList& roads, int64_t id) { return nemi_fdg_roads_found(seen<int64_t>(roads.all), roads.step, id); }
template <class S> int64_t roadAt(EncounterMemory zones, S x, S z, int64_t other) { return CALL(roads_at)(seen<S>(zones), seen<int64_t>(zones), value(x), value(z), other); }
template <class S> void roadsUnder(const EncounterList& roads, EncounterMemory zones, S x, S z, S yaw, const EncounterList& wheels, int64_t other, S metres, std::span<int32_t> out) {
    CALL(roads_under)(seen<int64_t>(roads.all), roads.step, seen<S>(zones), seen<int64_t>(zones), value(x), value(z), value(yaw), seen<S>(wheels.all), wheels.step, other, value(metres), items(out));
}

#define BOTH(S) \
    template bool soundHarm(const HarmZones<S>&); \
    template int32_t harmZone(const EncounterList&, std::span<const S, 3>); \
    template void harmLeft(const HarmZones<S>&, EncounterWords, bool, std::span<S, 5>); \
    template void stepHarm(const HarmZones<S>&, std::span<int64_t>, std::span<int64_t, 2>, EncounterMemory, EncounterRow&); \
    template void toVehicle(std::span<const S, 4>, std::span<const S, 3>, std::span<S, 3>); \
    template void fromVehicle(std::span<const S, 4>, std::span<const S, 3>, std::span<S, 3>); \
    template bool soundSeats(const SeatRows<S>&, S, S); \
    template void stepSeats(const SeatRows<S>&, std::span<const S, 7>, std::span<int64_t>, std::span<int64_t, 3>, EncounterMemory, std::span<S, 3>, void*, bool (*)(void*, int64_t), std::span<S>, EncounterRow&); \
    template void usualRoads(std::span<S>); \
    template bool soundRoads<S>(const EncounterList&, int32_t, const std::vector<std::string>&); \
    template int64_t roadAt(EncounterMemory, S, S, int64_t); \
    template void roadsUnder(const EncounterList&, EncounterMemory, S, S, S, const EncounterList&, int64_t, S, std::span<int32_t>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
