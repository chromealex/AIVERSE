// In-match progression on real units: store, system, unit pipeline hooks, commands, bot (Progression.h).
#include "Progression.h"
#include "engine/game/fledge/MatchSession.h"
#include "Systems.h"
#include "engine/mechanics/PerksData.h"
#include "engine/mechanics/PerksPersistence.h"
#include "../core/Archive.h"
#include "../core/Hash.h"
#include "../sim/Simulation.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {

using namespace detail;
namespace lg = nemi::lib::mechanics;

namespace {
inline int64_t toMilli(Real v) { return (q16(v) * 1000 + (v >= Real{} ? 32768 : -32768)) / 65536; }
inline Real fromMilli(int64_t m) { return Real::fromRatio(m, 1000); }
uint32_t msToTicks(uint32_t ms, uint32_t rate) { return uint32_t((uint64_t(ms) * rate + 999) / 1000); }
// engine stat -> library stat id (0: not mapped)
int64_t libStat(Stat s) {
    switch (s) {
        case Stat::Damage: return lg::perk_stat::OutgoingDamage;
        case Stat::Speed: return lg::perk_stat::MoveSpeed;
        case Stat::AttackSpeed: return lg::perk_stat::FireInterval;
        case Stat::Range: return lg::perk_stat::AttackRange;
        case Stat::MaxHp: return lg::perk_stat::MaxHealth;
        default: return 0;
    }
}
} // namespace


namespace {
const ProgressionConfig kNoProgression{};
const ProgressionConfig& rulesOf(const World& w) { const ProgressionConfig* r = progressionConfig(w); return r ? *r : kNoProgression; }
} // namespace
static lg::BattleDeck deckFor(const ProgressionConfig& PC, const Json& map, uint8_t player);
static void registerUnit(Simulation& sim, GameCore& m, ProgressionStore& st, Entity e, uint8_t player, int slot, uint8_t bearer);
static void adoptHeroes(Simulation& sim, GameCore& m, ProgressionStore& st);

const ProgressionConfig* progressionConfig(const World& w) { return w.resourceConst<ProgressionConfig>(); }
const ProgressionRules* progressionRules(const World& w) { const ProgressionConfig* c = progressionConfig(w); return c ? c->rules.get() : nullptr; }
ProgressionStore* progressionStore(Simulation& sim) { return progressionConfig(sim.world()) ? sim.world().resource<ProgressionStore>() : nullptr; }

const lg::PlayerProgress* progressionProgress(Simulation& sim, uint8_t player) {
    const ProgressionStore* st = progressionStore(sim);
    return st ? lg::progressOf(st->perks, player) : nullptr;
}

// ================================================================= setup

static lg::BattleDeck deckFor(const ProgressionConfig& PC, const Json& map, uint8_t player) {
    const ProgressionRules& R = *PC.rules;
    const std::string where = "progression: deck of player " + std::to_string(player);
    auto read = [&](const Json& j) {
        try { lg::BattleDeck d = lg::readBattleDeck(j); d.player = player; return d; }
        catch (const JsonError& e) { throw std::runtime_error(where + ": " + e.what()); }
    };
    // the match start payload (hosted battles put each slot's loadout into the map's player entry)
    if (map["players"].isArray() && player >= 1 && size_t(player) <= map["players"].size()) {
        const Json& pj = map["players"][size_t(player - 1)];
        if (pj.isObject() && pj.has("deck")) return read(pj["deck"]);
    }
    if (R.decks.isObject() && R.decks.has(std::to_string(player))) return read(R.decks[std::to_string(player)]);
    if (R.decks.isArray())
        for (auto& d : R.decks.items()) if (d.getInt("player", 0) == player) return read(d);
    if (!R.defaultDeck.isNull()) return read(R.defaultDeck);
    // no payload: the hero (lowest hero unit id) in slot 0, every other deck unit after it, all recruitable
    lg::BattleDeck d;
    d.player = player;
    d.enforceUnlocks = false;
    for (auto& [id, u] : R.defs.units) if (u.hero) { d.slots.push_back({0, id}); break; }
    for (auto& [id, u] : R.defs.units) {
        if (u.hero || d.slots.size() >= R.defs.deck.maxSlots) continue;
        d.slots.push_back({int32_t(d.slots.size()), id});
    }
    return d;
}

void setupProgression(Simulation& sim, GameCore& m, const Json& map) {
    World& w = sim.world();
    ProgressionConfig PC;
    PC.rules = m.rules().progression;
    if (!PC.rules || !PC.rules->enabled) { w.eraseResource<ProgressionConfig>(); w.eraseResource<ProgressionStore>(); return; }
    const uint32_t rate = sim.tickRate();
    // seconds -> ticks, per-second speeds -> per tick
    PC.pickup = PC.rules->pickup;
    PC.pickup.lifetime = msToTicks(PC.rules->pickup.lifetime, rate);
    PC.pickup.landing = msToTicks(PC.rules->pickup.landing, rate);
    PC.pickup.attractSpeed = PC.rules->pickup.attractSpeed / int64_t(rate);
    PC.pickup.attractAccel = PC.rules->pickup.attractAccel / int64_t(rate) / int64_t(rate);
    PC.pickup.maxSpeed = fxMax(PC.pickup.attractSpeed, PC.rules->pickup.maxSpeed / int64_t(rate));
    if (auto e = lg::pickupConfigError(PC.pickup); !e.empty()) throw std::runtime_error("progression." + e);
    PC.summon = PC.rules->summon;
    PC.summon.progressTicks = std::max<uint32_t>(1, msToTicks(PC.rules->summon.progressTicks, rate));
    PC.summon.cooldownTicks = msToTicks(PC.rules->summon.cooldownTicks, rate);
    PC.summon.chargeRecharge = msToTicks(PC.rules->summon.chargeRecharge, rate);
    if (auto e = lg::summonConfigError(PC.summon); !e.empty()) throw std::runtime_error("progression." + e);
    PC.points = PC.rules->points;   // the library file counts progressTicks / cooldownTicks in ticks already
    PC.allyLifetime = uint32_t((PC.rules->allyLifetimeSeconds * int64_t(rate)).toInt());
    // map summon circles: "progression": {"summonPoints": [...]} in the map adds / replaces points by id
    if (map["progression"].isObject()) {
        for (const auto& [k, v] : map["progression"].members()) {
            (void)v;
            if (k != "summonPoints") throw std::runtime_error("map progression: unknown key '" + k + "' (summonPoints)");
        }
        Json wrap = Json::object();
        wrap.set("summonPoints", map["progression"]["summonPoints"]);
        std::vector<lg::SummonPointDef> extra;
        try { extra = lg::readSummonPoints(wrap); } catch (const JsonError& e) { throw std::runtime_error(std::string("map progression: ") + e.what()); }
        for (auto& p : extra) {
            auto it = std::find_if(PC.points.begin(), PC.points.end(), [&](const lg::SummonPointDef& q) { return q.id == p.id; });
            if (it != PC.points.end()) *it = p; else PC.points.push_back(p);
        }
        std::sort(PC.points.begin(), PC.points.end(), [](const lg::SummonPointDef& a, const lg::SummonPointDef& b) { return a.id < b.id; });
    }
    w.setResource<ProgressionConfig>(PC);
    ProgressionStore& st = w.setResource<ProgressionStore>();
    assignSides<SideProgression>(sim.world(), SideProgression{});
    lg::seedPerks(st.perks, sim.config().seed ^ 0x50524f47ull);
    for (const auto& pi : sim.players()) {
        const uint8_t p = pi.slot;
        if (!PC.rules->players.empty() && !std::binary_search(PC.rules->players.begin(), PC.rules->players.end(), p)) continue;
        lg::BattleDeck deck = deckFor(PC, map, p);
        auto err = lg::battleDeckError(PC.rules->defs.units, PC.rules->defs.deck, deck, [&](int64_t id) { return PC.rules->defs.perks.contains(id); });
        if (!err.empty()) throw std::runtime_error("progression: deck of player " + std::to_string(p) + ": " + err);
        if (!lg::addPlayer(PC.rules->defs, st.perks, deck, 0)) throw std::runtime_error("progression: player " + std::to_string(p) + " could not join (too many perks?)");
        lg::addSummoner(PC.summon, st.summons, p, 0);
    }
    adoptHeroes(sim, m, st);
}

// ================================================================= unit table

static void registerUnit(Simulation& sim, GameCore& m, ProgressionStore& st, Entity e, uint8_t player, int slot, uint8_t bearer) {
    (void)st;
    World& w = sim.world();
    if (w.has<ProgUnit>(e)) return;
    w.add<ProgUnit>(e, ProgUnit{player, int8_t(slot), bearer});
    // a fresh unit at its type's health gets the perked maximum
    if (auto* u = w.tryGet<Unit>(e)) {
        const Real base = m.rules().types[u->type].maxHp;
        if (u->hp == base) u->hp = m.stat(sim, e, Stat::MaxHp);
    }
}

Entity progressionHeroOf(Simulation& sim, uint8_t player) {
    const ProgressionStore* st = progressionStore(sim);
    if (!st) return kNullEntity;
    World& w = sim.world();
    for (Entity e : entitiesByPacked<ProgUnit>(w)) {
        const ProgUnit& u = *w.tryGetConst<ProgUnit>(e);
        if (u.player == player && u.bearer == kProgBearerHero && w.has<Unit>(e) && w.get<Unit>(e).hp > Real{}) return e;
    }
    return kNullEntity;
}

static void adoptHeroes(Simulation& sim, GameCore& m, ProgressionStore& st) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    World& w = sim.world();
    // removed entities took their ProgUnit with them (ECS-only E2.3)
    const DirectControlRules* td = directControlRules(sim.world());
    for (auto& [player, p] : st.perks.players) {
        const uint8_t slot = uint8_t(player);
        if (progressionHeroOf(sim, slot).valid()) continue;
        Entity hero = td ? directControlHeroOf(sim, slot) : kNullEntity;
        if (!hero.valid() && !p.deck.slots.empty()) {
            auto ut = PC.rules->unitType.find(p.deck.slots[0].unit);
            if (ut != PC.rules->unitType.end())
                w.each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
                    if (!hero.valid() && o.player == slot && u.type == ut->second && u.hp > Real{} && !w.has<ProgUnit>(e)) hero = e;
                });
        }
        if (hero.valid()) registerUnit(sim, m, st, hero, slot, 0, uint8_t(kProgBearerHero));
    }
}

// ================================================================= events


// ================================================================= actions

bool progressionGrantXp(Simulation& sim, GameCore& m, uint8_t player, int64_t amount, bool pickup) { return callMatch(sim, MatchCall::ProgressionGrantXp, MatchArgs().add(int64_t(player)).add(amount).add(int64_t(pickup))) != 0; }

bool progressionGrantPerk(Simulation& sim, GameCore& m, uint8_t player, int64_t perk, int slot) { return callMatch(sim, MatchCall::ProgressionGrantPerk, MatchArgs().add(int64_t(player)).add(perk).add(int64_t(slot))) != 0; }

bool progressionChoose(Simulation& sim, GameCore& m, uint8_t player, uint32_t revision, int index) { return callMatch(sim, MatchCall::ProgressionChoose, MatchArgs().add(int64_t(player)).add(int64_t(revision)).add(int64_t(index))) != 0; }

bool progressionReroll(Simulation& sim, GameCore& m, uint8_t player, uint32_t revision) { return callMatch(sim, MatchCall::ProgressionReroll, MatchArgs().add(int64_t(player)).add(int64_t(revision))) != 0; }

bool progressionOpen(Simulation& sim, GameCore& m, uint8_t player) { return callMatch(sim, MatchCall::ProgressionOpen, MatchArgs().add(int64_t(player))) != 0; }

bool progressionClose(Simulation& sim, uint8_t player) {
    ProgressionStore* st = progressionStore(sim);
    if (!st || !lg::closeOffer(st->perks, player)) return false;
    const auto* p = lg::progressOf(st->perks, player);
    sim.emit({kEvProgOffer, player, progressionHeroOf(sim, player), kNullEntity, int64_t(p->offer.revision) | int64_t(ProgOfferEv::Closed) << 40, {}});
    return true;
}

// ================================================================= the system

bool progressionAtCircle(Simulation& sim, GameCore& m, uint8_t player) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    Entity h = progressionHeroOf(sim, player);
    if (!h.valid()) return false;
    const Vec3 at = sim.world().get<Transform>(h).pos;
    const int64_t team = m.teamOf(sim, player);
    for (auto& d : PC.points) {
        if (d.team && d.team != team) continue;
        const Real dx = at.x - d.position.x, dz = at.z - d.position.z;
        if (dx * dx + dz * dz <= d.radius * d.radius) return true;
    }
    return false;
}

// ================================================================= unit pipeline hooks

int64_t progressionStatOf(Simulation& sim, Entity e, int64_t stat, int64_t base) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    const ProgressionStore* st = progressionStore(sim);
    const ProgUnit* pu = st ? sim.world().tryGet<ProgUnit>(e) : nullptr;
    const lg::PlayerProgress* p = pu ? lg::progressOf(st->perks, pu->player) : nullptr;
    if (!p) return base;
    return lg::evaluateStat(PC.rules->defs, *p, stat, base, pu->slot, pu->bearer);
}

void progressionModStat(Simulation& sim, const GameCore& m, Entity e, Stat s, Real& value) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    const int64_t id = libStat(s);
    if (!id) return;
    const ProgressionStore* st = progressionStore(sim);
    const ProgUnit* pu = st ? sim.world().tryGet<ProgUnit>(e) : nullptr;
    const lg::PlayerProgress* p = pu ? lg::progressOf(st->perks, pu->player) : nullptr;
    if (!p || p->mods.empty()) return;
    const UnitType& t = m.rules().types[sim.world().get<Unit>(e).type];
    std::vector<lg::StatStep> steps;   // no effect on this stat: the engine value stays exact (no milli rounding)
    auto eval = [&](int64_t base) { steps.clear(); return lg::evaluateStat(PC.rules->defs, *p, id, base, pu->slot, pu->bearer, &steps); };
    switch (s) {
        case Stat::Range: {   // a bonus on top of the weapon range: the pipeline sees the whole range
            const Real wr = maxWeaponRange(t);
            const int64_t r = eval(toMilli(wr + value));
            if (!steps.empty()) value = fromMilli(r) - wr;
            break;
        }
        case Stat::AttackSpeed: {   // fireInterval in ms of the first weapon: interval = cooldown / attack speed
            if (t.weapons.empty() || value <= Real{} || t.weapons[0].cooldown <= Real{}) return;
            const Real cd = t.weapons[0].cooldown;
            const int64_t after = eval(toMilli(cd / value));
            if (!steps.empty()) value = after <= 0 ? Real::fromInt(1000) : fxMin(Real::fromInt(1000), cd * 1000 / after);
            break;
        }
        default: {
            const int64_t r = eval(toMilli(value));
            if (!steps.empty()) value = fromMilli(r);
            break;
        }
    }
}

const projectile::ProjectileFlight* progressionVariantFlight(const World& w, int weapon) {
    const ProgressionConfig& PC = rulesOf(w);
    const int v = progressionVariantIndex(weapon);
    return PC.rules && v >= 0 && size_t(v) < PC.rules->variants.size() ? &PC.rules->variants[size_t(v)].flight : nullptr;
}

int progressionFireCount(Simulation& sim, Entity firer) {
    const ProgressionStore* st = progressionStore(sim);
    if (!st || !sim.world().tryGet<ProgUnit>(firer)) return 1;
    const int64_t n = progressionStatOf(sim, firer, lg::perk_stat::FireCount, 1000);   // milli bullets, like every stat
    return int(std::clamp<int64_t>(n / 1000, 1, 8));
}

bool progressionPausesGameplay(Simulation& sim) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    if (!PC.rules->pauseOnOffer) return false;
    const ProgressionStore* st = progressionStore(sim);
    if (!st) return false;
    for (auto& [player, p] : st->perks.players) if (p.offer.open) return true;
    return false;
}

// ================================================================= hash / save

void hashProgression(Simulation& sim, Hasher& h) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    const ProgressionStore* st = progressionStore(sim);
    if (!st) return;
    h.u64(PC.rules->defsHash); h.u64(PC.rules->configHash);
    h.u64(lg::progressionHash(st->perks));
    h.u64(lg::progressionHash(st->pickups));
    h.u64(lg::progressionHash(st->summons));
    const World& cw = sim.world();
    const auto pus = entitiesByPacked<ProgUnit>(cw);
    h.u32(uint32_t(pus.size()));
    for (Entity e : pus) { const ProgUnit& u = *cw.tryGetConst<ProgUnit>(e); h.u64(e.packed()); h.u32(u.player); h.i32(u.slot); h.u32(u.bearer); if (PC.rules->anyNth) h.u32(u.shots); }
    for (size_t s = 0; s < sideCount<SideProgression>(cw); ++s) h.u32(sideOf<SideProgression>(cw, s).magnet);
    for (size_t s = 0; s < sideCount<SideProgression>(cw); ++s) h.i64(sideOf<SideProgression>(cw, s).kills);
    h.u32(uint32_t(st->orbQueue.size()));
    for (auto& o : st->orbQueue) { h.i64(o.owner); h.i64(o.value); h.v3(o.position); }
}

namespace {
struct ProgUnitRow { uint64_t entity = 0; ProgUnit unit; };   // save stream row: packed handle + component
void io(Archive& a, ProgUnitRow& r) { a(r.entity, r.unit.player, r.unit.slot, r.unit.bearer); }
} // namespace

void ioProgression(Simulation& sim, Archive& a) {
    const ProgressionConfig& PC = rulesOf(sim.world());
    ProgressionStore* st = progressionStore(sim);
    if (!st) { a.fail(); return; }
    World& w = sim.world();
    // magnet / kills are SideProgression components (ECS-only E1.5); the stream keeps the former slot-ordered lists
    auto magnet = gatherSides(w, &SideProgression::magnet);
    auto kills = gatherSides(w, &SideProgression::kills);
    // progression units are ProgUnit components (ECS-only E2.3); the stream keeps the packed-sorted list
    std::vector<ProgUnitRow> units;
    if (a.writing()) for (Entity e : entitiesByPacked<ProgUnit>(w)) units.push_back({e.packed(), w.get<ProgUnit>(e)});
    a(st->perks, st->pickups, st->summons, units, magnet, kills);
    uint32_t n = uint32_t(st->orbQueue.size());
    a(n);
    if (!a.writing()) { if (n > lg::kPickupMaxSpawns) { a.fail(); return; } st->orbQueue.resize(n); }
    for (auto& o : st->orbQueue) a(o.owner, o.value, o.position);
    if (PC.rules->anyNth) for (auto& u : units) a(u.unit.shots);   // everyNth counters (games without such perks: not saved)
    if (!a.writing()) {
        const size_t slots = sim.players().size() + 1;
        bool sorted = std::is_sorted(units.begin(), units.end(), [](const ProgUnitRow& x, const ProgUnitRow& y) { return x.entity < y.entity; });
        for (Entity e : entitiesByPacked<ProgUnit>(w)) w.remove<ProgUnit>(e);
        for (auto& r : units) {
            const Entity e = Entity::fromPacked(r.entity);
            if (!w.alive(e) || w.has<ProgUnit>(e)) { sorted = false; break; }
            w.add<ProgUnit>(e, r.unit);
        }
        if (!lg::valid(st->perks) || !lg::valid(st->pickups) || !lg::valid(st->summons) || !sorted ||
            magnet.size() != slots || kills.size() != slots || !scatterSides(w, std::move(magnet), &SideProgression::magnet) ||
            !scatterSides(w, std::move(kills), &SideProgression::kills)) a.fail();
    }
}

} // namespace nemi::game
