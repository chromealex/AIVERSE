// Fidelity mechanics: what the sample games need to play like their originals.
//   damage     the damage pipeline of every game: weapon bonuses vs tags, melee / pierce armor,
//              armor models subtract / percent / classes, shields
//   heroes     skill points and learned levels, hero limit and tiers, free first hero, revive with level
//   economy    gatherers per node, upkeep per resource / on income,
//              power fields (pylons), parallel queues (reactor), territory income per cell (DK mana),
//              cost growing with the number owned (DK imps)
//   units      crews: snipers kill drivers, any robot mans an empty vehicle ; infection;
//              eaters that submerge and resurface (Dune sandworm); death payloads (TA commander)
//   garrisons  upgrades paid with units, losing a level when captured, units staying home, clashes on the
//              road, forge-like player mods, resources gained on kills / captures / upgrades
// Everything runs only when the rules use one of these blocks (Rules::originals), so other games keep
// their exact checksums.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
int heroCount(const Rules& rules, const PlayerEconomy& eco) {
    int n = 0;
    for (size_t k = 0; k < rules.types.size(); ++k) if (rules.types[k].hero && k < eco.typeCountAll.size()) n += eco.typeCountAll[k];
    return n;
}
} // namespace

// ================================================================= damage

// ================================================================= death

// ================================================================= heroes

void GameCore::onHeroSpawn(Simulation& sim, Entity e, uint8_t owner) {
    World& w = sim.world();
    auto* h = w.tryGet<Hero>(e);
    if (!h || owner == 0 || owner >= sideEconomySlots(w)) return;
    auto& eco = sideEconomy(w, owner);
    Unit& u = w.get<Unit>(e);
    if (rules_->heroes.skills) h->points = 1;
    auto& dead = eco.deadHeroes;
    for (size_t k = 0; k < dead.size(); ++k) {
        if (dead[k].type != u.type) continue;
        h->level = dead[k].level;
        h->xp = dead[k].xp;
        std::copy(std::begin(dead[k].skill), std::end(dead[k].skill), h->skill);
        int spent = 0;
        for (auto s : h->skill) spent += s;
        h->points = uint8_t(std::max(0, (rules_->heroes.skills ? h->level : 0) - spent));
        u.hp = stat(sim, e, Stat::MaxHp);
        dead.erase(dead.begin() + long(k));
        break;
    }
    eco.heroesMade++;
}

bool GameCore::heroAllowed(Simulation& sim, uint8_t player, uint16_t type) const {
    if (player == 0 || player >= sideEconomySlots(sim.world()) || !rules_->types[type].hero) return true;
    const auto& eco = sideEconomy(sim.world(), player);
    int have = heroCount(*rules_, eco);
    if (rules_->heroes.max > 0 && have >= rules_->heroes.max) return false;
    const auto& tiers = rules_->heroes.tiers;
    if (!tiers.empty() && size_t(have) < tiers.size()) {
        bool ok = false;
        for (size_t k = size_t(have); k < tiers.size(); ++k) if (eco.typeCount[tiers[k]] > 0) ok = true;
        if (!ok) return false;
    }
    return true;
}

std::vector<Amount> GameCore::trainCost(Simulation& sim, uint8_t player, uint16_t type, Real* timeMult) const {
    const UnitType& t = rules_->types[type];
    std::vector<Amount> cost = t.cost;
    if (timeMult) *timeMult = kOne;
    if (player == 0 || player >= sideEconomySlots(sim.world())) return cost;
    const auto& eco = sideEconomy(sim.world(), player);
    if (t.costGrowth != Real{}) {
        int owned = eco.typeCountAll[type];
        for (auto& c : cost) c.value = c.value + c.value * t.costGrowth * owned;
    }
    if (!t.hero) return cost;
    for (auto& d : eco.deadHeroes) {
        if (d.type != type || !rules_->heroes.revive) continue;
        Real f = rules_->heroes.reviveShare + rules_->heroes.revivePerLevel * (d.level - 1);
        for (auto& c : cost) {
            c.value = c.value * f;
            for (auto& m : rules_->heroes.reviveMaxCost) if (m.res == c.res) c.value = fxMin(c.value, m.value);
        }
        if (timeMult) {
            Real tm = rules_->heroes.reviveTimeShare * f;
            if (rules_->heroes.reviveMaxTime > Real{} && t.buildTime > Real{}) tm = fxMin(tm, rules_->heroes.reviveMaxTime / t.buildTime);
            *timeMult = tm;
        }
        return cost;
    }
    if (rules_->heroes.freeFirst && eco.heroesMade == 0 && heroCount(*rules_, eco) == 0) cost.clear();
    return cost;
}

bool GameCore::skillLearned(Simulation& sim, Entity e, int index) const {
    auto* h = sim.world().tryGet<Hero>(e);
    return !h || index < 0 || index >= 8 || h->skill[index] > 0;
}

// ================================================================= economy

// Gather multiplier (upkeep) of a player for a resource: per resource when tiers name resources (economyOriginals).
Real GameCore::gatherMultFor(Simulation& sim, uint8_t player, int res) const {
    if (player >= sideEconomySlots(sim.world())) return kOne;
    const auto& p = sideEconomy(sim.world(), player);
    if (rules_->originals && res >= 0 && size_t(res) < p.gatherMultRes.size()) return p.gatherMultRes[size_t(res)];
    return p.gatherMult;
}

int GameCore::gatherersAt(Simulation& sim, Entity node) const {
    CoreScratch& cs = coreScratch(sim.world());
    if (cs.gatherCountTick != sim.tick() || cs.gatherRestoreSerial != sim.stateRestoreSerial()) {
        cs.gatherCount.clear();
        sim.world().eachExistingConst<Orders>([&](Entity, const Orders& ord) {
            if (ord.queue.empty() || ord.queue.front().type != OrderType::Gather || ord.queue.front().state != 2) return;
            const Entity target = ord.queue.front().target;
            if (sim.world().alive(target)) cs.noteGatherer(target);
        });
        cs.gatherCountTick = sim.tick();
        cs.gatherRestoreSerial = sim.stateRestoreSerial();
    }
    return cs.gatherCount.hasEntity(node) ? int(cs.gatherCount.get(node.index)) : 0;
}

bool GameCore::inField(Simulation& sim, uint8_t player, int16_t field, Vec3 centre, const UnitType&) const {
    bool in = false;
    sim.world().each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& tr) {
        if (in || o.player != player || (u.flags & kUnitUnderConstruction) || u.hp <= Real{}) return;
        const UnitType& pt = rules_->types[u.type];
        if (pt.fieldId == field && dist2D(tr.pos, centre) <= pt.fieldRadius) in = true;
    });
    return in;
}

Real GameCore::playerModsStat(Simulation& sim, uint8_t player, uint16_t type, Stat s, Real& mul) const {
    Real add{};
    if (player == 0 || player >= sideEconomySlots(sim.world())) return add;
    const auto& eco = sideEconomy(sim.world(), player);
    for (uint16_t src : rules_->playerModTypes) {
        const UnitType& st = rules_->types[src];
        int n = src < eco.typeCount.size() ? eco.typeCount[src] : 0;
        if (st.playerModsMax > 0) n = std::min(n, st.playerModsMax);
        if (n <= 0) continue;
        for (size_t i = 0; i < st.playerMods.size(); ++i) {
            const auto& [target, mod] = st.playerMods[i];
            if (mod.stat != s || !rules_->matches(target, type)) continue;
            add += mod.add * n;
            const auto* table = i < st.playerModsByCount.size() && !st.playerModsByCount[i].empty() ? &st.playerModsByCount[i] : nullptr;
            if (table) mul = mul * (*table)[size_t(std::min(n, int(table->size())) - 1)];
            else for (int k = 0; k < n; ++k) mul = mul * mod.mul;
        }
    }
    for (uint16_t r : rules_->perUnitResources) {
        int n = int(fxMax(Real{}, eco.stock[r]).floorInt());
        if (n <= 0) continue;
        for (auto& [tags, mod] : rules_->resources[r].perUnitMods) {
            if (mod.stat != s || (tags && !(rules_->types[type].tags & tags))) continue;
            add += mod.add * n;
            for (int k = 0; k < n; ++k) mul = mul * mod.mul;
        }
    }
    if (!modes_->levels.empty()) add += modesLevelStat(sim, player, type, s, mul);   // resource levels (Modes.cpp)
    return add;
}

// ================================================================= garrisons

// ================================================================= crews

bool GameCore::canCrew(Simulation& sim, Entity unit, Entity vehicle) const {
    World& w = sim.world();
    if (!w.alive(unit) || !w.alive(vehicle) || unit == vehicle || !w.has<Unit>(vehicle)) return false;
    const UnitType& ut = rules_->types[w.get<Unit>(unit).type];
    const UnitType& vt = rules_->types[w.get<Unit>(vehicle).type];
    if (!vt.crewed || w.get<Owner>(vehicle).player != 0 || w.get<Unit>(vehicle).hp <= Real{}) return false;
    if (ut.crews) return true;
    return vt.crewOpen && !ut.structure && !ut.crewed && w.has<Mobile>(unit) && (!vt.crewAccepts || (ut.tags & vt.crewAccepts));
}

// ================================================================= per tick

void GameCore::hashOriginals(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    for (auto& p : sideEconomies(sim.world())) {
        h.i32(p.heroesMade);
        h.u32(uint32_t(p.deadHeroes.size()));
        for (auto& d : p.deadHeroes) { h.u32(d.type); h.i32(d.level); h.fx(d.xp); }
    }
    for (auto& r : resurfaceQueue(std::as_const(w)).resurface) { h.u32(r.type); h.u32(r.owner); h.u32(r.at); }
    w.each<Shield>([&](Entity e, Shield& s) { h.u64(e.packed()); h.fx(s.value); h.u32(s.lastHit); });
    w.each<Eater>([&](Entity e, Eater& ea) { h.u64(e.packed()); h.i32(ea.kills); });
    w.each<Hero>([&](Entity e, Hero& hr) { h.u64(e.packed()); h.u32(hr.points); for (auto s : hr.skill) h.u32(s); });
}

} // namespace nemi::game
