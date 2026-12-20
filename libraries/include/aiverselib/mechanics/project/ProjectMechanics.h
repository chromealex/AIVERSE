#pragma once
#include "engine/game/GameCore.h"
#include "engine/game/NativeSystem.h"
#include "engine/mechanics/MechanicDocument.h"
#include "PhysicsBindings.h"
#include "RulesBindings.h"
#include "TimeBindings.h"

namespace aiverse::lib::mechanics::authoring {

// GPU-TWIN: exempt — load-time document decoding and ECS schema registration.
// SIMD: exempt — sparse component properties, no per-tick evaluation here.
// Resolve the entire document before any installer writes to the world.
// An omitted field inherits its declared default. Unrelated map data stays with its owner.
inline std::vector<Binding> readBindings(const World& world,const Json& map,
                                         std::span<const Entity> placed) {
    std::vector<Binding> bindings;
    const auto& entities=map["entities"].items();
    for (size_t i=0;i<entities.size();++i) {
        const auto& components=entities[i]["components"];
        if (components.isNull()) continue;
        if (!components.isObject())
            throw std::invalid_argument("Invalid components at entity "+std::to_string(i));
        for (auto group : groups) for (const auto& spec : group) {
            if (!components.has(spec.id)) continue;
            if (i>=placed.size() || !world.alive(placed[i]))
                throw std::invalid_argument(std::string(spec.title)+" requires a live entity at index "+std::to_string(i));
            bindings.push_back({placed[i],&spec,readConfig(spec,components[spec.id])});
        }
    }
    return bindings;
}

struct ProjectMechanics {
    static void setup(Simulation& sim,const Json& config) {
        if (!config.isObject() || config.size())
            throw std::invalid_argument("Configure project_mechanics on map entities");
        const auto& host=game::hostOf(sim);
        const auto bindings=readBindings(sim.world(),host.matchMap(),game::mapPlaced(sim.world()));
        if (bindings.empty()) return;
        installTime(sim,bindings);
        installPhysics(sim,bindings);
        installRules(sim,bindings);
    }
};
inline std::unique_ptr<game::NativeModule> createProjectMechanics() {
    return game::NativeSystem::installer<ProjectMechanics>();
}
} // namespace aiverse::lib::mechanics::authoring
