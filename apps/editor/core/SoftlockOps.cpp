// map_softlock_check: proves that the player of the open map cannot get stuck, or shows how (engine/playtest/SoftlockCheck.h,
// engine/game/SoftlockMap.h, docs/softlock-check.md). Puzzles of the map block "softlock" go to the solvers of the
// puzzle-solvers library, which the engine itself does not know.
#include "SoftlockOps.h"
#include <algorithm>
#include <fstream>
#include "SimTools.h"
#include "Workspace.h"
#include "aiverselib/mechanics/PuzzleVerdict.h"
#include "engine/game/GameCore.h"
#include "engine/game/SoftlockMap.h"

namespace aiverse::editor {
namespace {
namespace fs = std::filesystem;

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
} // namespace

Json softlockCheckOpenMap(Workspace& ws, const Json& p, const fs::path& folder, const std::string& folderName) {
    game::SoftlockMapOptions o;
    o.player = int(std::clamp<int64_t>(p.getInt("player", 0), 0, 254));
    o.unit = p.getStr("unit");
    o.destroyWalls = p.getBool("destroyWalls", true);
    o.puzzle = [](const Json& puzzle, std::string& why) { return lib::mechanics::puzzleVerdict(puzzle, why); };
    playtest::SoftlockOptions search;
    search.budget = size_t(std::clamp<int64_t>(p.getInt("budget", 200000), 1000, 2000000));
    const bool frames = p.getBool("frames", true);
    const Json map = mapForSim(ws.map.toJson(), ws.project.dir);
    Simulation sim(SimConfig{}, std::make_unique<game::GameCore>());
    sim.setup(ws.project.simRules(map), map);
    auto run = game::runSoftlockCheck(sim, map, o, search, frames);
    fs::create_directories(folder / "frames");
    for (auto& e : fs::directory_iterator(folder / "frames")) {        // the frames of the previous check
        const std::string name = e.path().filename().string();
        if (name.rfind("softlock-", 0) == 0 && e.path().extension() == ".png") fs::remove(e.path());
    }
    auto& found = run.report.find("findings")->itemsMut();
    for (size_t i = 0; i < run.frames.size() && i < found.size(); ++i) {
        if (run.frames[i].empty()) continue;
        const std::string name = "frames/softlock-" + std::to_string(i + 1) + ".png";
        std::ofstream f(folder / name, std::ios::binary);
        f.write(reinterpret_cast<const char*>(run.frames[i].data()), std::streamsize(run.frames[i].size()));
        if (!f) throw std::runtime_error("cannot write " + name);
        found[i].set("frame", Json::string(folderName.empty() ? name : folderName + "/" + name));
    }
    std::ofstream f(folder / "softlock.json", std::ios::binary);
    f << run.report.dump();
    if (!f) throw std::runtime_error("cannot write softlock.json");
    return std::move(run.report);
}

void registerSoftlockOps(Workspace& ws) {
    ws.registerOp({"map_softlock_check",
        "Proves that the player of the open map cannot get stuck, or shows how: from every situation the player can reach "
        "there must be a way to the goal (maps without a goal: back to the start). Reads terrain, structures and triggers "
        "(areas, variables, resources, doors that triggers remove or build, victory and defeat) plus the optional map block "
        "'softlock' (gates, links, actions, goals, puzzles) for logic that lives in scripts. Every finding has the steps "
        "into the dead end, the closed gates, what is missing and a top-down frame. 'proof' is true only when every rule "
        "was understood; 'notModelled' names the rest. Nothing is simulated and game data is not changed; the report goes "
        "to the project-relative folder 'out' (default playtest/softlock).",
        Json::parse(R"({"type":"object","properties":{"player":{"type":"integer","description":"slot; default: the first with a movable object"},
            "unit":{"type":"string","description":"type id that explores; default: the player's hero or first movable object"},
            "destroyWalls":{"type":"boolean","description":"an armed player breaks destructible enemy structures, default true"},
            "budget":{"type":"integer","description":"situations to visit at most, default 200000"},
            "frames":{"type":"boolean","description":"one picture per finding, default true"},
            "out":{"type":"string","description":"project-relative output folder, default playtest/softlock"}}})"),
        [&ws](const Json& p) {
            const std::string out = p.getStr("out", "playtest/softlock");
            const auto folder = insideProject(ws, out);
            return softlockCheckOpenMap(ws, p, folder, fs::path(out).generic_string());
        }});
}

} // namespace aiverse::editor
