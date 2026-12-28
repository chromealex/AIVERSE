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

namespace weather_detail {
inline Real unit(Real v) { return fxClamp(v, Real{}, Real::fromInt(1)); }
inline Real ramp(Real a, Real b, Real v) {
    const Real x = unit((v - a) / (b - a));
    return x * x * (Real::fromInt(3) - x * 2);
}

// x^p for x > 0 out of multiplications and square roots alone, so that both
// numeric modes walk the same road and lockstep peers agree. Good to about one
// part in two thousand for 1/64 <= x <= 4096 and |p| <= 4.
inline Real power(Real x, Real p) {
    const Real one = Real::fromInt(1), two = Real::fromInt(2);
    if (x <= Real{}) return Real{};
    Real log{};                                         // log2(x)
    while (x >= two) { x = x / two; log += one; }
    while (x < one) { x = x * two; log -= one; }
    Real bit = one / two;
    for (int i = 0; i < 14; ++i, bit = bit / two) {
        x = x * x;
        if (x >= two) { x = x / two; log += bit; }
    }
    Real e = log * p;
    const auto whole = e.floorInt();
    e -= Real::fromInt(whole);
    if (whole > 40) return Real::fromInt(std::int64_t(1) << 40);
    if (whole < -16) return Real{};
    Real out = one, root = two;
    bit = one;
    for (int i = 0; i < 14; ++i) {
        bit = bit / two;
        root = fxSqrt(root);                            // 2^(1/2), 2^(1/4), ...
        if (e >= bit) { e -= bit; out = out * root; }
    }
    return whole >= 0 ? out * (std::int64_t(1) << whole) : out / (std::int64_t(1) << -whole);
}
} // namespace weather_detail

// Speed at which a drop falls steadily, m/s: its weight against the drag of
// Schiller and Naumann. A large drop flattens and is held back by the share its
// weight bends its skin (Eotvos number).
inline Real dropTerminalSpeed(const WeatherAir& air) {
    const Real one = Real::fromInt(1), d = air.dropMillimetres;
    const Real heavier = air.dropDensity - air.density;
    if (d <= Real{} || heavier <= Real{} || air.density <= Real{} || air.viscosity <= Real{}) return Real{};
    const Real bend = heavier / 1000 * air.gravity * d * d / fxMax(air.dropSkin, one);
    const Real flat = one + bend * Real::fromRatio(16, 100);
    // Force of weight per air: 4 g d (ball - air) / (3 air), with d in millimetres.
    const Real push = air.gravity * d * heavier / air.density / 750;
    Real v = one;
    for (int i = 0; i < 40; ++i) {
        const Real re = fxMax(air.density * v * d * 1000 / air.viscosity, Real::fromRatio(1, 64));
        const Real drag = fxMax(Real::fromInt(24) / re *
            (one + weather_detail::power(re, Real::fromRatio(687, 1000)) * Real::fromRatio(15, 100)),
            Real::fromRatio(44, 100)) * flat;
        v = (v + fxSqrt(push / drag)) / 2;
    }
    return v;
}

inline bool validWeatherAir(const WeatherAir& a) {
    const Real zero{};
    return a.kind <= WeatherAirKind::Dust && a.gravity > zero && a.gravity <= Real::fromInt(300) &&
        a.density > zero && a.density <= Real::fromInt(1000) &&
        a.viscosity >= Real::fromInt(1) && a.viscosity <= Real::fromInt(1000) &&
        a.soundSpeed >= Real::fromInt(10) && a.soundSpeed <= Real::fromInt(10000) &&
        a.dropMillimetres >= Real::fromRatio(1, 100) && a.dropMillimetres <= Real::fromInt(20) &&
        a.dropDensity > zero && a.dropDensity <= Real::fromInt(20000) &&
        a.dropSkin >= Real::fromInt(1) && a.dropSkin <= Real::fromInt(1000) &&
        a.downpourMmPerHour >= zero && a.downpourMmPerHour <= Real::fromInt(1000) &&
        a.dustWind >= Real::fromInt(1) && a.dustWind <= Real::fromInt(200);
}

// Fills the derived speeds. A flake is all drag: 1.1 m/s in the Earth's air.
inline WeatherAir prepareWeatherAir(WeatherAir a) {
    if (!validWeatherAir(a)) throw std::invalid_argument("invalid PHYSIS weather air");
    a.dropSpeed = dropTerminalSpeed(a);
    a.flakeSpeed = Real::fromRatio(11, 10) *
        fxSqrt(a.gravity / Real::fromRatio(981, 100) * Real::fromRatio(12, 10) / a.density);
    return a;
}

// Common bodies. Numbers: NASA planetary fact sheets, rounded; Titan: Lorenz 1993.
inline WeatherAir weatherAirPreset(WeatherAirKind kind) {
    WeatherAir a;
    a.kind = kind;
    if (kind == WeatherAirKind::Methane) {              // Titan
        a.gravity = Real::fromRatio(135, 100); a.density = Real::fromRatio(53, 10);
        a.viscosity = Real::fromRatio(62, 10); a.soundSpeed = Real::fromInt(194);
        a.dropMillimetres = Real::fromRatio(45, 10); a.dropDensity = Real::fromInt(450);
        a.dropSkin = Real::fromInt(17); a.naturalFog = false;
    } else if (kind == WeatherAirKind::Acid) {          // Venus: drizzle that ends 30 km over the ground
        a.gravity = Real::fromRatio(887, 100); a.density = Real::fromInt(65);
        a.viscosity = Real::fromInt(33); a.soundSpeed = Real::fromInt(410);
        a.dropMillimetres = Real::fromRatio(2, 10); a.dropDensity = Real::fromInt(1800);
        a.rainFloorMeters = Real::fromInt(30000); a.naturalFog = false;
    } else if (kind == WeatherAirKind::Dust) {          // Mars
        a.gravity = Real::fromRatio(371, 100); a.density = Real::fromRatio(2, 100);
        a.viscosity = Real::fromInt(11); a.soundSpeed = Real::fromInt(240);
        a.dustWind = Real::fromInt(18); a.naturalFog = false;
    }
    return prepareWeatherAir(a);
}

// Millimetres an hour of a normalized rain or snow: drizzle under half a
// millimetre, a steady rain two to four, a downpour forty.
inline Real precipitationRate(const WeatherAir& air, Real fall) {
    fall = weather_detail::unit(fall);
    return fall < Real::fromRatio(1, 64) ? Real{}
        : air.downpourMmPerHour * weather_detail::power(fall, Real::fromRatio(22, 10));
}

// Loss of light per kilometre. Rain: twice the area of the drops of Marshall and
// Palmer (1948), .365 R^.63. Snow of the same water hides ten times more.
inline Real rainExtinctionPerKm(Real mmPerHour) {
    return Real::fromRatio(365, 1000) * weather_detail::power(mmPerHour, Real::fromRatio(63, 100));
}
inline Real snowExtinctionPerKm(Real mmPerHour) {
    return Real::fromRatio(36, 10) * weather_detail::power(mmPerHour, Real::fromRatio(7, 10));
}
// Full fog is seen through for 150 m, full dust for 400 m (contrast of a fiftieth).
inline Real fogExtinctionPerKm(Real fog) { return Real::fromRatio(3912, 150) * fog; }
inline Real dustExtinctionPerKm(Real dust) { return Real::fromRatio(3912, 400) * dust; }

inline bool validWeatherBank(const WeatherBank& b) {
    const Real zero{}, one = Real::fromInt(1);
    // A front has a way to go, along the ground, and is wider than the wall that leans back over it.
    if (b.kind == WeatherBankKind::DustFront &&
        ((b.driftPerTick.x == zero && b.driftPerTick.z == zero) || b.radiusMeters < b.heightMeters * 4)) return false;
    return b.kind <= WeatherBankKind::DustFront &&
        b.radiusMeters >= one && b.radiusMeters <= Real::fromInt(1000000) &&
        b.heightMeters >= one && b.heightMeters <= Real::fromInt(30000) &&
        b.strength >= zero && b.strength <= one &&
        b.cloudBaseMeters >= one && b.cloudBaseMeters <= Real::fromInt(20000) &&
        (b.kind != WeatherBankKind::Thunderstorm || b.cloudBaseMeters < b.heightMeters) &&
        b.strikesPerMinute >= zero && b.strikesPerMinute <= Real::fromInt(600) &&
        b.igniteChance >= zero && b.igniteChance <= one;
}

// Gathering at the start, thinning out before the end, 0..1.
inline Real weatherBankLife(const WeatherBank& b, std::uint64_t tick) {
    if (!b.enabled || !windActive(tick, b.startTick, b.durationTicks)) return Real{};
    if (b.rampTicks == 0) return b.strength;
    const auto age = tick - b.startTick;
    Real k = Real::fromInt(1);
    if (age < b.rampTicks) k = Real::fromRatio(std::int64_t(age), b.rampTicks);
    if (b.durationTicks != 0) {
        const auto left = std::uint64_t(b.durationTicks) - age;
        if (left < b.rampTicks) k = fxMin(k, Real::fromRatio(std::int64_t(left), b.rampTicks));
    }
    return b.strength * k;
}

// Seen from above: full over the middle two thirds, soft towards the rim.
inline Real weatherBankCover(const WeatherBank& b, Vec3 p, std::uint64_t tick) {
    if (fxAbs(p.x - b.center.x) >= b.radiusMeters || fxAbs(p.z - b.center.z) >= b.radiusMeters) return Real{};
    const Real life = weatherBankLife(b, tick);
    if (life <= Real{}) return Real{};
    // Normalize before squaring, wide banks would overflow Q47.16.
    const Real x = (p.x - b.center.x) / b.radiusMeters, z = (p.z - b.center.z) / b.radiusMeters;
    const Real one = Real::fromInt(1);
    return life * (one - weather_detail::ramp(Real::fromRatio(2, 3), one, fxSqrt(x * x + z * z)));
}

// Fog and dust lie on the ground and thin out over the upper half of the bank.
inline Real weatherBankAt(const WeatherBank& b, Vec3 p, std::uint64_t tick) {
    const Real up = (p.y - b.center.y) / b.heightMeters;
    if (up >= Real::fromInt(1)) return Real{};
    return weatherBankCover(b, p, tick) *
        (Real::fromInt(1) - weather_detail::ramp(Real::fromRatio(1, 2), Real::fromInt(1), up));
}

// ---- the wall of a dust front (from GENESIS, planet/DustFront.h). engine/render/shaders/weather_volumes.fdg and
// render::dustFrontInside() draw the same outline: change all three together; physis_weather_presentation compares them.

// Unit way of the front along the ground: x and z.
inline Vec3 dustFrontWay(const WeatherBank& b) {
    // Scaled up first: a slow drift per tick squared would vanish in Q47.16.
    const Real most = fxMax(fxAbs(b.driftPerTick.x), fxAbs(b.driftPerTick.z));
    if (most <= Real{}) return {Real{}, Real{}, Real::fromInt(1)};
    const Real x = b.driftPerTick.x / most, z = b.driftPerTick.z / most, n = fxSqrt(x * x + z * z);
    return {x / n, Real{}, z / n};
}

// Metres behind the edge at the foot of the wall, below zero before it. The edge bulges between narrow
// clefts, as cold air does that runs under warm (lobes and clefts, Simpson 1972).
inline Real dustFrontInside(const WeatherBank& b, Vec3 p) {
    const Real one = Real::fromInt(1), wide = b.radiusMeters, deep = wide / 2;
    const Vec3 way = dustFrontWay(b);
    const Real dx = p.x - b.center.x, dz = p.z - b.center.z;
    const Real u = (dx / wide) * way.z - (dz / wide) * way.x, v = ((dx / wide) * way.x + (dz / wide) * way.z) * 2;
    if (fxAbs(u) > Real::fromInt(2) || fxAbs(v) > Real::fromInt(2)) return -wide;
    const Real k = fxSqrt(u * u + v * v), slope = fxSqrt(u * u / 4 + v * v);
    const Real body = slope > Real::fromRatio(1, 1000) ? deep * k * (one - k) / slope : deep;
    // Along the rim, in metres of a front 120 km wide; smaller ones have smaller lobes.
    const Real size = fxMin(b.heightMeters / 2500, wide / 120000), rim = fxAtan2Turns(u, v) * (wide / size) * Real::fromRatio(471239, 100000);
    const auto wave = [](Real s, std::int64_t length, std::int64_t phase) {       // sine: length and phase in thousandths of a turn
        return fxSinTurns(s / length + Real::fromRatio(phase, 1000));
    };
    const Real lobes = wave(rim, 420973, 64) * 9000 + wave(rim, 144513, 414) * 5000 + wave(rim, 238761, 175) * 2600 +
        fxAbs(fxSinTurns(rim / 69115 + wave(rim, 169646, 0) * Real::fromRatio(955, 10000))) * 2300 +
        fxAbs(fxSinTurns(rim / 16965 + wave(rim, 44611, 0) * Real::fromRatio(1432, 10000))) * 800;
    return body + lobes * size * weather_detail::ramp(-one / 2, Real::fromRatio(3, 10), v);
}

// How far the wall leans back at a share of its height: steep below, round at the top.
inline Real dustFrontLean(const WeatherBank& b, Real share) {
    const Real s = fxMax(share, Real{}), s2 = s * s;
    return b.heightMeters * (s * Real::fromRatio(16, 100) + s2 * s2 * Real::fromRatio(95, 100));
}

// Height of the wall now: it rises from the ground and settles again.
inline Real dustFrontHeight(const WeatherBank& b, std::uint64_t tick) {
    return b.strength <= Real{} ? Real{} : b.heightMeters * (weatherBankLife(b, tick) / b.strength);
}

// Share of full dust at a point, 0..1: thick within the first part of its height behind the edge.
inline Real dustFrontAt(const WeatherBank& b, Vec3 p, std::uint64_t tick) {
    const Real one = Real::fromInt(1), tall = dustFrontHeight(b, tick);
    if (tall < one) return Real{};
    const Real up = fxMax((p.y - b.center.y) / tall, Real{});
    if (up >= Real::fromInt(2)) return Real{};
    const Real in = dustFrontInside(b, p) - dustFrontLean(b, up);
    if (in <= Real{}) return Real{};
    return b.strength * weather_detail::ramp(Real{}, b.heightMeters * Real::fromRatio(4, 10), in) *
        (one - weather_detail::ramp(Real::fromRatio(3, 4), Real::fromRatio(105, 100), up));
}

// The raining banks of a tick, gathered once so that a cell only compares distances.
inline std::vector<WeatherBank> rainingWeatherBanks(const World& world, std::uint64_t tick) {
    std::vector<WeatherBank> out;
    world.eachExistingConst<WeatherBank>([&](Entity, const WeatherBank& b) {
        if (b.kind == WeatherBankKind::Thunderstorm && weatherBankLife(b, tick) > Real{}) out.push_back(b);
    });
    return out;
}

// What they add to the climate of a cell. Times four, as stormForcingAt: Climate's
// own formula multiplies the excess of humidity so.
inline Forcing weatherBankForcingAt(const std::vector<WeatherBank>& banks, const Cell& cell,
                                    std::int32_t cellSizeMeters, std::uint64_t tick) {
    Forcing out;
    const auto side = std::int64_t(cellSizeMeters);
    const Vec3 p{Real::fromInt(std::int64_t(cell.x) * side + side / 2), cell.elevation,
                 Real::fromInt(std::int64_t(cell.z) * side + side / 2)};
    for (const auto& b : banks) out.precipitationBoost += weatherBankCover(b, p, tick) * 4;
    return out;
}

inline void advanceWeatherBanks(World& world, std::uint64_t processedTick) {
    world.eachExisting<WeatherBank>([&](Entity, WeatherBank& b) {
        if (b.enabled && windActive(processedTick, b.startTick, b.durationTicks))
            b.center = b.center + b.driftPerTick;
    });
}

// Climate tick with storms and weather banks; replaces advanceEnvironmentWithStorms
// (never call both in one tick).
inline void advanceEnvironmentWithWeather(World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    const auto tick = state->tick;
    const auto side = state->settings.cellSizeMeters;
    const auto banks = rainingWeatherBanks(world, tick);
    advanceClimateWithSurfaceAndForcing(world,
        [&](const Cell& cell) { return materialParametersAt(static_cast<const World&>(world), cell); },
        [&](const Cell& cell, std::uint64_t time) {
            const World& read = world;
            Forcing f = stormForcingAt(read, cell, time);
            f.precipitationBoost += weatherBankForcingAt(banks, cell, side, time).precipitationBoost;
            return f;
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
    using namespace weather_detail;
    WeatherSample out;
    const auto* air = world.resourceConst<WeatherAir>();
    const auto* state = world.resourceConst<State>();
    if (!air || !state || air->kind == WeatherAirKind::None) return out;
    Sample cell{};
    if (!read(world, cellAtPosition(world, position), cell)) return out;
    const Real one = Real::fromInt(1), zero{};
    out.valid = true;
    out.wind = windWithStormsAt(world, position);
    const Real blow = fxSqrt(out.wind.x * out.wind.x + out.wind.z * out.wind.z);

    const bool falls = air->kind != WeatherAirKind::Dust && position.y >= air->rainFloorMeters;
    if (falls) out.rain = unit(cell.atmosphere.rain + cell.atmosphere.snow);
    if (out.rain > zero) {
        out.millimetresPerHour = precipitationRate(*air, out.rain);
        // Snow melts within a few hundred metres of air above zero, so it still
        // reaches the ground at a degree or two. Only water freezes here.
        if (air->kind == WeatherAirKind::Water)
            out.snowShare = one - ramp(Real::fromRatio(3, 10), Real::fromRatio(28, 10), cell.atmosphere.temperature);
        out.fallSpeed = air->dropSpeed + (air->flakeSpeed - air->dropSpeed) * out.snowShare;
        out.fallMillimetres = air->dropMillimetres + (Real::fromInt(4) - air->dropMillimetres) * out.snowShare;
    }
    // Moist calm air just short of rain (Climate rains from 3/4 on), or dry
    // ground under a strong wind.
    if (air->kind == WeatherAirKind::Water && air->naturalFog)
        out.fog = ramp(Real::fromRatio(68, 100), Real::fromRatio(74, 100), cell.atmosphere.humidity) *
            (one - ramp(Real::fromInt(2), Real::fromInt(5), blow)) * (one - unit(out.rain * 8)) *
            (one - ramp(Real::fromInt(20), Real::fromInt(26), cell.atmosphere.temperature));
    if (air->kind == WeatherAirKind::Water || air->kind == WeatherAirKind::Dust) {
        const Real bare = air->kind == WeatherAirKind::Dust ? one
            : (one - ramp(Real::fromRatio(15, 100), Real::fromRatio(35, 100), cell.atmosphere.humidity)) *
              (one - unit(cell.surface.wetness * 4)) * (one - unit(cell.surface.snowpack * 100));
        out.dust = bare * ramp(air->dustWind, air->dustWind * 2, blow);
    }
    world.eachExistingConst<WeatherBank>([&](Entity, const WeatherBank& b) {
        if (b.kind == WeatherBankKind::Thunderstorm) {
            out.thunder = fxMax(out.thunder, weatherBankCover(b, position, state->tick));
            return;
        }
        const Real thick = b.kind == WeatherBankKind::DustFront ? dustFrontAt(b, position, state->tick)
            : weatherBankAt(b, position, state->tick);
        // Wind tears fog apart, rain washes it and the dust out.
        if (b.kind == WeatherBankKind::Fog)
            out.fog = fxMax(out.fog, thick * (one - ramp(Real::fromInt(5), Real::fromInt(12), blow)));
        else out.dust = fxMax(out.dust, thick * (one - unit(out.rain * 2)));
    });
    const Real wet = out.millimetresPerHour * (one - out.snowShare), white = out.millimetresPerHour * out.snowShare;
    out.extinctionPerKm = Real::fromRatio(4, 100) + fogExtinctionPerKm(out.fog) + dustExtinctionPerKm(out.dust);
    if (wet > zero) out.extinctionPerKm += rainExtinctionPerKm(wet);
    if (white > zero) out.extinctionPerKm += snowExtinctionPerKm(white);
    out.visibilityMeters = Real::fromInt(3912) / out.extinctionPerKm;
    return out;
}

} // namespace nemi::physis
