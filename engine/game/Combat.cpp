#include "DeformationCollision.h"
#include "engine/game/fledge/MatchSession.h"
#include "ProjectileEvents.h"
// Combat: target acquisition, weapons (height advantage, misses, squads), projectiles, damage,
// abilities (autocast, auras, buffs, stuns, summons, blink), hero experience, death (bounty, score,
// wrecks, depleted extractors).
#include "Damage.h"
#include "CampaignFight.h"
#include "Internal.h"
#include "engine/core/WorkerPool.h"
#include "engine/mechanics/EcsKinematicProjectileSystems.h"
#include "engine/mechanics/EcsOrderedImpactSystems.h"
#include "engine/mechanics/WeaponCadence.h"
#include "engine/mechanics/MultiTargetSelection.h"
#include <algorithm>
#include <map>
#include <limits>
#include <tuple>

namespace nemi::game {
using namespace detail;

// ================================================================= targeting

// ================================================================= damage

// Damage from game-independent engine hazards (PHYSIS tornadoes call it through GameModule::environmentDamage).
// Units off the map (carried, in cargo) are not reached; invulnerable types (trees) are skipped by dealDamage.
void GameCore::environmentDamage(Simulation& sim, Entity target, Real amount, Entity /*source*/) {
    if (!grid_) return;
    const auto* u = sim.world().tryGetConst<Unit>(target);
    if (!u || u->hp <= Real{} || (u->flags & kUnitOffMap) || amount <= Real{}) return;
    dealDamage(sim, target, amount, kDamagePure, kNullEntity, 0);
}

// Open water for PHYSIS tornadoes (waterspouts, weakening over water): map cells that are water and not ground
// ('~' deep water: 2 m, '=' shallow ford: 0.3 m). World units are map cells (PHYSIS metres in the samples).
Real GameCore::environmentWaterDepth(Simulation& sim, Real x, Real z) {
    const auto* gs = sim.world().resourceConst<GameState>();
    if (!gs || gs->grid.sphere() || gs->grid.flags.empty()) return Real{};
    int cx = 0, cy = 0;
    gs->grid.cellXY(Vec3{x, Real{}, z}, cx, cy);
    if (!gs->grid.inside(cx, cy)) return Real{};
    const uint8_t f = gs->grid.flags[size_t(gs->grid.index(cx, cy))];
    if (!(f & kCellWater)) return Real{};
    return (f & kCellGround) ? Real::fromRatio(3, 10) : Real::fromInt(2);
}

void GameCore::dealDamage(Simulation& sim, Entity target, Real dmg, uint16_t dmgType, Entity source, uint8_t sourceOwner, const WeaponDef* wd) {
    int64_t type = wd ? -2 : -1, at = 0;   // where the weapon stands in the rules
    for (size_t t = 0; wd && type < 0 && t < rules_->types.size(); ++t)
        for (size_t i = 0; i < rules_->types[t].weapons.size(); ++i) if (&rules_->types[t].weapons[i] == wd) { type = int64_t(t); at = int64_t(i); }
    callMatch(sim, MatchCall::DealDamage, MatchArgs().add(target).add(dmg).add(int64_t(dmgType)).add(source).add(int64_t(sourceOwner)).add(type).add(at));
}

// ================================================================= abilities

bool GameCore::canCast(Simulation& sim, Entity caster, int index) const {
    World& w = sim.world();
    auto* u = w.tryGet<Unit>(caster);
    if (!u || u->hp <= Real{} || (u->flags & (kUnitUnderConstruction | kUnitDisabled))) return false;
    const UnitType& t = rules_->types[u->type];
    if (index < 0 || size_t(index) >= t.abilities.size() || index >= 8) return false;
    const AbilityDef& a = rules_->advancedEffects ? abilityFor(sim, caster, index) : t.abilities[size_t(index)];
    if (a.aura) return false;
    if (auto* b = w.tryGet<Buffs>(caster); b && b->stunUntil > sim.tick()) return false;
    if (auto* h = w.tryGet<Hero>(caster); h && h->level < a.requiredLevel) return false;
    if (rules_->heroes.skills && w.has<Hero>(caster) && !skillLearned(sim, caster, index)) return false;
    if (u->energy < a.energyCost) return false;
    auto* st = w.tryGet<AbilityState>(caster);
    if (rules_->advancedEffects) {
        if (statusFlags(sim, caster) & (kStStun | kStSilence)) return false;
        const uint8_t owner = w.get<Owner>(caster).player;
        for (int rq : a.requires_) if (!requirementsMet(sim, owner, {Requirement{(rq & 0x8000) != 0, uint16_t(rq & 0x7FFF)}})) return false;
        if (!canAfford(sim, owner, a.cost)) return false;
        if (st && st->busyUntil > sim.tick()) return false;
        if (st && a.chargesMax > 0) return st->charges[index] > 0;
    }
    if (fieldOpsRules(sim.world()) && !fieldOpsCastReady(sim, caster, index)) return false;   // stockpile charge (FieldOps.cpp)
    return !st || st->readyAt[index] <= sim.tick();
}

void GameCore::castAbility(Simulation& sim, Entity caster, int index, Entity target, Vec3 point) { callMatch(sim, MatchCall::CastAbility, MatchArgs().add(caster).add(int64_t(index)).add(target).add(point)); }

// ================================================================= experience / death

void GameCore::addHeroXp(Simulation& sim, Entity h, Real xp, uint8_t player) { callMatch(sim, MatchCall::AddHeroXp, MatchArgs().add(h).add(xp).add(int64_t(player))); }

} // namespace nemi::game
