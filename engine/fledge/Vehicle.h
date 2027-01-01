// The motion of vehicles in Fledge (vehicle.fdg, which says what each number is), for Fixed and for FloatReal.
#pragma once
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

// A kind of vehicle with its numbers. Only cars have counts.
template <class S> struct VehicleRows {
    int32_t kind = 0;
    std::span<const S> numbers;
    std::span<const int32_t> counts;
};
inline constexpr size_t kCarNumbers = 27, kCarCounts = 7;

template <class S> struct VehicleGiven {
    std::span<const S, 6> pedals;
    int32_t buttons = 0; // 1 handbrake, 2 gear up, 4 gear down
    bool grounded = false;
    std::span<const S, 6> under; // height, normal, grip, rolling
    std::span<const S> wheels; // grip, rolling, height of each
    std::span<const int32_t> touch;
    std::span<const S, 5> health;
};

inline constexpr size_t kVehicleTold = 5, kVehicleWheelTold = 5, kVehicleEvents = 16;
template <class S> struct VehicleTold {
    std::span<S> numbers; // kVehicleTold, then kVehicleWheelTold for each wheel; all 0 before the step
    std::span<int32_t> marks; // for each wheel, and one more
    std::span<int64_t> events; // kind and value of each
};

template <class S> bool soundVehicle(const VehicleRows<S>& vehicle);
template <class S> bool soundVehicleState(std::span<const S, 17> state, std::span<const int64_t, 8> words);
template <class S> bool soundPedals(std::span<const S, 6> pedals);
template <class S> S vehicleSag(S mass, S gravity, S stiffness, int32_t wheels);
// How many events there are, or -1, and nothing written, if something given is not sound.
template <class S> int32_t stepVehicle(const VehicleRows<S>& vehicle, std::span<S, 17> state, std::span<int64_t, 8> words, uint32_t tick, S dt, const VehicleGiven<S>& given, const VehicleTold<S>& told);

// Pedals from keys and sticks: throttle, brake, steer, pitch, yaw.
template <class S> std::array<S, 5> pedalsFromAxes(S ahead, S right, S up);
template <class S> std::array<S, 5> pedalsFromStick(bool tank, S angle, S far, S yaw, S east, S north);

} // namespace nemi::fledge
