// Plays the scenarios of apps/editor/fledge/scenario_ops.fdg on copies of the open rules and map: headless, deterministic, nothing is saved.
#include "ScenarioOps.h"
#include "engine/sim/ScenarioTimeline.h"
#include "libraries/include/nemilib/app/Scenario.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include "SimTools.h"
#include "SoundGenOps.h"
#include "engine/game/ComputerPlayer.h"

namespace nemi::editor {

using namespace nemi::game;

namespace {
Json str(const std::string& s) { return Json::string(s); }
Json num(double v, int d = 2) { return Json::number(v, d); }
Json count(size_t n) { return Json::number(int64_t(n)); }

struct Run {
    std::unique_ptr<Simulation> sim;
    GameCore* mod = nullptr;
    std::unique_ptr<SimRefs> refs;
    std::map<std::string, int64_t> eventCounts;
    std::map<std::string, int64_t> triggerCounts;
    Json eventLog = Json::array(), triggerLog = Json::array(), messages = Json::array();
    int64_t eventLogDropped = 0;

    double seconds() const { return double(sim->tick()) / sim->tickRate(); }
    uint32_t tickOf(const Json& seconds) const { return uint32_t(std::llround(std::max(0.0, seconds.toDouble(0)) * sim->tickRate())); }
};

double counted(const std::map<std::string, int64_t>& counts, const std::string& name) {
    const auto at = counts.find(name);
    return at == counts.end() ? 0.0 : double(at->second);
}

// Value a check looks at.
double measure(const Run& r, const Json& c) {
    World& w = r.sim->world();
    const Rules& R = r.mod->rules();
    if (c.has("alive") || c.has("dead")) {
        const Json& ref = c.has("alive") ? c["alive"] : c["dead"];
        std::vector<Entity> v;
        r.refs->resolve(ref, v);
        int64_t n = 0;
        for (Entity e : v) if (w.alive(e) && w.has<Unit>(e) && w.get<Unit>(e).hp > Real{}) ++n;
        return double(n);
    }
    if (c.has("count")) { std::vector<Entity> v; r.refs->resolve(c["count"], v); return double(v.size()); }
    if (c.has("hp")) {
        Entity e = r.refs->one(c["hp"]);
        return w.alive(e) && w.has<Unit>(e) ? w.get<Unit>(e).hp.toDouble() : 0.0;
    }
    if (c.has("resource")) {
        int res = -1;
        for (size_t i = 0; i < R.resources.size(); ++i) if (R.resources[i].id == c.getStr("resource")) res = int(i);
        if (res < 0) throw std::runtime_error("check: unknown resource '" + c.getStr("resource") + "'");
        size_t pl = size_t(c["player"].integer(1));
        if (pl >= sideEconomySlots(w)) throw std::runtime_error("check: no player " + std::to_string(pl));
        return sideEconomy(w, pl).stock[size_t(res)].toDouble();
    }
    if (c.has("event")) {
        if (simEventByName(c.getStr("event")) < 0) throw std::runtime_error("check: unknown event '" + c.getStr("event") + "' (" + simEventNames() + ")");
        return counted(r.eventCounts, c.getStr("event"));
    }
    if (c.has("trigger")) { return counted(r.triggerCounts, c.getStr("trigger")); }
    if (c.has("variable")) {
        auto it = game::triggerState(r.sim->world()).vars.find(c.getStr("variable"));
        return it == game::triggerState(r.sim->world()).vars.end() ? 0.0 : it->second.toDouble();
    }
    if (c.has("distance")) {   // {"distance": "t1", "to": [x, z] | ref}
        const auto placeOf = [&](const Json& ref) -> const Transform* {
            const Entity e = r.refs->one(ref);
            return w.alive(e) ? w.tryGet<Transform>(e) : nullptr; // a number may name something without a place
        };
        const Transform *from = placeOf(c["distance"]), *to = nullptr;
        if (!from) return 1e9;
        const Vec3 p = from->pos;
        Vec3 q{};
        if (c["to"].isArray() && c["to"].size() == 2 && c["to"][0].isNumber()) q = {toFixed(c["to"][0].toDouble()), Real{}, toFixed(c["to"][1].toDouble())};
        else if (!(to = placeOf(c["to"]))) return 1e9;
        else q = to->pos;
        double dx = p.x.toDouble() - q.x.toDouble(), dz = p.z.toDouble() - q.z.toDouble();
        return std::sqrt(dx * dx + dz * dz);
    }
    if (c.has("status")) {   // {"status": "frost", "on": ref}
        if (std::none_of(R.statuses.begin(), R.statuses.end(), [&](const StatusDef& d) { return d.id == c.getStr("status"); }))
            throw std::runtime_error("check: unknown status '" + c.getStr("status") + "' (rules statuses)");
        Entity e = r.refs->one(c["on"]);
        int64_t n = 0;
        if (auto* st = w.alive(e) ? w.tryGet<Statuses>(e) : nullptr)
            for (auto& si : st->list) if (si.def < R.statuses.size() && R.statuses[si.def].id == c.getStr("status")) n += si.stacks;
        return double(n);
    }
    if (c.has("result")) { return double(r.sim->result()); }
    throw std::runtime_error("check needs one of: alive, dead, count, hp, resource, event, trigger, variable, distance, status, result");
}

void collectEvents(Run& r, const std::vector<int>& logTypes, bool logAll, int64_t maxLog) {
    const TriggerSet& ts = game::triggerSet(r.sim->world());
    for (auto& ev : r.sim->events()) {
        const char* name = simEventName(ev.type);
        r.eventCounts[name]++;
        if (ev.type == kEvTriggerFired) {
            std::string id = ev.value >= 0 && size_t(ev.value) < ts.defs.size() ? ts.defs[size_t(ev.value)].id : "";
            if (id.empty()) id = "#" + std::to_string(ev.value);
            r.triggerCounts[id]++;
            if (r.triggerLog.size() < 500) {
                Json t = Json::object();
                t.set("t", num(r.seconds())); t.set("trigger", str(id)); t.set("player", Json::number(int64_t(ev.player)));
                if (ev.a.valid()) t.set("unit", r.refs->refJson(ev.a));
                r.triggerLog.push(t);
            }
        }
        if (ev.type == kEvMessage && ev.value >= 0 && size_t(ev.value) < game::triggerState(r.sim->world()).messages.size() && r.messages.size() < 200) {
            Json m = Json::object();
            m.set("t", num(r.seconds())); m.set("player", Json::number(int64_t(ev.player))); m.set("text", str(game::triggerState(r.sim->world()).messages[size_t(ev.value)]));
            r.messages.push(m);
        }
        const bool want = logAll || std::find(logTypes.begin(), logTypes.end(), int(ev.type)) != logTypes.end();
        if (!want) continue;
        if (int64_t(r.eventLog.size()) >= maxLog) { r.eventLogDropped++; continue; }
        r.eventLog.push(eventJson(*r.refs, ev));
        r.eventLog.at(r.eventLog.size() - 1).set("t", num(r.seconds()));
    }
}

// The open map with what the scenario changes in it. Its objects go on the map, so the real loader places them: buildings snap to the grid.
Json changedMap(const Workspace& ws, const Json& plan) {
    Json map = mapForSim(ws.map.toJson(), ws.project.dir);
    const Json& change = plan["map"];
    if (change.getBool("clear")) {
        for (const char* key : {"entities", "roads", "waves"}) map.erase(key);
        for (auto& player : map.member("players").itemsMut()) { player.erase("start"); player.erase("waves"); }
    }
    for (const auto& [key, value] : change["parts"].members()) map.set(key, value);
    for (const auto& [slot, stock] : change["resources"].members()) {
        const size_t i = size_t(std::atoi(slot.c_str()));
        if (i < 1 || i > map["players"].size()) throw std::runtime_error("resources: no player " + slot);
        for (const auto& [id, amount] : stock.members()) map.member("players").at(i - 1).member("resources").set(id, amount);
    }
    if (!map["entities"].isArray()) map.set("entities", Json::array());
    for (const auto& object : plan["objects"].items()) {
        if (ws.project.rules.findType(object.getStr("type")) < 0) throw std::runtime_error("spawn: unknown type '" + object.getStr("type") + "'");
        map.member("entities").push(object);
    }
    return map;
}

void start(Run& r, const Workspace& ws, const Json& plan) {
    const Json map = changedMap(ws, plan);
    SimConfig config;
    config.seed = uint64_t(plan["seed"].integer());
    r.sim = std::make_unique<Simulation>(config, std::make_unique<GameCore>());
    r.sim->setup(ws.project.rulesJson, map);
    r.mod = r.sim->module().getIf<GameCore>();
    r.refs = std::make_unique<SimRefs>(SimRefs{*r.sim, *r.mod, mapEntityIds(*r.sim, *r.mod, map)});
    for (const auto& [name, members] : plan["groups"].members())
        for (const auto& member : members.items())
            if (const auto at = r.refs->ids.find(member.str()); at != r.refs->ids.end()) r.refs->groups[name].push_back(at->second);
}

struct Timed { uint32_t tick; size_t at; }; // a command or a check by its number in the plan

// Those with a time in its order; of the same time the first one goes first.
std::vector<Timed> timed(const Run& r, const Json& list, bool always) {
    std::vector<Timed> out;
    for (size_t i = 0; i < list.size(); ++i)
        if (always || list[i].has("t")) out.push_back({r.tickOf(list[i]["t"]), i});
    std::stable_sort(out.begin(), out.end(), [](const Timed& a, const Timed& b) { return a.tick < b.tick; });
    return out;
}

Json failure(size_t at, const std::exception& e) {
    Json out = Json::object();
    out.set("at", count(at));
    out.set("error", str(e.what()));
    return out;
}

// What a check sees now.
Json look(const Run& r, const Json& checks, size_t at) {
    try {
        Json out = Json::object();
        out.set("at", count(at));
        out.set("actual", exactNumber(measure(r, checks[at])));
        if (checks[at].has("alive")) {
            std::vector<Entity> all;
            r.refs->resolve(checks[at]["alive"], all);
            out.set("all", count(all.size()));
        }
        out.set("t", num(r.seconds()));
        return out;
    } catch (const std::exception& e) { return failure(at, e); }
}

// Adds what the references name; each filter in a list counts for itself.
void watch(const Run& r, const Json& refs, Json& out) {
    for (const auto& ref : refs.items()) {
        if (ref.isArray()) {
            watch(r, ref, out);
            continue;
        }
        std::vector<Entity> found;
        r.refs->resolve(ref, found);
        if (found.empty() && ref.isObject()) {
            Json none = Json::object();
            none.set("filter", ref);
            none.set("count", count(0));
            out.push(std::move(none));
        }
        for (const Entity e : found) out.push(entityJson(*r.refs, e));
    }
}

Json watched(const Run& r, const Json& refs) {
    Json out = Json::array();
    watch(r, refs, out);
    return out;
}

std::vector<int> loggedTypes(const Json& names) {
    std::vector<int> out;
    for (const auto& name : names.items()) {
        out.push_back(simEventByName(name.str()));
        if (out.back() < 0) throw std::runtime_error("events: unknown event '" + name.str() + "' (" + simEventNames() + ")");
    }
    return out;
}

std::vector<ComputerPlayer> botsOf(const Run& r, const Json& plan) {
    std::vector<ComputerPlayer> out;
    const Json& bots = plan["bots"];
    for (const auto& player : r.sim->players()) {
        const bool named = std::any_of(bots.items().begin(), bots.items().end(), [&](const Json& b) { return b.integer() == player.slot; });
        if (named || (bots.isString() && bots.str() == "all")) out.emplace_back(player.slot, uint64_t(plan["seed"].integer()), AIConfig{});
    }
    return out;
}

Json report(const Run& r, const Json& watch) {
    Json out = Json::object(), counts = Json::object(), ids = Json::object();
    out.set("seconds", num(r.seconds()));
    out.set("result", Json::number(int64_t(r.sim->result())));
    if (watch.size()) out.set("watch", watched(r, watch));
    for (const auto& [name, n] : r.eventCounts) if (!name.empty()) counts.set(name, Json::number(n));
    out.set("events", counts);
    out.set("eventLog", r.eventLog);
    if (r.eventLogDropped) out.set("eventLogDropped", Json::number(r.eventLogDropped));
    out.set("triggers", r.triggerLog);
    out.set("messages", r.messages);
    for (const auto& [name, e] : r.refs->ids) ids.set(name, Json::number(int64_t(e.packed())));
    out.set("ids", ids);
    char sum[32];
    std::snprintf(sum, sizeof sum, "%016llx", (unsigned long long)r.sim->checksum());
    out.set("checksum", str(sum));
    return out;
}

Json play(const Workspace& ws, const Json& plan) {
    Run r;
    start(r, ws, plan);
    const Json &commands = plan["commands"], &checks = plan["checks"], &watch = plan["watch"];
    const auto orders = timed(r, commands, true), looks = timed(r, checks, false);
    const auto types = loggedTypes(plan["events"]);
    const uint32_t limit = r.tickOf(plan["seconds"]);
    const double every = plan["every"].toDouble(0);
    const uint32_t step = every > 0 && watch.size() ? std::max(1u, r.tickOf(plan["every"])) : 0;
    auto bots = botsOf(r, plan);
    Json seen = Json::array(), failed = Json::array(), timeline = Json::array();
    size_t ordered = 0, looked = 0;
    const auto lookNow = [&] {
        for (; looked < looks.size() && looks[looked].tick <= r.sim->tick(); ++looked) seen.push(look(r, checks, looks[looked].at));
    };
    lookNow();
    while (r.sim->tick() < limit) {
        for (; ordered < orders.size() && orders[ordered].tick <= r.sim->tick(); ++ordered) {
            try {
                Command c = commandFromJson(*r.refs, commands[orders[ordered].at], 1);
                c.tick = r.sim->tick();
                r.sim->inject(c); // in this very tick, without the delay of a player, as a recorded command
            } catch (const std::exception& e) { failed.push(failure(orders[ordered].at, e)); }
        }
        for (auto& b : bots) b.update(*r.sim);
        r.sim->step();
        collectEvents(r, types, plan["events"].boolean(), plan["most"].integer());
        lookNow();
        if (step && r.sim->tick() % step == 0 && timeline.size() < 400) {
            Json now = Json::object();
            now.set("t", num(r.seconds()));
            now.set("objects", watched(r, watch));
            timeline.push(std::move(now));
        }
        if (plan.getBool("stop") && r.sim->result() != 0) break;
    }
    for (; looked < looks.size(); ++looked) {
        Json late = look(r, checks, looks[looked].at);
        late.set("late", Json::fromBool(true));
        seen.push(std::move(late));
    }
    for (size_t i = 0; i < checks.size(); ++i) if (!checks[i].has("t")) seen.push(look(r, checks, i));
    Json out = report(r, watch);
    out.set("checks", seen);
    out.set("failed", failed);
    out.set("timeline", timeline);
    return out;
}

#include "TimelinePreview.inc"
} // namespace

Json eventJson(const SimRefs& refs, const SimEvent& ev) {
    Json j = Json::object();
    j.set("event", str(simEventName(ev.type)));
    if (ev.player) j.set("player", Json::number(int64_t(ev.player == kHostileNeutral ? -1 : ev.player)));
    World& w = refs.sim.world();
    auto ref = [&](const char* key, Entity e) {
        if (!e.valid()) return;
        j.set(key, refs.refJson(e));
        if (w.alive(e) && w.has<Unit>(e)) j.set(std::string(key) + "Type", str(refs.mod.rules().types[w.get<Unit>(e).type].id));
    };
    ref("a", ev.a);
    ref("b", ev.b);
    if (ev.value) j.set("value", Json::number(ev.value));
    if ((ev.type == kEvDied || ev.type == kEvTrainDone || ev.type == kEvBuildDone || ev.type == kEvTrainStarted || ev.type == kEvBuildPlaced) &&
        ev.value >= 0 && size_t(ev.value) < refs.mod.rules().types.size())
        j.set("unitType", str(refs.mod.rules().types[size_t(ev.value)].id));
    if (q16(ev.pos.x) || q16(ev.pos.z)) { j.set("x", num(ev.pos.x.toDouble())); j.set("z", num(ev.pos.z.toDouble())); }
    return j;
}

std::optional<Json> scenarioAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "scenario.play") return play(ws, with);
    if (what == "scenario.preview") return timelinePreview(ws, with);
    return std::nullopt;
}

} // namespace nemi::editor
