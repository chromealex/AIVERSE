// PHYSIS Stage 2: data-driven climate zones and migrating atmospheric fronts.
// All authoritative state resides in common ECS components; no rendering or games.
#pragma once
#include "Physis.h"

namespace nemi::physis {

struct ClimateZone {
    Real temperatureOffset{}; // constant regional delta in degrees C
    Real humidityOffset{};    // relative humidity delta [-1..1]
    Real pressureOffset{};    // hPa delta
    Vec2 prevailingWind{};     // m/s, x/z
    Real seasonTemperatureAmplitude = Real::fromInt(10);
    Real seasonHumidityAmplitude = Real::fromRatio(1, 10);
    std::uint32_t yearTicks = 24000; // full period in host's fixed ticks
    std::uint32_t phaseTicks = 0;    // biome offset, not wall time
};

struct WeatherFront {
    Vec2 center{};     // grid coordinates (can be fractional)
    Vec2 velocity{};   // grid cells per tick
    Real radiusCells = Real::fromInt(8); // Manhattan radius
    Real temperatureDelta{};
    Real humidityDelta{};
    Real pressureDelta{};
    Vec2 windDelta{};
    Real precipitationBoost{};
};

// Pure periodic triangle: winter=-1 at t=0, summer=+1 at t=yearTicks/2.
// No sin() and no floating point; stable across CPUs and replay.
inline Real seasonSignal(std::uint64_t tick, const ClimateZone& zone) {
    return fledge::climateSeason<Real>(tick, zone.yearTicks, zone.phaseTicks);
}

inline std::vector<WeatherFront> weatherFronts(const World& world) {
    std::vector<WeatherFront> fronts;
    world.eachExistingConst<WeatherFront>([&](Entity, const WeatherFront& front) { fronts.push_back(front); });
    return fronts;
}

// What the climate zones of the cells and the fronts add to the air.
inline void climateForcing(const World& world, const ForcedCells& cells, std::span<const WeatherFront> fronts, std::span<Forcing> out) {
    static_assert(sizeof(WeatherFront) == 11 * sizeof(Real));
    std::array<Real, 7 * kCellBlock> zones{};
    std::array<std::int64_t, 2 * kCellBlock> years;
    const std::size_t many = cells.cells.size();
    for (std::size_t i = 0; i < many; ++i) {
        const auto* zone = world.tryGetConst<ClimateZone>(cellAt(world, cells.cells[i].x, cells.cells[i].z));
        years[2 * i] = zone ? std::int64_t(zone->yearTicks) : -1;
        years[2 * i + 1] = zone ? std::int64_t(zone->phaseTicks) : 0;
        if (!zone) continue;
        const Real numbers[7] = {zone->temperatureOffset, zone->humidityOffset, zone->pressureOffset, zone->prevailingWind.x,
                                 zone->prevailingWind.y, zone->seasonTemperatureAmplitude, zone->seasonHumidityAmplitude};
        std::copy_n(numbers, 7, &zones[7 * i]);
    }
    fledge::climateForces(physisNumbers(out.data(), many), cells.at, std::span<const Real>(zones).first(7 * many),
                          std::span<const std::int64_t>(years).first(2 * many), physisNumbers(fronts.data(), fronts.size()), cells.tick);
}

// extraForcing(ForcedCells, span<Forcing>) writes what else acts on the air of the cells.
template<class SurfaceProvider, class ExtraForcingProvider>
inline void advanceClimateWithSurfaceAndForcing(World& world,
                                                 SurfaceProvider&& surfaceProvider,
                                                 ExtraForcingProvider&& extraForcing) {
    // Exactly one atmosphere/surface pass. Fronts move only after all cells
    // have seen them at the same place.
    const auto fronts = weatherFronts(world);
    advanceWith(world, [&](const ForcedCells& cells, std::span<Forcing> base, std::span<Forcing> more) {
        climateForcing(static_cast<const World&>(world), cells, fronts, base);
        extraForcing(cells, more);
    }, surfaceProvider);
    world.eachExisting<WeatherFront>([](Entity, WeatherFront& front) {
        front.center += front.velocity;
    });
}

template<class SurfaceProvider>
inline void advanceClimateWithSurface(World& world, SurfaceProvider&& surfaceProvider) {
    advanceClimateWithSurfaceAndForcing(world, surfaceProvider,
        [](const ForcedCells&, std::span<Forcing>) {});
}

inline void advanceClimate(World& world) {
    advanceClimateWithSurface(world, [](const Cell&) { return SurfaceParameters{}; });
}

} // namespace nemi::physis
