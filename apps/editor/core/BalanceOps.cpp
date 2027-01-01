// Balance tools for game designers working through MCP: the matches and fights that apps/editor/fledge/balance_ops.fdg asks for and
// reports on, and the trials and the advice of difficulty curves (curve_ops.fdg).
// Everything runs headless on copies of the open rules/map; nothing is saved.
#include "BalanceOps.h"
#include "FledgeOps.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <stdexcept>
#include "engine/core/HashPrimitives.h"
#include "libraries/include/nemilib/BehaviorAdaptive.h"
#include "engine/sim/Simulation.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"

namespace nemi::editor {

namespace {
using namespace nemi::game;

Json num(double v, int dec = 2) { return Json::number(v, dec); }
Json inum(int64_t v) { return Json::number(v); }
Json str(const std::string& s) { return Json::string(s); }

std::unique_ptr<Simulation> makeSim(const Json& rules, const Json& map, uint64_t seed) {
    SimConfig cfg;
    cfg.seed = seed;
    auto sim = std::make_unique<Simulation>(cfg, std::make_unique<GameCore>());
    sim->setup(rules, map);
    return sim;
}

// Per-slot rules moved to the ECS world during the 5.0 transition.
template<class Sim, class Core>
const AIPlayerRules* trialSettings(Sim& sim, Core& core, uint8_t slot) {
    if constexpr (requires { aiPlayerRules(sim,slot); }) return aiPlayerRules(sim,slot);
    else return core.aiPlayer(slot);
}

// Apply the project's own XP progression to a disposable world before tick 1.
// Read effective values from the same stat pipeline used by the running match.
Json trialHeroes(Simulation& sim, GameCore& core, uint8_t slot, int level) {
    Json rows=Json::array();
    auto& world=sim.world();
    world.each<Hero,Owner,Unit>([&](Entity e,Hero& hero,Owner& owner,Unit& unit) {
        if (owner.player!=slot || unit.hp<=Real{}) return;
        const auto& type=core.rules().types.at(unit.type);
        if (rows.size()>=64) throw std::runtime_error("At most 64 starting heroes per side");
        if (level && (level<hero.level || size_t(level-1)>type.xpLevels.size()))
            throw std::runtime_error("Hero "+type.id+" requires a level between "+
                std::to_string(hero.level)+" and "+std::to_string(type.xpLevels.size()+1));
        Json row=Json::object();
        row.set("type",str(type.id));
        row.set("initialLevel",inum(hero.level));
        row.set("initialMaxHp",num(core.stat(sim,e,Stat::MaxHp).toDouble(),4));
        if (level>hero.level) {
            const auto need=Real::fromInt(type.xpLevels[size_t(level-2)]);
            if (need<=hero.xp) throw std::runtime_error("Invalid XP thresholds for "+type.id);
            core.addHeroXp(sim,e,need-hero.xp,slot);
            if (hero.level!=level) throw std::runtime_error("Unreachable level for "+type.id);
        }
        row.set("level",inum(hero.level));
        row.set("xp",num(hero.xp.toDouble(),4));
        row.set("hp",num(unit.hp.toDouble(),4));
        row.set("maxHp",num(core.stat(sim,e,Stat::MaxHp).toDouble(),4));
        row.set("armor",num(core.stat(sim,e,Stat::Armor).toDouble(),4));
        rows.push(std::move(row));
    });
    if (level && !rows.size()) throw std::runtime_error("No starting hero for player "+std::to_string(slot));
    return rows;
}

// GPU-TWIN: exempt — bounded editor preparation of disposable match inputs.
void configureTrial(Json& map,Json& rules,const Json& settings,int opponentSlot) {
    if (settings.has("rewardPercent")) {
        bool found=false;
        for (auto& entry:rules.member("types").membersMut()) {
            if (auto* bounty=entry.second.find("bounty")) {
                for (auto& resource:bounty->membersMut()) {
                    auto& amount=resource.second;
                    if (amount.fx()<=Real{}) continue;
                    found=true;
                    amount=num(amount.fx().toDouble()*settings.getInt("rewardPercent")/100,6);
                }
            }
        }
        if (!found) throw std::runtime_error("No positive resource bounties to tune");
    }
    if (settings.has("waveCountPercent") || settings.has("waveIntervalPercent")) {
        bool counts=false,times=false;
        auto* waves=map.find("waves");
        if (waves) for (auto& wave:waves->itemsMut()) {
            if (wave.getInt("player",2)!=opponentSlot) continue;
            if (settings.has("waveIntervalPercent")) {
                for (auto key:{"time","every"}) {
                    if (wave.getFx(key)<=Real{}) continue;
                    wave.set(key,num(wave.getFx(key).toDouble()*settings.getInt("waveIntervalPercent")/100,6));
                    times=true;
                }
            }
            if (settings.has("waveCountPercent")) {
                if (auto* spawn=wave.find("spawn")) for (auto& group:spawn->itemsMut()) {
                    const auto n=group.getInt("count",1);
                    if (n<1 || n>100000) throw std::runtime_error("Invalid wave count");
                    const auto scaled=std::max<int64_t>(1,(n*settings.getInt("waveCountPercent")+50)/100);
                    if (scaled>100000) throw std::runtime_error("Wave count exceeds trial limit");
                    group.set("count",inum(scaled));
                    counts=true;
                }
            }
        }
        if ((settings.has("waveCountPercent") && !counts) || (settings.has("waveIntervalPercent") && !times))
            throw std::runtime_error("Both starts need opponent waves for this selection");
    }
}

void configureStartingHealth(Simulation& sim,GameCore& core,int slot,int percent) {
    size_t units=0;
    sim.world().each<Owner,Unit>([&](Entity e,Owner& o,Unit& unit) {
        if (o.player!=slot || unit.hp<=Real{} || core.rules().types.at(unit.type).structure) return;
        ++units;
        if (percent==100) return;
        const Real before=core.stat(sim,e,Stat::MaxHp);
        if (before<=Real{} || !core.addBuff(sim,e,Stat::MaxHp,Real{},Real::fromRatio(percent,100),Real{}))
            throw std::runtime_error("Starting unit cannot receive an HP adjustment");
        const Real after=core.stat(sim,e,Stat::MaxHp);
        if (after<=Real{} || after==before) throw std::runtime_error("Starting unit ignores HP modifiers");
        unit.hp=fxMin(after,unit.hp/before*after);
    });
    if (!units) throw std::runtime_error("Both starts need non-structure units for HP tuning");
}

// A number with all its digits, for the operations in Fledge.
Json exact(double v) {
    char text[40];
    std::snprintf(text, sizeof text, "%.17g", v);
    return Json::parse(text);
}

// One round on an arena: every group attack-moves onto the middle of the other until one is gone.
Json fight(const Json& rules, const std::vector<UnitType>& types, const Json& map, uint64_t seed, double seconds) {
    auto sim = makeSim(rules, map, seed);
    const uint32_t limit = uint32_t(seconds * double(sim->tickRate()));
    auto order = [&]() {
        for (uint8_t pl = 1; pl <= 2; ++pl) {
            Command c; c.type = kCmdAttack; c.player = pl;
            Real sx{}, sz{}; int n = 0;
            sim->world().each<Unit, Owner, Transform>([&](Entity e, Unit&, Owner& o, Transform& t) {
                if (o.player == pl) c.units.push_back(e);
                else if (o.player != 0) { sx = sx + t.pos.x; sz = sz + t.pos.z; ++n; }
            });
            if (c.units.empty() || n == 0) continue;
            c.point = {sx / Real::fromInt(n), Real{}, sz / Real::fromInt(n)};
            sim->submit(c);
        }
    };
    while (sim->tick() < limit && sim->result() == 0) {
        if (sim->tick() % (sim->tickRate() * 3) == 0) order();
        sim->step();
    }
    int left[3] = {};
    double health[3] = {};
    sim->world().each<Unit, Owner>([&](Entity, Unit& u, Owner& o) {
        if (o.player < 1 || o.player > 2) return;
        left[o.player]++;
        health[o.player] += u.hp.toDouble() / std::max(1.0, types[u.type].maxHp.toDouble());
    });
    Json out = Json::array();
    out.push(exact(double(sim->tick()) / sim->tickRate()));
    for (int i : {1, 2}) out.push(inum(left[i]));
    for (int i : {1, 2}) out.push(exact(health[i]));
    return out;
}
} // namespace

Json balanceTypes(const Workspace& ws) {
    const Rules& R = ws.project.rules;
    Json out = Json::array();
    for (const auto& t : R.types) {
        Json o = Json::object(), cost = Json::array(), weapons = Json::array();
        for (const auto& a : t.cost) {
            Json part = Json::array();
            part.push(str(R.resources[a.res].id));
            part.push(exact(a.value.toDouble()));
            cost.push(std::move(part));
        }
        for (const auto& w : t.weapons) {
            Json weapon = Json::object(), against = Json::array();
            for (size_t i = 0; i < std::max<size_t>(1, R.armorTypes.size()); ++i) against.push(exact(R.damageMult(w.damageType, uint16_t(i)).toDouble()));
            weapon.set("damage", exact(w.damage.toDouble()));
            weapon.set("cooldown", exact(w.cooldown.toDouble()));
            weapon.set("range", exact(w.range.toDouble()));
            weapon.set("against", std::move(against));
            weapons.push(std::move(weapon));
        }
        o.set("id", str(t.id)); o.set("name", str(t.name));
        o.set("structure", Json::fromBool(t.structure));
        o.set("cost", std::move(cost));
        o.set("hp", exact(t.maxHp.toDouble())); o.set("armor", exact(t.armor.toDouble()));
        o.set("armorType", inum(t.armorType));
        o.set("speed", exact(t.speed.toDouble())); o.set("time", exact(t.buildTime.toDouble()));
        o.set("supply", exact(t.supplyUsed.toDouble())); o.set("radius", exact(t.radius.toDouble()));
        o.set("weapons", std::move(weapons));
        out.push(std::move(o));
    }
    return out;
}

Json balanceArmorTypes(const Workspace& ws) {
    Json out = Json::array();
    for (const auto& id : ws.project.rules.armorTypes) out.push(str(id));
    return out;
}

Json balanceFights(Workspace& ws, const Json& fights) {
    Json out = Json::array();
    for (const auto& f : fights.items()) {
        const Json rules = ws.project.simRules(f["map"]);
        Json rounds = Json::array();
        for (int64_t k = 1; k <= f.getInt("runs"); ++k) rounds.push(fight(rules, ws.project.rules.types, f["map"], uint64_t(k), f["seconds"].toDouble()));
        out.push(std::move(rounds));
    }
    return out;
}

Json balanceMatches(Workspace& ws, const Json& p) {
    Json baseMap = ws.map.toJson();
    if (p["factions"].isObject()) { // {"1": "orcs", "2": "humans"}
        Json* players = baseMap.find("players");
        for (auto& [slot, f] : p["factions"].members()) {
            size_t i = size_t(std::max(1, std::atoi(slot.c_str())) - 1);
            if (!players || i >= players->size()) throw std::runtime_error("no player " + slot + " on the map");
            players->itemsMut()[i].set("faction", f);
        }
    }
    const int64_t first = p.getInt("seed");
    Json games = Json::array();
    for (int64_t k = 0; k < p.getInt("runs"); ++k) {
        Json map = baseMap;
        Json* players = map.find("players");
        if (p.getBool("mirror") && (k & 1) && players && players->size() == 2) { // swap factions: separates map side from faction
            auto& arr = players->itemsMut();
            Json a = arr[0]["faction"], b = arr[1]["faction"];
            arr[0].set("faction", b); arr[1].set("faction", a);
        }
        auto sim = makeSim(ws.project.simRules(map), map, uint64_t(int(first + k)));
        AIConfig ai;
        ai.thinkTicks = int(p.getInt("thinkTicks"));
        std::vector<ComputerPlayer> bots;
        for (auto& pl : sim->players()) bots.emplace_back(pl.slot, uint64_t(int(first + k)), ai);
        const size_t types = ws.project.rules.types.size();
        std::map<int64_t, int64_t> built, lost;
        const uint32_t limit = uint32_t(p["seconds"].toDouble() * double(sim->tickRate()));
        while (sim->tick() < limit && sim->result() == 0) {
            for (auto& b : bots) b.update(*sim);
            sim->step();
            for (auto& ev : sim->events()) {
                if (size_t(ev.value) >= types) continue;
                if (ev.type == kEvTrainDone || ev.type == kEvBuildDone) ++built[ev.value];
                if (ev.type == kEvDied && ev.player != 0) ++lost[ev.value];
            }
        }
        const auto rows = [](const std::map<int64_t, int64_t>& counts) {
            Json list = Json::array();
            for (auto [type, n] : counts) { Json row = Json::array(); row.push(inum(type)); row.push(inum(n)); list.push(std::move(row)); }
            return list;
        };
        Json seats = Json::array(), game = Json::object();
        for (auto& pl : sim->players()) {
            Json seat = Json::object();
            seat.set("slot", inum(pl.slot)); seat.set("name", str(pl.name)); seat.set("team", inum(pl.team));
            if (players && size_t(pl.slot - 1) < players->size()) seat.set("faction", str((*players)[size_t(pl.slot - 1)].getStr("faction", "-")));
            seats.push(std::move(seat));
        }
        game.set("result", inum(sim->result()));
        game.set("seconds", exact(double(sim->tick()) / sim->tickRate()));
        game.set("players", std::move(seats));
        game.set("built", rows(built)); game.set("lost", rows(lost));
        games.push(std::move(game));
    }
    return games;
}

// The profile and the requested hero level move together between seats.
Json balanceTrial(Workspace& ws, const Json& p) {
    const Json &ai=p["ai"], &opponent=p["opponent"], &settings=p["settings"];
    const auto seed=p.getInt("seed"), seconds=p.getInt("seconds");
    const int heroLevel=int(p.getInt("heroLevel"));
    const bool preview=p.getBool("previewOnly");
    Json heroes=Json::array(), checks=Json::array();
    Json map=ws.map.toJson(), outcomes=Json::array();
    const auto revision=std::to_string(fnv1a64(ws.project.simRules(map).dump(-1),fnv1a64(map.dump(-1))));
    auto* players=map.find("players");
    if (!players || !players->isArray() || players->size()!=2)
        throw std::runtime_error("Open a two-player map for paired calibration");
    for (int side=0;side<2;++side) {
        // Always start from the original map so wave adjustments cannot leak between legs.
        Json leg=map;
        auto* seats=leg.find("players");
        seats->at(side).set("ai",ai);
        seats->at(1-side).set("ai",opponent);
        auto rules=ws.project.simRules(leg);
        configureTrial(leg,rules,settings,2-side);
        auto sim=makeSim(rules,leg,uint64_t(seed));
        auto& core=sim->module().as<GameCore>();
        if (!core.hasGrid() || core.rules().scriptedAI || core.aiKind())
            throw std::runtime_error("Calibration requires built-in computer players");
        std::vector<ComputerPlayer> bots;
        int team=0,other=0;
        for (auto& pl:sim->players()) {
            const auto* settings=trialSettings(*sim,core,pl.slot);
            const auto& expected=pl.slot==side+1?ai:opponent;
            if (!settings || !settings->set || settings->preset!=expected.getStr("preset"))
                throw std::runtime_error("Map did not apply the requested player profile");
            (pl.slot==side+1?team:other)=pl.team;
            bots.emplace_back(pl.slot,uint64_t(seed),AIConfig{});
        }
        if (bots.size()!=2 || team<=0 || other<=0 || team==other)
            throw std::runtime_error("Expected two opposing teams");
        if (settings.has("hpPercent"))
            configureStartingHealth(*sim,core,2-side,int(settings.getInt("hpPercent")));
        if (heroLevel || preview)
            heroes.push(trialHeroes(*sim,core,uint8_t(side+1),heroLevel));
        if (preview) {
            if (settings.isObject()) {
                // Inspect the loaded data, after the engine has parsed the adjusted documents.
                Json check=Json::object();
                const auto* seat=trialSettings(*sim,core,uint8_t(2-side));
                if (seat) check.set("thinkTicks",inum(seat->thinkTicks));
                if (const auto* state=sim->world().resource<GameState>()) {
                    for (size_t slot=0;slot<state->waves.size();++slot) {
                        const auto& wave=mapWave(sim->world(),*state,slot);
                        if (wave.player!=2-side) continue;
                        check.set("firstWaveTime",num(double(wave.tick)/sim->tickRate(),4));
                        check.set("firstWaveInterval",num(double(wave.every)/sim->tickRate(),4));
                        int64_t total=0;
                        for (const auto& spawn:wave.spawn) total+=spawn.second;
                        check.set("firstWaveSize",inum(total));
                        break;
                    }
                }
                for (const auto& type:core.rules().types) {
                    if (type.bounty.empty()) continue;
                    check.set("firstBountyType",str(type.id));
                    check.set("firstBountyValue",num(type.bounty.front().value.toDouble(),4));
                    break;
                }
                checks.push(std::move(check));
            }
            continue;
        }
        auto limit=uint64_t(seconds)*sim->tickRate();
        while (sim->tick()<limit && !sim->result()) {
            for (auto& bot:bots) bot.update(*sim);
            sim->step();
        }
        const int result=sim->result();
        outcomes.push(str(!result?"timeout":result<0?"draw":result==team?"win":"loss"));
    }
    Json out=Json::object();
    out.set("outcomes",std::move(outcomes));
    out.set("checks",std::move(checks));
    out.set("heroes",std::move(heroes));
    out.set("revision",str(revision));
    return out;
}

Json balanceAdvice(const Json& p) {
    const auto n = [](const Json& at, const char* key) { return int(at.getInt(key)); };
    lib::DifficultyPolicy policy;
    policy.mode = lib::DifficultyMode(n(p, "mode"));
    policy.ease = n(p, "ease"); policy.harden = n(p, "harden"); policy.step = n(p, "step");
    policy.minGames = n(p, "minGames"); policy.powerShare = n(p, "powerShare");
    for (size_t i = 0; i < policy.weights.size(); ++i) policy.weights[i] = int(p["weights"][i].integer());
    lib::DifficultyObservation seen{n(p, "levelPercent"), n(p, "powerPercent"), n(p, "ratingGap"), n(p, "performance"), n(p, "pressure"),
                                    n(p, "wins"), n(p, "games"), n(p, "failures"), p.getBool("excluded"), p.getBool("ranked")};
    if (p.has("build")) {
        lib::DifficultyPower power;
        for (size_t i = 0; i < power.metrics.size(); ++i) power.metrics[i] = {int(p["build"][i][size_t(0)].integer()), int(p["build"][i][size_t(1)].integer())};
        seen.powerPercent = lib::difficultyPowerPercent(power).value();
    }
    const Json& s = p["state"];
    lib::AiDirectorState state{uint32_t(n(s, "lastTick")), uint32_t(n(s, "lastCueTick")), n(s, "difficulty"), s.getBool("initialized"), s.getBool("issuedCue")};
    const auto advice = lib::adviseDifficulty(policy, state, seen, n(p, "base"), uint32_t(n(p, "checkpoint")));
    if (!advice) return {};
    Json next = Json::object(), out = Json::object();
    next.set("lastTick", inum(state.lastTick)); next.set("lastCueTick", inum(state.lastCueTick)); next.set("difficulty", inum(state.difficulty));
    next.set("initialized", Json::fromBool(state.initialized)); next.set("issuedCue", Json::fromBool(state.issuedCue));
    out.set("state", std::move(next));
    out.set("powerPercent", inum(seen.powerPercent));
    out.set("target", inum(advice->target)); out.set("offset", inum(advice->offset));
    out.set("cue", str(advice->cue == lib::AiDirectorCue::Rest ? "rest" : advice->cue == lib::AiDirectorCue::Challenge ? "challenge" : "none"));
    out.set("hint", Json::fromBool(advice->hint)); out.set("resource", Json::fromBool(advice->resource));
    out.set("offerEasy", Json::fromBool(advice->offerEasy)); out.set("calibrated", Json::fromBool(advice->calibrated));
    return out;
}

void registerBalanceOps(Workspace& ws) {
    registerFledgeOps(ws, "curves");
    registerFledgeOps(ws, "balance");
}

} // namespace nemi::editor
