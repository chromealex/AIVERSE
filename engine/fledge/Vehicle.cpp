#include "Vehicle.h"
#include "Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using detail::SmallMemory;
using detail::items;
using detail::pick;
using detail::value;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class S> bool soundVehicle(const VehicleRows<S>& v) {
    const SmallMemory memory;
    return CALL(vehicle_sound)(v.kind, items(v.numbers), items(v.counts));
}
template <class S> bool soundVehicleState(std::span<const S, 17> state, std::span<const int64_t, 8> words) {
    const SmallMemory memory;
    return CALL(vehicle_sound_state)(items(state), items(words));
}
template <class S> bool soundPedals(std::span<const S, 6> pedals) {
    const SmallMemory memory;
    return CALL(vehicle_sound_pedals)(items(pedals));
}
template <class S> S vehicleSag(S mass, S gravity, S stiffness, int32_t wheels) {
    const SmallMemory memory;
    return std::bit_cast<S>(CALL(vehicle_sag)(value(mass), value(gravity), value(stiffness), wheels));
}
template <class S> int32_t stepVehicle(const VehicleRows<S>& v, std::span<S, 17> state, std::span<int64_t, 8> words, uint32_t tick, S dt, const VehicleGiven<S>& g, const VehicleTold<S>& told) {
    const SmallMemory memory;
    return CALL(vehicle_step)(v.kind, items(v.numbers), items(v.counts), items(state), items(words), int64_t(tick), value(dt), items(g.pedals), g.buttons, g.grounded,
                              items(g.under), items(g.wheels), items(g.touch), items(g.health), items(told.numbers), items(told.marks), items(told.events));
}

template <class S> std::array<S, 5> pedalsFromAxes(S ahead, S right, S up) {
    std::array<S, 5> out{};
    CALL(vehicle_axes)(items(std::span(out)), value(ahead), value(right), value(up));
    return out;
}
template <class S> std::array<S, 5> pedalsFromStick(bool tank, S angle, S far, S yaw, S east, S north) {
    std::array<S, 5> out{};
    CALL(vehicle_stick)(items(std::span(out)), tank, value(angle), value(far), value(yaw), value(east), value(north));
    return out;
}

#define BOTH(S) \
    template std::array<S, 5> pedalsFromAxes(S, S, S); \
    template std::array<S, 5> pedalsFromStick(bool, S, S, S, S, S); \
    template bool soundVehicle(const VehicleRows<S>&); \
    template bool soundVehicleState(std::span<const S, 17>, std::span<const int64_t, 8>); \
    template bool soundPedals(std::span<const S, 6>); \
    template S vehicleSag(S, S, S, int32_t); \
    template int32_t stepVehicle(const VehicleRows<S>&, std::span<S, 17>, std::span<int64_t, 8>, uint32_t, S, const VehicleGiven<S>&, const VehicleTold<S>&);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
