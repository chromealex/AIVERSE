// Seats, damage and roads of vehicles in Fledge (vehicle_seats.fdg, vehicle_harm.fdg and road_grip.fdg, which say what each number is), for
// Fixed and for FloatReal. Seats, zones, requests and surfaces are the structs of the caller, which Fledge reads where they lie.
#pragma once
#include "Encounters.h"

namespace nemi::fledge {

// A list of structs: how many numbers of 64 bits each has.
struct EncounterList {
    EncounterMemory all;
    int32_t step = 0;
};
template <class List> EncounterList listOf(List&& list) { return {memoryOf(list), int32_t(sizeof(*std::data(list)) / 8)}; }

template <class S> struct HarmZones {
    EncounterList zones;
    EncounterWords loses;
    std::span<const S> left;
};
template <class S> bool soundHarm(const HarmZones<S>& z);
// The place of the zone, or -1.
template <class S> int32_t harmZone(const EncounterList& zones, std::span<const S, 3> at);
template <class S> void harmLeft(const HarmZones<S>& z, EncounterWords health, bool disabled, std::span<S, 5> out);
// Writes what it gives to `out`: nothing if something is not sound.
template <class S> void stepHarm(const HarmZones<S>& z, std::span<int64_t> health, std::span<int64_t, 2> state, EncounterMemory harm, EncounterRow& out);
// `place`: x, y, z and yaw of the vehicle.
template <class S> void toVehicle(std::span<const S, 4> place, std::span<const S, 3> at, std::span<S, 3> out);
template <class S> void fromVehicle(std::span<const S, 4> place, std::span<const S, 3> at, std::span<S, 3> out);

template <class S> struct SeatRows {
    EncounterList seats;
    std::span<const int32_t> many;
    std::span<const S> outs;
};
template <class S> bool soundSeats(const SeatRows<S>& s, S quickIn, S quickOut);
// `free` tells whether nothing is at `point`.
template <class S> void stepSeats(const SeatRows<S>& s, std::span<const S, 7> vehicle, std::span<int64_t> who, std::span<int64_t, 3> state, EncounterMemory asks, std::span<S, 3> point, void* owner,
                                  bool (*free)(void*, int64_t), std::span<S> places, EncounterRow& out);

std::string roadNames(); // one in each line
template <class S> void usualRoads(std::span<S> gripAndRolling);
template <class S> bool soundRoads(const EncounterList& roads, int32_t grip, const std::vector<std::string>& names);
int32_t foundRoad(const EncounterList& roads, int64_t id);
template <class S> int64_t roadAt(EncounterMemory zones, S x, S z, int64_t other);
template <class S> void roadsUnder(const EncounterList& roads, EncounterMemory zones, S x, S z, S yaw, const EncounterList& wheels, int64_t other, S metres, std::span<int32_t> out);

} // namespace nemi::fledge
