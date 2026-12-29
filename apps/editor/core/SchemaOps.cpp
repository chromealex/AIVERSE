// The loader is the specification: there is no second list of keys next to the parser. The real loader of a game runs with a JsonAccessLog, and
// what it asked for says which keys of rules.json and the map nobody reads (rules_lint) and what keys there are (rules_schema). Blocks that only
// the view reads, such as lights and sprites, are left out. What the operations say is in apps/editor/fledge/schema_ops.fdg.
#include "SchemaOps.h"
#include "FledgeOps.h"
#include "apps/editor/fledge/EditorOps.h"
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
    Json r = Json::object(), unnamed = Json::array(), from = Json::array();
    r.set("blocks", blocks);
    for (auto& key : found.unnamed) unnamed.push(str(key));
    r.set("undocumented", unnamed);
    for (auto& id : games) from.push(str(id));
    r.set("fromGames", from);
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

namespace {
// The keys of the open game that nobody reads, and what stopped the loader.
Json lintOpenGame(const Workspace& ws) {
    std::string error;
    Json out = Json::object();
    out.set("issues", lintGameData(ws.project.rulesJson, ws.map.toJson(), &error));
    out.set("error", str(error));
    return out;
}
} // namespace

std::optional<Json> schemaAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "schema.lint") return lintOpenGame(ws);
    if (what == "schema.keys") return schemaJson(ws, with.str());
    if (what != "schema.format") return std::nullopt;
    const std::string text = readText(ws.engineDir + "/docs/game-format.md");
    Json out = Json::object(), kept = Json::object();
    kept.set("text", str(text.empty() ? "docs/game-format.md not found in " + ws.engineDir : text));
    out.set("kept", kept);
    return out;
}

void registerSchemaOps(Workspace& ws) {
    registerFledgeOps(ws, "schema");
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
            Json with = lintOpenGame(ws);
            with.set("answer", std::move(r));
            with.set("checks", Json::fromBool(isValidate));
            return fledge::editorStep("schema_rules", "seen", with);
        };
        ws.registerOp(std::move(op));
    }
}

} // namespace nemi::editor
