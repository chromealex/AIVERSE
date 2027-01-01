#include "Lab.h"
#include <nemilib/mechanics/PhysicalCommon.h>
#include <nemilib/mechanics/portals-rewind/Palimpsest.h>
#include <cmath>

namespace lab {
namespace {
using namespace lib::mechanics;
struct Bridge {
    world::SpatialWorld space{};
    nav::NavLink link{4, {0_fx, 4_fx, 1_fx}, {6_fx, 4_fx, 1_fx}};
    uint64_t generation{};
    int64_t claim{};
    bool restored{};
};
StructurePiece deck() {
    StructurePiece part;
    part.id = 3;
    part.box = {{Real::fromRatio(-1,2), 3_fx, {}}, {Real::fromRatio(13,2), 4_fx, 2_fx}};
    return part;
}
StructureConfig rules() {
    StructureConfig config;
    config.debrisLifetime = UINT32_MAX;
    return config;
}
void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto id = w.create();
    auto& bridge = w.add<Bridge>(id);
    auto& state = w.add<StructureState>(id);
    for (int i = 0; i < 2; ++i) {
        StructurePiece pier;
        pier.id = i + 1;
        pier.anchored = true;
        const auto x = i ? 6_fx : -1_fx;
        pier.box = {{x, {}, {}}, {x + 1_fx, 3_fx, 2_fx}};
        addPiece(state, pier);
        bridge.space.add({uint32_t(pier.id), pier.box});
    }
    addPiece(state, deck());
    bridge.space.add({3, deck().box});
    bridge.generation = bridge.space.colliderGeneration(3);
    w.add<PalimpsestHistory>(id, PalimpsestHistory{id, 3, 3600}).record(w, id, 0);
    sim.setCommandAccess(SystemAccess::named("lab.bridge").write<Bridge, StructureState>()
        .read<PalimpsestHistory>().hasOrderedEffects());
    sim.addSystem(SystemAccess::named("lab.debris").write<StructureState>().stage("motion"),
        [](Simulation& current) {
            current.world().eachExisting<StructureState>([&](Entity, StructureState& state) {
                const auto tick = current.tick() + 1;
                if (!state.debris.empty() && state.lastTick < tick)
                    (void)stepStructure(rules(), state, tick, current.dt(), {});
            });
        });
}
void act(Simulation& sim, int action) {
    auto& w = sim.world();
    w.eachExisting<Bridge>([&](Entity id, Bridge& bridge) {
        auto& state = w.get<StructureState>(id);
        if (!action) {
            if (!bridge.link.enabled || bridge.space.colliderGeneration(3) != bridge.generation) return;
            StructureDamage hit{1, {3_fx, Real::fromRatio(7,2), 1_fx},
                                Real::fromRatio(1,4), 200, {}};
            auto staged = state;
            const auto report = stepStructure(rules(), staged, sim.tick()+1,
                                              sim.dt(), std::span(&hit, 1));
            if (!report || report->spawned.size() != 1 ||
                !bridge.space.removeIfGeneration(3, bridge.generation)) return;
            state = std::move(staged);
            bridge.claim = report->spawned.front().id;
            bridge.link.enabled = false;
            bridge.restored = false;
            return;
        }
        const PalimpsestRequest request{id, 0, 3, bridge.claim, bridge.space.mutationVersion()};
        const auto result = confirmPalimpsestRestore<WorldCollision>(w, bridge.space, request,
            deck(), rules(), 3, bridge.link, [](const World& world, Entity owner, const DebrisBody& b) {
                const auto* part = world.tryGetConst<Bridge>(owner);
                return part && part->claim == b.id;
            });
        if (result.allowed()) {
            bridge.generation = bridge.space.colliderGeneration(3);
            bridge.claim = 0;
            bridge.restored = true;
        }
    });
}
std::string status(const World& world, bool ru) {
    Text text{"Мост цел. Снимок сохранён", "Bridge intact. Snapshot saved"};
    world.eachExistingConst<Bridge>([&](Entity, const Bridge& bridge) {
        if (!bridge.link.enabled) text = {"Пролёт упал. Маршрут закрыт", "Deck collapsed. Route closed"};
        if (bridge.restored) text = {"Пролёт восстановлен. Путь открыт", "Deck restored. Route open"};
    });
    return text.get(ru);
}
void draw(const World& world, Set& s) {
    world.eachExistingConst<Bridge>([&](Entity id, const Bridge& bridge) {
        const auto& debris = world.tryGetConst<StructureState>(id)->debris;
        const float top = bridge.link.enabled || debris.empty() ? 4.f : 1 + num(debris.begin()->second.box.min.y);
        s.add(nemi_demos_lab_palimpsest(s.seconds, bridge.link.enabled, top));
    });
}
} // namespace
const Exhibit palimpsest{"palimpsest", {"История моста","Bridge history"},
    {"Обрушьте пролёт и верните его из снимка. Течение реки не повернёт вспять.",
     "Drop the deck and restore it from a snapshot. The river keeps flowing."},
    {"Обрушить мост","Break bridge"},{"Вернуть пролёт","Restore deck"},setup,act,status,draw};
} // namespace lab
