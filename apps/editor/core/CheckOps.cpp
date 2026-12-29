#include "CheckOps.h"
#include "ReplayProject.h"
#include "SimTools.h"
#include "apps/editor/fledge/HeardKeys.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/PlaytestHost.h"
#include "engine/game/SoftlockMap.h"
#include "engine/playtest/Playtest.h"
#include "engine/sim/Simulation.h"
#include "nemilib/mechanics/PuzzleVerdict.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {
namespace {

Json str(const std::string& s) { return Json::string(s); }

// A folder for a report, somewhere below the project.
fs::path insideProject(const Workspace& ws, const std::string& relative) {
    if (ws.project.dir.empty()) throw std::runtime_error("open a project first");
    const fs::path given(relative);
    if (relative.empty() || given.is_absolute() || given.has_root_name() || given.has_root_directory() || relative[0] == '/' || relative[0] == '\\')
        throw std::runtime_error("out: expected a project-relative folder");
    const auto root = fs::weakly_canonical(ws.project.dir), target = fs::weakly_canonical(root / relative);
    const auto rel = target.lexically_relative(root);
    if (rel.empty() || *rel.begin() == ".." || rel == ".") throw std::runtime_error("out: path escapes the project");
    return target;
}

template <typename Bytes> void writeFile(const fs::path& path, const Bytes& bytes) {
    std::ofstream file(path, std::ios::binary);
    file.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
    if (!file) throw std::runtime_error("cannot write " + path.filename().string());
}

// ---- the proof that nobody gets stuck

// Writes softlock.json and one picture for each finding. In the report of a playtest ("report") names of files start from its folder.
Json softlock(Workspace& ws, const Json& with) {
    const bool inReport = with.has("report");
    const std::string given = with.getStr(inReport ? "report" : "out");
    const fs::path folder = insideProject(ws, given);
    game::SoftlockMapOptions o;
    o.player = int(with.getInt("player"));
    o.unit = with.getStr("unit");
    o.destroyWalls = with.getBool("destroyWalls");
    o.puzzle = [](const Json& puzzle, std::string& why) { return lib::mechanics::puzzleVerdict(puzzle, why); };
    playtest::SoftlockOptions search;
    search.budget = size_t(with.getInt("budget"));
    const Json map = mapForSim(ws.map.toJson(), ws.project.dir);
    Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
    sim.setup(ws.project.simRules(map), map);
    auto run = game::runSoftlockCheck(sim, map, o, search, with.getBool("frames"));
    fs::create_directories(folder / "frames");
    for (const auto& e : fs::directory_iterator(folder / "frames")) // the pictures of the last check
        if (e.path().filename().string().starts_with("softlock-") && e.path().extension() == ".png") fs::remove(e.path());
    auto& found = run.report.find("findings")->itemsMut();
    for (size_t i = 0; i < std::min(run.frames.size(), found.size()); ++i) {
        if (run.frames[i].empty()) continue;
        const std::string name = "frames/softlock-" + std::to_string(i + 1) + ".png";
        writeFile(folder / name, run.frames[i]);
        found[i].set("frame", str(inReport ? name : fs::path(given).generic_string() + "/" + name));
    }
    writeFile(folder / "softlock.json", run.report.dump());
    return std::move(run.report);
}

// Bots do not explore; a proof that fails is a line of their report.
Json softlockOfReport(Workspace& ws, const Json& with) {
    try {
        return softlock(ws, with);
    } catch (const std::exception& e) {
        Json out = Json::object();
        out.set("ok", Json::fromBool(false));
        out.set("status", str("invalid"));
        out.set("summary", str(e.what()));
        return out;
    }
}

// ---- matches of bots

std::string fromProject(const Workspace& ws, const std::string& path) {
    std::error_code ec;
    const auto relative = fs::relative(path, ws.project.dir, ec);
    return ec || relative.empty() ? fs::path(path).filename().generic_string() : relative.generic_string();
}

std::vector<fs::path> runsIn(const fs::path& folder) {
    std::vector<fs::path> out;
    for (const auto& e : fs::directory_iterator(folder / "runs")) if (e.path().extension() == ".json") out.push_back(e.path());
    std::sort(out.begin(), out.end());
    return out;
}

Json start(Workspace& ws, const std::string& given) {
    const fs::path folder = insideProject(ws, given);
    for (const char* part : {"frames", "replays", "runs"}) fs::create_directories(folder / part);
    for (const auto& old : runsIn(folder)) fs::remove(old);
    const std::string& file = ws.map.path;
    Json out = Json::object();
    out.set("name", str(file.empty() ? "map" : fs::path(file).stem().string()));
    out.set("map", str(file.empty() ? "" : fromProject(ws, file)));
    out.set("unsaved", Json::fromBool(ws.map.dirty));
    return out;
}

// What a match that never started leaves behind.
Json crashed(uint64_t seed, const std::string& why) {
    Json out = Json::parse(R"x({"schema":"aiverse.playtest.run/1","seed":0,"winner":"none (crash)","players":[],"frames":[],
        "incidents":[{"kind":"crash","failure":true,"tick":0,"second":0,"detail":""}]})x");
    out.set("seed", Json::number(int64_t(seed)));
    out.member("incidents").at(0).set("detail", str("setup failed: " + why));
    return out;
}

Json match(Workspace& ws, const Json& with) {
    const fs::path folder = insideProject(ws, with.getStr("out"));
    const std::string id = with.getStr("id"), &file = ws.map.path;
    const auto seed = uint64_t(with.getInt("seed"));
    const Json map = mapForSim(ws.map.toJson(), ws.project.dir);
    game::PlaytestMatchOptions o;
    o.seconds = with["seconds"].toDouble();
    o.difficulty = int(with.getInt("difficulty"));
    o.rulesPath = fromProject(ws, ws.project.rulesPath());
    o.mapPath = file.empty() ? "" : fromProject(ws, file);
    if (!file.empty() && !ws.map.dirty) o.dataHash = hashGameData(ws.project.rulesPath(), file);
    o.observer.passiveSlots = game::passiveSlotsOfMap(map);
    o.observer.stuckSeconds = with["stuckSeconds"].toDouble(o.observer.stuckSeconds);
    o.observer.deadEndSeconds = with["deadEndSeconds"].toDouble(o.observer.deadEndSeconds);
    o.observer.idleSeconds = with["idleSeconds"].toDouble(o.observer.idleSeconds);
    o.observer.frozenSeconds = with["frozenSeconds"].toDouble(o.observer.frozenSeconds);
    o.observer.frames = with.getBool("frames");
    const auto make = [&] {
        SimConfig config;
        config.seed = seed;
        auto sim = std::make_unique<Simulation>(config, std::make_unique<game::GameCore>());
        sim->setup(ws.project.simRules(map), map);
        return sim;
    };
    if (with.getBool("twice")) o.makeTwin = make;
    Json out;
    try {
        const auto sim = make();
        auto played = game::runPlaytestMatch(*sim, seed, o, "frames/" + id + "-");
        for (const auto& frame : played.frames) writeFile(folder / "frames" / (id + "-" + frame.label + ".png"), frame.png);
        if (played.replay.save((folder / "replays" / (id + ".rpl")).string())) played.run.set("replay", str("replays/" + id + ".rpl"));
        out = std::move(played.run);
    } catch (const std::exception& e) {
        out = crashed(seed, e.what());
    }
    for (const char* name : {"id", "map", "repro"}) out.set(name, with[name]);
    writeFile(folder / "runs" / (id + ".json"), out.dump());
    return out;
}

Json reportOf(Json summary, const std::vector<Json>& runs, const std::string& folder) {
    Json out = Json::object(), classes = Json::array(), all = Json::array();
    for (const Json& run : runs) {
        classes.push(str(playtest::classify(run)));
        all.push(run);
    }
    out.set("summary", std::move(summary));
    out.set("classes", classes);
    out.set("runs", all);
    out.set("folder", str(fs::path(folder).generic_string()));
    return out;
}

Json finish(Workspace& ws, const Json& with) {
    const fs::path folder = insideProject(ws, with.getStr("out"));
    const std::vector<Json>& runs = with["runs"].items();
    Json summary = playtest::summarize(runs);
    if (with.has("softlock")) summary.set("softlock", with["softlock"]);
    writeFile(folder / "summary.json", summary.dump());
    writeFile(folder / "report.md", playtest::reportMarkdown(summary, runs));
    writeFile(folder / "report.html", playtest::reportHtml(summary, runs));
    return reportOf(std::move(summary), runs, with.getStr("out"));
}

Json lastReport(const Workspace& ws, const std::string& given) {
    const fs::path folder = insideProject(ws, given);
    if (!fs::is_regular_file(folder / "summary.json")) throw std::runtime_error("no playtest report in " + given + " (playtest_run)");
    std::vector<Json> runs;
    for (const auto& file : runsIn(folder)) runs.push_back(Json::parseFile(file.string()));
    return reportOf(Json::parseFile((folder / "summary.json").string()), runs, given);
}

// ---- keys of the rules whose value is the one of a missing key

// The real loader is asked: a key counts only when every lookup of it was a read with a default, and that default is its value. Keys of blocks
// that the loader goes through, of the view, of levels and of entries in "extends" stay.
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
    if (designs) loaded = game::expandDesigns(loaded);   // the loader reads the expanded copy
    JsonAccessLog log;
    Json::setAccessLog(&log);
    try {
        Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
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
    Simulation sim(cfg, std::make_unique<game::GameCore>());
    sim.setup(rules, map);
    std::vector<game::ComputerPlayer> bots;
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

Json usual(Workspace& ws, bool applies) {
    Project& project = ws.project;
    if (project.actorSession()) throw std::runtime_error("rules_prune reads game::Rules; actor-session rules (rules.actor) are not supported yet (docs/no-genre-split-audit.md G1)");
    const Json map = ws.map.toJson();
    Json pruned = project.rulesJson, out = Json::object(), keys = Json::array();
    for (const auto& dropped : prune(pruned, map)) {
        Json one = Json::object();
        one.set("path", str(dropped.path));
        one.set("value", dropped.value);
        keys.push(std::move(one));
    }
    out.set("keys", keys);
    out.set("saved", Json::number(int64_t(project.rulesJson.dump(-1).size() - pruned.dump(-1).size())));
    if (!applies) return out;
    const auto resolved = [](const Json& rules) { return needsExtends(rules) ? resolveExtends(rules) : rules; };
    if (botHashes(resolved(project.rulesJson), map) != botHashes(resolved(pruned), map))
        throw std::runtime_error("not applied: a bot match on the open map differs without these keys (report it: a loader default is not what it reads)");
    std::swap(project.rulesJson, pruned);
    if (!project.reloadRules()) {
        const std::string why = project.rulesError;
        std::swap(project.rulesJson, pruned);
        project.reloadRules();
        throw std::runtime_error("not applied: " + why);
    }
    if (std::string error; !project.saveRules(&error)) throw std::runtime_error(error);
    return out;
}

} // namespace

std::optional<Json> checkAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("check.")) return {};
    const std::string part = what.substr(6);
    if (part == "softlock") return with.has("report") ? softlockOfReport(ws, with) : softlock(ws, with);
    if (part == "start") return start(ws, with.str());
    if (part == "match") return match(ws, with);
    if (part == "finish") return finish(ws, with);
    if (part == "report") return lastReport(ws, with.str());
    if (part == "usual") return usual(ws, with.boolean());
    return {};
}

} // namespace nemi::editor
