// rules_prune: keys of rules.json whose value is exactly what the loader uses when the key is missing.
// Like rules_lint it runs the real loader (Simulation::setup) with a JsonAccessLog: a key is a candidate
// only when every lookup of it was a typed read with a default (getFx / getInt / getStr / getBool) and
// that default equals the value. Conservative on purpose: keys of iterated objects, presentation blocks,
// level overrides, design-generated types and entries taking part in "extends" are never touched, and
// apply checks that a bot match on the open map gives the same checksums before saving.
#include "SchemaOps.h"
#include "apps/editor/fledge/HeardKeys.h"
#include "engine/data/JsonCompose.h"
#include <stdexcept>
#include "engine/sim/Simulation.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"

namespace nemi::editor {
using namespace nemi::game;

namespace {
bool matches(const Json& v, const std::string& def) {
    if (def.empty()) return false;
    const std::string d = def.substr(1);
    switch (def[0]) {
    case 'n': return v.isNumber() && std::to_string(q16(v.fx())) == d;
    case 'i': return v.isNumber() && v.numberLiteral().find_first_not_of("-0123456789") == std::string::npos && std::to_string(v.integer()) == d;
    case 's': return v.isString() && v.str() == d;
    case 'b': return v.type() == Json::Type::Bool && v.boolean() == (d == "1");
    default: return false;
    }
}

// What can be removed from the raw (composed, unresolved) document, removed from `raw`.
std::vector<fledge::HeardKeys::Dropped> prune(Json& raw, const Json& map) {
    Json loaded = needsExtends(raw) ? resolveExtends(raw) : raw;
    const bool designs = loaded.has("designs");
    if (designs) loaded = expandDesigns(loaded);   // the loader reads the expanded copy
    JsonAccessLog log;
    Json::setAccessLog(&log);
    try {
        Simulation sim(SimConfig{}, std::make_unique<GameCore>());
        sim.setup(loaded, map);
    } catch (...) {
        Json::setAccessLog(nullptr);
        throw;
    }
    Json::setAccessLog(nullptr);
    return fledge::HeardKeys({&loaded}, log).dropUsual(raw, log, matches, designs);
}

std::vector<uint64_t> botHashes(const Json& rules, const Json& map) {
    SimConfig cfg; cfg.seed = 11;
    Simulation sim(cfg, std::make_unique<GameCore>());
    sim.setup(rules, map);
    std::vector<ComputerPlayer> bots;
    for (auto& p : sim.players()) bots.emplace_back(p.slot, 11);
    std::vector<uint64_t> h;
    for (uint32_t t = 0; t < 1200 && sim.result() == 0; ++t) {
        for (auto& b : bots) b.update(sim);
        sim.step();
        if (sim.tick() % 100 == 0) h.push_back(sim.checksum());
    }
    h.push_back(sim.checksum());
    return h;
}
} // namespace

void registerPruneOps(Workspace& ws) {
    ws.registerOp({"rules_prune",
        "Find keys in rules.json (and its included files) set to exactly the value the engine uses when the key is missing, "
        "so they can be dropped: a smaller rules file, the same game. Runs the real loader; skips presentation blocks, level "
        "overrides and entries in \"extends\" chains. apply: true removes them, checks a bot match on the open map gives the same "
        "checksums, and saves (each part back to its file).",
        Json::parse(R"({"properties": {"apply": {"type": "boolean"}, "limit": {"type": "integer"}}})"),
        [&ws](const Json& p) {
            if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game)");
            if (ws.project.actorSession()) throw std::runtime_error("rules_prune reads game::Rules; actor-session rules (rules.actor) are not supported yet (docs/no-genre-split-audit.md G1)");
            const Json map = ws.map.toJson();
            Json pruned = ws.project.rulesJson;
            const size_t before = pruned.dump(-1).size();
            const auto keys = prune(pruned, map);
            Json r = Json::object(), list = Json::array();
            const size_t limit = size_t(p.getInt("limit", 200));
            for (auto& c : keys) {
                if (list.size() >= limit) break;
                Json k = Json::object();
                k.set("path", Json::string(c.path));
                k.set("value", c.value);
                list.push(k);
            }
            r.set("count", Json::number(int64_t(keys.size())));
            r.set("bytesSaved", Json::number(int64_t(before - pruned.dump(-1).size())));
            r.set("keys", list);
            if (!p.getBool("apply") || keys.empty()) return r;
            const Json resolvedOld = needsExtends(ws.project.rulesJson) ? resolveExtends(ws.project.rulesJson) : ws.project.rulesJson;
            const Json resolvedNew = needsExtends(pruned) ? resolveExtends(pruned) : pruned;
            if (botHashes(resolvedOld, map) != botHashes(resolvedNew, map))
                throw std::runtime_error("not applied: a bot match on the open map differs without these keys (report it: a loader default is not what it reads)");
            const Json backup = ws.project.rulesJson;
            ws.project.rulesJson = pruned;
            if (!ws.project.reloadRules()) {
                ws.project.rulesJson = backup;
                ws.project.reloadRules();
                throw std::runtime_error("not applied: " + ws.project.rulesError);
            }
            ws.note({Change::Rules, 0, 0, -1, -1, -1, "Правила: убраны значения по умолчанию"});
            std::string err;
            if (!ws.project.saveRules(&err)) throw std::runtime_error(err);
            r.set("applied", Json::fromBool(true));
            return r;
        }});
}

} // namespace nemi::editor
