// PHYSIS Stage 10: storms as deterministic ECS events and atmospheric forcing.
// Simplified authored vortex/cyclone model; not a mesoscale CFD weather solver.
#pragma once
#include "PhysisGravity.h"
#include "PhysisDisasters.h"
#include <cstdint>

namespace nemi::physis {

// MeasuredHurricane: the ring wind falls off as real hurricanes do (Holland 1980)
// instead of linearly to the rim, and the eye is dry. eyeRadiusMeters is the
// radius of the fiercest wind for every kind.
enum class StormKind : std::uint8_t { Hurricane = 0, Tornado = 1, MeasuredHurricane = 2 };

struct StormEvent {
    // The numbers come first, in the order of tornado.fdg.
    Vec3 center{};                   // Fixed world metres
    Vec3 driftPerTick{};             // Fixed metres per committed climate tick
    Real eyeRadiusMeters = Real::fromInt(200);
    Real outerRadiusMeters = Real::fromInt(2000);
    Real heightMeters = Real::fromInt(5000);
    Real tangentialWind = Real::fromInt(35); // m/s at peak ring
    Real radialInflow = Real::fromInt(2);    // m/s toward core
    Real updraft = Real::fromInt(5);        // m/s in core
    Real precipitationBoost = Real::fromRatio(1, 3); // normalized 0..1
    Real pressureDrop = Real::fromInt(30);  // positive hPa decrease
    std::uint64_t startTick = 0;
    std::uint32_t durationTicks = 0;         // zero = indefinite
    StormKind kind = StormKind::Hurricane;
    bool clockwise = false;
    bool enabled = true;
};

struct StormInfluence {
    Vec3 wind{};                // physical velocity: X/Z wind, Y updraft
    Real precipitationBoost{};
    Real pressureOffset{};
};

inline bool stormActive(const StormEvent& event, std::uint64_t tick) {
    return event.enabled && windActive(tick, event.startTick,
                                       event.durationTicks);
}

// The storm as the numbers of winds.fdg.
inline void addStorm(WindRows& rows, const StormEvent& e) {
    if (!stormActive(e, rows.tick)) return;
    rows.storms.insert(rows.storms.end(), {e.center.x, e.center.y, e.center.z, e.eyeRadiusMeters, e.outerRadiusMeters, e.heightMeters,
                                           e.tangentialWind, e.radialInflow, e.updraft, e.precipitationBoost, e.pressureDrop});
    rows.words.insert(rows.words.end(), {std::int32_t(e.kind), e.clockwise ? 1 : 0});
}

inline StormInfluence stormContribution(const StormEvent& event,
                                         Vec3 position,
                                         std::uint64_t tick) {
    WindRows rows;
    rows.tick = tick;
    addStorm(rows, event);
    if (rows.storms.empty()) return {};
    const auto out = fledge::stormAt<Real>(rows.storms, rows.words, position);
    return {out.wind, out.rain, out.pressure};
}

// Read-only physical wind contribution; storms do not modify WindZone or physics.
template<class StormVisitor>
inline StormInfluence stormsAtWith(const World& world, Vec3 position,
                                   std::uint64_t tick, StormVisitor&& visitStorms) {
    (void)world; // visitor supplies candidates; keeping World mirrors reference API.
    WindRows rows;
    rows.tick = tick;
    visitStorms([&](Entity, const StormEvent& event) { addStorm(rows, event); });
    if (rows.storms.empty()) return {};
    const auto out = fledge::stormsAt<Real>(rows.storms, rows.words, position);
    return {out.wind, out.rain, out.pressure};
}

inline StormInfluence stormsAt(const World& world, Vec3 position,
                               std::uint64_t tick) {
    return stormsAtWith(world, position, tick,
        [&](auto&& callback) { world.eachExistingConst<StormEvent>(callback); });
}

// All wind fields of the world in this tick: zones, shelters and storms.
inline WindRows windRows(const World& world) {
    const auto* state = world.resourceConst<State>();
    WindRows rows = emptyWindRows(world, state ? state->tick : 0);
    if (!state) return rows;
    world.eachExistingConst<WindZone>([&](Entity, const WindZone& zone) { rows.add(zone); });
    world.eachExistingConst<WindShelter>([&](Entity, const WindShelter& shelter) { rows.add(shelter); });
    world.eachExistingConst<StormEvent>([&](Entity, const StormEvent& event) { addStorm(rows, event); });
    return rows;
}

// The full wind at many points; still air without PHYSIS.
inline void windsWithStorms(const World& world, const WindRows& rows, std::span<const Vec3> places, std::span<Vec3> out) {
    std::fill(out.begin(), out.end(), Vec3{});
    if (!world.resourceConst<State>()) return;
    std::array<Vec3, kCellBlock> base;
    for (std::size_t from = 0; from < places.size(); from += kCellBlock) {
        const auto some = places.subspan(from, std::min(kCellBlock, places.size() - from));
        for (std::size_t i = 0; i < some.size(); ++i) base[i] = cellWindAt(world, some[i]);
        fledge::fullWinds<Real>(rows.fields(), std::span<const Vec3>(base).first(some.size()), some, out.subspan(from, some.size()));
    }
}

inline Vec3 windWithStormsAt(const World& world, const WindRows& rows, Vec3 position) {
    Vec3 out{};
    windsWithStorms(world, rows, std::span(&position, 1), std::span(&out, 1));
    return out;
}
inline Vec3 windWithStormsAt(const World& world, Vec3 position) { return windWithStormsAt(world, windRows(world), position); }

// The middles of cells on their ground, in metres.
inline void cellMiddles(const World& world, const ForcedCells& cells, std::span<Vec3> out) {
    const auto* state = world.resourceConst<State>();
    const auto side = std::int64_t(state ? state->settings.cellSizeMeters : 0);
    // Fixed::fromInt converts to raw; prevent signed overflow on invalid maps.
    constexpr std::int64_t kMaxMetres =
        (std::numeric_limits<std::int64_t>::max() / kQ16One) / 2;
    const auto middle = [&](std::int32_t at) { return Real::fromInt(std::clamp(std::int64_t(at) * side + side / 2, -kMaxMetres, kMaxMetres)); };
    for (std::size_t i = 0; i < cells.cells.size(); ++i)
        out[i] = {middle(cells.cells[i].x), cells.cells[i].elevation, middle(cells.cells[i].z)};
}

// What the storms add to the climate of cells. Their wind is added by windWithStormsAt,
// not also to the slowly relaxing climate wind.
inline void stormForcing(const World& world, const WindRows& rows, const ForcedCells& cells, std::span<Forcing> out) {
    const auto* state = world.resourceConst<State>();
    if (!state || rows.storms.empty()) return;
    std::array<Vec3, kCellBlock> places;
    cellMiddles(world, cells, places);
    fledge::pushStorms<Real>(physisNumbers(out.data(), out.size()), rows.storms, rows.words, std::span<const Vec3>(places).first(out.size()));
}

// Moves tracks once after climate has consumed their previous-tick positions.
inline void advanceStormTracks(World& world, std::uint64_t processedTick) {
    world.eachExisting<StormEvent>([&](Entity, StormEvent& event) {
        if (stormActive(event, processedTick))
            event.center = event.center + event.driftPerTick;
    });
}

// Single climate tick, including pressure/rain from storms, no physics step.
inline void advanceEnvironmentWithStorms(World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    const auto tick = state->tick;
    const auto storms = windRows(world);
    advanceClimateWithSurfaceAndForcing(world,
        [&](const Cell& cell) {
            return materialParametersAt(static_cast<const World&>(world), cell);
        },
        [&](const ForcedCells& cells, std::span<Forcing> more) {
            stormForcing(static_cast<const World&>(world), storms, cells, more);
        });
    advanceStormTracks(world, tick);
}

inline void advanceEnvironmentWithStormsAndDisasters(
    World& world, FloodMode mode = FloodMode::LocalShallow) {
    if (mode != FloodMode::LocalShallow && mode != FloodMode::ExternalAuthority)
        throw std::invalid_argument("invalid PHYSIS flood authority");
    advanceEnvironmentWithStorms(world);
    advanceDisasters(world, mode);
}

} // namespace nemi::physis
