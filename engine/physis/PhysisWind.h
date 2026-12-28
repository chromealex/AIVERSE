// PHYSIS Stage 8: deterministic, game-independent 3D wind sampling (no renderer/Box3D).
// Wind is velocity in m/s; X/Z ground plane, Y up. Full ECS ownership.
#pragma once
#include "PhysisEnvironment.h"

namespace nemi::physis {

// Local additive wind volume. A zero duration means it is active indefinitely.
// Gusts use quantized tick/sample cells and seeded integer mixing, never wall time.
struct WindZone {
    Vec3 center{};
    Real radiusMeters = Real::fromInt(100);
    Vec3 velocity{};                   // m/s
    Real gustAmplitude{};             // m/s, symmetric per axis
    std::uint64_t seed = 1;
    std::uint64_t startTick = 0;
    std::uint32_t durationTicks = 0;
    std::uint32_t gustPeriodTicks = 8;
};

// A simple isotropic shelter/obstacle modifier, not a CFD pressure solver.
// Only the queried wind vector is attenuated; authoritative weather is unchanged.
struct WindShelter {
    Vec3 center{};
    Real radiusMeters = Real::fromInt(20);
    Real attenuation = Real::fromRatio(1, 2); // 0 unchanged, 1 fully blocked
};

inline bool windActive(std::uint64_t tick, std::uint64_t start,
                       std::uint32_t duration) {
    return tick >= start && (duration == 0 || tick - start < duration);
}

// 1 in the middle, straight down to 0 at the radius.
inline Real radialWeight(Vec3 delta, Real radius) { return fledge::windWeight(delta, radius); }

// The wind fields of a world as the lists of numbers that winds.fdg reads. Built once for any number of points of one tick.
struct WindRows {
    std::vector<Real> zones, shelters, storms;
    std::vector<std::uint64_t> bits;
    std::vector<std::int32_t> words;
    std::uint64_t seed = 1, tick = 0;

    void add(const WindZone& zone) {
        if (!windActive(tick, zone.startTick, zone.durationTicks)) return;
        zones.insert(zones.end(), {zone.center.x, zone.center.y, zone.center.z, zone.radiusMeters,
                                   zone.velocity.x, zone.velocity.y, zone.velocity.z, zone.gustAmplitude});
        bits.insert(bits.end(), {zone.seed, zone.startTick, zone.gustPeriodTicks});
    }
    void add(const WindShelter& shelter) {
        shelters.insert(shelters.end(), {shelter.center.x, shelter.center.y, shelter.center.z, shelter.radiusMeters, shelter.attenuation});
    }
    fledge::WindFields<Real> fields() const { return {zones, bits, shelters, storms, words, {seed, tick}}; }
};

inline WindRows emptyWindRows(const World& world, std::uint64_t tick) {
    WindRows rows;
    if (const auto* state = world.resourceConst<State>()) rows.seed = state->settings.seed;
    rows.tick = tick;
    return rows;
}

// Optional additional velocity from zones/gusts, without PHYSIS climate base.
template<class ZoneVisitor>
inline Vec3 localWindAtWith(const World& world, Vec3 position,
                            std::uint64_t tick, ZoneVisitor&& visitZones) {
    WindRows rows = emptyWindRows(world, tick);
    visitZones([&](Entity, const WindZone& zone) { rows.add(zone); });
    Vec3 out{};
    fledge::localWinds<Real>(rows.fields(), std::span(&position, 1), std::span(&out, 1));
    return out;
}

inline Vec3 localWindAt(const World& world, Vec3 position, std::uint64_t tick) {
    return localWindAtWith(world, position, tick, [&](auto&& callback) {
        world.eachExistingConst<WindZone>(callback);
    });
}

// The wind of the climate cell at a point.
inline Vec3 cellWindAt(const World& world, Vec3 position) {
    const auto* atmosphere = world.tryGetConst<Atmosphere>(cellAtPosition(world, position));
    return atmosphere ? Vec3{atmosphere->wind.x, Real{}, atmosphere->wind.y} : Vec3{};
}

// Canonical read-only wind field consumed by physics, foliage, particles,
// ballistics and camera/audio adapters. No consumer modifies ECS weather.
template<class ZoneVisitor, class ShelterVisitor>
inline Vec3 windAtWith(const World& world, Vec3 position,
                       ZoneVisitor&& visitZones, ShelterVisitor&& visitShelters) {
    const auto* state = world.resourceConst<State>();
    if (!state) return Vec3{};
    WindRows rows = emptyWindRows(world, state->tick);
    visitZones([&](Entity, const WindZone& zone) { rows.add(zone); });
    visitShelters([&](Entity, const WindShelter& shelter) { rows.add(shelter); });
    const Vec3 base = cellWindAt(world, position);
    Vec3 out{};
    fledge::plainWinds<Real>(rows.fields(), std::span(&base, 1), std::span(&position, 1), std::span(&out, 1));
    return out;
}

inline Vec3 windAt(const World& world, Vec3 position) {
    return windAtWith(world, position,
        [&](auto&& callback) { world.eachExistingConst<WindZone>(callback); },
        [&](auto&& callback) { world.eachExistingConst<WindShelter>(callback); });
}

} // namespace nemi::physis
