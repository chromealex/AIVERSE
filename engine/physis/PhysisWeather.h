// PHYSIS weather (2026-12-23): what falls out of the air, how fast, how far one
// sees through it, for air of any body. Carried over from the Nemi GENESIS
// planet scene; the rules are game- and renderer-independent.
//
//   WeatherAir   (resource)  what the air is and what can fall in it: water,
//                            methane (Titan), acid that dries up on the way
//                            down (Venus), dust only (Mars), none;
//   WeatherBank  (component) an authored moving volume: fog, dust or a
//                            thunderstorm (rain now, lightning: PhysisLightning.h),
//                            or a dust front: a wall of dust that comes nearer;
//   weatherAt()              one read-only answer for a point: millimetres an
//                            hour, share of flakes, speed and size of what falls,
//                            fog, dust, visibility, thunder, wind.
//
// Rain and snow stay owned by the climate cells (Atmosphere::rain / snow): a bank
// only adds forcing to the climate, weatherAt() reads the cell and converts it.
// Fixed-point, no clock, no random state. Without WeatherAir in the World nothing
// here runs and old saves keep their schema.
// GPU-TWIN: exempt — point queries and at most kMaxWeatherBanks volumes per
// climate cell inside the existing cell pass; no bulk loop of its own.
#pragma once
#include "PhysisStorm.h"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace nemi::physis {

enum class WeatherAirKind : std::uint8_t { None = 0, Water = 1, Methane = 2, Acid = 3, Dust = 4 };

struct WeatherAir {
    WeatherAirKind kind = WeatherAirKind::Water;
    Real gravity = Real::fromRatio(981, 100);           // m/s2
    Real density = Real::fromRatio(12, 10);             // of the air near the ground, kg/m3
    Real viscosity = Real::fromInt(18);                 // of the air, uPa s
    Real soundSpeed = Real::fromInt(340);               // m/s, for thunder
    Real dropMillimetres = Real::fromInt(2);            // a common large drop
    Real dropDensity = Real::fromInt(1000);             // kg/m3
    Real dropSkin = Real::fromInt(73);                  // surface tension, mN/m
    Real downpourMmPerHour = Real::fromInt(40);         // what rain = 1 means
    Real rainFloorMeters = Real::fromInt(-1000000);     // below it the rain has dried up (Venus)
    Real dustWind = Real::fromInt(14);                  // m/s that begins to lift dry ground
    bool naturalFog = true;                             // moist calm cells make fog without a bank
    // Derived by prepareWeatherAir(); saved, so a load never recomputes them.
    Real dropSpeed{};                                   // m/s
    Real flakeSpeed{};
};

// DustFront (haboob): cold air that runs along the ground and carries a wall of
// dust before it. It goes the way of its drift; radiusMeters is half its width
// across that way, half of that its half-depth, heightMeters the wall.
enum class WeatherBankKind : std::uint8_t { Fog = 0, Dust = 1, Thunderstorm = 2, DustFront = 3 };

struct WeatherBank {
    WeatherBankKind kind = WeatherBankKind::Fog;
    Vec3 center{};                                      // on the ground, metres
    Vec3 driftPerTick{};
    Real radiusMeters = Real::fromInt(500);
    Real heightMeters = Real::fromInt(60);              // top of the bank; of a thunderstorm: of its cloud
    Real strength = Real::fromInt(1);                   // 0..1
    std::uint64_t startTick = 0;
    std::uint32_t durationTicks = 0;                    // zero = indefinite
    std::uint32_t rampTicks = 60;                       // gathering and thinning out
    // Thunderstorm only (PhysisLightning.h).
    Real cloudBaseMeters = Real::fromInt(900);
    Real strikesPerMinute = Real::fromInt(6);
    Real igniteChance = Real::fromRatio(1, 10);         // of a stroke into dry ground
    bool enabled = true;
};

inline constexpr std::size_t kMaxWeatherBanks = 64;

// One point of the weather. Shares are 0..1 unless a unit is told.
struct WeatherSample {
    bool valid = false;
    Real rain{};                // how hard it falls, as in the climate cell
    Real millimetresPerHour{};  // the same as water
    Real snowShare{};           // of what falls, the share of flakes
    Real fallSpeed{};           // m/s
    Real fallMillimetres{};     // a common drop or flake
    Real fog{}, dust{}, thunder{};
    Real extinctionPerKm{};     // of light, by all of it together
    Real visibilityMeters{};
    Vec3 wind{};                // m/s, storms included
};

// The numbers of weather.fdg, in its order.
inline fledge::AirNumbers<Real> airNumbers(const WeatherAir& a) {
    return {a.gravity, a.density, a.viscosity, a.soundSpeed, a.dropMillimetres, a.dropDensity, a.dropSkin, a.downpourMmPerHour,
            a.rainFloorMeters, a.dustWind, a.dropSpeed, a.flakeSpeed};
}
inline WeatherAir weatherAirOf(WeatherAirKind kind, bool naturalFog, const fledge::AirNumbers<Real>& n) {
    return {kind, n[0], n[1], n[2], n[3], n[4], n[5], n[6], n[7], n[8], n[9], naturalFog, n[10], n[11]};
}

// Fills the derived speeds. A flake is all drag: 1.1 m/s in the Earth's air.
inline WeatherAir prepareWeatherAir(const WeatherAir& a) {
    auto numbers = airNumbers(a);
    if (!fledge::prepareAir(numbers, std::int32_t(a.kind))) throw std::invalid_argument("invalid PHYSIS weather air");
    return weatherAirOf(a.kind, a.naturalFog, numbers);
}

// Common bodies: the Earth, Titan, Venus, Mars.
inline WeatherAir weatherAirPreset(WeatherAirKind kind) {
    return weatherAirOf(kind, kind == WeatherAirKind::None || kind == WeatherAirKind::Water, fledge::airPreset<Real>(std::int32_t(kind)));
}

// Millimetres an hour of a normalized rain or snow.
inline Real precipitationRate(const WeatherAir& air, Real fall) { return fledge::hourlyRain(airNumbers(air), fall); }

// Loss of light per kilometre.
inline Real rainExtinctionPerKm(Real mmPerHour) { return fledge::airHides(mmPerHour, Real{}, Real{}, Real{})[0]; }
inline Real snowExtinctionPerKm(Real mmPerHour) { return fledge::airHides(Real{}, mmPerHour, Real{}, Real{})[1]; }
inline Real fogExtinctionPerKm(Real fog) { return fledge::airHides(Real{}, Real{}, fog, Real{})[2]; }
inline Real dustExtinctionPerKm(Real dust) { return fledge::airHides(Real{}, Real{}, Real{}, dust)[3]; }

// Banks as the lists of numbers that weather.fdg reads.
struct WeatherBankRows {
    std::vector<Real> banks;
    std::vector<std::int64_t> words;

    WeatherBankRows() = default;
    explicit WeatherBankRows(const WeatherBank& bank) { add(bank); }
    explicit WeatherBankRows(const World& world) {
        world.eachExistingConst<WeatherBank>([&](Entity, const WeatherBank& bank) { add(bank); });
    }
    void add(const WeatherBank& b) {
        banks.insert(banks.end(), {b.center.x, b.center.y, b.center.z, b.driftPerTick.x, b.driftPerTick.y, b.driftPerTick.z, b.radiusMeters,
                                   b.heightMeters, b.strength, b.cloudBaseMeters, b.strikesPerMinute, b.igniteChance});
        words.insert(words.end(), {std::int64_t(b.kind), std::int64_t(b.startTick), b.durationTicks, b.rampTicks, b.enabled ? 1 : 0});
    }
    fledge::BankRows<Real> view() const { return {banks, words}; }
};

inline bool validWeatherBank(const WeatherBank& b) { return fledge::soundBank(WeatherBankRows(b).view()); }

// Gathering at the start, thinning out before the end, 0..1.
inline Real weatherBankLife(const WeatherBank& b, std::uint64_t tick) { return fledge::bankNow(WeatherBankRows(b).view(), tick, Vec3{})[0]; }
// Seen from above: full over the middle two thirds, soft towards the rim.
inline Real weatherBankCover(const WeatherBank& b, Vec3 p, std::uint64_t tick) { return fledge::bankNow(WeatherBankRows(b).view(), tick, p)[1]; }
// Fog and dust lie on the ground and thin out over the upper half of the bank.
inline Real weatherBankAt(const WeatherBank& b, Vec3 p, std::uint64_t tick) { return fledge::bankNow(WeatherBankRows(b).view(), tick, p)[2]; }

// ---- the wall of a dust front (from GENESIS, planet/DustFront.h). engine/render/shaders/weather_volumes.fdg and
// render::dustFrontInside() draw the same outline as weather.fdg: change all three together; physis_weather_presentation compares them.

// Unit way of the front along the ground: x and z.
inline Vec3 dustFrontWay(const WeatherBank& b) { return fledge::frontWay(WeatherBankRows(b).view()); }
// Metres behind the edge at the foot of the wall, below zero before it.
inline Real dustFrontInside(const WeatherBank& b, Vec3 p) { return fledge::frontInside(WeatherBankRows(b).view(), p); }
// Height of the wall now: it rises from the ground and settles again.
inline Real dustFrontHeight(const WeatherBank& b, std::uint64_t tick) { return fledge::bankNow(WeatherBankRows(b).view(), tick, Vec3{})[3]; }
// Share of full dust at a point, 0..1.
inline Real dustFrontAt(const WeatherBank& b, Vec3 p, std::uint64_t tick) { return fledge::frontDust(WeatherBankRows(b).view(), tick, p); }

inline void advanceWeatherBanks(World& world, std::uint64_t processedTick) {
    WeatherBankRows rows(static_cast<const World&>(world));
    fledge::driftBanks<Real>(rows.banks, rows.words, processedTick);
    std::size_t i = 0;
    world.eachExisting<WeatherBank>([&](Entity, WeatherBank& b) {
        const Real* at = &rows.banks[12 * i++];
        b.center = {at[0], at[1], at[2]};
    });
}

// Climate tick with storms and weather banks; replaces advanceEnvironmentWithStorms
// (never call both in one tick).
inline void advanceEnvironmentWithWeather(World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    const auto tick = state->tick;
    const WeatherBankRows banks(static_cast<const World&>(world));
    const auto storms = windRows(world);
    advanceClimateWithSurfaceAndForcing(world,
        [&](const Cell& cell) { return materialParametersAt(static_cast<const World&>(world), cell); },
        [&](const ForcedCells& cells, std::span<Forcing> more) {
            stormForcing(static_cast<const World&>(world), storms, cells, more);
            if (banks.words.empty()) return;
            std::array<Vec3, kCellBlock> places;
            cellMiddles(static_cast<const World&>(world), cells, places);
            fledge::pushBanks<Real>(physisNumbers(more.data(), more.size()), banks.view(), std::span<const Vec3>(places).first(more.size()), cells.tick);
        });
    advanceStormTracks(world, tick);
    advanceWeatherBanks(world, tick);
}

inline Entity addWeatherBank(World& world, const WeatherBank& bank) {
    if (!validWeatherBank(bank)) throw std::invalid_argument("invalid PHYSIS weather bank");
    if (world.countExisting<WeatherBank>() >= kMaxWeatherBanks)
        throw std::length_error("PHYSIS weather banks: at most 64");
    const Entity e = world.create();
    world.add<WeatherBank>(e, bank);
    return e;
}

// The weather at a point of the current committed tick. Read-only; for clients,
// sensors, AI sight and vehicles alike. valid = false outside the grid, without
// WeatherAir, or where the body has no air.
inline WeatherSample weatherAt(const World& world, Vec3 position) {
    WeatherSample out;
    const auto* air = world.resourceConst<WeatherAir>();
    const auto* state = world.resourceConst<State>();
    if (!air || !state || air->kind == WeatherAirKind::None) return out;
    Sample cell{};
    if (!read(world, cellAtPosition(world, position), cell)) return out;
    out.valid = true;
    out.wind = windWithStormsAt(world, position);
    const auto& a = cell.atmosphere;
    const auto& g = cell.surface;
    const std::array<Real, 10> numbers{a.temperature, a.humidity, a.pressure, a.wind.x, a.wind.y, a.rain, a.snow, g.wetness, g.snowpack, g.ice};
    const WeatherBankRows banks(world);
    const auto s = fledge::weatherSample<Real>(airNumbers(*air), std::int32_t(air->kind), air->naturalFog, numbers, out.wind, banks.view(), state->tick, position);
    out.rain = s[0]; out.millimetresPerHour = s[1]; out.snowShare = s[2]; out.fallSpeed = s[3]; out.fallMillimetres = s[4];
    out.fog = s[5]; out.dust = s[6]; out.thunder = s[7]; out.extinctionPerKm = s[8]; out.visibilityMeters = s[9];
    return out;
}

} // namespace nemi::physis
