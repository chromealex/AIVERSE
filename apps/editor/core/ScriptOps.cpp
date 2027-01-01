// What the operations of apps/editor/fledge/script_ops.fdg ask: which scripts a game names, whether they compile, and how it plays with them.
#include "ScriptOps.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {
Json str(const std::string& s) { return Json::string(s); }

game::ScriptReader folderReader(const std::string& dir) {
    return [dir](const std::string& p, std::string& out) {
        std::ifstream f(fs::path(dir) / p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
}

Json named(const Workspace& ws) {
    const Json map = ws.map.toJson();
    Json out = Json::object();
    for (const bool view : {false, true}) {
        Json list = Json::array();
        for (const auto& f : game::scriptFiles(ws.project.rulesJson, map, view)) list.push(str(f));
        out.set(view ? "view" : "rules", std::move(list));
    }
    return out;
}

// One line for each script that is not there or does not compile.
Json faults(const Workspace& ws) {
    const auto read = folderReader(ws.project.dir);
    Json out = Json::array();
    const Json all = named(ws);
    for (const auto& [kind, list] : all.members())
        for (const auto& f : list.items()) {
            std::string text, error = f.str() + ": file not found";
            if (read(f.str(), text)) error = game::checkScriptSyntax(f.str(), text, kind == "rules");
            if (!error.empty()) out.push(str(error));
        }
    return out;
}

// Bots play the open map; "log" is what the scripts said, none without scripts.
Json play(const Workspace& ws, const Json& with) {
    const Json map = ws.map.toJson();
    SimConfig cfg;
    cfg.seed = uint64_t(with["seed"].integer());
    Json out = Json::object();
    try {
        Simulation sim(cfg, std::make_unique<game::GameCore>());
        sim.setup(ws.project.simRules(map), map);
        std::vector<game::ComputerPlayer> bots;
        for (auto& pl : sim.players()) bots.emplace_back(pl.slot, cfg.seed);
        const uint32_t ticks = uint32_t(std::stod(with.getStr("seconds")) * sim.tickRate());
        while (sim.tick() < ticks && sim.result() == 0) {
            for (auto& b : bots) b.update(sim);
            sim.step();
        }
        out.set("ticks", Json::number(int64_t(sim.tick())));
        out.set("result", Json::number(int64_t(sim.result())));
        if (auto* scripts = sim.module().as<game::GameCore>().scripts()) {
            Json log = Json::array();
            for (const auto& e : scripts->log()) {
                Json line = Json::object();
                line.set("tick", Json::number(int64_t(e.tick)));
                line.set("text", str(e.text));
                line.set("error", Json::fromBool(e.error));
                log.push(std::move(line));
            }
            out.set("log", std::move(log));
        }
    } catch (const std::exception& e) { out.set("error", str(e.what())); }
    return out;
}
} // namespace

std::optional<Json> scriptAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "scripts.named") return named(ws);
    if (what == "scripts.faults") return faults(ws);
    if (what == "scripts.play") return play(ws, with);
    if (what == "scripts.api") return game::scriptApiReference();
    return std::nullopt;
}

Json Project::simRules(const Json& map) const {
    Json r = rulesJson;
    if (!dir.empty()) game::embedScripts(r, map, folderReader(dir), nullptr);   // missing files: reported by the engine
    return r;
}

} // namespace nemi::editor
