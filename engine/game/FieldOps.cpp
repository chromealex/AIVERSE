// Field operations (FieldOps.h): repair / reclaim / assist / patrol work, self-destruct, stockpiles and
// interceptors, ambient income (wind, tide), aircraft attack runs, repair pads.
#include "FieldOps.h"
#include <algorithm>
#include <stdexcept>
#include "../core/Archive.h"
#include "../core/Hash.h"
#include "Systems.h"

namespace nemi::game {
using namespace detail;

namespace {
[[noreturn]] void bad(const std::string& where, const std::string& what) { throw std::runtime_error(where + ": " + what); }

void amounts(const Rules& R, const std::string& where, const Json& j, std::vector<Amount>& out) {
    if (j.isNull()) return;
    if (!j.isObject()) bad(where, "expected an object {\"resource\": amount}");
    for (const auto& [id, v] : j.members()) {
        const int r = R.findResource(id);
        if (r < 0) bad(where, "unknown resource '" + id + "'");
        out.push_back({uint16_t(r), v.fx()});
    }
}

} // namespace

namespace {
const FieldOpsRules kNoFieldOps{};
const FieldOpsRules& rulesOf(const World& w) { const FieldOpsRules* r = fieldOpsRules(w); return r ? *r : kNoFieldOps; }
} // namespace

const FieldOpsRules* fieldOpsRules(const World& w) { return w.resourceConst<FieldOpsRules>(); }
FieldOpsStore* fieldOpsStore(Simulation& sim) { return fieldOpsRules(sim.world()) ? sim.world().resource<FieldOpsStore>() : nullptr; }

void setupFieldOps(Simulation& sim, GameCore& m, const Json& rulesJson, const Json& map) {
    World& w = sim.world();
    FieldOpsRules F;
    const Rules& R = m.rules();
    F.types.assign(R.types.size(), {});
    bool any = false;
    if (const Json& j = rulesJson["repair"]; !j.isNull()) {
        if (!j.isObject()) bad("rules repair", "expected an object {\"cost\": 0, \"units\": true}");
        F.repairCost = fxMax(Real{}, j.getFx("cost", F.repairCost));
        F.repairUnits = j.getBool("units", false);
        any = true;
    }
    if (const Json& j = rulesJson["reclaim"]; !j.isNull()) {
        if (!j.isObject()) bad("rules reclaim", "expected an object {\"units\": true, \"refund\": 1}");
        F.reclaimUnits = j.getBool("units", true);
        F.reclaimRefund = fxMax(Real{}, j.getFx("refund", F.reclaimRefund));
        any = true;
    }
    if (const Json& j = rulesJson["selfDestruct"]; !j.isNull()) {
        if (j.isObject()) F.selfDestructTime = j.getFx("time", F.selfDestructTime);
        F.selfDestructOn = j.isObject() || j.boolean(false);
        if (F.selfDestructTime < Real{}) bad("rules selfDestruct", "time must be >= 0");
        any = any || F.selfDestructOn;
    }
    // ambient: rules block, map block merged over it key by key
    for (const Json* aj : {&rulesJson["ambient"], &map["ambient"]}) {
        if (aj->isNull()) continue;
        if (!aj->isObject()) bad("ambient", "expected an object {\"wind\": {...}, \"tidal\": n}");
        if (const Json& wj = (*aj)["wind"]; !wj.isNull()) {
            if (!wj.isObject()) bad("ambient wind", "expected an object {\"min\", \"max\", \"every\": [a, b]}");
            F.ambient.wind = true;
            F.ambient.windMin = wj.getFx("min", F.ambient.windMin);
            F.ambient.windMax = wj.getFx("max", F.ambient.windMax);
            if (const Json& ev = wj["every"]; ev.isArray() && ev.size() == 2) { F.ambient.everyMin = ev[size_t(0)].fx(); F.ambient.everyMax = ev[size_t(1)].fx(); }
            else if (ev.isNumber()) F.ambient.everyMin = F.ambient.everyMax = ev.fx();
            if (F.ambient.windMax < F.ambient.windMin || F.ambient.everyMin <= Real{} || F.ambient.everyMax < F.ambient.everyMin)
                bad("ambient wind", "needs min <= max and 0 < every[0] <= every[1]");
        }
        F.ambient.tidal = aj->getFx("tidal", F.ambient.tidal);
        any = true;
    }
    for (const auto& [id, tj] : rulesJson["types"].members()) {
        if (!tj.isObject()) continue;
        const int ti = R.findType(id);
        if (ti < 0) continue;
        FieldOpsTypeDef& d = F.types[size_t(ti)];
        const UnitType& ut = R.types[size_t(ti)];
        const std::string where = "type '" + id + "'";
        d.assist = tj.getBool("assist", false);
        d.patrolWork = tj.getBool("patrolWork", false);
        if (const Json& sj = tj["stockpile"]; !sj.isNull()) {
            if (!sj.isObject()) bad(where + " stockpile", "expected an object {\"max\", \"time\", \"cost\", \"abilities\"}");
            d.stockpile.max = int(sj.getInt("max", 1));
            d.stockpile.time = sj.getFx("time", d.stockpile.time);
            if (d.stockpile.max <= 0 || d.stockpile.time <= Real{}) bad(where + " stockpile", "max and time must be > 0");
            amounts(R, where + " stockpile cost", sj["cost"], d.stockpile.cost);
            if (const Json& ab = sj["abilities"]; ab.isArray()) {
                d.stockpile.abilities = 0;
                for (const Json& a : ab.items()) {
                    int k = -1;
                    for (size_t i = 0; i < ut.abilities.size() && i < 8; ++i) if (ut.abilities[i].id == a.str()) k = int(i);
                    if (k < 0) bad(where + " stockpile abilities", "unknown ability '" + a.str() + "' of this type");
                    d.stockpile.abilities |= uint8_t(1u << k);
                }
            }
            F.anyStock = true;
        }
        if (const Json& ij = tj["intercept"]; !ij.isNull()) {
            if (!ij.isObject()) bad(where + " intercept", "expected an object {\"radius\", \"tags\": [...]}");
            d.intercept.radius = ij.getFx("radius");
            if (d.intercept.radius <= Real{}) bad(where + " intercept", "radius must be > 0");
            for (const Json& tg : ij["tags"].items()) {
                const uint64_t bit = R.tagMask(tg.str());
                if (!bit) bad(where + " intercept tags", "no type has the tag '" + tg.str() + "'");
                d.intercept.tags |= bit;
            }
            if (!d.intercept.tags) bad(where + " intercept", "needs \"tags\": the shooters whose projectiles it stops");
            F.anyIntercept = true;
        }
        if (const Json& aj = tj["ambientIncome"]; !aj.isNull()) {
            if (!aj.isObject()) bad(where + " ambientIncome", "expected an object {\"wind\": {\"energy\": 1}, \"tidal\": {...}}");
            for (const auto& [src, rj] : aj.members()) {
                const uint8_t s = src == "wind" ? 0 : src == "tidal" ? 1 : 0xFF;
                if (s == 0xFF) bad(where + " ambientIncome", "unknown source '" + src + "' (wind, tidal)");
                std::vector<Amount> am;
                amounts(R, where + " ambientIncome " + src, rj, am);
                for (auto& a : am) d.ambient.push_back({s, a.res, a.value});
            }
        }
        if (const Json& rj = tj["attackRun"]; !rj.isNull()) {
            d.overshoot = rj.isObject() ? rj.getFx("overshoot", Real::fromInt(4)) : Real::fromInt(4);
            if (d.overshoot <= Real{}) bad(where + " attackRun", "overshoot must be > 0");
            F.anyRun = true;
        }
        if (const Json& pj = tj["repairPad"]; !pj.isNull()) {
            if (!pj.isObject()) bad(where + " repairPad", "expected an object {\"heal\", \"radius\"}");
            d.padHeal = pj.getFx("heal");
            d.padRadius = pj.getFx("radius", d.padRadius);
            if (d.padHeal <= Real{}) bad(where + " repairPad", "heal must be > 0");
            F.anyPad = true;
        }
        d.seekRepair = tj.getFx("seekRepair");
        F.anyPatrol = F.anyPatrol || d.patrolWork;
        F.anyAssist = F.anyAssist || d.assist;
        any = any || d.assist || d.patrolWork || d.stockpile.max > 0 || d.intercept.radius > Real{} || !d.ambient.empty() ||
              d.overshoot > Real{} || d.padHeal > Real{} || d.seekRepair > Real{};
    }
    F.enabled = any;
    if (!F.enabled) { w.eraseResource<FieldOpsRules>(); w.eraseResource<FieldOpsStore>(); return; }
    const Real windMin = F.ambient.windMin;
    w.setResource<FieldOpsRules>(std::move(F));
    w.setResource<FieldOpsStore>().wind = windMin;
}

// ---------------------------------------------------------------- commands

// ---------------------------------------------------------------- reclaim order

// ---------------------------------------------------------------- hooks

int fieldOpsStockpile(Simulation& sim, Entity e) {
    const FieldOpsRules& F = rulesOf(sim.world());
    auto* st = fieldOpsStore(sim);
    if (!st) return -1;
    auto* u = sim.world().tryGet<Unit>(e);
    if (!u || u->type >= F.types.size() || F.types[u->type].stockpile.max <= 0) return -1;
    const auto* sp = sim.world().tryGetConst<FieldStockpile>(e);
    return sp ? sp->count : 0;
}

bool fieldOpsCastReady(Simulation& sim, Entity caster, int ability) {
    const FieldOpsRules& F = rulesOf(sim.world());
    if (!F.anyStock || ability < 0 || ability >= 8) return true;
    auto* u = sim.world().tryGet<Unit>(caster);
    if (!u || u->type >= F.types.size()) return true;
    const StockpileDef& sd = F.types[u->type].stockpile;
    if (sd.max <= 0 || !(sd.abilities & (1u << ability))) return true;
    return fieldOpsStockpile(sim, caster) > 0;
}

uint32_t fieldOpsSelfDestructAt(Simulation& sim, Entity e) {
    auto* st = fieldOpsStore(sim);
    if (!st) return 0;
    const auto* sd = sim.world().tryGetConst<FieldSelfDestruct>(e);
    return sd ? sd->at : 0;
}

// ---------------------------------------------------------------- tick

// ---------------------------------------------------------------- hash / save

void hashFieldOps(Simulation& sim, Hasher& h) {
    auto* st = fieldOpsStore(sim);
    if (!st) return;
    h.fx(st->wind); h.u32(st->nextWind);
    const World& w = sim.world();
    const auto sd = entitiesByIndex<FieldSelfDestruct>(w), sp = entitiesByIndex<FieldStockpile>(w), ar = entitiesByIndex<FieldAttackRun>(w);
    h.u32(uint32_t(sd.size())); for (Entity e : sd) { h.u32(e.index); h.u32(w.tryGetConst<FieldSelfDestruct>(e)->at); }
    h.u32(uint32_t(sp.size())); for (Entity e : sp) { const auto& s = *w.tryGetConst<FieldStockpile>(e); h.u32(e.index); h.i32(s.count); h.fx(s.progress); }
    h.u32(uint32_t(ar.size())); for (Entity e : ar) { const auto& r = *w.tryGetConst<FieldAttackRun>(e); h.u32(e.index); h.u32(r.target.index); h.v3(r.goal); h.v3(r.dir); }
}

void ioFieldOps(Simulation& sim, Archive& a) {
    auto* st = fieldOpsStore(sim);
    if (!st) return;
    a(st->wind, st->nextWind);
    // the per-unit components, in entity index order (the former sorted store lists)
    World& w = sim.world();
    ioByIndex<FieldSelfDestruct>(a, w, [&](FieldSelfDestruct& c) { a(c.at); });
    ioByIndex<FieldStockpile>(a, w, [&](FieldStockpile& c) { a(c.count, c.progress); });
    ioByIndex<FieldAttackRun>(a, w, [&](FieldAttackRun& c) { a(c.target, c.goal, c.dir); });
}

} // namespace nemi::game
