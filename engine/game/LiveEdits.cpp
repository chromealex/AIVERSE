// LivePatch object edits for the built-in components of GameCore (engine/sim/LiveEdit.h, docs/livepatch.md
// Stage 31). Every writer validates first and leaves the World unchanged when it refuses. Only fields whose
// direct write keeps the module's derived state consistent are registered; others stay read-only until their
// owner provides a transfer path (Owner.player: supply and per-player bookkeeping; Unit.type: type change).
#include "Internal.h"
#include "engine/sim/LiveEdit.h"

namespace aiverse::game {
namespace {
Vec3 vec(std::span<const int64_t> v) { return {Fixed::fromRaw(v[0]), Fixed::fromRaw(v[1]), Fixed::fromRaw(v[2])}; }
} // namespace

void GameCore::registerLiveEdits(Simulation& sim) {
    // Transform.pos: mobile objects only. Structures own grid footprints (blocking, pathing); moving them needs the
    // construction owner, so they refuse. prevPos follows, so the paused frame shows the edit without a streak.
    sim.registerLiveEditField({"Transform", "pos", "Position", LiveEditValue::Vec3,
        [](Simulation& s, Entity e, std::span<const int64_t> v) {
            World& w = s.world();
            auto* t = w.tryGet<Transform>(e);
            if (!t || w.has<Footprint>(e)) return false;
            const Vec3 p = vec(v);
            t->pos = p; t->prevPos = p;
            return true;
        }});
    sim.registerLiveEditField({"Transform", "yaw", "Yaw (turns)", LiveEditValue::Fixed,
        [](Simulation& s, Entity e, std::span<const int64_t> v) {
            auto* t = s.world().tryGet<Transform>(e);
            if (!t || v[0] < 0 || v[0] >= Fixed::kOne) return false;
            t->yaw = Fixed::fromRaw(v[0]);
            return true;
        }});
    // Unit.hp: (0, MaxHp stat]. Zero is a removal and goes through the Remove op (silent death owner).
    sim.registerLiveEditField({"Unit", "hp", "Health", LiveEditValue::Fixed,
        [this](Simulation& s, Entity e, std::span<const int64_t> v) {
            auto* u = s.world().tryGet<Unit>(e);
            if (!u || v[0] <= 0 || v[0] > stat(s, e, Stat::MaxHp).raw) return false;
            u->hp = Fixed::fromRaw(v[0]);
            return true;
        }});
    sim.registerLiveEditField({"Unit", "energy", "Energy", LiveEditValue::Fixed,
        [this](Simulation& s, Entity e, std::span<const int64_t> v) {
            auto* u = s.world().tryGet<Unit>(e);
            if (!u || u->type >= rules_.types.size() || v[0] < 0 || v[0] > rules_.types[u->type].maxEnergy.raw)
                return false;
            u->energy = Fixed::fromRaw(v[0]);
            return true;
        }});
    sim.registerLiveEditField({"Unit", "facing", "Facing", LiveEditValue::Vec3,
        [](Simulation& s, Entity e, std::span<const int64_t> v) {
            auto* u = s.world().tryGet<Unit>(e);
            if (!u || (v[0] == 0 && v[1] == 0 && v[2] == 0)) return false;
            u->facing = vec(v);
            return true;
        }});
    // Spawn: the normal spawn owner (footprints, surface projection, starting stats) by rules type id.
    sim.registerLiveEditSpawn([this](Simulation& s, const std::string& type, uint8_t owner, Vec3 point) {
        const int index = rules_.findType(type);
        if (index < 0 || size_t(index) >= rules_.types.size()) return kNullEntity;
        return spawn(s, uint16_t(index), owner, point);
    });
    // Remove: a silent death (no death effects, rewards or kill credit) handled by the existing death owner at
    // the next tick, so cargo, garrisons, native kHookDeath and scripts see the normal removal path.
    sim.registerLiveEditRemove([](Simulation& s, Entity e) {
        auto* u = s.world().tryGet<Unit>(e);
        if (!u || u->hp.raw <= 0) return false;
        u->hp = Fixed{};
        u->flags |= kUnitSilent;
        return true;
    });
}

} // namespace aiverse::game
