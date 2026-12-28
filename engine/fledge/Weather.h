#pragma once
// The rules of PHYSIS, written in Fledge: climate.fdg, snow.fdg, snow_volume.fdg, disasters.fdg, winds.fdg, weather.fdg and lightning.fdg, which say what the numbers in
// these lists are. engine/physis is what other code uses. `S` is Fixed or FloatReal.
#include "engine/core/Fixed.h"
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

// Structs of nothing but numbers as a list of them.
template <class S, class T> std::span<const S> numbersOf(std::span<const T> list) {
    static_assert(sizeof(T) % sizeof(S) == 0 && alignof(T) == alignof(S));
    return {reinterpret_cast<const S*>(list.data()), list.size() * (sizeof(T) / sizeof(S))};
}
template <class S, class T> std::span<S> numbersOf(std::span<T> list) {
    static_assert(sizeof(T) % sizeof(S) == 0 && alignof(T) == alignof(S));
    return {reinterpret_cast<S*>(list.data()), list.size() * (sizeof(T) / sizeof(S))};
}

using Places = std::span<const int32_t>;
using SnowRules = std::span<const uint32_t, 9>;

template <class S> void startClimate(std::span<S> air, Places at, uint64_t seed, S warm, S damp);
template <class S> void blowClimate(std::span<S> air, std::span<const S> push, std::span<const S> more, Places at, uint64_t seed, uint64_t tick, S warm, S damp);
enum class SnowOwner : int32_t { Simple, Layers, Outside };
template <class S> void settleClimate(std::span<S> ground, std::span<const S> air, std::span<const S> matter, SnowOwner snow);
template <class S> S climateSeason(uint64_t tick, int64_t year, int64_t phase);
template <class S> void climateForces(std::span<S> push, Places at, std::span<const S> zones, std::span<const int64_t> years, std::span<const S> fronts, uint64_t tick);

// A column has water, depth, new snow, snow without room and what melted; `rest` four numbers. tickSnow is false, and does nothing, if a column is not sound.
template <class S> S stepSnow(std::span<S, 5> column, std::span<int64_t, 4> rest, S falls, S warm, S wind, SnowRules rules);
template <class S> bool tickSnow(std::span<S> columns, std::span<int64_t> rest, std::span<const uint8_t> live, std::span<const S> air, std::span<const S> freezing, int32_t wide, SnowRules rules);
template <class S> S snowDepth(S water, uint32_t density);
template <class S> S fittedSnow(S water, S depth, SnowRules rules);
template <class S> bool soundSnow(std::span<const S> columns, std::span<const int64_t> rest, std::span<const uint8_t> live, SnowRules rules);
template <class S> S snowPart(S a, S b);
// Columns of unequal area: ten numbers.
template <class S> int64_t stepSnowVolume(std::span<int64_t, 10> column, S falls, S warm, S wind, SnowRules rules);
void fitSnowVolume(std::span<int64_t, 10> column, SnowRules rules);
bool soundSnowVolume(std::span<const int64_t, 10> column, SnowRules rules);
uint64_t snowVolumeShare(uint64_t a, uint64_t b, uint64_t d);
int64_t snowVolumeBulk(int64_t water, int64_t density);

template <class S> struct DisasterGrid {
    int32_t size[3]; // width, height, 1 if water runs here
    Places at;
    std::span<const S> ground, air, soil;
    std::span<const uint8_t> live;
    std::span<const S> old, rules;
    std::span<S> next;
    std::span<int64_t> leaves;
};
template <class S> void stepDisasters(const DisasterGrid<S>& grid, Places centres, std::span<const S> quakes, uint64_t seed, uint64_t tick, size_t from, size_t to);
template <class S> void runFlood(const DisasterGrid<S>& grid, size_t from, size_t to);

template <class S> struct WindFields {
    std::span<const S> zones;
    std::span<const uint64_t> bits;
    std::span<const S> shelters, storms;
    std::span<const int32_t> words;
    uint64_t times[2]; // seed, tick
};
template <class S> struct StormAt {
    BasicVec3<S> wind;
    S rain, pressure;
};
template <class S> void localWinds(const WindFields<S>& fields, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out);
template <class S> void plainWinds(const WindFields<S>& fields, std::span<const BasicVec3<S>> base, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out);
template <class S> void fullWinds(const WindFields<S>& fields, std::span<const BasicVec3<S>> base, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out);
template <class S> S windWeight(BasicVec3<S> gap, S radius);
template <class S> StormAt<S> stormAt(std::span<const S> storm, std::span<const int32_t> words, BasicVec3<S> place);
template <class S> StormAt<S> stormsAt(std::span<const S> storms, std::span<const int32_t> words, BasicVec3<S> place);
template <class S> void pushStorms(std::span<S> push, std::span<const S> storms, std::span<const int32_t> words, std::span<const BasicVec3<S>> places);

template <class S> struct GravityFields {
    std::span<const S> fields;
    std::span<const int32_t> words;
    std::span<const uint64_t> ids;
    BasicVec3<S> common;
    S most;
};
template <class S> void gravityAt(const GravityFields<S>& fields, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out);
template <class S> S gravityShare(const GravityFields<S>& field, BasicVec3<S> place);
template <class S> BasicVec3<S> gravityOf(const GravityFields<S>& field, BasicVec3<S> place, S share);

// Nine numbers for each body: the force of the wind, of gravity, and both.
template <class S> void windLoads(std::span<S> out, std::span<const S> bodies, std::span<const BasicVec3<S>> winds, std::span<const BasicVec3<S>> pulls);
template <class S> void carryThings(std::span<S> things, std::span<const S> bodies, std::span<const BasicVec3<S>> winds, std::span<const BasicVec3<S>> pulls, S seconds);

// The numbers of an air, and of banks with their words.
template <class S> using AirNumbers = std::array<S, 12>;
template <class S> struct BankRows {
    std::span<const S> banks;
    std::span<const int64_t> words;
};
template <class S> S powerOf(S x, S p);
template <class S> AirNumbers<S> airPreset(int32_t kind);
template <class S> bool prepareAir(AirNumbers<S>& air, int32_t kind);
template <class S> S hourlyRain(const AirNumbers<S>& air, S falls);
template <class S> std::array<S, 4> airHides(S rain, S snow, S fog, S dust);
template <class S> bool soundBank(const BankRows<S>& bank);
template <class S> std::array<S, 4> bankNow(const BankRows<S>& bank, uint64_t tick, BasicVec3<S> at); // strength, seen from above, at the point, height of a front
template <class S> BasicVec3<S> frontWay(const BankRows<S>& bank);
template <class S> S frontInside(const BankRows<S>& bank, BasicVec3<S> at);
template <class S> S frontDust(const BankRows<S>& bank, uint64_t tick, BasicVec3<S> at);
template <class S> void pushBanks(std::span<S> push, const BankRows<S>& banks, std::span<const BasicVec3<S>> places, uint64_t tick);
template <class S> void driftBanks(std::span<S> banks, std::span<const int64_t> words, uint64_t tick);
template <class S> std::array<S, 10> weatherSample(const AirNumbers<S>& air, int32_t kind, bool misty, std::span<const S, 10> cell, BasicVec3<S> wind, const BankRows<S>& banks, uint64_t tick, BasicVec3<S> at);

inline constexpr size_t kStrokeNumbers = 13, kStrokeBits = 4;
template <class S> int32_t lightningStrokes(std::span<S> out, std::span<uint64_t> bits, const BankRows<S>& banks, uint64_t seed, uint64_t tick, uint32_t rate);
template <class S> struct ThunderAt {
    S distance, loudness;
    int64_t ticks[2]; // until it is heard, how many it lasts
};
template <class S> bool lightningThunder(ThunderAt<S>& out, BasicVec3<S> from, BasicVec3<S> to, BasicVec3<S> ear, S power, S sound, uint32_t rate);
template <class S> int32_t lightningBolt(std::span<S, 211> out, BasicVec3<S> from, BasicVec3<S> to, uint64_t seed);

} // namespace nemi::fledge
