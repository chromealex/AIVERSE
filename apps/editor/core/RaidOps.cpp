// What the operations of raid_ops.fdg need of the game: its blocks "raid" as they were read, and a raid of bots.
#include "RaidOps.h"
#include "SimTools.h"
#include "SoundGenOps.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::editor {

namespace {
Json str(const std::string& s) { return Json::string(s); }
Json number(int64_t v) { return Json::number(v); }
Json sec(Real f) { return exactNumber(double(q16(f)) / 65536.0); }

template <class List, class Name> Json names(const List& list, const Name& name) {
    Json out = Json::array();
    for (const auto& x : list) out.push(str(name(x)));
    return out;
}
const auto idOf = [](const auto& x) -> const std::string& { return x.id; };

Json known(const Workspace& ws, const Json& map) {
    const game::Rules& rules = ws.project.rules;
    Json r = Json::object();
    r.set("enabled", Json::fromBool(rules.raid.enabled));
    if (!rules.raid.enabled) return r;
    const game::RaidRules R = game::raidRulesForMap(rules, map);   // throws on bad map data
    r.set("mode", str(R.pvp ? "pvp" : "pve"));
    r.set("duration", sec(R.duration));
    r.set("startDelay", sec(R.startDelay));
    r.set("raiders", names(R.raiderTypes, [&](auto t) { return rules.types[t].id; }));
    Json pts = Json::array();
    for (auto& p : R.points) {
        Json j = Json::object();
        j.set("id", str(p.id));
        for (const auto& [name, value] : {std::pair{"x", p.x}, {"z", p.z}, {"radius", p.radius}, {"channel", p.channel}, {"open", p.open}, {"sleep", p.sleep},
                                          {"opensAt", p.opensAt}}) j.set(name, sec(value));
        j.set("scope", str(p.scope == game::RaidScope::Point ? "point" : "player"));
        j.set("call", Json::fromBool(p.call));
        j.set("follow", Json::fromBool(p.follow));
        j.set("requires", names(p.requires_, [](auto& q) { return q; }));
        j.set("origin", str(rules.raid.findPoint(p.id) >= 0 ? "rules" : "map"));
        pts.push(j);
    }
    r.set("points", pts);
    Json objs = Json::array();
    for (auto& o : R.objectives) {
        Json j = Json::object();
        j.set("id", str(o.id)); j.set("text", str(o.text)); j.set("kind", number(int64_t(o.kind)));
        j.set("count", number(int64_t(o.count)));
        j.set("required", Json::fromBool(o.required)); j.set("shared", Json::fromBool(o.shared));
        objs.push(j);
    }
    r.set("objectives", objs);
    r.set("lootTables", names(R.loot, idOf));
    Json inter = Json::array();
    for (size_t t = 0; t < R.interact.size(); ++t) if (R.interact[t].on) inter.push(str(rules.types[t].id));
    r.set("interactables", inter);
    // counts on the open map
    int raidersOnMap = 0, objects = 0;
    for (auto& e : ws.map.data.entities) {
        const int t = rules.findType(e.type);
        if (t < 0) continue;
        if (size_t(t) < R.interact.size() && R.interact[size_t(t)].on) ++objects;
        bool rd = std::find(R.raiderTypes.begin(), R.raiderTypes.end(), uint16_t(t)) != R.raiderTypes.end() || (rules.types[size_t(t)].tags & R.raiderTags);
        if (R.raiderTypes.empty() && !R.raiderTags) rd = rules.types[size_t(t)].mech.inventorySlots > 0;
        raidersOnMap += rd;
    }
    r.set("raidersOnMap", number(raidersOnMap));
    r.set("interactablesOnMap", number(objects));
    return r;
}

// The name of an event that a summary shows, or null: there are too many of channels and loot.
const char* eventName(const SimEvent& ev) {
    switch (ev.type) {
    case game::kEvRaidPhase: return "phase";
    case game::kEvRaidPoint: return "point";
    case game::kEvRaidExtracted: return "extracted";
    case game::kEvRaidObjective: return "objective";
    case game::kEvRaidPlayer: return "player";
    case game::kEvRaidInteract: return (ev.value >> 16) == 2 ? "interacted" : nullptr;
    default: return nullptr;
    }
}

Json run(const Workspace& ws, uint64_t seed, double seconds, size_t lines) {
    SimConfig cfg;
    cfg.seed = seed;
    Simulation sim(cfg, std::make_unique<game::GameCore>());
    const Json simMap = mapForSim(ws.map.toJson(), ws.project.dir);
    sim.setup(ws.project.simRules(simMap), simMap);
    auto& mod = sim.module().as<game::GameCore>();
    const game::RaidRules* raid = game::raidRules(sim.world());
    if (!raid || !raid->enabled) throw std::runtime_error("the game has no rules \"raid\" block (docs/raid.md)");
    std::vector<game::ComputerPlayer> bots;
    for (auto& pl : sim.players()) bots.emplace_back(pl.slot, seed);
    const uint32_t limit = uint32_t(seconds * double(sim.tickRate()));
    Json events = Json::array();
    while (sim.tick() < limit && sim.result() == 0) {
        for (auto& b : bots) b.update(sim);
        sim.step();
        for (auto& ev : sim.events()) {
            const char* name = events.size() < lines ? eventName(ev) : nullptr;
            if (!name) continue;
            Json e = Json::object();
            e.set("event", str(name));
            e.set("tick", number(int64_t(sim.tick()))); e.set("player", number(int64_t(ev.player))); e.set("value", number(int64_t(ev.value)));
            events.push(std::move(e));
        }
    }
    Json r = Json::object();
    r.set("phase", number(int64_t(game::raidStore(sim)->phase)));
    r.set("result", number(sim.result())); r.set("tick", number(int64_t(sim.tick()))); r.set("rate", number(int64_t(sim.tickRate())));
    r.set("points", names(raid->points, idOf)); r.set("objectives", names(raid->objectives, idOf)); r.set("types", names(mod.rules().types, idOf));
    r.set("events", std::move(events));
    Json receipts = Json::array();
    for (const auto& p : game::sidesWith<game::RaidPlayer>(static_cast<const World&>(sim.world())))
        receipts.push(Json::parse(p.receipt.empty() ? game::raidReceiptJson(sim, mod, p) : p.receipt));
    r.set("receipts", receipts);
    if (auto* se = mod.scripts(); se && se->errorCount() > 0) {
        Json errs = Json::array();
        for (auto& l : se->log()) if (l.error && errs.size() < 20) errs.push(str(l.text));
        r.set("scriptErrors", errs);
    }
    char sum[20];
    std::snprintf(sum, sizeof sum, "%016llx", static_cast<unsigned long long>(sim.checksum()));
    r.set("checksum", str(sum));
    return r;
}
} // namespace

std::optional<Json> raidAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "raid.on") return Json::fromBool(ws.project.rules.raid.enabled);
    if (what == "raid.known") return known(ws, with);
    if (what == "raid.run") return run(ws, uint64_t(with.getInt("seed")), with["seconds"].toDouble(), size_t(with.getInt("lines")));
    if (what != "raid.check") return std::nullopt;
    game::raidRulesForMap(ws.project.rules, with);
    return Json::fromBool(true);
}

} // namespace nemi::editor
