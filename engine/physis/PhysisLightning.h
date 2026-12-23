// PHYSIS lightning (2026-12-23): strokes of the thunderstorm banks of
// PhysisWeather.h, and the thunder that follows them at the speed of sound.
//
// Three kinds, as in nature: about a quarter goes to the ground, half stays in
// the cloud, the rest crawls along its underside. A stroke is one small record in
// the LightningField resource; its crooked channel is not stored, every reader
// builds the same one from the seed (lightningBolt). A stroke to the ground
// prefers high ground and may light a dry cell (needs PHYSIS disasters).
// Fixed-point; the choice of each tick depends only on the grid seed, the tick and
// the bank, so there is no random state to save.
// GPU-TWIN: exempt — at most 64 banks a tick and one record per stroke.
#pragma once
#include "PhysisWeather.h"
#include "PhysisDisasters.h"
#include <array>
#include <vector>

namespace aiverse::physis {

enum class LightningKind : std::uint8_t { Ground = 0, Cloud = 1, Crawler = 2 };

struct LightningStrike {
    std::uint32_t id = 0;               // 1, 2, 3 ... in order of the strokes
    LightningKind kind = LightningKind::Cloud;
    std::uint64_t tick = 0;             // climate tick it flashed on
    Vec3 from{}, to{};                  // ends of the channel, metres
    std::uint64_t seed = 0;             // shape of the channel
    std::uint32_t flashes = 1;          // the channel lights up so many times within half a second
    Real power = Real::fromInt(1);      // 1/2 .. 2, a common stroke is 1
    bool ignited = false;               // lit the ground
};

struct LightningField {
    std::vector<LightningStrike> strikes; // oldest first
    std::uint32_t nextId = 1;
    std::uint32_t keepTicks = 1800;       // thunder from 20 km away takes a minute
};

inline constexpr std::size_t kMaxLightningStrikes = 256;
inline constexpr std::int32_t kThunderMeters = 20000; // farther away nobody hears it

namespace weather_detail {
struct Dice {                           // counter-based: no state survives the tick
    std::uint64_t state;
    std::uint64_t next() { return state = mix64(state + 0x9E3779B97F4A7C15ull); }
    Real share() { return Real::fromRatio(std::int64_t(next() >> 48), 65536); }          // [0, 1)
    Real signedShare() { return Real::fromRatio(std::int64_t(next() >> 47) - 65536, 65536); }
};
inline Real groundHeight(const World& world, Vec3 p, Real fallback) {
    const auto* cell = world.tryGetConst<Cell>(cellAtPosition(world, p));
    return cell ? cell->elevation : fallback;
}
inline Real length(Vec3 v) {
    const Real most = fxMax(fxAbs(v.x), fxMax(fxAbs(v.y), fxAbs(v.z)));
    if (most <= Real{}) return Real{};
    v = {v.x / most, v.y / most, v.z / most};
    return most * fxSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
} // namespace weather_detail

// One committed tick: call after advanceEnvironmentWithWeather. ticksPerSecond is
// the fixed rate of the host. Returns the number of new strokes.
inline std::uint32_t advanceLightning(World& world, std::uint32_t ticksPerSecond) {
    using namespace weather_detail;
    const World& read = world;
    const auto* state = read.resourceConst<State>();
    const auto* air = read.resourceConst<WeatherAir>();
    if (!state || !air || !read.resourceConst<LightningField>() || ticksPerSecond == 0) return 0;
    const auto tick = state->tick;
    std::vector<LightningStrike> fresh;
    std::uint64_t ordinal = 0;
    if (air->kind != WeatherAirKind::None)
        read.eachExistingConst<WeatherBank>([&](Entity, const WeatherBank& b) {
            ++ordinal;
            if (b.kind != WeatherBankKind::Thunderstorm) return;
            const Real life = weatherBankLife(b, tick);
            const Real odds = b.strikesPerMinute * life / 60 / std::int64_t(ticksPerSecond);
            Dice dice{mix64(state->settings.seed ^ mix64(tick * 0xD1B54A32D192ED03ull + ordinal))};
            if (life <= Real{} || dice.share() >= odds) return;
            LightningStrike s;
            s.tick = tick;
            const Real kind = dice.share();
            s.kind = kind < Real::fromRatio(1, 4) ? LightningKind::Ground
                : kind < Real::fromRatio(3, 4) ? LightningKind::Cloud : LightningKind::Crawler;
            const auto place = [&] {
                // Even over the disc: the root of the share, times a direction out of a square.
                Real x = dice.signedShare(), z = dice.signedShare();
                for (int i = 0; i < 8 && x * x + z * z > Real::fromInt(1); ++i) { x = dice.signedShare(); z = dice.signedShare(); }
                if (x * x + z * z > Real::fromInt(1)) { x = x / 2; z = z / 2; }
                const Real r = b.radiusMeters * Real::fromRatio(4, 5);
                return Vec3{b.center.x + x * r, b.center.y, b.center.z + z * r};
            };
            const Vec3 a = place();
            const Real base = b.center.y + b.cloudBaseMeters, thick = b.heightMeters - b.cloudBaseMeters;
            s.from = {a.x, base + thick * dice.share() / 4, a.z};
            if (s.kind == LightningKind::Ground) {
                // Of three places near the foot the highest is struck.
                const Real spread = b.cloudBaseMeters / 2;
                for (int i = 0; i < 3; ++i) {
                    Vec3 p{a.x + dice.signedShare() * spread, Real{}, a.z + dice.signedShare() * spread};
                    p.y = groundHeight(read, p, b.center.y);
                    if (i == 0 || p.y > s.to.y) s.to = p;
                }
            } else {
                const Vec3 other = place();
                s.to = {other.x, s.kind == LightningKind::Crawler ? s.from.y : base + thick * (dice.share() + Real::fromInt(1)) / 2, other.z};
            }
            s.flashes = 1 + std::uint32_t(dice.next() % 5);
            s.power = Real::fromRatio(1, 2) + dice.share() * dice.share() * Real::fromRatio(3, 2);
            s.seed = dice.next();
            s.ignited = s.kind == LightningKind::Ground && dice.share() < b.igniteChance;   // settled below
            fresh.push_back(s);
        });
    auto& field = *world.resource<LightningField>();
    std::erase_if(field.strikes, [&](const LightningStrike& s) { return tick - s.tick > field.keepTicks; });
    for (auto& s : fresh) {
        s.id = field.nextId++;
        if (s.ignited) {
            s.ignited = false;
            const auto* cell = read.tryGetConst<Cell>(cellAtPosition(read, s.to));
            const auto* surface = read.tryGetConst<Surface>(cellAtPosition(read, s.to));
            if (cell && surface && surface->wetness < Real::fromRatio(1, 4) && surface->snowpack <= Real{})
                s.ignited = ignite(world, cell->x, cell->z, Real::fromRatio(1, 2));
        }
        field.strikes.push_back(s);
    }
    if (field.strikes.size() > kMaxLightningStrikes)
        field.strikes.erase(field.strikes.begin(), field.strikes.end() - std::ptrdiff_t(kMaxLightningStrikes));
    return std::uint32_t(fresh.size());
}

// ---- Readers -------------------------------------------------------------------------------

struct Thunder {
    bool audible = false;
    Real distanceMeters{};              // to the nearest point of the channel
    std::uint64_t arrivesTick = 0;      // first tick the listener hears it
    std::uint32_t lastsTicks = 0;       // the far end of the channel is heard later
    Real loudness{};                    // 1 within a hundred metres, 0 at 20 km
};

inline Thunder thunderAt(const LightningStrike& s, Vec3 listener, Real soundSpeed, std::uint32_t ticksPerSecond) {
    using weather_detail::length;
    Thunder out;
    if (soundSpeed <= Real{} || ticksPerSecond == 0) return out;
    const Vec3 along = s.to - s.from;
    const Real size = length(along);
    Real share{};
    if (size > Real{}) {
        const Vec3 d{along.x / size, along.y / size, along.z / size}, r = listener - s.from;
        share = fxClamp((r.x * d.x + r.y * d.y + r.z * d.z) / size, Real{}, Real::fromInt(1));
    }
    const Vec3 closest{s.from.x + along.x * share, s.from.y + along.y * share, s.from.z + along.z * share};
    out.distanceMeters = length(listener - closest);
    const Real farthest = fxMax(length(listener - s.from), length(listener - s.to));
    const Real limit = Real::fromInt(kThunderMeters);
    if (out.distanceMeters >= limit) return out;
    out.audible = true;
    out.arrivesTick = s.tick + std::uint64_t((out.distanceMeters / soundSpeed * std::int64_t(ticksPerSecond)).floorInt());
    out.lastsTicks = std::uint32_t(((farthest - out.distanceMeters) / soundSpeed * std::int64_t(ticksPerSecond)).floorInt()) + ticksPerSecond / 2 + 1;
    const Real close = Real::fromInt(100) / fxMax(out.distanceMeters, Real::fromInt(100));
    out.loudness = fxClamp(fxSqrt(close) * (Real::fromInt(1) - out.distanceMeters / limit) * s.power, Real{}, Real::fromInt(1));
    return out;
}

// The channel for a renderer: a trunk of 33 points and up to four branches of 9,
// the same on every machine. Displaced midpoints (Fournier, Fussell and Carpenter
// 1982): every halving bends half as far.
struct LightningBolt {
    std::array<Vec3, 33> trunk{};
    struct Branch { std::array<Vec3, 9> points{}; Real power{}; };
    std::array<Branch, 4> branches{};
    std::uint32_t branchCount = 0;
};

namespace weather_detail {
template<std::size_t N>
inline void crook(std::array<Vec3, N>& p, Vec3 from, Vec3 to, Dice& dice) {
    p[0] = from; p[N - 1] = to;
    Real bend = length(to - from) / 7;
    for (std::size_t step = N - 1; step > 1; step /= 2, bend = bend / 2)
        for (std::size_t i = 0; i + step < N; i += step) {
            const Vec3 a = p[i], b = p[i + step];
            p[i + step / 2] = {(a.x + b.x) / 2 + dice.signedShare() * bend,
                               (a.y + b.y) / 2 + dice.signedShare() * bend / 3,
                               (a.z + b.z) / 2 + dice.signedShare() * bend};
        }
}
} // namespace weather_detail

inline LightningBolt lightningBolt(const LightningStrike& s) {
    using namespace weather_detail;
    LightningBolt out;
    Dice dice{s.seed};
    crook(out.trunk, s.from, s.to, dice);
    out.branchCount = 2 + std::uint32_t(dice.next() % 3);
    const Vec3 whole = s.to - s.from;
    const Real size = length(whole);
    for (std::uint32_t i = 0; i < out.branchCount; ++i) {
        const std::size_t at = 4 + std::size_t(dice.next() % 20);
        const Real part = Real::fromRatio(1, 5) + dice.share() / 5;
        const Vec3 from = out.trunk[at];
        const Vec3 to{from.x + whole.x * part + dice.signedShare() * size / 5,
                      from.y + whole.y * part * Real::fromRatio(3, 4),
                      from.z + whole.z * part + dice.signedShare() * size / 5};
        crook(out.branches[i].points, from, to, dice);
        out.branches[i].power = part;
    }
    return out;
}

} // namespace aiverse::physis
