// Map section "ground" (engine/world/ground, docs/soft-ground.md): units of a match leave tracks in snow, mud and sand. The load of a type
// comes from "loads"; other units on the ground walk on two feet with 80 kg.
#include "engine/game/GroundMap.h"
#include "engine/game/GameCore.h"
#include "engine/world/ground/GroundEcs.h"
#include <vector>

namespace aiverse::game {

void setupGround(Simulation& sim, GameCore& core, const Json& map) {
    if (map["ground"].isNull()) return;                        // nothing registered: other maps keep saves and checksums
    auto scene = ground::parseGround(map["ground"]);
    std::vector<ground::GroundLoad> loads;
    for (const auto& type : core.rules().types) {
        ground::GroundLoad l;
        if (type.layer != kLayerGround || !(type.speed > Real{})) l.kind = ground::GroundLoad::None;
        if (const auto it = scene.loads.find(type.name); it != scene.loads.end()) { l = it->second; scene.loads.erase(it); }
        loads.push_back(l);
    }
    if (!scene.loads.empty()) throw std::runtime_error("ground.loads: unknown type '" + scene.loads.begin()->first + "'");
    sim.addSystem(SystemAccess::named("ground.walkers").read<Unit, Transform>().write<ground::GroundWalker>().stage("ground.walkers"), [loads](Simulation& s) {
        World& world = s.world();
        std::vector<std::pair<Entity, uint16_t>> fresh;
        static_cast<const World&>(world).eachExistingConst<Unit>([&](Entity e, const Unit& u) { if (!static_cast<const World&>(world).tryGetConst<ground::GroundWalker>(e)) fresh.push_back({e, u.type}); });
        for (const auto& [e, type] : fresh) world.add<ground::GroundWalker>(e, ground::GroundWalker{.load = loads[type]});
    });
    ground::installGround(sim);
    ground::spawnGround(sim, scene);
}

} // namespace aiverse::game
