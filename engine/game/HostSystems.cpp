// GameCore picks the actor or voxel systems from the project's data (HostSystems.h). The grid systems run beside them
// in the same match when the data has grid content too (GameCore::gridContent, docs/no-genre-split-audit.md).
#include "GameCore.h"
#include <stdexcept>
#if defined(AIVERSE_GAME_NO_ACTOR_SYSTEMS)
namespace aiverse::actor { class ActorHost; }
#else
#include "../actor/ActorModule.h"
#endif

namespace aiverse::game {
namespace {
std::vector<HostSystemsKind>& hostKinds() { static std::vector<HostSystemsKind> k; return k; }
}

void registerHostSystems(HostSystemsKind kind) {
    auto& k = hostKinds();
    for (auto& existing : k)
        if (existing.name == kind.name) { existing = std::move(kind); return; }
    k.push_back(std::move(kind));
}

std::vector<std::string> hostSystemsNames() {
    std::vector<std::string> names;
    for (const auto& k : hostKinds()) names.push_back(k.name);
    return names;
}

uint32_t GameCore::matchTickRate(const Json& rules, const Json& map) {
#if !defined(AIVERSE_GAME_NO_ACTOR_SYSTEMS)
    if (worldSpaceMap(map)) return actor::readConfig(rules).tickRate;
#endif
    (void)rules; (void)map;
    return SimConfig{}.tickRate;
}

std::shared_ptr<HostSystems> GameCore::makeHostSystems(const Json& rules, const Json& map) {
    if (worldSpaceMap(map)) {
#if defined(AIVERSE_GAME_NO_ACTOR_SYSTEMS)
        throw std::runtime_error("World-space actor systems are not in this build; add actor-systems to packaging.engineModules");
#else
        return HostSystems::bind<actor::ActorHost>();
#endif
    }
    for (const auto& k : hostKinds())
        if (k.wants && k.create && k.wants(rules, map)) return k.create();
    return nullptr;
}
}

namespace aiverse::actor {
ActorHost* tryHost(Simulation& sim) {
#if defined(AIVERSE_GAME_NO_ACTOR_SYSTEMS)
    (void)sim;
    return nullptr;
#else
    auto* core = sim.module().getIf<game::GameCore>();
    return core && core->systems() ? core->systems()->getIf<ActorHost>() : nullptr;
#endif
}
ActorHost& host(Simulation& sim) {
    if (auto* a = tryHost(sim)) return *a;
    throw std::logic_error("actor::host: the simulation does not run a world-space map");
}
const ActorHost& host(const Simulation& sim) { return host(const_cast<Simulation&>(sim)); }
}
