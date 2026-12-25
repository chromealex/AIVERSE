// Characters among units in a shared match (SharedMatch, engine/sim/HostSystems.h; docs/game-format.md).
//
// Each character has one unit of the type rules actor.unitType with the component CharacterUnit. To the grid it is a
// unit like any other: it gives sight, is acquired, shot at, splashed, healed and killed. It neither moves nor fights
// by itself. The character's health is the authority; the unit's hp is the same value in the type's scale plus
// the fraction of a point that whole health points cannot hold. Per tick:
//   shared.bodies      hp changed since the last tick goes to the characters; GridBody is brought up to date
//   (host systems)     characters move against GridBody and queue GridHits
//   shared.characters  units follow their characters; queued hits go through dealDamage
//   (grid systems)     units see, block and hurt the characters' units
//   shared.damage      hp changed by the grid goes to the characters, before "death" removes units without hp
// GPU-TWIN: exempt — a handful of characters, and results feed the authoritative tick at once.
#include "GameCore.h"
#include "HostSystems.h"
#include "Internal.h"
#include "Mech.h"
#include "Script.h"
#include "SharedMatch.h"
#include "engine/core/FixedMath.h"
#include "engine/sim/HostSystems.h"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <utility>

namespace aiverse::game {
using namespace detail;
namespace {
struct CharacterType { uint16_t type = 0; };   // World resource, setup data

HostSystems& hostSystems(Simulation& sim) { return *hostOf(sim).systems(); }

Real hpOf(int32_t health, const UnitType& t) { return t.maxHp * health / 100; }
int32_t healthOf(Real hp, const UnitType& t) {
    if (hp <= Real{}) return hp < t.maxHp * -10 ? -1000 : int32_t((hp * 100 / t.maxHp).floorInt());
    const Real points = hp * 100 / t.maxHp - Real::fromRatio(1, 1000);   // a rounded whole value stays that value
    return std::min(100, int32_t(points.floorInt()) + 1);
}

// Unit per slot (index 0 = slot 1); kNullEntity where a character has none.
std::vector<Entity> characterUnits(const World& w, size_t count) {
    std::vector<Entity> units(count);
    w.eachExistingConst<CharacterUnit>([&](Entity e, const CharacterUnit& c) {
        if (c.slot >= 1 && c.slot <= count && w.has<Unit>(e)) units[c.slot - 1] = e;
    });
    return units;
}

// The grid changed hp: the same change for the character, by its own rules (armour, knockdown, its vehicle).
void applyUnitHealth(Simulation& sim) {
    HostSystems& host = hostSystems(sim);
    World& w = sim.world();
    const UnitType& t = gameRules(w)->types[w.resourceConst<CharacterType>()->type];
    const auto characters = host.characters(sim);
    const auto units = characterUnits(w, characters.size());
    bool changed = false;
    for (const auto& c : characters) {
        const Entity e = units[size_t(c.slot - 1)];
        if (!e.valid() || c.health <= 0) continue;
        const int32_t health = healthOf(w.tryGetConst<Unit>(e)->hp, t);
        if (health == c.health) continue;
        host.hurtCharacter(sim, c.slot, c.health - health);
        changed = true;
    }
    if (!changed) return;
    for (const auto& c : host.characters(sim)) {   // what the character's own rules made of it
        const Entity e = units[size_t(c.slot - 1)];
        if (!e.valid()) continue;
        const Unit& now = *w.tryGetConst<Unit>(e);
        if (healthOf(now.hp, t) == c.health || (c.health <= 0 && now.hp <= Real{})) continue;
        Unit& u = w.get<Unit>(e);
        u.hp = hpOf(c.health, t);
        if (c.health > 0) u.flags &= uint16_t(~kUnitSilent);
    }
}
} // namespace

SystemAccess sharedAccess(const GameCore& core, const char* name) {
    // The queued hits use the whole damage path of weapons, scripts included.
    SystemAccess access = SystemAccess::named(name);
    access.include(coreSystemAccess("weapons"));
    if (core.scripts() && (core.scripts()->hooks() & ScriptEngine::kHookDamage)) access.include(coreSystemAccess("scripts"));
    access.read<BridgeLaid, Footprint>().readResource<CharacterType>()
        .write<CharacterUnit, GridBody, Unit, Owner, Transform, Buffs, Statuses, PlayerEconomy>()
        .writeResource<GridHits, GameState>().changesStructure().hasOrderedEffects();
    core.systems()->declareCharacters(access);
    return access;
}

void setupSharedCharacters(Simulation& sim, const Json& rulesJson) {
    const Rules& rules = *gameRules(sim.world());
    const std::string id = characterUnitType(rulesJson);
    const int type = rules.findType(id);
    if (type < 0) throw std::runtime_error("actor.unitType: unknown type '" + id + "'");
    const UnitType& t = rules.types[size_t(type)];
    if (t.structure || t.speed > Real{} || !t.weapons.empty() || !t.abilities.empty() || t.resourceNode >= 0 || t.collider || t.hero ||
        t.members > 1 || t.invulnerable || t.maxHp <= Real{} || !(t.layer & kLayerGround))
        throw std::runtime_error("actor.unitType '" + id + "': a character's type is a ground unit with health and without speed, weapons, abilities or a structure (the character moves and fights itself)");
    sim.registerPersistentComponent<CharacterUnit>("game.characterUnit", 1);
    sim.registerPersistentComponent<GridBody>("game.gridBody", 1);
    sim.world().setResource<CharacterType>(CharacterType{uint16_t(type)});
    sim.world().setResource<GridHits>();
}

namespace {
// What characters can meet of a unit or building right now; nothing for units off the map, open gates and laid bridges.
std::optional<GridBody> bodyOf(Simulation& sim, Entity e, const Unit& u) {
    const World& w = sim.world();
    const auto* owner = w.tryGetConst<Owner>(e);
    const auto* tr = w.tryGetConst<Transform>(e);
    if (!owner || !tr || u.hp <= Real{} || (u.flags & kUnitOffMap) || w.has<CharacterUnit>(e)) return std::nullopt;
    const GameCore& core = hostOf(sim);
    const Rules& rules = *gameRules(w);
    const UnitType& t = rules.types[u.type];
    GridBody b;
    b.team = owner->player == kHostileNeutral ? 255 : owner->player ? matchTeam(sim, owner->player) : 0;
    Vec3 base = tr->pos;
    if (t.structure) {
        const auto* f = w.tryGetConst<Footprint>(e);
        const auto* gate = w.tryGetConst<BridgeLaid>(e);
        if (!f || (gate && gate->laid)) return std::nullopt;
        b.structure = true;
        base.y = core.groundHeight(sim, base);
        b.min = {Real::fromInt(f->x), base.y, Real::fromInt(f->y)};
        b.max = {Real::fromInt(f->x + f->w), base.y + t.bodyHeight, Real::fromInt(f->y + f->h)};
        return b;
    }
    // Without simulated altitude air units fly where they are drawn (view.flyHeight).
    if (!(rules.mech.altitude && t.mech.altMax > Real{}))
        base.y = core.groundHeight(sim, base) + (t.layer & kLayerAir ? t.view.getFx("flyHeight", Real::fromRatio(24, 10)) : Real{});
    b.radius = t.radius;
    b.min = base - Vec3{t.radius, Real{}, t.radius};
    b.max = base + Vec3{t.radius, t.bodyHeight, t.radius};
    return b;
}
} // namespace

void sysSharedBodies(Simulation& sim) {
    applyUnitHealth(sim);
    World& w = sim.world();
    const World& view = w;
    std::vector<Entity> entities;
    view.eachExistingConst<Unit>([&](Entity e, const Unit&) { entities.push_back(e); });
    for (const Entity e : entities) {
        const auto now = bodyOf(sim, e, *view.tryGetConst<Unit>(e));
        const auto* old = view.tryGetConst<GridBody>(e);
        if (!now) { if (old) w.remove<GridBody>(e); }
        else if (!old) w.add<GridBody>(e, *now);
        else if (!(*old == *now)) w.get<GridBody>(e) = *now;
    }
}

void sysSharedCharacters(Simulation& sim) {
    GameCore& core = hostOf(sim);
    World& w = sim.world();
    const uint16_t type = w.resourceConst<CharacterType>()->type;
    const UnitType& t = gameRules(w)->types[type];
    const auto characters = hostSystems(sim).characters(sim);
    auto units = characterUnits(w, characters.size());

    const auto& grid = core.state(sim).grid;
    for (const auto& c : characters) {
        Entity& e = units[size_t(c.slot - 1)];
        if (!e.valid()) {
            if (c.health <= 0) continue;
            e = core.spawn(sim, type, c.slot, c.pos);
            w.add<CharacterUnit>(e, CharacterUnit{c.slot});
        }
        Unit& u = w.get<Unit>(e);
        if (healthOf(u.hp, t) != c.health && !(c.health <= 0 && u.hp <= Real{})) {   // the host's own hits and heals
            u.hp = hpOf(c.health, t);
            if (c.health <= 0) { u.lastAttacker = 0; u.lastHitBy = kNullEntity; }
        }
        if (w.get<Owner>(e).player != c.slot) w.get<Owner>(e).player = c.slot;
        u.facing = {fxSinTurns(c.yaw), Real{}, fxCosTurns(c.yaw)};
        int cx = 0, cy = 0;
        grid.cellXY(c.pos, cx, cy);
        const bool onMap = grid.inside(cx, cy) && c.pos.x >= Real{} && c.pos.z >= Real{};
        u.flags = uint16_t(onMap ? u.flags & ~kUnitInHand : u.flags | kUnitInHand);
        if (onMap) w.get<Transform>(e).pos = {c.pos.x, grid.hf ? grid.surfaceHeight(c.pos.x, c.pos.z) : Real{}, c.pos.z};
    }

    std::vector<GridHit> hits;
    hits.swap(w.resource<GridHits>()->queue);
    for (const GridHit& hit : hits)
        if (w.alive(hit.target) && w.has<Unit>(hit.target))
            core.dealDamage(sim, hit.target, Real::fromInt(hit.amount), hit.damageType == kNoDamageType ? kDamagePure : hit.damageType,
                            units[size_t(hit.slot - 1)], hit.slot);
}

void sysSharedDamage(Simulation& sim) { applyUnitHealth(sim); }

bool characterInSight(Simulation& sim, Vec3 from, Entity target) {
    const auto* c = std::as_const(sim.world()).tryGetConst<CharacterUnit>(target);
    if (!c) return true;
    // Chest of the shooter to chest of the character, wherever it stands (a roof, a storey).
    const Vec3 up{Real{}, kOne, Real{}};
    const HostSystems& host = hostSystems(sim);
    const auto characters = host.characters(sim);
    return host.lineClear(from + up, characters.at(size_t(c->slot - 1)).pos + up);
}

std::vector<GridObject> gridObjects(Simulation& sim, uint8_t viewer, Vec3 center, Real radius, size_t limit) {
    std::vector<GridObject> out;
    const auto* core = sim.module().getIf<GameCore>();
    const World& w = sim.world();
    if (!core || !core->hasGrid() || !w.resourceConst<SharedMatch>() || viewer == 0) return out;
    const Rules& rules = core->rules();
    const auto& grid = hostOf(sim).state(sim).grid;
    const auto& vision = sideOf<SideVision>(w, viewer).cells;
    const auto sight = [&](Vec3 p) -> int {
        const int x = int(p.x.floorInt()), y = int(p.z.floorInt());
        return grid.inside(x, y) ? vision[size_t(grid.index(x, y))] : 0;
    };
    const auto near = [&](Vec3 p) { return (p - center).xz().lengthSq() <= radius * radius; };
    w.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
        const auto* owner = w.tryGetConst<Owner>(e);
        const auto* tr = w.tryGetConst<Transform>(e);
        if (!owner || !tr || u.hp <= Real{} || (u.flags & (kUnitInCargo | kUnitHidden)) || w.has<CharacterUnit>(e) || !near(tr->pos)) return;
        const UnitType& t = rules.types[u.type];
        if (owner->player != viewer && !sim.allied(owner->player, viewer)) {
            if (!core->canSee(sim, e, viewer)) return;
            const int seen = sight(tr->pos);
            if (seen != 2 && !(t.structure && owner->player == 0 && seen == 1)) return;
            const uint32_t status = core->statusFlags(sim, e);
            if (t.trap >= 0 && (status & kStInvisible) && !(status & kStRevealed)) return;
        }
        GridObject o;
        o.entity = e; o.type = u.type; o.owner = owner->player; o.pos = tr->pos; o.facing = u.facing;
        o.hp = uint8_t(std::clamp<int64_t>(t.maxHp > Real{} ? (u.hp * 255 / t.maxHp).floorInt() : 255, 1, 255));
        if (const auto* c = w.tryGetConst<Construction>(e)) o.build = uint8_t(std::clamp<int64_t>((c->progress * 255).floorInt(), 0, 254));
        if (const auto* m = w.tryGetConst<Mobile>(e); m && m->moving) o.flags |= GridObject::kMoving;
        if (const auto* c = w.tryGetConst<Combat>(e); c && c->target.valid() && w.alive(c->target)) o.flags |= GridObject::kAttacking;
        if (const auto* b = w.tryGetConst<GridBody>(e)) { o.flags |= GridObject::kSolid; o.body = *b; }
        out.push_back(std::move(o));
    });
    w.eachExistingConst<Projectile>([&](Entity e, const Projectile& p) {
        const auto* tr = w.tryGetConst<Transform>(e);
        if (!tr || !near(tr->pos) || sight(tr->pos) != 2) return;
        GridObject o;
        o.entity = e; o.owner = p.owner; o.pos = tr->pos; o.weapon = p.weapon;
        o.type = p.sourceType;
        if (const auto* source = w.alive(p.source) ? w.tryGetConst<Unit>(p.source) : nullptr; o.type >= rules.types.size() && source) o.type = source->type;
        o.flags = GridObject::kProjectile;
        const Vec3 step = tr->pos == tr->prevPos ? p.aim - tr->pos : tr->pos - tr->prevPos;
        if (const Real length = step.length(); length > Real{}) o.facing = step / length;
        out.push_back(std::move(o));
    });
    if (out.size() > limit) {   // the nearest ones
        const auto closer = [&](const GridObject& a, const GridObject& b) {
            const Real da = (a.pos - center).lengthSq(), db = (b.pos - center).lengthSq();
            return da != db ? da < db : a.entity.index < b.entity.index;
        };
        std::nth_element(out.begin(), out.begin() + ptrdiff_t(limit), out.end(), closer);
        out.resize(limit);
    }
    std::sort(out.begin(), out.end(), [](const GridObject& a, const GridObject& b) { return a.entity.index < b.entity.index; });
    return out;
}
} // namespace aiverse::game
