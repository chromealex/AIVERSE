// PHYSIS Stage 4: optional deterministic wildfire / shallow flood / quake layer.
// Generic spatial ECS state. No game, renderer, or platform dependencies.
#pragma once
#include "PhysisEnvironment.h"
#include <array>
#include <algorithm>

namespace nemi::physis {

struct HazardCell {
    Real fuel = Real::fromInt(1); // remaining flammable fuel, normalized
    Real fire{};                   // local fire intensity, normalized
    Real waterDepth{};             // metres above terrain (shallow approximation)
    Real quake{};                  // instantaneous normalized ground-shaking intensity
};

// Select exactly one water authority per world. When NEREID (or any external
// water service) is authoritative, PHYSIS retains fire/quake but does not
// advance its standalone shallow-water approximation.
enum class FloodMode : std::uint8_t { LocalShallow = 0, ExternalAuthority = 1 };

struct DisasterConfig {
    Real fireSpreadRate = Real::fromRatio(1, 16);
    Real fireGrowthRate = Real::fromRatio(1, 64);
    Real fuelConsumptionRate = Real::fromRatio(1, 128);
    Real rainSuppressionRate = Real::fromRatio(1, 8);
    Real wetnessSuppressionRate = Real::fromRatio(1, 64);
    Real rainInflowRate = Real::fromRatio(1, 64); // metres per normalized rain tick
    Real waterFlowFraction = Real::fromRatio(1, 4);
    Real evaporationRate{}; // metres / tick; explicit zero by default
};

// Disasters own their fixed-tick guard in a world resource for rollback.
struct DisasterState {
    DisasterConfig config{};
    std::uint64_t lastProcessedTick = 0;
};

// A generic timed, spatial event. Consumers decide whether to shake a camera,
// stress a building or produce audiovisual FX; PHYSIS doesn't access them.
struct QuakeEvent {
    std::int32_t centerX = 0;
    std::int32_t centerZ = 0;
    Real radiusCells = Real::fromInt(8);
    Real magnitude = Real::fromInt(1);
    std::uint64_t startTick = 1;
    std::uint32_t durationTicks = 30;
};

inline void initializeDisasters(World& world, DisasterConfig config = {}) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS required before disasters");
    if (world.resourceConst<DisasterState>())
        throw std::logic_error("PHYSIS disasters already initialized");
    if (config.fireSpreadRate < Real{} || config.fireGrowthRate < Real{} ||
        config.fuelConsumptionRate < Real{} || config.rainSuppressionRate < Real{} ||
        config.wetnessSuppressionRate < Real{} || config.rainInflowRate < Real{} ||
        config.waterFlowFraction < Real{} ||
        config.waterFlowFraction > Real::fromInt(1) ||
        config.evaporationRate < Real{})
        throw std::invalid_argument("negative/invalid PHYSIS disaster coefficients");
    for (Entity entity : state->cells)
        if (world.alive(entity) && !world.has<HazardCell>(entity))
            world.add<HazardCell>(entity, HazardCell{});
    world.setResource<DisasterState>(DisasterState{config, state->tick});
}

inline bool ignite(World& world, std::int32_t x, std::int32_t z,
                   Real strength = Real::fromInt(1)) {
    if (!world.resourceConst<DisasterState>()) return false;
    auto* hazard = world.tryGet<HazardCell>(cellAt(world, x, z));
    if (!hazard || hazard->fuel <= Real{}) return false;
    hazard->fire = fxClamp(fxMax(hazard->fire, strength), Real{}, Real::fromInt(1));
    return true;
}

inline bool hazardAt(const World& world, std::int32_t x, std::int32_t z,
                     HazardCell& output) {
    const auto* hazard = world.tryGetConst<HazardCell>(cellAt(world, x, z));
    if (!hazard) return false;
    output = *hazard;
    return true;
}

inline void advanceDisasters(World& world,
                             FloodMode floodMode = FloodMode::LocalShallow) {
    if (floodMode != FloodMode::LocalShallow && floodMode != FloodMode::ExternalAuthority)
        throw std::invalid_argument("invalid PHYSIS flood authority");
    const auto* climate = world.resourceConst<State>();
    auto* disaster = world.resource<DisasterState>();
    if (!climate || !disaster) throw std::logic_error("PHYSIS disasters not initialized");
    // The atmosphere / surface update must have committed exactly one tick.
    if (climate->tick != disaster->lastProcessedTick + 1)
        throw std::logic_error("PHYSIS disaster step must follow one climate tick");
    const auto config = disaster->config;
    const std::int32_t width = climate->settings.width;
    const std::int32_t height = climate->settings.height;
    const std::size_t count = climate->cells.size();
    static_assert(sizeof(HazardCell) == 4 * sizeof(Real) && sizeof(DisasterConfig) == 8 * sizeof(Real));
    if (count != std::size_t(width) * std::size_t(height)) throw std::logic_error("PHYSIS disasters: invalid grid");
    std::vector<HazardCell> old(count), next(count);
    // Flood transfer is recorded per SOURCE cell and direction, then gathered
    // per RECEIVING cell, so parallel lanes never write a neighbour's slot.
    std::vector<std::int64_t> outflow(4 * count);
    std::vector<std::int32_t> at(2 * count);
    std::vector<Real> ground(count);
    std::vector<Atmosphere> air(count);
    std::vector<Surface> surfaces(count);
    // Streaming (PhysisStreaming.h): dormant cells keep their hazard state and
    // are walls for flood transfer; active cells still read their frozen fire.
    std::vector<std::uint8_t> live(count);

    // Read phase: snapshot each component once; subsequent work cannot observe
    // writes from this same disaster step.
    const World& view = world;
    const auto* mask = view.resourceConst<ActiveChunks>();
    forEachCellRange(count, [&](std::size_t begin, std::size_t end) {
        for (std::size_t i = begin; i < end; ++i) {
            const Entity entity = climate->cells[i];
            if (const auto* value = view.tryGetConst<HazardCell>(entity)) old[i] = *value;
            if (const auto* value = view.tryGetConst<Cell>(entity)) { at[2 * i] = value->x; at[2 * i + 1] = value->z; ground[i] = value->elevation; }
            if (const auto* value = view.tryGetConst<Atmosphere>(entity)) air[i] = *value;
            if (const auto* value = view.tryGetConst<Surface>(entity)) surfaces[i] = *value;
            live[i] = cellSimulated(mask, width, i);
        }
    });
    std::vector<std::int32_t> centres;
    std::vector<Real> quakes;
    view.eachExistingConst<QuakeEvent>([&](Entity, const QuakeEvent& event) {
        if (climate->tick < event.startTick || climate->tick - event.startTick >= event.durationTicks) return;
        centres.insert(centres.end(), {event.centerX, event.centerZ});
        quakes.insert(quakes.end(), {event.radiusCells, event.magnitude});
    });
    const fledge::DisasterGrid<Real> grid{{width, height, floodMode == FloodMode::LocalShallow ? 1 : 0}, at, ground,
        physisNumbers(std::as_const(air).data(), count), physisNumbers(std::as_const(surfaces).data(), count), live,
        physisNumbers(std::as_const(old).data(), count), physisNumbers(&config, 1), physisNumbers(next.data(), count), outflow};
    forEachCellRange(count, [&](std::size_t begin, std::size_t end) {
        fledge::stepDisasters<Real>(grid, centres, quakes, climate->settings.seed, climate->tick, begin, end);
    });
    // Commit phase. Read-only clients never see any partially propagated fire or
    // water depth during the computation of the next disaster state.
    // ExternalAuthority clears the local flood: NEREID owns water level/depth via its own ECS.
    if (cellPassIsParallel(count)) world.prepareExistingWrite<HazardCell>();
    forEachCellRange(count, [&](std::size_t begin, std::size_t end) {
        fledge::runFlood<Real>(grid, begin, end);
        for (std::size_t i = begin; i < end; ++i)
            if (live[i])
                if (auto* hazard = world.tryGet<HazardCell>(climate->cells[i])) *hazard = next[i];
    });
    disaster->lastProcessedTick = climate->tick;
}

// Canonical opt-in scheduler for environments with disasters. Exactly one
// climate step and one disaster step; native projects may keep either separate.
inline void advanceEnvironmentWithDisasters(
    World& world, FloodMode floodMode = FloodMode::LocalShallow) {
    // Reject invalid host configuration before advancing authoritative climate.
    if (floodMode != FloodMode::LocalShallow && floodMode != FloodMode::ExternalAuthority)
        throw std::invalid_argument("invalid PHYSIS flood authority");
    advanceEnvironment(world);
    advanceDisasters(world, floodMode);
}

} // namespace nemi::physis
