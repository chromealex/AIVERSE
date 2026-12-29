// A driver of a race that a machine plays, in Fledge (race_driver.fdg, which says what each number is), for Fixed and for FloatReal.
#pragma once
#include "Encounters.h"

namespace nemi::fledge {

template <class S> struct RaceTrack {
    std::span<const S> points, distances, bends;
    S length;
};
// Rules: numbers and two whole ones.
template <class S> struct RaceDriverRules {
    std::span<const S, 18> numbers;
    int64_t skill = 0, band = 0;
};
template <class S> struct RaceDriverCar {
    std::span<const S, 7> car; // place, speed, yaw
    int64_t place = 1, racers = 1;
    EncounterMemory others; // id, place, speed of each
};
template <class S> bool soundRaceDriver(const RaceDriverRules<S>& r);
template <class S> bool measureTrack(std::span<const S> points, std::span<S> far, std::span<S> bends, std::span<S, 1> length);
template <class S> S alongTrack(const RaceTrack<S>& t, S x, S z, int32_t& part, int32_t window);
template <class S> void placeOnTrack(const RaceTrack<S>& t, S far, std::span<S, 5> out);
template <class S> int32_t driveRace(const RaceDriverRules<S>& r, const RaceTrack<S>& t, std::span<int64_t, 3> state, std::span<S, 2> lane, const RaceDriverCar<S>& car, std::span<S, 7> out);

} // namespace nemi::fledge
