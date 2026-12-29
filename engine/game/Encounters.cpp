// Boss encounters at run time (rules "encounters", Encounters.h): parsing into the boss-encounters library
// definitions, unit discovery, boss brains, mob behaviour -> unit orders, telegraph resolution -> damage + statuses,
// the encounter schedule, hashing and saving. Integer / Fixed maths only; loops in entity order or sorted vectors.
#include "Encounters.h"
#include "EncounterCastArchive.h"
#include "engine/mechanics/EncounterPacing.h"
#include "Systems.h"
#include "engine/mechanics/EncounterPersistence.h"
#include "../core/Archive.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <stdexcept>
#include <limits>

namespace nemi::game {
using namespace detail;

namespace {

[[noreturn]] void fail(const std::string& where, const std::string& what) { throw std::runtime_error(where + ": " + what); }

uint32_t ticksOf(Real s, uint32_t rate) { return s <= Real{} ? 0 : uint32_t(((s * int64_t(rate)) + kHalf).floorInt()); }
Real nonNeg(const Json& j, const char* key, Real def, const std::string& where) {
    Real v = j.getFx(key, def);
    if (v < Real{}) fail(where + "." + key, "must not be negative");
    return v;
}
uint32_t secs(const Json& j, const char* key, uint32_t defTicks, uint32_t rate, const std::string& where, uint32_t maxTicks = 36000) {
    if (!j.has(key)) return defTicks;
    uint32_t t = ticksOf(nonNeg(j, key, Real{}, where), rate);
    if (t > maxTicks) fail(where + "." + key, "too long");
    return t;
}
// multiplier (1 = unchanged) -> milli
int64_t milliOf(const Json& j, const char* key, int64_t def, const std::string& where, int64_t high = 100000) {
    if (!j.has(key)) return def;
    int64_t v = (nonNeg(j, key, Real{}, where) * 1000 + kHalf).floorInt();
    if (v > high) fail(where + "." + key, "too large");
    return v;
}
int typeIdx(const Rules& r, const std::string& id, const std::string& where) {
    int t = r.findType(id);
    if (t < 0) fail(where, "unknown unit type '" + id + "'");
    return t;
}
int statusIdx(const Rules& r, const std::string& id, const std::string& where) {
    int s = r.findStatus(id);
    if (s < 0 || size_t(s) >= r.userStatuses) fail(where, "unknown status '" + id + "' (rules \"statuses\")");
    return s;
}
Vec2 forwardOf(Real turns) { return {fxSinTurns(turns), fxCosTurns(turns)}; }
Real yawOf(Vec3 facing) { return (facing.x == Real{} && facing.z == Real{}) ? Real{} : fxAtan2Turns(facing.x, facing.z); }
int64_t idOf(Entity e) { return int64_t(e.packed()) + 1; }
bool liveUnit(World& w, Entity e) {
    if (!w.alive(e)) return false;
    auto* u = w.tryGet<Unit>(e);
    return u && u->hp > Real{} && !(u->flags & kUnitOffMap);
}
Real areaExtent(const lg::TelegraphDef& d) {
    Real off = fxAbs(d.offset.x) + fxAbs(d.offset.y);
    return (d.area.shape == lg::AreaShape::Line ? d.area.length : d.area.radius) + off;
}

// ---- persistence of the store (save + hash use the same bytes)
// The boss / add / mob components in packed-handle order (the former sorted store lists): count, then the packed
// entity and the fields of each. Loading replaces all of them.
template <class T, class Fn> void ioUnits(Archive& a, World& w, Fn&& fields) {
    if (a.writing()) {
        const auto list = entitiesByPacked<T>(w);
        uint32_t n = uint32_t(list.size());
        a(n);
        for (Entity e : list) { uint64_t key = e.packed(); a(key); fields(w.get<T>(e)); }
        return;
    }
    for (Entity e : entitiesByPacked<T>(w)) w.remove<T>(e);
    uint32_t n = 0;
    a(n);
    for (uint32_t i = 0; i < n && a.ok(); ++i) {
        uint64_t key = 0;
        a(key);
        T c{};
        fields(c);
        const Entity e = Entity::fromPacked(key);
        if (!a.ok() || !w.alive(e) || w.has<T>(e)) { a.fail(); return; }
        w.add<T>(e, std::move(c));
    }
}

void ioStore(Archive& a, World& w, EncounterStore& s) {
    using lg::io;
    ioUnits<EncBossState>(a, w, [&](EncBossState& b) { io(a, b.brain); a(b.target, b.participant, b.window, b.engaged, b.defeated, b.damageMilli, b.speedMilli, b.goal); });
    ioUnits<EncAdd>(a, w, [&](EncAdd& x) { a(x.boss, x.phase, x.wave); });
    ioUnits<EncMobState>(a, w, [&](EncMobState& m) { io(a, m.brain); a(m.priority, m.home, m.goal, m.order, m.readyAt); });
    auto& casts = *w.resource<EncounterCasts>();
    ioEncounterCasts(a, casts, encounterConfig(w)->rules.attacks.size());
    a(s.nextCast);
    if (!a.writing() && (!a.ok() || s.nextCast <= 0 ||
        (!casts.order.empty() && s.nextCast <= casts.world.get<EncCast>(casts.order.back()).t.id))) {
        a.fail();
        return;
    }
    io(a, s.schedule);
}

} // namespace


// ================================================================= data

EncounterRules parseEncounters(const Json& j, const Rules& rules, uint32_t rate) {
    EncounterRules R;
    if (!j.isObject()) return R;
    R.enabled = true;
    if (j.has("wavePacing")) {
        const auto& p=j["wavePacing"];
        if (!p.isObject() || p.size()!=1 || !p["maxRestTicks"].isNumber()) fail("encounters.wavePacing","expected maxRestTicks");
        const auto n=p.getInt("maxRestTicks");
        if (n<1 || n>lg::waveRestMaxTicks || p["maxRestTicks"].fx()!=Real::fromInt(n))
            fail("encounters.wavePacing.maxRestTicks","expected integer 1..36000");
        R.maxWaveRestTicks=static_cast<uint32_t>(n);
    }
    if (rate == 0) rate = 20;
    const size_t ntypes = rules.types.size();
    R.bossOfType.assign(ntypes, -1);
    R.mobOfType.assign(ntypes, -1);

    // ---- attacks
    for (auto& [id, a] : j["attacks"].members()) {
        const std::string w = "encounters.attacks." + id;
        if (!a.isObject()) fail(w, "expected an object");
        EncAttack ea; ea.id = id;
        lg::TelegraphDef d; d.id = int64_t(R.attacks.size()) + 1;
        const std::string shape = a.getStr("shape", "");
        if (shape == "circle") d.area.shape = lg::AreaShape::Circle;
        else if (shape == "cone") d.area.shape = lg::AreaShape::Cone;
        else if (shape == "line") d.area.shape = lg::AreaShape::Line;
        else if (shape == "ring") d.area.shape = lg::AreaShape::Ring;
        else fail(w + ".shape", "circle, cone, line or ring");
        auto positive = [&](const char* key, Real def) {
            Real v = nonNeg(a, key, def, w);
            if (v <= Real{}) fail(w + "." + key, "must be positive (" + shape + ")");
            return v;
        };
        if (d.area.shape == lg::AreaShape::Line) {
            d.area.length = positive("length", Real::fromInt(6));
            d.area.halfWidth = positive("width", Real::fromInt(2)) / 2;
        } else {
            d.area.radius = positive("radius", Real::fromInt(3));
        }
        if (d.area.shape == lg::AreaShape::Ring) d.area.inner = nonNeg(a, "inner", d.area.radius / 2, w);
        if (d.area.shape == lg::AreaShape::Cone) {
            Real deg = nonNeg(a, "angle", Real::fromInt(90), w);
            if (deg <= Real{} || deg > Real::fromInt(360)) fail(w + ".angle", "0 < angle <= 360 degrees (full opening)");
            d.area.halfAngle = deg / 720;
        }
        const std::string anchor = a.getStr("anchor", "source");
        if (anchor == "aim") d.anchor = lg::AreaAnchor::Aim;
        else if (anchor != "source") fail(w + ".anchor", "'source' (at the caster, facing the aim) or 'aim' (centred on the aimed point)");
        if (const Json& o = a["offset"]; o.isArray()) {
            if (o.size() != 2) fail(w + ".offset", "expected [right, forward]");
            d.offset = {o[0].fx(), o[1].fx()};
        }
        d.windup = secs(a, "windup", ticksOf(Real::fromRatio(3, 4), rate), rate, w);
        d.active = std::max<uint32_t>(1, secs(a, "active", 1, rate, w));
        d.recovery = secs(a, "recovery", ticksOf(Real::fromRatio(1, 2), rate), rate, w);
        d.interval = secs(a, "interval", 0, rate, w);
        d.cooldown = secs(a, "cooldown", 0, rate, w);
        const Real dmg = nonNeg(a, "damage", Real{}, w);
        d.damage = (dmg * 1000).floorInt();                      // milli damage: hits keep fractions
        d.damageMin = (nonNeg(a, "damageMin", dmg, w) * 1000).floorInt();
        if (d.damageMin > d.damage) fail(w + ".damageMin", "must not exceed damage");
        d.falloff = a.getBool("falloff", false);
        d.oncePerTarget = a.getBool("oncePerTarget", true);
        d.trackAim = a.getBool("trackAim", false);
        d.sweep = a.getBool("sweep", false);
        d.cancelOnSourceDeath = a.getBool("cancelOnDeath", true);
        d.friendlyFire = a.getBool("friendlyFire", false);
        d.minRange = nonNeg(a, "minRange", Real{}, w);
        d.maxRange = nonNeg(a, "maxRange", Real{}, w);
        if (d.interval > d.active) fail(w + ".interval", "must not exceed active");
        if (d.sweep && d.area.shape != lg::AreaShape::Line) fail(w + ".sweep", "only line attacks sweep");
        if (d.maxRange > Real{} && d.minRange > d.maxRange) fail(w + ".minRange", "above maxRange");
        const Real statusDur = nonNeg(a, "statusDuration", Real::fromInt(2), w);
        for (auto& s : a["statuses"].items()) {
            EncStatusHit h;
            if (s.isString()) { h.status = int16_t(statusIdx(rules, s.str(), w + ".statuses")); h.duration = statusDur; }
            else if (s.isObject()) { h.status = int16_t(statusIdx(rules, s.getStr("status", ""), w + ".statuses")); h.duration = nonNeg(s, "duration", statusDur, w + ".statuses"); }
            else fail(w + ".statuses", "status id or {\"status\": id, \"duration\": seconds}");
            ea.statuses.push_back(h);
        }
        if (ea.statuses.size() > lg::kTelegraphMaxStatuses) fail(w + ".statuses", "too many");
        for (size_t k = 0; k < ea.statuses.size(); ++k) d.statuses.push_back(int64_t(k) + 1);   // per-attack slot ids (the hit reports them)
        if (a.has("damageType")) {
            const std::string dt = a.getStr("damageType", "");
            auto it = std::find(rules.damageTypes.begin(), rules.damageTypes.end(), dt);
            if (it == rules.damageTypes.end()) fail(w + ".damageType", "unknown damage type '" + dt + "'");
            ea.damageType = uint16_t(it - rules.damageTypes.begin());
        }
        ea.ability = a.getStr("ability", "");
        ea.decal = a.getBool("decal", true);
        ea.reach = d.maxRange > Real{} ? d.maxRange : areaExtent(d);
        if (!lg::valid(d)) fail(w, "invalid attack (sizes, ranges or times out of bounds)");
        R.telegraphs[d.id] = d;
        R.attacks.push_back(std::move(ea));
    }
    auto attackRef = [&](const std::string& id, const std::string& where) {
        int k = R.findAttack(id);
        if (k < 0) fail(where, "unknown attack '" + id + "' (encounters.attacks)");
        return int64_t(k) + 1;
    };

    // ---- bosses (by unit type)
    for (auto& [tid, b] : j["bosses"].members()) {
        const std::string w = "encounters.bosses." + tid;
        if (!b.isObject()) fail(w, "expected an object");
        if (R.attacks.empty()) fail(w, "bosses need encounters.attacks");
        EncBossDef ed; ed.type = uint16_t(typeIdx(rules, tid, w));
        if (rules.types[ed.type].structure) fail(w, "a boss must be a mobile unit");
        ed.engage = nonNeg(b, "engageRange", ed.engage, w);
        ed.lose = fxMax(ed.engage, nonNeg(b, "loseRange", fxMax(ed.lose, ed.engage), w));
        ed.approach = nonNeg(b, "approach", ed.approach, w);
        ed.weaponDamage = b.getBool("weaponDamage", true);
        for (auto& s : b["immune"].items()) ed.immune.push_back(int16_t(statusIdx(rules, s.str(), w + ".immune")));
        std::sort(ed.immune.begin(), ed.immune.end());
        lg::BossDef bd; bd.id = int64_t(ed.type) + 1;
        bd.archetype = uint8_t(std::clamp<int64_t>(b.getInt("archetype", 0), 0, 8));
        const Json& phases = b["phases"];
        if (!phases.isArray() || phases.size() == 0) fail(w + ".phases", "list at least one phase");
        if (phases.size() > lg::kBossMaxPhases) fail(w + ".phases", "at most 16 phases");
        for (size_t i = 0; i < phases.size(); ++i) {
            const Json& p = phases[i];
            const std::string pw = w + ".phases[" + std::to_string(i) + "]";
            lg::BossPhaseDef pd; pd.id = int64_t(i) + 1;
            pd.hpBelowMilli = milliOf(p, "hpBelow", 1000, pw, 1000);
            pd.afterTicks = secs(p, "after", 0, rate, pw, 3600000);
            if (i > 0 && pd.hpBelowMilli >= 1000 && pd.afterTicks == 0) fail(pw, "needs \"hpBelow\" < 1 or \"after\" seconds");
            pd.damageMilli = milliOf(p, "damage", 1000, pw);
            pd.speedMilli = milliOf(p, "speed", 1000, pw);
            pd.cooldownMilli = milliOf(p, "cooldown", 1000, pw);
            if (pd.speedMilli != 1000) R.speedMods = true;
            pd.globalCooldown = secs(p, "globalCooldown", 0, rate, pw);
            pd.transitionTicks = secs(p, "transition", 0, rate, pw);
            const std::string mode = p.getStr("mode", "byRange");
            if (mode == "byRange") pd.mode = lg::PatternMode::ByRange;
            else if (mode == "sequence") pd.mode = lg::PatternMode::Sequence;
            else if (mode == "weighted") pd.mode = lg::PatternMode::Weighted;
            else fail(pw + ".mode", "byRange, sequence or weighted");
            for (auto& e : p["pattern"].items()) {
                lg::BossPatternEntry pe;
                if (e.isString()) pe.attack = attackRef(e.str(), pw + ".pattern");
                else {
                    pe.attack = attackRef(e.getStr("attack", ""), pw + ".pattern");
                    if (e.has("alternate")) pe.alternate = attackRef(e.getStr("alternate", ""), pw + ".pattern");
                    pe.minRange = nonNeg(e, "minRange", Real{}, pw + ".pattern");
                    pe.maxRange = nonNeg(e, "maxRange", Real{}, pw + ".pattern");
                    pe.weight = uint32_t(std::clamp<int64_t>(e.getInt("weight", 1), 1, 1000000));
                }
                pd.pattern.push_back(pe);
            }
            if (pd.pattern.size() > lg::kBossMaxPattern) fail(pw + ".pattern", "at most 32 entries");
            for (auto& a : p["adds"].items()) {
                const std::string aw = pw + ".adds";
                lg::AddWaveDef wd;
                wd.unit = int64_t(typeIdx(rules, a.getStr("unit", ""), aw)) + 1;
                wd.count = uint32_t(std::clamp<int64_t>(a.getInt("count", 1), 1, 256));
                wd.maxAlive = uint32_t(std::clamp<int64_t>(a.getInt("maxAlive", 0), 0, 4096));
                wd.every = secs(a, "every", 0, rate, aw, 3600000);
                wd.minRadius = nonNeg(a, "minRadius", wd.minRadius, aw);
                wd.maxRadius = fxMax(wd.minRadius, nonNeg(a, "maxRadius", fxMax(wd.maxRadius, wd.minRadius), aw));
                pd.adds.push_back(wd);
            }
            if (pd.adds.size() > lg::kBossMaxAdds) fail(pw + ".adds", "at most 8 waves");
            bd.phases.push_back(std::move(pd));
        }
        if (const Json& e = b["enrage"]; e.isObject()) {
            const std::string ew = w + ".enrage";
            bd.enrage.afterTicks = secs(e, "after", 0, rate, ew, 3600000);
            bd.enrage.hpBelowMilli = milliOf(e, "hpBelow", 0, ew, 1000);
            bd.enrage.damageMilli = milliOf(e, "damage", 1000, ew);
            bd.enrage.speedMilli = milliOf(e, "speed", 1000, ew);
            bd.enrage.cooldownMilli = milliOf(e, "cooldown", 1000, ew);
            if (bd.enrage.speedMilli != 1000) R.speedMods = true;
        }
        if (!lg::valid(bd, R.telegraphs)) fail(w, "invalid boss (phases, ranges or multipliers out of bounds)");
        if (ed.weaponDamage) {
            bool scaled = bd.enrage.damageMilli != 1000;
            for (auto& pd : bd.phases) scaled = scaled || pd.damageMilli != 1000;
            if (scaled) R.damageMods = true;
        }
        R.bossOfType[ed.type] = int16_t(R.bosses.size());
        R.bossSet[bd.id] = std::move(bd);
        R.bosses.push_back(std::move(ed));
    }

    // ---- mobs (by unit type)
    auto tagsOf = [&](const Json& list, const std::string& where) {
        uint64_t mask = 0;
        if (!list.isArray()) fail(where, "expected a list of unit type tags");
        for (auto& t : list.items()) {
            const uint64_t bit = rules.tagMask(t.str());
            if (!bit) fail(where, "unknown tag '" + t.str() + "' (no unit type has it)");
            mask |= bit;
        }
        return mask;
    };
    const uint64_t preferAll = j.has("preferTags") ? tagsOf(j["preferTags"], "encounters.preferTags") : 0;
    const Real preferRangeAll = nonNeg(j, "preferRange", Real{}, "encounters");
    for (auto& [tid, m] : j["mobs"].members()) {
        const std::string w = "encounters.mobs." + tid;
        if (!m.isObject()) fail(w, "expected an object");
        EncMobDef md; md.type = uint16_t(typeIdx(rules, tid, w));
        if (rules.types[md.type].structure) fail(w, "a mob must be a mobile unit");
        auto& c = md.cfg;
        c.aggroRange = nonNeg(m, "aggroRange", c.aggroRange, w);
        c.loseRange = nonNeg(m, "loseRange", fxMax(c.loseRange, c.aggroRange), w);
        if (c.loseRange < c.aggroRange) fail(w + ".loseRange", "must be at least aggroRange");
        c.stopDistance = nonNeg(m, "stopDistance", c.stopDistance, w);
        c.switchMargin = nonNeg(m, "switchMargin", c.switchMargin, w);
        c.wanderMin = nonNeg(m, "wanderMin", c.wanderMin, w);
        c.wanderMax = nonNeg(m, "wanderMax", fxMax(c.wanderMax, c.wanderMin), w);
        if (c.wanderMax < c.wanderMin) fail(w + ".wanderMax", "must be at least wanderMin");
        c.arriveRadius = nonNeg(m, "arriveRadius", c.arriveRadius, w);
        if (c.arriveRadius <= Real{}) fail(w + ".arriveRadius", "must be positive");
        c.leashRadius = nonNeg(m, "leash", Real{}, w);
        c.wanderDelay = secs(m, "wanderDelay", ticksOf(Real::fromInt(1), rate), rate, w);
        c.wanderLegTicks = std::max<uint32_t>(1, secs(m, "wanderLeg", ticksOf(Real::fromInt(5), rate), rate, w));
        c.wanderAttempts = uint32_t(std::clamp<int64_t>(m.getInt("wanderAttempts", 10), 1, 32));
        c.fleeBelowMilli = milliOf(m, "fleeBelow", 0, w, 1000);
        c.fleeRecoverMilli = milliOf(m, "fleeRecover", c.fleeBelowMilli, w, 1000);
        if (c.fleeRecoverMilli < c.fleeBelowMilli) fail(w + ".fleeRecover", "must be at least fleeBelow");
        c.fleeRange = nonNeg(m, "fleeRange", c.fleeRange, w);
        c.fleeTicks = secs(m, "fleeTime", ticksOf(Real::fromInt(3), rate), rate, w);
        c.wander = m.getBool("wander", true);
        c.spacingMilli = std::max<int64_t>(1, milliOf(m, "spacing", c.spacingMilli, w, 10000));
        c.correctionMilli = milliOf(m, "correction", c.correctionMilli, w, 1000);
        c.lookAhead = nonNeg(m, "lookAhead", c.lookAhead, w);
        c.maxNeighbours = uint32_t(std::clamp<int64_t>(m.getInt("neighbours", c.maxNeighbours), 0, int64_t(lg::kMobMaxNeighbours)));
        if (m.has("attack")) md.attack = int16_t(attackRef(m.getStr("attack", ""), w + ".attack") - 1);
        md.think = std::max<uint32_t>(1, secs(m, "think", ticksOf(Real::fromRatio(1, 5), rate), rate, w));
        md.flowDistance = nonNeg(m, "flowDistance", md.flowDistance, w);
        md.preferTags = m.has("preferTags") ? tagsOf(m["preferTags"], w + ".preferTags") : preferAll;
        md.preferRange = nonNeg(m, "preferRange", preferRangeAll, w);
        R.preferAny |= md.preferTags;
        if (!lg::valid(c)) fail(w, "invalid behaviour (ranges or times out of bounds)");
        R.mobOfType[md.type] = int16_t(R.mobs.size());
        R.mobs.push_back(md);
    }

    // ---- schedule
    if (const Json& s = j["schedule"]; s.isObject()) {
        const std::string w = "encounters.schedule";
        auto& d = R.schedule;
        d.personal = s.getBool("personal", true);
        d.rotation = s.getBool("rotation", false);
        d.archetypes = uint8_t(std::clamp<int64_t>(s.getInt("archetypes", 0), 0, 8));
        if (d.rotation && d.archetypes == 0) fail(w + ".archetypes", "rotation needs 1..8 archetypes");
        if (const Json& sd = s["spawnDistance"]; sd.isArray()) {
            if (sd.size() != 2) fail(w + ".spawnDistance", "expected [min, max]");
            R.spawnMin = sd[0].fx(); R.spawnMax = sd[1].fx();
            if (R.spawnMin < Real{} || R.spawnMax < R.spawnMin) fail(w + ".spawnDistance", "0 <= min <= max");
        }
        const Json& wins = s["windows"];
        if (wins.size() > lg::kScheduleMaxWindows) fail(w + ".windows", "at most 64 windows");
        for (size_t i = 0; i < wins.size(); ++i) {
            const Json& x = wins[i];
            const std::string ww = w + ".windows[" + std::to_string(i) + "]";
            lg::EncounterWindowDef wd; wd.id = int64_t(i) + 1;
            wd.start = secs(x, "start", 0, rate, ww, 3600000);
            wd.end = secs(x, "end", 0, rate, ww, 3600000);
            if (wd.end <= wd.start) fail(ww + ".end", "must be after start");
            if (!d.windows.empty() && wd.start < d.windows.back().start) fail(ww + ".start", "windows must be in start order");
            wd.breather = secs(x, "breather", 0, rate, ww, 3600000);
            wd.excludePrevious = x.getBool("excludePrevious", false);
            wd.pauseWaves = x.getBool("pauseWaves", true);
            for (auto& v : x["variants"].items()) {
                lg::BossVariant bv;
                const std::string bid = v.isString() ? v.str() : v.getStr("boss", "");
                const int t = typeIdx(R.bosses.empty() ? rules : rules, bid, ww + ".variants");
                if (R.bossOfType[size_t(t)] < 0) fail(ww + ".variants", "'" + bid + "' is not in encounters.bosses");
                bv.boss = int64_t(t) + 1;
                bv.archetype = R.bossSet.at(bv.boss).archetype;
                if (v.isObject()) {
                    bv.weight = uint32_t(std::clamp<int64_t>(v.getInt("weight", 1), 1, 1000000));
                    bv.archetype = uint8_t(std::clamp<int64_t>(v.getInt("archetype", bv.archetype), 0, 8));
                }
                if (d.rotation && bv.archetype > d.archetypes) fail(ww + ".variants", "archetype above schedule.archetypes");
                wd.variants.push_back(bv);
            }
            if (wd.variants.empty()) fail(ww + ".variants", "list at least one boss");
            d.windows.push_back(std::move(wd));
        }
        if (!lg::valid(d)) fail(w, "invalid schedule");
    }
    for (auto& a : R.attacks)
        if (!a.ability.empty()) {
            bool any = false;
            for (auto& t : rules.types) for (auto& ab : t.abilities) if (ab.id == a.ability) any = true;
            if (!any) fail("encounters.attacks." + a.id + ".ability", "no unit type has an ability '" + a.ability + "'");
        }
    return R;
}

// ================================================================= setup / state

namespace {
const EncounterConfig kNoEncounters{};
const EncounterConfig& rulesOf(const World& w) { const EncounterConfig* r = encounterConfig(w); return r ? *r : kNoEncounters; }
} // namespace

const EncounterConfig* encounterConfig(const World& w) { return w.resourceConst<EncounterConfig>(); }
EncStatusKind encStatusKind(const World& w, int status) {
    const EncounterConfig* ec = encounterConfig(w);
    return ec && status >= 0 && size_t(status) < ec->statusKinds.size() ? ec->statusKinds[size_t(status)] : EncStatusKind::Other;
}
EncounterStore* encounterStore(Simulation& sim) { return encounterConfig(sim.world()) ? sim.world().resource<EncounterStore>() : nullptr; }

// Hostile creeps (owner 255) are always monsters: no computer player owns them.
bool encMonsterPlayer(const World& w, uint8_t slot) {
    const EncounterConfig& EC = rulesOf(w); return slot == kHostileNeutral || std::binary_search(EC.monsters.begin(), EC.monsters.end(), slot); }

int64_t encTeamKey(Simulation& sim, GameCore& m, uint8_t owner) {
    if (owner == 0) return 0;                       // passive neutral: unaffiliated
    if (owner == kHostileNeutral) return 256;       // creeps: one side of their own (never hit each other)
    return int64_t(m.teamOf(sim, owner));
}

void setupEncounters(Simulation& sim, GameCore& m, const Json& rulesJson, const Json& map) {
    World& w = sim.world();
    EncounterConfig EC;
    EC.rules = parseEncounters(rulesJson["encounters"], m.rules(), sim.tickRate());
    if (!EC.rules.enabled) { w.eraseResource<EncounterConfig>(); w.eraseResource<EncounterStore>(); w.eraseResource<EncounterCasts>(); w.eraseResource<EncPreferred>(); return; }
    if (m.state(sim).grid.surf) throw std::runtime_error("encounters: planet maps are not supported (flat maps only)");
    const Rules& r = m.rules();
    EC.statusKinds.assign(r.statuses.size(), EncStatusKind::Other);
    for (size_t i = 0; i < r.statuses.size(); ++i) {
        const StatusDef& s = r.statuses[i];
        EncStatusKind k = EncStatusKind::Other;
        if (s.flags & kStStun) k = EncStatusKind::Stun;
        else if (s.flags & kStRoot) k = EncStatusKind::Root;
        else if (s.tickAmount > Real{}) k = EncStatusKind::Burn;
        else for (auto& md : s.mods) if (md.stat == Stat::Speed && (md.mul < kOne || md.add < Real{})) k = EncStatusKind::Slow;
        EC.statusKinds[i] = k;
    }
    EC.monsters.clear();
    const Json& players = map["players"];
    for (size_t p = 0; p < players.size() && p < 255; ++p)
        if (players[p].getBool("monsters", false)) EC.monsters.push_back(uint8_t(p + 1));
    w.setResource<EncounterConfig>(EC);
    w.setResource<EncPreferred>();
    sim.world().setResource<EncounterStore>();
    sim.world().setResource<EncounterCasts>();
    if (EC.rules.maxWaveRestTicks) {
        sim.registerPersistentResource<lg::WavePacingState>("game.encounter.wave-pacing",1);
        sim.world().setResource<lg::WavePacingState>(lg::WavePacingState{EC.rules.maxWaveRestTicks,{}});
        sim.addPersistentLoadValidator("game.encounter.wave-pacing.config",
            [max=EC.rules.maxWaveRestTicks](const World& world,std::string& reason){
                const auto* p=world.resourceConst<lg::WavePacingState>();
                if (!p || p->maxRestTicks!=max || !lg::validWavePacing(*p)) {
                    reason="Encounter wave pacing configuration differs";return false;
                }
                return true;
            });
    }
}

void hashEncounters(Simulation& sim, Hasher& h) {
    EncounterStore* st = encounterStore(sim);
    if (!st) return;
    std::string bytes;
    Archive a(&bytes);
    ioStore(a, sim.world(), *st);   // writing never changes the store
    h.str(bytes);
}

void ioEncounters(Simulation& sim, Archive& a) {
    EncounterStore* st = encounterStore(sim);
    if (!st) return;
    ioStore(a, sim.world(), *st);
}

Real encSpeedMul(Simulation& sim, Entity e) {
    EncounterStore* st = encounterStore(sim);
    if (!st) return kOne;
    const EncBossState* b = sim.world().tryGetConst<EncBossState>(e);
    return b && b->speedMilli != 1000 ? Real::fromRatio(b->speedMilli, 1000) : kOne;
}

Real encDamageMul(Simulation& sim, Entity e) {
    const EncounterConfig& EC = rulesOf(sim.world());
    EncounterStore* st = encounterStore(sim);
    if (!st) return Real::fromInt(1);
    const EncBossState* b = sim.world().tryGetConst<EncBossState>(e);
    if (!b || b->damageMilli == 1000) return Real::fromInt(1);
    const auto* u = sim.world().tryGet<Unit>(e);
    if (!u || u->type >= EC.rules.bossOfType.size() || EC.rules.bossOfType[u->type] < 0) return Real::fromInt(1);
    if (!EC.rules.bosses[size_t(EC.rules.bossOfType[u->type])].weaponDamage) return Real::fromInt(1);
    return Real::fromRatio(b->damageMilli, 1000);
}

bool encWavesAllowed(Simulation& sim, uint8_t player) {
    const EncounterConfig& EC = rulesOf(sim.world());
    if (!encounterConfig(sim.world())) return true;
    const World& read=sim.world();
    const auto* st=read.resourceConst<EncounterStore>();
    if (st && !lg::ordinaryWavesAllowed(EC.rules.schedule,st->schedule,sim.tick(),player)) return false;
    if (!EC.rules.maxWaveRestTicks) return true;
    const auto* pacing=read.resourceConst<lg::WavePacingState>();
    return pacing && pacing->maxRestTicks==EC.rules.maxWaveRestTicks &&
        !lg::waveRestActive(*pacing,player,sim.tick());
}
bool encRequestWaveRest(Simulation& sim,uint8_t player,uint32_t duration) {
    const EncounterConfig& EC = rulesOf(sim.world());
    const auto* seat=sim.player(player);
    if (!encounterConfig(sim.world()) || !EC.rules.maxWaveRestTicks || !seat || !seat->alive || seat->controller==SeatController::Empty || encMonsterPlayer(sim.world(), player)) return false;
    const World& read=sim.world();
    const auto* pacing=read.resourceConst<lg::WavePacingState>();
    if (!pacing || pacing->maxRestTicks!=EC.rules.maxWaveRestTicks) return false;
    auto* write=sim.world().resource<lg::WavePacingState>();
    return write && lg::beginWaveRest(*write,player,sim.tick(),duration);
}
bool encWaveChallengeAllowed(Simulation& sim,uint8_t player) {
    const EncounterConfig& EC = rulesOf(sim.world());
    const auto* seat=sim.player(player);
    if (!encounterConfig(sim.world()) || !EC.rules.maxWaveRestTicks || !seat || !seat->alive || seat->controller==SeatController::Empty || encMonsterPlayer(sim.world(), player)) return false;
    const World& read=sim.world();
    const auto* pacing=read.resourceConst<lg::WavePacingState>();
    return pacing && pacing->maxRestTicks==EC.rules.maxWaveRestTicks &&
        !lg::waveRestPendingOrActive(*pacing,player,sim.tick()) && encWavesAllowed(sim,player);
}

lg::TelegraphView encView(const World& w, const EncCast& c, uint32_t tick) {
    const EncounterConfig& EC = rulesOf(w); return lg::telegraphView(EC.rules.telegraphs, c.t, tick); }

// ================================================================= queries

// ================================================================= casting

bool encCast(Simulation& sim, GameCore& m, Entity caster, int attack, Vec3 aim, Entity target, int64_t damageMilli) {
    const EncounterConfig& EC = rulesOf(sim.world());
    EncounterStore* st = encounterStore(sim);
    World& w = sim.world();
    if (!st || st->nextCast == std::numeric_limits<int64_t>::max() || attack < 0 || size_t(attack) >= EC.rules.attacks.size() || !liveUnit(w, caster)) return false;
    Unit& u = w.get<Unit>(caster);
    const Vec3 p = w.get<Transform>(caster).pos;
    const uint8_t owner = w.get<Owner>(caster).player;
    lg::CasterPose pose{p.xz(), yawOf(u.facing), true};
    const int64_t team = encTeamKey(sim, m, owner);
    auto inst = lg::beginTelegraph(EC.rules.telegraphs, int64_t(attack) + 1, st->nextCast, sim.tick(), idOf(caster), team, pose, aim.xz(),
                                   w.alive(target) ? idOf(target) : 0);
    if (!inst) return false;
    EncCast c; c.t = std::move(*inst); c.caster = caster.packed(); c.owner = owner; c.attack = uint16_t(attack);
    c.damageMilli = std::clamp<int64_t>(damageMilli, 0, 100000);
    appendEncounterCast(*w.resource<EncounterCasts>(), std::move(c));
    ++st->nextCast;
    const Vec3 d = aim - p;
    if (d.x != Real{} || d.z != Real{}) { Vec2 f = forwardOf(yawOf(Vec3{d.x, Real{}, d.z})); u.facing = {f.x, Real{}, f.y}; }
    return true;
}

// ================================================================= the system

} // namespace nemi::game
