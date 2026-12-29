// The loader is the specification: instead of keeping a second list of keys next to the parser,
// these tools run the real game loader (Simulation::setup) with a JsonAccessLog installed and look
// at which keys it asked for.
// - rules_lint: keys in rules.json / the map that nothing reads (typos, misplaced blocks), with the
//   closest key the loader asked for at that place.
// - rules_schema: the doc text plus, per block path ("types.*.weapons[]"), every key the loader
//   asks for there, collected over all games in templates/ and recent projects; keys missing from docs/game-format.md are
//   listed as undocumented.
// Presentation-only blocks (view, sprite, visual terrain/fog keys, lights, ...) are read by the
// view, not the simulation loader, so they are skipped.
#include "SchemaOps.h"
#include "apps/editor/fledge/HeardKeys.h"
#include "engine/data/JsonCompose.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include "engine/sim/Simulation.h"
#include "engine/game/GameCore.h"

namespace nemi::editor {

namespace fs = std::filesystem;
using namespace nemi::game;

namespace {
Json str(const std::string& s) { return Json::string(s); }

// Loads the game while `log` listens.
void listen(const Json& rules, const Json& map, JsonAccessLog& log, std::string* err) {
    Json::setAccessLog(&log);
    try {
        SimConfig cfg;
        Simulation sim(cfg, std::make_unique<GameCore>());
        sim.setup(rules, map);
    } catch (const std::exception& e) {
        if (err) *err = e.what();
    }
    Json::setAccessLog(nullptr);
}

std::string readText(const std::string& f) {
    std::ifstream in(f, std::ios::binary);
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// First map of a game folder: game.json "maps" entries, else maps/*.json (sorted).
std::vector<std::string> gameMaps(const fs::path& dir, const Json& manifest) {
    std::vector<std::string> out;
    for (auto& m : manifest["maps"].items()) {
        std::string f = m.isString() ? m.str() : m.getStr("file");
        if (!f.empty()) out.push_back((dir / f).string());
    }
    if (out.empty() && fs::exists(dir / "maps")) {
        for (auto& e : fs::directory_iterator(dir / "maps")) if (e.path().extension() == ".json") out.push_back(e.path().string());
        std::sort(out.begin(), out.end());
    }
    return out;
}

Json schemaJson(Workspace& ws, const std::string& prefix) {
    fledge::HeardKeys::Blocks all;
    std::set<std::string> games;
    auto add = [&](const std::string& id, const Json& rules, const Json& map) {
        JsonAccessLog log;
        listen(rules, map, log, nullptr);
        fledge::HeardKeys({&rules, &map}, log).addTo(all);
        games.insert(id);
    };
    for (auto& gi : ws.listGames()) {
        try {
            Project pr;
            std::string err;
            if (!pr.load(gi.dir, &err)) continue;
            auto maps = gameMaps(gi.dir, pr.manifest);
            for (size_t i = 0; i < maps.size() && i < 3; ++i) {
                MapDoc md;
                if (!md.load(maps[i], &err)) continue;
                add(gi.id, pr.rulesJson, md.toJson());
            }
        } catch (...) {}
    }
    if (!ws.project.dir.empty()) add("(open game)", ws.project.rulesJson, ws.map.toJson());

    const auto found = fledge::formatKeys(all, prefix, readText(ws.engineDir + "/docs/game-format.md"));
    Json blocks = Json::object();
    for (size_t i = 0; i < found.keys.size();) {
        const std::string& path = found.keys[i].first;
        Json keys = Json::array();
        for (; i < found.keys.size() && found.keys[i].first == path; ++i) keys.push(str(found.keys[i].second));
        blocks.set(path, std::move(keys));
    }
    Json r = Json::object();
    r.set("blocks", blocks);
    Json u = Json::array();
    for (auto& key : found.unnamed) u.push(str(key));
    r.set("undocumented", u);
    Json g = Json::array();
    for (auto& id : games) g.push(str(id));
    r.set("fromGames", g);
    r.set("note", str("Keys the real loader asks for at each block path ('*' = any id, '[]' = array items), collected by loading every game "
                      "in templates/. Blocks no game uses yet show only their top key; their fields are in the doc text."));
    return r;
}

Json lintJson(const Json& issues, const std::string& loadError) {
    Json r = Json::object();
    r.set("ok", Json::fromBool(issues.size() == 0 && loadError.empty()));
    if (!loadError.empty()) r.set("loadError", str(loadError));
    r.set("issues", issues);
    r.set("summary", str(issues.size() == 0 ? "Неизвестных ключей нет" : "Ключей, которые загрузчик не читает: " + std::to_string(issues.size())));
    return r;
}
} // namespace

Json lintGameData(const Json& rulesIn, const Json& map, std::string* loadError) {
    // "extends" entries get their bases and unit designs expand into plain type blocks before loading:
    // lint the copy the loader really reads (otherwise every key would look unread)
    Json inherited;
    if (needsExtends(rulesIn)) {
        try { inherited = resolveExtends(rulesIn); } catch (const std::exception& e) { if (loadError) *loadError = e.what(); return Json::array(); }
    }
    const Json& rules0 = inherited.isObject() ? inherited : rulesIn;
    Json expanded;
    if (rules0.has("designs")) {
        try { expanded = game::expandDesigns(rules0); } catch (const std::exception& e) { if (loadError) *loadError = e.what(); return Json::array(); }
    }
    const Json& rules = rules0.has("designs") ? expanded : rules0;
    JsonAccessLog log;
    listen(rules, map, log, loadError);
    Json issues = Json::array();
    for (auto& one : fledge::HeardKeys({&rules, &map}, log).unread()) {
        Json issue = Json::object();
        issue.set("path", str(one.path));
        issue.set("problem", str(one.problem));
        if (!one.suggest.empty()) issue.set("suggest", str(one.suggest));
        issues.push(std::move(issue));
    }
    return issues;
}

void registerSchemaOps(Workspace& ws) {
    ws.registerOp({"rules_lint",
        "Find keys in rules.json and the open map that the game loader never reads (typos like 'helth', blocks in the wrong place), "
        "with the closest key the loader expects there. Runs the real loader; presentation blocks (view, sprite, lights) are skipped.",
        Json::parse("{}"), [&ws](const Json&) {
            if (ws.project.dir.empty()) throw std::runtime_error("no game is open (open_game)");
            std::string err;
            Json issues = lintGameData(ws.project.rulesJson, ws.map.toJson(), &err);
            return lintJson(issues, err);
        }});
    ws.registerOp({"rules_schema",
        "Reference of the game data format. 'part': 'doc' (docs/game-format.md: meaning and examples), 'keys' (every key the real loader "
        "reads, per block path, from all games, plus keys missing from the doc), or 'all' (default). 'path' narrows keys to a prefix, "
        "e.g. 'types.*.weapons'. Read this before editing rules.",
        Json::parse(R"({"properties": {"part": {"type": "string", "enum": ["all", "doc", "keys"]}, "path": {"type": "string"}}})"),
        [&ws](const Json& p) {
            const std::string part = p.getStr("part", "all");
            Json r = Json::object();
            if (part != "keys") {
                std::string text = readText(ws.engineDir + "/docs/game-format.md");
                r.set("text", str(text.empty() ? "docs/game-format.md not found in " + ws.engineDir : text));
            }
            if (part != "doc") r.set("keys", schemaJson(ws, p.getStr("path")));
            return r;
        }});

    registerPruneOps(ws);

    // edits report unknown keys right away
    for (const char* name : {"rules_set", "rules_merge", "map_validate"}) {
        auto it = std::find_if(ws.ops().begin(), ws.ops().end(), [&](const Workspace::Op& o) { return o.name == name; });
        if (it == ws.ops().end()) continue;
        Workspace::Op op = *it;
        auto inner = op.fn;
        const bool isValidate = std::string(name) == "map_validate";
        op.fn = [&ws, inner, isValidate](const Json& p) {
            Json r = inner(p);
            if (ws.project.dir.empty() || r.has("error")) return r;
            std::string err;
            Json issues = lintGameData(ws.project.rulesJson, ws.map.toJson(), &err);
            if (!err.empty()) {   // the full load stopped early: every key after that point would look unread, so report the cause
                if (!isValidate) r.set("loadError", str(err));   // map_validate already lists the loader error itself
                return r;
            }
            if (issues.size() == 0) return r;
            if (isValidate) {
                for (auto& i : issues.items()) {
                    Json w = Json::object();
                    w.set("error", Json::fromBool(false));
                    w.set("text", str(i.getStr("path") + ": " + i.getStr("problem")));
                    r.member("issues").push(w);
                }
            } else {
                r.set("unknownKeys", issues);
            }
            return r;
        };
        ws.registerOp(std::move(op));
    }
}

} // namespace nemi::editor
