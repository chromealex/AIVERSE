#include "Weather.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::items;
using detail::pick;
using detail::value;

namespace {
template <class V> detail::Items flat(std::span<V> list) { return {const_cast<std::remove_const_t<V>*>(list.data()), list.size() * 3, sizeof(V) / 3}; }
template <class S> detail::Items one(const BasicVec3<S>& p) { return {const_cast<S*>(&p.x), 3, sizeof(S)}; }
} // namespace
#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define AS_S(call) std::bit_cast<S>(call)

template <class S> void startClimate(std::span<S> air, Places at, uint64_t seed, S warm, S damp) {
    const ThreadMemory memory;
    CALL(climate_start)(items(air), items(at), seed, value(warm), value(damp));
}
template <class S> void blowClimate(std::span<S> air, std::span<const S> push, std::span<const S> more, Places at, uint64_t seed, uint64_t tick, S warm, S damp) {
    const ThreadMemory memory;
    CALL(climate_blow)(items(air), items(push), items(more), items(at), seed, tick, value(warm), value(damp));
}
template <class S> void settleClimate(std::span<S> ground, std::span<const S> air, std::span<const S> matter, SnowOwner snow) {
    const ThreadMemory memory;
    CALL(climate_settle)(items(ground), items(air), items(matter), int32_t(snow));
}
template <class S> S climateSeason(uint64_t tick, int64_t year, int64_t phase) {
    const ThreadMemory memory;
    return AS_S(CALL(climate_season)(tick, year, phase, value(S{})));
}
template <class S> void climateForces(std::span<S> push, Places at, std::span<const S> zones, std::span<const int64_t> years, std::span<const S> fronts, uint64_t tick) {
    const ThreadMemory memory;
    CALL(climate_forces)(items(push), items(at), items(zones), items(years), items(fronts), tick);
}

template <class S> S stepSnow(std::span<S, 5> column, std::span<int64_t, 4> rest, S falls, S warm, S wind, SnowRules rules) {
    const ThreadMemory memory;
    return AS_S(CALL(snow_step)(items(column), items(rest), value(falls), value(warm), value(wind), items(rules)));
}
template <class S> bool tickSnow(std::span<S> columns, std::span<int64_t> rest, std::span<const uint8_t> live, std::span<const S> air, std::span<const S> freezing, int32_t wide, SnowRules rules) {
    const ThreadMemory memory;
    return CALL(snow_tick)(items(columns), items(rest), items(live), items(air), items(freezing), wide, items(rules));
}
template <class S> S snowDepth(S water, uint32_t density) {
    const ThreadMemory memory;
    return AS_S(CALL(snow_depth)(value(water), int64_t(density)));
}
template <class S> S fittedSnow(S water, S depth, SnowRules rules) {
    const ThreadMemory memory;
    return AS_S(CALL(snow_fitted)(value(water), value(depth), items(rules)));
}
template <class S> bool soundSnow(std::span<const S> columns, std::span<const int64_t> rest, std::span<const uint8_t> live, SnowRules rules) {
    const ThreadMemory memory;
    return CALL(snow_sound)(items(columns), items(rest), items(live), items(rules));
}
template <class S> S snowPart(S a, S b) {
    const ThreadMemory memory;
    return AS_S(CALL(snow_part)(value(a), value(b)));
}
template <class S> int64_t stepSnowVolume(std::span<int64_t, 10> column, S falls, S warm, S wind, SnowRules rules) {
    const ThreadMemory memory;
    return CALL(snow_volume_step)(items(column), value(falls), value(warm), value(wind), items(rules));
}
void fitSnowVolume(std::span<int64_t, 10> column, SnowRules rules) {
    const ThreadMemory memory;
    nemi_fdg_snow_volume_fit(items(column), items(rules));
}
bool soundSnowVolume(std::span<const int64_t, 10> column, SnowRules rules) {
    const ThreadMemory memory;
    return nemi_fdg_snow_volume_sound(items(column), items(rules));
}
uint64_t snowVolumeShare(uint64_t a, uint64_t b, uint64_t d) {
    const ThreadMemory memory;
    return nemi_fdg_snow_volume_share(a, b, d);
}
int64_t snowVolumeBulk(int64_t water, int64_t density) {
    const ThreadMemory memory;
    return nemi_fdg_snow_volume_bulk(water, density);
}

#define GRID items(std::span(g.size)), items(g.at), items(g.ground), items(g.air), items(g.soil), items(g.live), items(g.old), items(g.rules), items(g.next), items(g.leaves)
template <class S> void stepDisasters(const DisasterGrid<S>& g, Places centres, std::span<const S> quakes, uint64_t seed, uint64_t tick, size_t from, size_t to) {
    const ThreadMemory memory;
    CALL(disasters_step)(GRID, items(centres), items(quakes), seed, tick, int32_t(from), int32_t(to));
}
template <class S> void runFlood(const DisasterGrid<S>& g, size_t from, size_t to) {
    const ThreadMemory memory;
    CALL(disasters_run)(GRID, int32_t(from), int32_t(to));
}

#define FIELDS items(f.zones), items(f.bits), items(f.shelters), items(f.storms), items(f.words), items(std::span(f.times))
template <class S> void localWinds(const WindFields<S>& f, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out) {
    const ThreadMemory memory;
    CALL(wind_local)(FIELDS, flat(places), flat(out));
}
template <class S> void plainWinds(const WindFields<S>& f, std::span<const BasicVec3<S>> base, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out) {
    const ThreadMemory memory;
    CALL(wind_plain)(FIELDS, flat(base), flat(places), flat(out));
}
template <class S> void fullWinds(const WindFields<S>& f, std::span<const BasicVec3<S>> base, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out) {
    const ThreadMemory memory;
    CALL(wind_full)(FIELDS, flat(base), flat(places), flat(out));
}
template <class S> S windWeight(BasicVec3<S> gap, S radius) {
    const ThreadMemory memory;
    return AS_S(CALL(wind_weight)(value(gap), value(radius)));
}
template <class S> StormAt<S> stormAt(std::span<const S> storm, std::span<const int32_t> words, BasicVec3<S> place) {
    const ThreadMemory memory;
    StormAt<S> out{};
    CALL(storm_one)(items(storm), items(words), one(place), items(numbersOf<S>(std::span(&out, 1))));
    return out;
}
template <class S> StormAt<S> stormsAt(std::span<const S> storms, std::span<const int32_t> words, BasicVec3<S> place) {
    const ThreadMemory memory;
    StormAt<S> out{};
    CALL(storm_all)(items(storms), items(words), one(place), items(numbersOf<S>(std::span(&out, 1))));
    return out;
}
template <class S> void pushStorms(std::span<S> push, std::span<const S> storms, std::span<const int32_t> words, std::span<const BasicVec3<S>> places) {
    const ThreadMemory memory;
    CALL(storm_push)(items(push), items(storms), items(words), flat(places));
}

template <class S> void gravityAt(const GravityFields<S>& f, std::span<const BasicVec3<S>> places, std::span<BasicVec3<S>> out) {
    const ThreadMemory memory;
    CALL(gravity_at)(items(f.fields), items(f.words), items(f.ids), one(f.common), items(std::span(&f.most, 1)), flat(places), flat(out));
}
template <class S> S gravityShare(const GravityFields<S>& f, BasicVec3<S> place) {
    const ThreadMemory memory;
    return AS_S(CALL(gravity_weight)(items(f.fields), items(f.words), one(place)));
}
template <class S> BasicVec3<S> gravityOf(const GravityFields<S>& f, BasicVec3<S> place, S share) {
    const ThreadMemory memory;
    BasicVec3<S> out{};
    CALL(gravity_one)(items(f.fields), items(f.words), one(place), one(out), value(share));
    return out;
}
template <class S> void windLoads(std::span<S> out, std::span<const S> bodies, std::span<const BasicVec3<S>> winds, std::span<const BasicVec3<S>> pulls) {
    const ThreadMemory memory;
    CALL(wind_load)(items(out), items(bodies), flat(winds), flat(pulls));
}
template <class S> void carryThings(std::span<S> things, std::span<const S> bodies, std::span<const BasicVec3<S>> winds, std::span<const BasicVec3<S>> pulls, S seconds) {
    const ThreadMemory memory;
    CALL(wind_carry)(items(things), items(bodies), flat(winds), flat(pulls), value(seconds));
}

template <class S, size_t N, class List> std::array<S, N> numbers(const List& list) {
    std::array<S, N> out{};
    if (size_t(list.len) == N) std::memcpy(out.data(), list.ptr, sizeof out);
    return out;
}
#define BANKS(b) items(b.banks), items(b.words)
template <class S> S powerOf(S x, S p) {
    const ThreadMemory memory;
    return AS_S(CALL(air_power)(value(x), value(p)));
}
template <class S> AirNumbers<S> airPreset(int32_t kind) {
    const ThreadMemory memory;
    return numbers<S, 12>(CALL(air_preset)(kind));
}
template <class S> bool prepareAir(AirNumbers<S>& air, int32_t kind) {
    const ThreadMemory memory;
    return CALL(air_prepare)(items(std::span(air)), kind);
}
template <class S> S hourlyRain(const AirNumbers<S>& air, S falls) {
    const ThreadMemory memory;
    return AS_S(CALL(air_hourly)(items(std::span(air)), value(falls)));
}
template <class S> std::array<S, 4> airHides(S rain, S snow, S fog, S dust) {
    const ThreadMemory memory;
    return numbers<S, 4>(CALL(air_hides)(value(rain), value(snow), value(fog), value(dust)));
}
template <class S> bool soundBank(const BankRows<S>& b) {
    const ThreadMemory memory;
    return CALL(bank_sound)(BANKS(b));
}
template <class S> std::array<S, 4> bankNow(const BankRows<S>& b, uint64_t tick, BasicVec3<S> at) {
    const ThreadMemory memory;
    return numbers<S, 4>(CALL(bank_now)(BANKS(b), tick, value(at)));
}
template <class S> BasicVec3<S> frontWay(const BankRows<S>& b) {
    const ThreadMemory memory;
    return std::bit_cast<BasicVec3<S>>(CALL(bank_way)(BANKS(b)));
}
template <class S> S frontInside(const BankRows<S>& b, BasicVec3<S> at) {
    const ThreadMemory memory;
    return AS_S(CALL(bank_inside)(BANKS(b), value(at)));
}
template <class S> S frontDust(const BankRows<S>& b, uint64_t tick, BasicVec3<S> at) {
    const ThreadMemory memory;
    return AS_S(CALL(bank_wall)(BANKS(b), tick, value(at)));
}
template <class S> void pushBanks(std::span<S> push, const BankRows<S>& b, std::span<const BasicVec3<S>> places, uint64_t tick) {
    const ThreadMemory memory;
    CALL(bank_rain)(items(push), BANKS(b), flat(places), tick);
}
template <class S> void driftBanks(std::span<S> banks, std::span<const int64_t> words, uint64_t tick) {
    const ThreadMemory memory;
    CALL(bank_drift)(items(banks), items(words), tick);
}
template <class S> std::array<S, 10> weatherSample(const AirNumbers<S>& air, int32_t kind, bool misty, std::span<const S, 10> cell, BasicVec3<S> wind, const BankRows<S>& b, uint64_t tick, BasicVec3<S> at) {
    const ThreadMemory memory;
    std::array<S, 10> out{};
    CALL(weather_sample)(items(std::span(out)), items(std::span(air)), kind, misty, items(cell), value(wind), BANKS(b), tick, value(at));
    return out;
}

template <class S> int32_t lightningStrokes(std::span<S> out, std::span<uint64_t> bits, const BankRows<S>& b, uint64_t seed, uint64_t tick, uint32_t rate) {
    const ThreadMemory memory;
    return CALL(lightning_strokes)(items(out), items(bits), BANKS(b), seed, tick, int64_t(rate));
}
template <class S> bool lightningThunder(ThunderAt<S>& out, BasicVec3<S> from, BasicVec3<S> to, BasicVec3<S> ear, S power, S sound, uint32_t rate) {
    const ThreadMemory memory;
    static_assert(sizeof(ThunderAt<S>) == 4 * sizeof(S));
    return CALL(lightning_thunder)(detail::Items{&out.distance, 2, sizeof(S)}, items(std::span(out.ticks)), value(from), value(to), value(ear), value(power), value(sound), int64_t(rate));
}
template <class S> int32_t lightningBolt(std::span<S, 211> out, BasicVec3<S> from, BasicVec3<S> to, uint64_t seed) {
    const ThreadMemory memory;
    return CALL(lightning_bolt)(items(out), value(from), value(to), seed);
}

#define VECS(S) std::span<const BasicVec3<S>>
#define BOTH(S) \
    template void startClimate(std::span<S>, Places, uint64_t, S, S); \
    template void blowClimate(std::span<S>, std::span<const S>, std::span<const S>, Places, uint64_t, uint64_t, S, S); \
    template void settleClimate(std::span<S>, std::span<const S>, std::span<const S>, SnowOwner); \
    template S climateSeason(uint64_t, int64_t, int64_t); \
    template void climateForces(std::span<S>, Places, std::span<const S>, std::span<const int64_t>, std::span<const S>, uint64_t); \
    template S stepSnow(std::span<S, 5>, std::span<int64_t, 4>, S, S, S, SnowRules); \
    template bool tickSnow(std::span<S>, std::span<int64_t>, std::span<const uint8_t>, std::span<const S>, std::span<const S>, int32_t, SnowRules); \
    template S snowDepth(S, uint32_t); \
    template S fittedSnow(S, S, SnowRules); \
    template bool soundSnow(std::span<const S>, std::span<const int64_t>, std::span<const uint8_t>, SnowRules); \
    template S snowPart(S, S); \
    template int64_t stepSnowVolume(std::span<int64_t, 10>, S, S, S, SnowRules); \
    template void stepDisasters(const DisasterGrid<S>&, Places, std::span<const S>, uint64_t, uint64_t, size_t, size_t); \
    template void runFlood(const DisasterGrid<S>&, size_t, size_t); \
    template void localWinds(const WindFields<S>&, VECS(S), std::span<BasicVec3<S>>); \
    template void plainWinds(const WindFields<S>&, VECS(S), VECS(S), std::span<BasicVec3<S>>); \
    template void fullWinds(const WindFields<S>&, VECS(S), VECS(S), std::span<BasicVec3<S>>); \
    template S windWeight(BasicVec3<S>, S); \
    template StormAt<S> stormAt(std::span<const S>, std::span<const int32_t>, BasicVec3<S>); \
    template StormAt<S> stormsAt(std::span<const S>, std::span<const int32_t>, BasicVec3<S>); \
    template void pushStorms(std::span<S>, std::span<const S>, std::span<const int32_t>, VECS(S)); \
    template void gravityAt(const GravityFields<S>&, VECS(S), std::span<BasicVec3<S>>); \
    template S gravityShare(const GravityFields<S>&, BasicVec3<S>); \
    template BasicVec3<S> gravityOf(const GravityFields<S>&, BasicVec3<S>, S); \
    template void windLoads(std::span<S>, std::span<const S>, VECS(S), VECS(S)); \
    template void carryThings(std::span<S>, std::span<const S>, VECS(S), VECS(S), S); \
    template S powerOf(S, S); \
    template AirNumbers<S> airPreset<S>(int32_t); \
    template bool prepareAir(AirNumbers<S>&, int32_t); \
    template S hourlyRain(const AirNumbers<S>&, S); \
    template std::array<S, 4> airHides(S, S, S, S); \
    template bool soundBank(const BankRows<S>&); \
    template std::array<S, 4> bankNow(const BankRows<S>&, uint64_t, BasicVec3<S>); \
    template BasicVec3<S> frontWay(const BankRows<S>&); \
    template S frontInside(const BankRows<S>&, BasicVec3<S>); \
    template S frontDust(const BankRows<S>&, uint64_t, BasicVec3<S>); \
    template void pushBanks(std::span<S>, const BankRows<S>&, VECS(S), uint64_t); \
    template void driftBanks(std::span<S>, std::span<const int64_t>, uint64_t); \
    template std::array<S, 10> weatherSample(const AirNumbers<S>&, int32_t, bool, std::span<const S, 10>, BasicVec3<S>, const BankRows<S>&, uint64_t, BasicVec3<S>); \
    template int32_t lightningStrokes(std::span<S>, std::span<uint64_t>, const BankRows<S>&, uint64_t, uint64_t, uint32_t); \
    template bool lightningThunder(ThunderAt<S>&, BasicVec3<S>, BasicVec3<S>, BasicVec3<S>, S, S, uint32_t); \
    template int32_t lightningBolt(std::span<S, 211>, BasicVec3<S>, BasicVec3<S>, uint64_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge
