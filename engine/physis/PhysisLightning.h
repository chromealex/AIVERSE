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

namespace nemi::physis {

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
inline Real groundHeight(const World& world, Vec3 p, Real fallback) {
    const auto* cell = world.tryGetConst<Cell>(cellAtPosition(world, p));
    return cell ? cell->elevation : fallback;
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
    if (air->kind != WeatherAirKind::None) {
        const WeatherBankRows banks(read);
        const std::size_t most = banks.words.size() / 5;
        std::vector<Real> numbers(most * fledge::kStrokeNumbers);
        std::vector<std::uint64_t> bits(most * fledge::kStrokeBits);
        const auto many = std::size_t(fledge::lightningStrokes<Real>(numbers, bits, banks.view(), state->settings.seed, tick, ticksPerSecond));
        for (std::size_t i = 0; i < many; ++i) {
            const Real* n = &numbers[i * fledge::kStrokeNumbers];
            const std::uint64_t* b = &bits[i * fledge::kStrokeBits];
            LightningStrike s;
            s.tick = tick;
            s.kind = LightningKind(b[0]);
            s.from = {n[0], n[1], n[2]};
            s.to = {n[3], n[4], n[5]};
            // Of three places near the foot the highest is struck.
            if (s.kind == LightningKind::Ground)
                for (int k = 0; k < 3; ++k) {
                    Vec3 p{n[3 + 3 * k], n[4 + 3 * k], n[5 + 3 * k]};
                    p.y = groundHeight(read, p, p.y);
                    if (k == 0 || p.y > s.to.y) s.to = p;
                }
            s.flashes = std::uint32_t(b[1]);
            s.power = n[12];
            s.seed = b[2];
            s.ignited = b[3] != 0;   // settled below
            fresh.push_back(s);
        }
    }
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
    fledge::ThunderAt<Real> heard{};
    Thunder out;
    out.audible = fledge::lightningThunder(heard, s.from, s.to, listener, s.power, soundSpeed, ticksPerSecond);
    out.distanceMeters = heard.distance;
    if (!out.audible) return out;
    out.arrivesTick = s.tick + std::uint64_t(heard.ticks[0]);
    out.lastsTicks = std::uint32_t(heard.ticks[1]);
    out.loudness = heard.loudness;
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

inline LightningBolt lightningBolt(const LightningStrike& s) {
    std::array<Real, 211> numbers;
    LightningBolt out;
    out.branchCount = std::uint32_t(fledge::lightningBolt(std::span(numbers), s.from, s.to, s.seed));
    const auto point = [&](std::size_t at) { return Vec3{numbers[at], numbers[at + 1], numbers[at + 2]}; };
    for (std::size_t i = 0; i < out.trunk.size(); ++i) out.trunk[i] = point(3 * i);
    for (std::size_t b = 0; b < out.branches.size(); ++b) {
        const std::size_t at = 99 + 28 * b;
        for (std::size_t i = 0; i < 9; ++i) out.branches[b].points[i] = point(at + 3 * i);
        out.branches[b].power = numbers[at + 27];
    }
    return out;
}

} // namespace nemi::physis
