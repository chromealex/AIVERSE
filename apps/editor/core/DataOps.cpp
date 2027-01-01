// What the operations of apps/editor/fledge/project_ops.fdg ask of the host: files of the open game, the size of a build, a mission.
// Engine code is out of reach on purpose: paths are confined to the open game's folder.
#include "DataOps.h"
#include "ShellCommand.h"
#include "SimTools.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include "engine/game/Campaign.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/Script.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {
using namespace nemi::game;
Json str(const std::string& s) { return Json::string(s); }

// "lang/ru.json" -> absolute path inside the game folder; throws for anything outside it.
fs::path gamePath(const Workspace& ws, const std::string& rel) {
    fs::path p = fs::path(rel).lexically_normal();
    if (p.is_absolute() || p.empty() || *p.begin() == "..") throw std::runtime_error("path must stay inside the game folder: " + rel);
    fs::path checked=ws.project.dir;
    for(const auto& part:p) {
        checked/=part;
        if(fs::is_symlink(fs::symlink_status(checked)))
            throw std::runtime_error("project text paths cannot traverse symlinks");
    }
    return checked;
}

std::string textOf(const fs::path& file, const std::string& rel) {
    std::ifstream f(file, std::ios::binary);
    if (!f) throw std::runtime_error("cannot open " + rel);
    std::string text(size_t(fs::file_size(file)), '\0');
    f.read(text.data(), std::streamsize(text.size()));
    text.resize(size_t(f.gcount()));
    return text;
}

// The same for files that may be links, as long as they lead to a place in the folder of the game.
fs::path pathInside(const Workspace& ws, const std::string& rel) {
    const fs::path given(rel);
    if (rel.empty() || given.is_absolute() || given.has_root_name() || given.has_root_directory() || rel[0] == '/' || rel[0] == '\\')
        throw std::runtime_error("expected a project-relative path");
    const auto root = fs::weakly_canonical(ws.project.dir), target = fs::weakly_canonical(root / given);
    const auto inside = target.lexically_relative(root);
    if (inside.empty() || *inside.begin() == "..") throw std::runtime_error("path escapes the project");
    return target;
}

Json documentInside(const Workspace& ws, const std::string& rel) {
    const auto file = pathInside(ws, rel);
    const bool exists = fs::is_regular_file(file);
    Json out = Json::object();
    out.set("exists", Json::fromBool(exists));
    if (!exists) return out;
    const auto text = textOf(file, rel);
    out.set("size", Json::number(int64_t(text.size())));
    out.set("now", Json::number(int64_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count())));
    out.set("json", Json::parse(text));
    return out;
}

void writeAll(const fs::path& file, const std::string& text) {
    std::ofstream o(file, std::ios::binary | std::ios::trunc);
    if (!o) throw std::runtime_error("cannot write " + file.filename().string());
    o << text;
    o.close();
    if (!o) throw std::runtime_error("cannot finish writing " + file.filename().string());
}

// Texts of files, null for one that is not there; "engine:" in front of a path is a file of the engine.
Json textsOf(const Workspace& ws, const Json& paths) {
    constexpr std::string_view kEngine = "engine:";
    Json out = Json::array();
    for (const auto& path : paths.items()) {
        const std::string rel = path.str();
        const bool own = rel.starts_with(kEngine);
        const fs::path file = own ? fs::path(ws.engineDir) / rel.substr(kEngine.size()) : fs::path(ws.project.dir) / rel;
        out.push(fs::is_regular_file(file) ? str(textOf(file, rel)) : Json());
    }
    return out;
}

std::string ownerOf(const Workspace& ws, const fs::path& file, const fs::path& norm) {
    if (norm == "rules.json" || norm == "game.json" || norm == fs::path(ws.project.rulesPath()).lexically_relative(ws.project.dir)) return "rules";
    for (const auto& rules : ws.project.rulesFiles()) if (norm == fs::path(rules).lexically_normal()) return "included";
    if (!ws.map.path.empty() && fs::path(ws.map.path).lexically_normal() == file.lexically_normal()) return "map";
    return "";
}

Json look(const Workspace& ws, const Json& asked) {
    const std::string rel = asked.getStr("path");
    const fs::path file = gamePath(ws, rel), norm = fs::path(rel).lexically_normal();
    const bool exists = fs::exists(file);
    Json out = Json::object();
    out.set("path", str(norm.generic_string()));
    out.set("owner", str(ownerOf(ws, file, norm)));
    out.set("exists", Json::fromBool(exists));
    if (!exists || !fs::is_regular_file(file)) return out;
    const auto size = fs::file_size(file);
    out.set("size", Json::number(int64_t(size)));
    if (asked["text"].isString()) out.set("same", Json::fromBool(size == asked["text"].str().size() && textOf(file, rel) == asked["text"].str()));
    return out;
}

Json estimate(const Workspace& ws, const std::string& target) {
    const fs::path out = fs::path(ws.project.dir) / "Builds" / ".temp" / "estimate";   // hidden: not a finished build
    std::string cmd = "\"" + ws.buildTool + "\" --project \"" + ws.project.dir + "\" --engine \"" + ws.engineDir + "\" --target " + target +
                      " --estimate --out \"" + out.string() + "\" 2>&1";
#if defined(_WIN32)
    cmd = "\"" + cmd + "\"";   // cmd.exe strips the outer quotes of a command that starts with one
    FILE* pipe = shellOpen(cmd);
#else
    FILE* pipe = popen(cmd.c_str(), "r");
#endif
    if (!pipe) throw std::runtime_error("cannot start nemibuild");
    std::string log; char buf[512];
    while (std::fgets(buf, sizeof buf, pipe)) log += buf;
#if defined(_WIN32)
    int rc = shellClose(pipe);
#else
    int rc = pclose(pipe);
#endif
    if (rc != 0) throw std::runtime_error("nemibuild --estimate failed:\n" + log.substr(log.size() > 3000 ? log.size() - 3000 : 0));
    return Json::parseFile((out / target / "size-report.json").string());
}

Json mission(const Workspace& ws, const Json& asked) {
    const Json &mission = asked["mission"], &carry = asked["carry"];
    Json map = mapForSim(Json::parseFile(ws.project.dir + "/" + mission.getStr("map")), ws.project.dir);
    applyCarry(map, carry, 1);
    SimConfig cfg;
    cfg.seed = uint64_t(asked.getInt("seed"));
    Simulation sim(cfg, std::make_unique<GameCore>());
    sim.setup(ws.project.rulesJson, map);
    restoreCarry(sim, carry, 1);
    std::vector<ComputerPlayer> bots;
    for (auto& pl : sim.players()) bots.emplace_back(pl.slot, cfg.seed);
    MissionOutcome out;
    const uint32_t limit = uint32_t(asked["seconds"].toDouble() * sim.tickRate());
    while (sim.tick() < limit) {
        for (auto& b : bots) b.update(sim);
        sim.step();
        out = missionOutcome(sim, mission, 1);
        if (out.finished) break;
    }
    auto* mod = sim.module().getIf<GameCore>();
    Json mj = Json::object();
    mj.set("finished", Json::fromBool(out.finished));
    mj.set("won", Json::fromBool(out.won));
    mj.set("seconds", Json::number(int64_t(sim.tick() / sim.tickRate())));
    Json objs = Json::array();
    for (auto& o : mod->state(sim).mech.objectives) {
        Json oj = Json::object();
        oj.set("id", str(o.id)); oj.set("state", str(o.state == 1 ? "done" : o.state == 2 ? "failed" : "active"));
        objs.push(oj);
    }
    mj.set("objectives", objs);
    mj.set("dialogs", Json::number(int64_t(mod->state(sim).mech.dialogs.size())));
    if (out.won && !out.next.empty()) { mj.set("carry", collectCarry(sim, mission["carry"], 1)); }
    mj.set("next", str(out.next));
    return mj;
}

Json filesUnder(const Workspace& ws, const std::string& folder) {
    Json files = Json::array();
    if (!folder.empty() && !ws.project.dir.empty()) pathInside(ws, folder);
    const fs::path root = fs::path(ws.project.dir) / folder;
    if (ws.project.dir.empty() || !fs::is_directory(root)) return files;
    for (const auto& e : fs::recursive_directory_iterator(root))
        if (e.is_regular_file()) files.push(str(e.path().lexically_relative(ws.project.dir).generic_string()));
    return files;
}
} // namespace

std::optional<Json> projectAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "look") return look(ws, with);
    if (what == "script") return str(checkScriptSyntax(with.getStr("name"), with.getStr("text"), with.getBool("rules")));
    if (what == "estimate") return estimate(ws, with.str());
    if (what == "tools") return ws.toolchainCheck(with.str());
    if (what == "install") { ws.startTool("--install-toolchain " + with.str(), "toolchain-" + with.str(), false); return Json(); }
    if (what == "document") {
        const auto file = ws.project.dir + "/" + with.str();
        return fs::exists(file) ? Json::parseFile(file) : Json();
    }
    if (what == "texts") return textsOf(ws, with);
    if (what == "json") return documentInside(ws, with.str());
    if (what == "exist") {
        Json out = Json::array();
        for (const auto& rel : with.items()) out.push(Json::fromBool(fs::exists(fs::path(ws.project.dir) / rel.str())));
        return out;
    }
    if (what == "files") return filesUnder(ws, with.str());
    if (what == "mission") return mission(ws, with);
    return {};
}

std::string readProjectText(const Workspace& ws, const std::string& rel) { return textOf(gamePath(ws, rel), rel); }

void writeProjectText(const Workspace& ws, const std::string& rel, const std::string& text) {
    const fs::path file = gamePath(ws, rel);
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    std::ofstream o(file, std::ios::binary);
    if (!o) throw std::runtime_error("cannot write " + rel);
    o << text;
}

fs::path newProjectFile(const Workspace& ws, const std::string& rel) {
    const fs::path file = gamePath(ws, rel);
    fs::create_directories(file.parent_path());
    return file;
}

void removeProjectFile(const Workspace& ws, const std::string& rel) {
    std::error_code ec;
    pathInside(ws, rel);   // only checks: of a link, the link itself goes
    fs::remove(fs::path(ws.project.dir) / rel, ec);
    if (ec) throw std::runtime_error("cannot delete " + rel + ": " + ec.message());
}

void publishProjectTexts(const Workspace& ws, const Json& files, const std::string& lock, const Json& still) {
    std::vector<fs::path> paths;
    for (const auto& file : files.items()) paths.push_back(pathInside(ws, file[size_t(0)].str()));
    for (size_t i = 0; i < paths.size(); ++i) {
        const fs::path folder = paths[i].parent_path(), staging = folder / lock;
        fs::create_directories(folder);
        if (lock.empty()) { writeAll(paths[i], files[i][size_t(1)].str()); continue; }
        if (!fs::create_directory(staging)) throw std::runtime_error(files[i][size_t(0)].str() + " is being saved already");
        struct Cleanup { fs::path dir; ~Cleanup() { std::error_code ec; fs::remove_all(dir, ec); } } cleanup{staging};
        if (i == 0 && !still.isNull() && still.integer() != (fs::exists(paths[i]) ? Json::parseFile(paths[i].string()).getInt("revision") : 0))
            throw std::runtime_error(files[i][size_t(0)].str() + " has been changed meanwhile; get it and try again");
        writeAll(staging / paths[i].filename(), files[i][size_t(1)].str());
        fs::rename(staging / paths[i].filename(), paths[i]);
    }
}

} // namespace nemi::editor
