// PHYSIS Stage 18 — opt-in generic native GameModule map-configuration loader.
// Authored by any game's editor map; never depends on editor, game-module or Box3D.
#pragma once
#include "PhysisFieldAssets.h"
#include "PhysisRuntimeFields.h"
#include "PhysisFieldInstallMode.h"
#include "PhysisFieldRuntimeState.h"
#include "PhysisTornadoAssets.h"
#include "PhysisWeatherAssets.h"
#include "engine/data/Json.h"
#include <optional>
#include <stdexcept>
#include <string>
#include <cstdint>
#include <limits>

namespace nemi::physis {

std::optional<InstallOptions> optionsFromMap(const Json& map);

// "physis.noFuelOnWater": true — cells whose centre the host reports as open
// water (GameModule::environmentWaterDepth) start without fuel, so lakes and
// rivers do not burn. Applied once at install; off by default.
inline void clearFuelOnWater(Simulation& sim, const Json& physisBlock) {
    const Json& flag = physisBlock["noFuelOnWater"];
    if (flag.isNull()) return;
    if (flag.type() != Json::Type::Bool) throw std::invalid_argument("PHYSIS noFuelOnWater must be boolean");
    if (!flag.boolean()) return;
    const auto* state = sim.world().resourceConst<State>();
    if (!state || !sim.world().resourceConst<DisasterState>()) return;
    const auto cs = std::int64_t(state->settings.cellSizeMeters);
    std::vector<Entity> wet;
    for (const Entity e : state->cells) {
        const auto* c = sim.world().tryGetConst<Cell>(e);
        if (!c) continue;
        const Real x = Real::fromInt(std::int64_t(c->x) * cs) + Real::fromRatio(cs, 2);
        const Real z = Real::fromInt(std::int64_t(c->z) * cs) + Real::fromRatio(cs, 2);
        if (sim.module().environmentWaterDepth(sim, x, z) >= Real::fromRatio(1, 5)) wet.push_back(e);
    }
    for (const Entity e : wet)
        if (auto* hz = sim.world().tryGet<HazardCell>(e)) { hz->fuel = Real{}; hz->fire = Real{}; }
}

// Authored fires: stateless, applied after the tick whose climate tick
// matches (so saves / replays need no extra state). No system when empty.
inline void addIgnitionSystem(Simulation& sim, const std::vector<AuthoredIgnition>& ignitions) {
    if (ignitions.empty()) return;
    sim.addSystem(SystemAccess::named("physis.ignitions")
        .write<HazardCell>()
        .readResource<State, DisasterState>(), [ignitions](Simulation& s) {
        const auto* st = s.world().resourceConst<State>();
        if (!st) return;
        for (const auto& g : ignitions)
            if (g.tick == st->tick) (void)applyIgnition(s.world(), g);
    });
}

// Explicit opt-in from GameModule::setup, before persistence registration seals.
// Returns false if PHYSIS is absent or disabled. Never advances ECS frames.
inline bool installFromMap(Simulation& sim, const Json& map) {
    const auto options = optionsFromMap(map);
    if (!options) return false;
    // Parse/validate all authored field volumes BEFORE mutating/initializing
    // ECS or sealing persistence. No partial setup from malformed map input.
    if (sim.world().resourceConst<State>() ||
        sim.world().resourceConst<AuthoredFieldInstallMode>() ||
        sim.world().resourceConst<RuntimeFieldRegistry>() ||
        sim.world().resourceConst<FieldRuntimeState>())
        throw std::logic_error("PHYSIS authored fields already installed");
    const auto fields = parseFieldAssets(map["physis"], *options);
    const auto tornadoes = parseTornadoes(map["physis"], sim.tickRate());
    const auto ignitions = parseIgnitions(map["physis"], sim.tickRate());
    const auto weather = parseWeather(map["physis"], sim.tickRate());
    if (!ignitions.empty() && !options->enableDisasters)
        throw std::invalid_argument("PHYSIS ignitions require enableDisasters");
    install(sim, *options);
    spawnFieldAssets(sim.world(), fields);
    spawnTornadoes(sim.world(), tornadoes);   // after fields: stable entity order
    if (weather) for (const auto& bank : weather->banks) (void)addWeatherBank(sim.world(), bank.second);
    clearFuelOnWater(sim, map["physis"]);
    addIgnitionSystem(sim, ignitions);
    sim.world().setResource<AuthoredFieldInstallMode>(AuthoredFieldInstallMode{AuthoredFieldMode::Static});
    return true;
}

// Opt-in alternative to installFromMap for projects requiring stable authored
// field identities across snapshots and native ECS save/replay. This changes
// the persistence manifest intentionally; do not switch existing saves silently.
inline bool installTrackedFromMap(Simulation& sim, const Json& map) {
    const auto options = optionsFromMap(map);
    if (!options) return false;
    if (sim.world().resourceConst<State>() ||
        sim.world().resourceConst<AuthoredFieldInstallMode>() ||
        sim.world().resourceConst<RuntimeFieldRegistry>() ||
        sim.world().resourceConst<FieldRuntimeState>())
        throw std::logic_error("PHYSIS authored fields already installed");
    const auto fields = parseFieldAssets(map["physis"], *options);
    const auto tornadoes = parseTornadoes(map["physis"], sim.tickRate());
    const auto ignitions = parseIgnitions(map["physis"], sim.tickRate());
    const auto weather = parseWeather(map["physis"], sim.tickRate());
    if (!ignitions.empty() && !options->enableDisasters)
        throw std::invalid_argument("PHYSIS ignitions require enableDisasters");
    install(sim, *options);
    sim.registerPersistentResource<RuntimeFieldRegistry>(
        "physis.authored_field_registry", 1);
    reconcileTrackedRuntimeFields(sim.world(), fields);
    spawnTornadoes(sim.world(), tornadoes);
    if (weather) for (const auto& bank : weather->banks) (void)addWeatherBank(sim.world(), bank.second);
    clearFuelOnWater(sim, map["physis"]);
    addIgnitionSystem(sim, ignitions);
    sim.world().setResource<AuthoredFieldInstallMode>(AuthoredFieldInstallMode{AuthoredFieldMode::Tracked});
    return true;
}

} // namespace nemi::physis
