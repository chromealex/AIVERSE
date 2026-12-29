// Arsenal (rules "arsenal", Arsenal.h): weapon slots and ammo of the directly controlled hero, free fire along the aim
// (projectile programs launched at a point, hit-scan for speed 0), crates on the map (ammo, money, health, gun shop),
// money for kills and the price of dying. Fixed maths only; every loop runs in player-slot or entity-index order.
#include "Arsenal.h"
#include "engine/mechanics/WeaponCadence.h"
#include "Systems.h"
#include "../core/Archive.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {
using namespace detail;

namespace {
Real nonNegative(const Json& j, const char* key, Real def, const std::string& where) {
    Real v = j.getFx(key, def);
    if (v < Real{}) throw std::runtime_error(where + "." + key + ": must not be negative");
    return v;
}
int32_t ammoOf(const Json& j, const char* key, int32_t def, const std::string& where) {
    if (!j.has(key)) return def;
    const int64_t v = j.getInt(key, def);
    if (v < -1 || v > 1000000) throw std::runtime_error(where + "." + key + ": -1 (unlimited) or 0..1000000");
    return int32_t(v);
}
} // namespace

// ================================================================= data

namespace {
const ArsenalRules kNoArsenal{};
const ArsenalRules& rulesOf(const World& w) { const ArsenalRules* r = arsenalRules(w); return r ? *r : kNoArsenal; }
} // namespace
static void adoptCrates(Simulation& sim, ArsenalStore& st);

const ArsenalRules* arsenalRules(const World& w) { return w.resourceConst<ArsenalRules>(); }
const ArsenalStore* arsenalStore(const World& w) { return arsenalRules(w) ? w.resourceConst<ArsenalStore>() : nullptr; }

ArsenalRules parseArsenal(const Json& j, const std::vector<std::string>& ids, const std::vector<std::string>& resources) {
    ArsenalRules r;
    if (!j.isObject()) return r;
    r.enabled = true;
    auto typeIndex = [&](const std::string& id, const std::string& where) {
        for (size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return uint16_t(i);
        throw std::runtime_error(where + ": unknown type '" + id + "'");
    };
    const Json& ws = j["weapons"];
    if (!ws.isArray() || ws.size() == 0) throw std::runtime_error("arsenal.weapons: list at least one weapon slot");
    if (ws.size() > 32) throw std::runtime_error("arsenal.weapons: at most 32 slots");
    for (size_t i = 0; i < ws.size(); ++i) {
        const Json& v = ws[i];
        const std::string where = "arsenal.weapons[" + std::to_string(i) + "]";
        ArsenalWeapon a;
        a.weapon = v.isString() ? v.str() : v.getStr("weapon");
        if (a.weapon.empty()) throw std::runtime_error(where + ".weapon: the weapon id of the hero type");
        for (auto& o : r.weapons) if (o.weapon == a.weapon) throw std::runtime_error(where + ": weapon '" + a.weapon + "' listed twice");
        a.name = v.isObject() ? v.getStr("name", a.weapon) : a.weapon;
        if (v.isObject()) a.icon = v.getStr("icon");
        if (v.isObject()) {
            a.start = ammoOf(v, "start", 0, where);
            a.max = ammoOf(v, "max", 999, where);
            if (a.max < 0) throw std::runtime_error(where + ".max: must not be negative");
            if (a.start > a.max) a.start = a.max;
            const int64_t pellets = v.getInt("pellets", 1);
            if (pellets < 1 || pellets > 16) throw std::runtime_error(where + ".pellets: 1..16");
            a.pellets = int(pellets);
            const Real spread = nonNegative(v, "spread", Real{}, where);
            if (spread > Real::fromInt(180)) throw std::runtime_error(where + ".spread: at most 180 degrees");
            a.spread = spread / 360;
            a.windup = v.getBool("windup", true);
        }
        r.weapons.push_back(std::move(a));
    }
    if (j.has("money")) {
        const std::string res = j.getStr("money");
        for (size_t i = 0; i < resources.size(); ++i) if (resources[i] == res) r.money = int16_t(i);
        if (r.money < 0) throw std::runtime_error("arsenal.money: unknown resource '" + res + "'");
    } else if (!resources.empty()) r.money = 0;
    r.loseOnDeath = j.getBool("loseOnDeath", true);
    r.hitsNeutral = j.getBool("hitsNeutral", true);
    r.payNeutral = j.getBool("payNeutral", true);
    r.deathFine = nonNegative(j, "deathFine", Real{}, "arsenal");
    r.pickupReach = nonNegative(j, "pickupReach", r.pickupReach, "arsenal");
    r.aimWindup = j.getBool("aimWindup", false);
    if (const Json& ps = j["pickups"]; ps.isObject()) for (auto& [id, v] : ps.members()) {
        const std::string where = "arsenal.pickups." + id;
        ArsenalPickupType p;
        p.type = typeIndex(id, where);
        if (v.has("weapon")) {
            const std::string wid = v.getStr("weapon");
            for (size_t i = 0; i < r.weapons.size(); ++i) if (r.weapons[i].weapon == wid) p.weapon = int16_t(i);
            if (p.weapon < 0) throw std::runtime_error(where + ".weapon: '" + wid + "' is not an arsenal slot");
            p.ammo = ammoOf(v, "ammo", 10, where);
            if (p.ammo <= 0) throw std::runtime_error(where + ".ammo: must be positive");
        }
        p.money = nonNegative(v, "money", Real{}, where);
        p.heal = nonNegative(v, "heal", Real{}, where);
        p.price = nonNegative(v, "price", Real{}, where);
        p.respawnSeconds = nonNegative(v, "respawn", p.respawnSeconds, where);
        if ((p.money > Real{} || p.price > Real{}) && r.money < 0) throw std::runtime_error(where + ": money needs the 'money' resource");
        if (p.weapon < 0 && p.money == Real{} && p.heal == Real{}) throw std::runtime_error(where + ": gives nothing (weapon, money or heal)");
        r.pickups.push_back(p);
    }
    std::sort(r.pickups.begin(), r.pickups.end(), [](const ArsenalPickupType& a, const ArsenalPickupType& b) { return a.type < b.type; });
    return r;
}

ArsenalStore* arsenalStore(Simulation& sim) { return arsenalRules(sim.world()) ? sim.world().resource<ArsenalStore>() : nullptr; }

const ArsenalHand* arsenalHand(Simulation& sim, uint8_t player) {
    auto* st = arsenalStore(sim);
    return st && player < st->hands.size() ? &st->hands[player] : nullptr;
}

bool arsenalIsCrate(Simulation& sim, Entity e) {
    return arsenalStore(sim) && sim.world().has<ArsenalCrate>(e);
}

void setupArsenal(Simulation& sim, GameCore& m, const Json& rulesJson) {
    std::vector<std::string> ids, res;
    for (auto& t : m.rules().types) ids.push_back(t.id);
    for (auto& r : m.rules().resources) res.push_back(r.id);
    World& w = sim.world();
    ArsenalRules R = parseArsenal(rulesJson["arsenal"], ids, res);
    if (!R.enabled) { w.eraseResource<ArsenalRules>(); w.eraseResource<ArsenalStore>(); return; }
    if (!directControlRules(sim.world())) throw std::runtime_error("arsenal: needs the 'directControl' block (the hero carries the weapons)");
    const auto& types = m.rules().types;
    for (auto& a : R.weapons) {
        a.index.assign(types.size(), -1);
        for (size_t t = 0; t < types.size(); ++t)
            for (size_t i = 0; i < types[t].weapons.size() && i < 127; ++i)
                if (types[t].weapons[i].id == a.weapon) { a.index[t] = int16_t(i); break; }
        for (uint16_t h : directControlRules(sim.world())->heroTypes) {
            if (a.index[h] < 0) throw std::runtime_error("arsenal.weapons: hero type '" + types[h].id + "' has no weapon '" + a.weapon + "'");
            R.preciseCadence |= types[h].weapons[size_t(a.index[h])].preciseCooldown;
        }
    }
    for (auto& p : R.pickups) p.respawnTicks = uint32_t((p.respawnSeconds * int64_t(sim.tickRate())).toInt());
    w.setResource<ArsenalRules>(std::move(R));
    auto& st = w.setResource<ArsenalStore>();
    st.hands.assign(sim.players().size() + 1, {});
    adoptCrates(sim, st);
}

void hashArsenal(Simulation& sim, Hasher& h, bool includeCadence) {
    const ArsenalRules& R = rulesOf(sim.world());
    auto* st = arsenalStore(sim);
    if (!st) return;
    h.u32(uint32_t(st->hands.size()));
    for (auto& a : st->hands) {
        h.u64(a.hero.packed()); h.i32(a.current); h.u32(a.readyAt);
        if (includeCadence && R.preciseCadence) h.fx(a.preciseRemaining);
        h.u32(uint32_t(a.ammo.size())); for (int32_t n : a.ammo) h.i32(n);
        if (R.aimWindup) { h.u32(a.aimActive); h.u32(a.aimTrigger); h.u32(a.aimPending); h.i32(a.aimSlot); h.u32(a.aimUntil); }
    }
    const World& cw = sim.world();
    const auto crates = entitiesByIndex<ArsenalCrate>(cw);
    h.u32(uint32_t(crates.size()));
    for (Entity e : crates) { const ArsenalCrate& c = *cw.tryGetConst<ArsenalCrate>(e); h.u64(e.packed()); h.u32(c.kind); h.u32(c.respawnAt); }
}

void ioArsenal(Simulation& sim, Archive& a) {
    const ArsenalRules& R = rulesOf(sim.world());
    auto* st = arsenalStore(sim);
    if (!st) return;
    constexpr uint32_t fractionalHeader = 0x41435731u; // ACW1
    uint32_t n = uint32_t(st->hands.size());
    uint32_t header = R.preciseCadence ? fractionalHeader : n;
    a(header);
    const bool storedFractional = header == fractionalHeader;
    if (storedFractional) {
        if (!R.preciseCadence) { a.fail(); return; }
        a(n);
    }
    else n = header; // Legacy saves begin with the hand count and retain the readyAt tick.
    if (!a.writing()) { if (n > 256) { a.fail(); return; } st->hands.assign(n, {}); }
    for (auto& hd : st->hands) {
        uint32_t k = uint32_t(hd.ammo.size());
        a(hd.hero, hd.current, hd.readyAt, k);
        if (!a.writing()) { if (k > 32) { a.fail(); return; } hd.ammo.assign(k, 0); }
        for (auto& x : hd.ammo) a(x);
        a(hd.aimActive, hd.aimTrigger, hd.aimPending, hd.aimSlot, hd.aimUntil);
        if (storedFractional) { a(hd.preciseRemaining); if (hd.preciseRemaining < Real{}) { a.fail(); return; } }
    }
    // crates: ArsenalCrate components (ECS-only E2.4), ascending entity index
    ioByIndex<ArsenalCrate>(a, sim.world(), [&](ArsenalCrate& c) { a(c.kind, c.respawnAt); if (c.kind >= R.pickups.size()) a.fail(); });
}

// ================================================================= loadout and weapon choice

// ================================================================= crates

static void adoptCrates(Simulation& sim, ArsenalStore& st) {
    const ArsenalRules& R = rulesOf(sim.world());
    World& w = sim.world();
    (void)st;   // crates are components on the pickup units: they leave with them
    if (R.pickups.empty()) return;
    std::vector<std::pair<Entity, ArsenalCrate>> fresh;
    w.each<Unit, Transform>([&](Entity e, Unit& u, Transform&) {
        auto it = std::lower_bound(R.pickups.begin(), R.pickups.end(), u.type, [](const ArsenalPickupType& p, uint16_t t) { return p.type < t; });
        if (it == R.pickups.end() || it->type != u.type || w.has<ArsenalCrate>(e)) return;
        fresh.push_back({e, ArsenalCrate{uint16_t(it - R.pickups.begin()), 0}});
    });
    for (auto& [e, c] : fresh) w.add<ArsenalCrate>(e, c);   // after the walk: adding may move the pool
}

// ================================================================= firing

// ================================================================= per tick

} // namespace nemi::game
