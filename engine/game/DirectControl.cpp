// Top-down direct control (rules "directControl", DirectControl.h): hero adoption / respawn, sticky quantized input, movement
// with acceleration, wall sliding and unit push-out, facing, aim snap and auto-fire targeting, abilities aimed along
// the stick, a computer pilot for bots. Integer / Fixed maths only; every loop runs in player-slot or entity order.
#include "DeformationCollision.h"
#include "engine/game/fledge/MatchSession.h"
#include "engine/data/ProjectKeys.h"
#include "DirectControl.h"
#include "engine/mechanics/WeaponCadence.h"
#include "Driving.h"
#include "Systems.h"
#include "Encounters.h"
#include "../core/Archive.h"
#include "../core/FixedMath.h"
#include "ServiceState.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {

namespace {
const DirectControlConfig& directControlConfigOf(const World& w) {
    static const DirectControlConfig kNone{};   // no "directControl": rules off
    const DirectControlConfig* c = w.resourceConst<DirectControlConfig>();
    return c ? *c : kNone;
}
} // namespace
const DirectControlRules* directControlRules(const World& w) {
    const DirectControlConfig* c = w.resourceConst<DirectControlConfig>();
    return c ? &c->rules : nullptr;
}
static void dcAdopt(Simulation& sim, GameCore& m, DirectControlPilot& p, Entity e);
static void dcRespawnAndAdopt(Simulation& sim, GameCore& m, DirectControlStore& /*st*/);

using namespace detail;
static_assert(kCmdDirectControl == net::kCmdHeroInput && kCmdDirectControlAbility == net::kCmdHeroAbility, "one hero command scheme");

namespace {
const Real kSkin = Real::fromRatio(1, 64);   // bodies fit corridors exactly as wide as they are

Real cosDegrees(Real deg) { return fxCosTurns(deg / 360); }

int typeIndex(const std::vector<std::string>& ids, const std::string& id, const std::string& where) {
    for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return int(i);
    throw std::runtime_error(where + ": unknown type '" + id + "'");
}
std::vector<uint16_t> typeList(const Json& j, const std::vector<std::string>& ids, const std::string& where) {
    std::vector<uint16_t> out;
    if (j.isString()) out.push_back(uint16_t(typeIndex(ids, j.str(), where)));
    else for (auto& it : j.items()) out.push_back(uint16_t(typeIndex(ids, it.str(), where)));
    return out;
}
Real nonNegative(const Json& j, const std::string& key, Real def, const std::string& where) {
    Real v = j.getFx(key, def);
    if (v < Real{}) throw std::runtime_error(where + "." + key + ": must not be negative");
    return v;
}
} // namespace

// ================================================================= data

DirectControlRules parseDirectControl(const Json& j, const std::vector<std::string>& ids) {
    DirectControlRules r;
    if (!j.isObject()) return r;
    r.enabled = true;
    r.heroTypes = typeList(j["heroes"], ids, "directControl.heroes");
    if (r.heroTypes.empty()) throw std::runtime_error("directControl.heroes: list at least one unit type");
    r.respawn = nonNegative(j, "respawn", Real{}, "directControl");
    if (const Json& mv = j["move"]; mv.isObject()) {
        r.accel = nonNegative(mv, "accel", r.accel, "directControl.move");
        r.decel = nonNegative(mv, "decel", r.decel, "directControl.move");
        r.turnRate = nonNegative(mv, "turnRate", Real{}, "directControl.move") / 360;
        r.collideUnits = mv.getBool("collideUnits", true);
    }
    if (const Json& in = j["input"]; in.isObject()) {
        r.sectors = int(in.getInt("sectors", 0));
        r.magnitudeSteps = int(in.getInt("magnitudeSteps", 0));
        if (r.sectors < 0 || r.sectors > 3600) throw std::runtime_error("directControl.input.sectors: 0 (full resolution) or 1..3600");
        if (r.magnitudeSteps < 0 || r.magnitudeSteps > 1000) throw std::runtime_error("directControl.input.magnitudeSteps: 0 (full resolution) or 1..1000");
        Real dz = in.getFx("deadzone", Real::fromRatio(5, 100));
        if (dz < Real{} || dz >= Real::fromInt(1)) throw std::runtime_error("directControl.input.deadzone: 0 <= deadzone < 1");
        r.deadzone = int32_t((dz * 1000).toInt());
    }
    const Json& aim = j["aim"];
    {
        Real cone = aim.getFx("snapCone", Real::fromInt(15));
        if (cone < Real{} || cone > Real::fromInt(180)) throw std::runtime_error("directControl.aim.snapCone: 0..180 degrees");
        r.snapOn = cone > Real{};
        r.snapCos = cosDegrees(cone);
        r.aimFires = aim.getBool("fires", true);
        r.aimRange = nonNegative(aim, "range", Real{}, "directControl.aim");
        r.freeFire = aim.getBool("freeFire", false);
        r.faceTarget = aim.getBool("faceTarget", false);
    }
    if (const Json& ab = j["abilities"]; ab.isObject()) {
        const Json& hold = ab["hold"];
        if (hold.isString()) r.holdIds.push_back(hold.str());
        else for (auto& it : hold.items()) r.holdIds.push_back(it.str());
        r.rootWhileCasting = ab.getBool("rootWhileCasting", false);
    }
    if (const Json& sq = j["squad"]; sq.isObject()) {
        auto& q = r.squad;
        q.enabled = true;
        q.types = typeList(sq["types"], ids, "directControl.squad.types");
        if (q.types.empty()) throw std::runtime_error("directControl.squad.types: list at least one unit type");
        q.size = int(sq.getInt("size", 0));
        if (q.size < 0 || q.size > 64) throw std::runtime_error("directControl.squad.size: 0 (every unit) or 1..64");
        q.radius = nonNegative(sq, "radius", q.radius, "directControl.squad");
        q.tolerance = nonNegative(sq, "tolerance", q.tolerance, "directControl.squad");
        q.rotate = sq.getBool("rotate", true);
        q.fireWhileMoving = sq.getBool("fireWhileMoving", false);
        q.repathSeconds = nonNegative(sq, "repath", q.repathSeconds, "directControl.squad");
    }
    if (const Json& es = j["escape"]; es.isObject() || es.boolean(false)) {
        auto& e = r.escape;
        e.enabled = es.isObject() ? es.getBool("enabled", true) : true;
        if (es.isObject()) {
            e.duration = nonNegative(es, "duration", e.duration, "directControl.escape");
            e.cooldown = nonNegative(es, "cooldown", e.cooldown, "directControl.escape");
            e.pause = es.getBool("pause", true);
        }
        if (e.enabled && e.duration <= Real{}) throw std::runtime_error("directControl.escape.duration: must be positive");
    }
    const Json& af = j["autoFire"];
    {
        r.autoFire = af.isObject() ? af.getBool("enabled", true) : af.boolean(true);   // "autoFire": false switches it off
        if (af.isObject()) {
            r.fireWhileMoving = af.getBool("whileMoving", false);
            Real cone = af.getFx("cone", Real::fromInt(360));
            if (cone <= Real{} || cone > Real::fromInt(360)) throw std::runtime_error("directControl.autoFire.cone: 0 < cone <= 360 degrees");
            r.autoCos = cone >= Real::fromInt(360) ? Real::fromInt(-2) : cosDegrees(cone / 2);
            r.autoRange = nonNegative(af, "range", Real{}, "directControl.autoFire");
            r.lineOfFire = af.getBool("lineOfFire", true);
            r.preferArmed = af.getBool("preferArmed", false);
            const std::string mode = af.getStr("retarget", "nearest");
            if (mode == "nearest") r.retarget = RetargetMode::Nearest;
            else if (mode == "keep") r.retarget = RetargetMode::Keep;
            else throw std::runtime_error("directControl.autoFire.retarget: 'nearest' or 'keep' (got '" + mode + "')");
            r.retargetSeconds = nonNegative(af, "interval", Real{}, "directControl.autoFire");
            r.switchMargin = nonNegative(af, "switchMargin", Real{}, "directControl.autoFire");
            r.priority = typeList(af["priority"], ids, "directControl.autoFire.priority");
            r.movingSpeed = nonNegative(af, "movingSpeed", r.movingSpeed, "directControl.autoFire");
        }
    }
    r.botProgression = j["bot"].getBool("progression", false);
    if (const Json& b = j["bot"]; b.isObject()) {
        auto& B = r.bot;
        auto share = [&](const Json& o, const char* key, int64_t def, const std::string& where) -> int64_t {
            if (!o.has(key)) return def;
            const Real v = o.getFx(key, Real{});
            if (!o[key].isNumber() || v < Real{} || v > Real::fromInt(1)) throw std::runtime_error(where + "." + key + ": a share of max health, 0..1");
            return (q16(v) * 1000 + 32768) >> 16;   // milli, rounded (0.6 -> 600)
        };
        if (b["orbRange"].isString()) {
            if (b.getStr("orbRange") != "weapon") throw std::runtime_error("directControl.bot.orbRange: cells or \"weapon\"");
            B.orbWeapon = true;
        } else B.orbRange = nonNegative(b, "orbRange", B.orbRange, "directControl.bot");
        if (const Json& k = b["kite"]; k.isObject()) {
            B.swarmHealthMilli = share(k, "swarmHealth", B.swarmHealthMilli, "directControl.bot.kite");
            B.hitShareMilli = share(k, "hitShare", B.hitShareMilli, "directControl.bot.kite");
            B.swarmCount = int(k.getInt("swarmCount", B.swarmCount));
            if (B.swarmCount < 1 || B.swarmCount > 64) throw std::runtime_error("directControl.bot.kite.swarmCount: 1..64");
            B.margin = nonNegative(k, "margin", B.margin, "directControl.bot.kite");
        }
        for (size_t i = 0; i < b["pickups"].size(); ++i) {
            const Json& pj = b["pickups"][i];
            const std::string where = "directControl.bot.pickups[" + std::to_string(i) + "]";
            if (!pj.isObject()) throw std::runtime_error(where + ": expected {\"type\": id, \"hurtBelow\": share, \"range\": cells}");
            DirectControlRules::BotPickup p;
            if (pj.has("type")) {
                auto t = typeList(pj["type"], ids, where + ".type");
                if (t.size() != 1) throw std::runtime_error(where + ".type: one unit type id");
                p.type = t[0];
            } else throw std::runtime_error(where + ".type: the pickup unit type expected");
            p.hurtBelowMilli = share(pj, "hurtBelow", p.hurtBelowMilli, where);
            p.range = nonNegative(pj, "range", p.range, where);
            B.pickups.push_back(p);
        }
        B.pathCheck = b.getBool("pathCheck", false);
    }
    r.extended = r.freeFire || !r.holdIds.empty() || r.rootWhileCasting || r.squad.enabled || r.escape.enabled;
    return r;
}

// ================================================================= setup / state

DirectControlStore* directControlStore(Simulation& sim) {
    const DirectControlConfig& T = directControlConfigOf(sim.world());
 return T.rules.enabled ? sim.world().resource<DirectControlStore>() : nullptr; }

void setupDirectControl(Simulation& sim, GameCore& m, const Json& rulesJson) {
    sim.world().eraseResource<DirectControlConfig>();
    std::vector<std::string> ids;
    for (auto& t : m.rules().types) ids.push_back(t.id);
    DirectControlRules parsed = parseDirectControl(project_keys::control(rulesJson), ids);
    if (!parsed.enabled) return;
    DirectControlConfig& T = sim.world().setResource<DirectControlConfig>();   // set only with "directControl"
    T.rules = std::move(parsed);
    if (m.state(sim).grid.surf) throw std::runtime_error("directControl: planet maps are not supported (flat maps only)");
    T.rules.retargetTicks = uint32_t((T.rules.retargetSeconds * int64_t(sim.tickRate())).toInt());
    T.rules.squad.repathTicks = uint32_t(std::max<int64_t>(1, (T.rules.squad.repathSeconds * int64_t(sim.tickRate())).toInt()));
    for (auto& id : T.rules.holdIds) {   // hold abilities must exist on some hero type
        bool found = false;
        for (uint16_t ht : T.rules.heroTypes) for (auto& a : m.rules().types[ht].abilities) found |= a.id == id;
        if (!found) throw std::runtime_error("directControl.abilities.hold: no hero type has an ability '" + id + "'");
    }
    for (uint16_t ht : T.rules.heroTypes)   // windups run in the sim: their state is hashed / saved
        for (auto& a : m.rules().types[ht].abilities) {
            T.rules.extended |= a.castTime > Real{};
            for (auto& l : a.levels) T.rules.extended |= l.castTime > Real{};
        }
    auto& st = sim.world().setResource<DirectControlStore>();
    DirectControlPilot first;
    first.heroType = T.rules.heroTypes[0];
    assignSides<DirectControlPilot>(sim.world(), first);   // pilots are components on the seat entities (ECS-only E1.7)
    dcRespawnAndAdopt(sim, m, st);
}

static void dcAdopt(Simulation& sim, GameCore& m, DirectControlPilot& p, Entity e) {
    World& w = sim.world();
    Unit& u = w.get<Unit>(e);
    p.hero = e;
    p.heroType = u.type;
    p.home = w.get<Transform>(e).pos;
    p.vel = {};
    p.target = kNullEntity;
    p.retargetAt = 0;
    u.flags |= kUnitPossessed;
    if (auto* o = w.tryGet<Orders>(e)) o->queue.clear();
    if (w.has<Mobile>(e)) m.stopMoving(sim, e);
    if (auto* c = w.tryGet<Combat>(e)) { c->target = kNullEntity; c->autoTarget = false; }
}

static void dcRespawnAndAdopt(Simulation& sim, GameCore& m, DirectControlStore& /*st*/) {
    const DirectControlConfig& T = directControlConfigOf(sim.world());
    World& w = sim.world();
    const uint32_t tick = sim.tick();
    for (size_t pl = 1; pl < sideCount<DirectControlPilot>(sim.world()); ++pl) {
        DirectControlPilot& p = sideOf<DirectControlPilot>(sim.world(), pl);
        if (p.hero.valid()) {
            const Unit* u = w.alive(p.hero) ? w.tryGet<Unit>(p.hero) : nullptr;
            if (u && u->hp > Real{}) continue;
            p.hero = kNullEntity; p.target = kNullEntity; p.vel = {};
            if (T.rules.respawn > Real{}) p.respawnAt = tick + uint32_t(std::max<int64_t>(1, (T.rules.respawn * int64_t(sim.tickRate())).toInt()));
            continue;
        }
        auto* pi = sim.player(uint8_t(pl));
        if (!pi || !pi->alive) continue;
        if (p.respawnAt) {
            if (tick < p.respawnAt) continue;
            p.respawnAt = 0;
            Entity e = m.spawn(sim, p.heroType, uint8_t(pl), p.home);
            if (w.alive(e)) { dcAdopt(sim, m, p, e); continue; }
        }
        if (tick % 20 != 0 && tick != 0) continue;   // a trained / placed hero is picked up within a second
        Entity found;
        w.each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
            if (found.valid() || o.player != pl || u.hp <= Real{} || (u.flags & (kUnitOffMap | kUnitUnderConstruction | kUnitPossessed))) return;
            if (std::find(T.rules.heroTypes.begin(), T.rules.heroTypes.end(), u.type) != T.rules.heroTypes.end()) found = e;
        });
        if (found.valid()) dcAdopt(sim, m, p, found);
    }
}

Entity directControlHeroOf(Simulation& sim, uint8_t player) {
    auto* st = directControlStore(sim);
    if (!st || player >= sideCount<DirectControlPilot>(sim.world())) return kNullEntity;
    Entity e = sideOf<DirectControlPilot>(sim.world(), player).hero;
    return sim.world().alive(e) ? e : kNullEntity;
}

void hashDirectControl(Simulation& sim, Hasher& h) {
    const DirectControlConfig& T = directControlConfigOf(sim.world());
    auto* st = directControlStore(sim);
    if (!st) return;
    for (auto& p : allSides<DirectControlPilot>(sim.world())) {
        h.u64(p.hero.packed()); h.u32(p.heroType); h.v3(p.home); h.u32(p.respawnAt);
        h.u64(uint64_t(direct_control::pack(p.input))); h.u32(p.inputTick);
        if (p.controlHeld) h.u32(1);
        h.v3(p.vel); h.u64(p.target.packed()); h.u32(p.retargetAt);
        if (!T.rules.extended) continue;   // games without squads / escape / holds / windups keep their checksums
        h.i32(p.held); h.i32(p.heldAngle); h.u32(p.heldDir); h.i32(p.casting); h.u32(p.castAt);
        h.u64(p.castTarget.packed()); h.v3(p.castPoint); h.u32(p.escapeReadyAt);
        h.u32(uint32_t(p.squad.size()));
        for (Entity e : p.squad) h.u64(e.packed());
    }
}

void ioDirectControl(Simulation& sim, Archive& a) {
    const DirectControlConfig& T = directControlConfigOf(sim.world());
    auto* st = directControlStore(sim);
    if (!st) return;
    uint32_t n = uint32_t(sideCount<DirectControlPilot>(sim.world()));
    nemi::io(a, n);
    if (!a.writing() && n != sideCount<DirectControlPilot>(sim.world())) { a.fail(); return; }
    for (auto& p : allSides<DirectControlPilot>(sim.world())) {
        int64_t in = direct_control::pack(p.input);
        a(p.hero, p.heroType, p.home, p.respawnAt, in, p.inputTick, p.controlHeld, p.vel, p.target, p.retargetAt);
        if (!a.writing()) p.input = direct_control::unpack(in);
        if (!T.rules.extended) continue;   // the save layout of plain top-down games is unchanged
        a(p.held, p.heldAngle, p.heldDir, p.casting, p.castAt, p.castTarget, p.castPoint, p.escapeReadyAt);
        uint32_t ns = uint32_t(p.squad.size());
        nemi::io(a, ns);
        if (!a.writing()) { if (ns > 4096) { a.fail(); return; } p.squad.assign(ns, kNullEntity); }
        for (Entity& e : p.squad) a(e);
    }
}

// ================================================================= commands

// ================================================================= escape

uint32_t directControlEscapeReadyAt(Simulation& sim, uint8_t player) {
    auto* st = directControlStore(sim);
    return st && player < sideCount<DirectControlPilot>(sim.world()) ? sideOf<DirectControlPilot>(sim.world(), player).escapeReadyAt : 0;
}

Real directControlEscapeBudget(Simulation& sim, GameCore& m, uint8_t player) { return matchReal(callMatch(sim, MatchCall::EscapeBudget, MatchArgs().add(int64_t(player)))); }

bool directControlEscapeAllowed(Simulation& sim, GameCore& m, uint8_t player, Vec3 to, std::string* why) {
    std::vector<int64_t> more;
    const bool may = callMatch(sim, MatchCall::EscapeAllowed, MatchArgs().add(int64_t(player)).add(to), &more) != 0;
    if (why && !may) *why = readMatchText(more);
    return may;
}

// ================================================================= squad

std::vector<Entity> directControlSquadOf(Simulation& sim, uint8_t player) {
    auto* st = directControlStore(sim);
    std::vector<Entity> out;
    if (!st || player >= sideCount<DirectControlPilot>(sim.world())) return out;
    for (Entity e : sideOf<DirectControlPilot>(sim.world(), player).squad) if (sim.world().alive(e)) out.push_back(e);
    return out;
}

bool directControlIsFollower(Simulation& sim, Entity e) {
    const DirectControlConfig& T = directControlConfigOf(sim.world());
    if (!T.rules.squad.enabled || !sim.world().alive(e)) return false;
    auto* u = sim.world().tryGet<Unit>(e);
    return u && (u->flags & kUnitFollower);
}

// ================================================================= free fire

// ================================================================= per tick

std::vector<DirectControlAimCandidate> directControlAimCandidates(Simulation& sim, GameCore& m, uint8_t player, Real range) {
    std::vector<int64_t> w;
    callMatch(sim, MatchCall::AimCandidates, MatchArgs().add(int64_t(player)).add(range), &w);
    std::vector<DirectControlAimCandidate> out;
    for (size_t i = 0; i + 5 <= w.size(); i += 5)
        out.push_back({Entity::fromPacked(uint64_t(w[i])), {matchReal(w[i + 1]), matchReal(w[i + 2]), matchReal(w[i + 3])}, matchReal(w[i + 4])});
    return out;
}

// ================================================================= computer pilot

bool directControlReachable(Simulation& sim, GameCore& m, Entity e, Vec3 to) { return callMatch(sim, MatchCall::Reachable, MatchArgs().add(e).add(to)) != 0; }

Real directControlBotOrbRange(Simulation& sim, GameCore& m, uint8_t player) { return matchReal(callMatch(sim, MatchCall::OrbRange, MatchArgs().add(int64_t(player)))); }

bool directControlBotPickupGoal(Simulation& sim, GameCore& m, uint8_t player, Vec3& goal, Real& stand) {
    std::vector<int64_t> w;
    if (!callMatch(sim, MatchCall::PickupGoal, MatchArgs().add(int64_t(player)), &w)) return false;
    goal = {matchReal(w[0]), matchReal(w[1]), matchReal(w[2])};
    stand = matchReal(w[3]);
    return true;
}

bool directControlSteerCommand(Simulation& sim, GameCore& m, uint8_t player, Vec3 goal, Real stand, Command& out, Real kite) {
    std::vector<int64_t> w;
    return callMatch(sim, MatchCall::Steer, MatchArgs().add(int64_t(player)).add(goal).add(stand).add(kite), &w) && readSentCommand(w, out);
}

// former inline accessors of the class (ECS-only E3)

} // namespace nemi::game
