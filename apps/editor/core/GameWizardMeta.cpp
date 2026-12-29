// Game wizard: the kit files and a check of everything with bots.
#include "GameWizardImpl.h"

#include <algorithm>
#include <filesystem>
#include <memory>
#include "SimTools.h"
#include "engine/pack/FileCopy.h"
#include "engine/sim/Simulation.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"

namespace fs = std::filesystem;

namespace nemi::editor::wiz {

void copyKit(GameMaker::Ctx& c) {
    std::error_code ec;
    if (!fs::is_directory(c.kitDir, ec)) throw std::runtime_error("нет набора мастера: " + c.kitDir);
    int n = 0;
    for (auto it = fs::recursive_directory_iterator(c.kitDir, ec); !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        const fs::path rel = fs::relative(it->path(), c.kitDir, ec);
        const std::string r = rel.generic_string();
        if (r == "README.md" || r.rfind("lang/", 0) == 0) continue;   // languages are merged (writeLanguages)
        if (r.rfind("ui/screens/", 0) == 0 && c.spec.tutorial == "none" && false) continue;
        const fs::path to = fs::path(c.dir) / rel;
        fs::create_directories(to.parent_path(), ec);
        nemi::pack::copyFileReplaceOrThrow(it->path(), to);
        ++n;
    }
    // menus: ui/main.lua loads the wizard's meta first (an existing main.lua keeps its code after it)
    const std::string mainLua = c.path("ui/main.lua");
    const std::string old = readText(mainLua);
    if (old.find("wizard_meta") == std::string::npos)
        writeText(mainLua, "-- Game wizard: the meta game (ui/wizard_meta.lua, config ui/wizard.json)\nrequire('wizard_meta')\n" + old);
    c.did("набор мастера: " + std::to_string(n) + " файлов (tools/wizard/kit)");
}

// ---------------------------------------------------------------------------------------------------- check

namespace {
struct RunResult { bool ok = false; int winner = 0; double seconds = 0; std::string error; int scriptErrors = 0; std::string firstScriptError; int64_t tutStep = 0; };

RunResult runMap(Workspace& ws, const std::string& mapFile, uint32_t maxSeconds, bool autoTutorial, uint64_t seed) {
    RunResult r;
    try {
        Json map = Json::parseFile(ws.project.dir + "/" + mapFile);
        if (autoTutorial) { Json iv = Json::object(); iv.set("wiz_tutorial_auto", Json::number(int64_t(1))); map.set("initialVars", iv); }
        const Json simMap = mapForSim(map, ws.project.dir);
        SimConfig cfg;
        cfg.seed = seed;
        Simulation sim(cfg, std::make_unique<game::GameCore>());
        sim.setup(ws.project.simRules(simMap), simMap);
        auto& mod = sim.module().as<game::GameCore>();
        game::AIConfig ai;
        ai.thinkTicks = 10;
        std::vector<game::ComputerPlayer> bots;
        for (auto& pl : sim.players()) bots.emplace_back(pl.slot, cfg.seed, ai);
        const uint32_t limit = maxSeconds * sim.tickRate();
        while (sim.tick() < limit && sim.result() == 0) {
            for (auto& b : bots) b.update(sim);
            sim.step();
        }
        r.winner = sim.result();
        r.seconds = double(sim.tick()) / sim.tickRate();
        if (auto* se = mod.scripts())
            for (auto& e : se->log()) if (e.error) { if (!r.scriptErrors++) r.firstScriptError = e.text; }
        auto& vars = game::triggerState(sim.world()).vars;
        auto it = vars.find("wiz_tutorial_step");
        if (it != vars.end()) r.tutStep = it->second.toInt();
        r.ok = true;
    } catch (const std::exception& e) {
        r.error = e.what();
    }
    return r;
}
} // namespace

void verifyGame(Workspace& ws, GameMaker::Ctx& c) {
    Json ui = ws.call("ui_validate", Json::object(), "wizard");
    if (ui.has("error")) c.warn("ui_validate: " + ui.getStr("error"));
    else if (ui["errors"].size()) c.warn("экраны: " + std::to_string(ui["errors"].size()) + " ошибок (ui_validate), первая: " + ui["errors"][0].dump(0));
    if (!c.spec.verifyLevels) return;
    Json checks = Json::array();
    const Json& maps = c.manifest["maps"];
    for (size_t i = 0; i < maps.size(); ++i) {
        const std::string file = maps[i].getStr("file");
        const bool tut = int(i) + 1 == c.tutorialMap;
        if (!tut && file.rfind("maps/wiz_level_", 0) != 0) continue;
        if (!tut && checks.size() > 3 && file != "maps/wiz_level_" + std::to_string(c.spec.levels) + ".json" &&
            (c.spec.bossEvery <= 0 || file.find("_" + std::to_string(c.spec.bossEvery) + ".json") == std::string::npos))
            continue;   // a sample: the first levels, the first boss and the last one (the rest are the same generator)
        RunResult r = runMap(ws, file, tut ? 900 : 300, tut, 7 + i);
        Json e = Json::object();
        e.set("map", Json::string(file));
        e.set("ok", Json::fromBool(r.ok));
        e.set("seconds", Json::number(r.seconds, 1));
        e.set("winner", Json::number(int64_t(r.winner)));
        if (!r.error.empty()) { e.set("error", Json::string(r.error)); c.warn(file + ": не загружается — " + r.error); }
        if (r.scriptErrors) { e.set("scriptErrors", Json::number(int64_t(r.scriptErrors))); c.warn(file + ": ошибки скриптов: " + r.firstScriptError); }
        if (tut) {
            const int total = int(c.tutorialSteps.size());
            e.set("tutorialSteps", Json::number(int64_t(total)));
            e.set("tutorialReached", Json::number(r.tutStep));
            if (r.ok && r.winner != 1) {
                std::string at;
                if (r.tutStep >= 1 && r.tutStep <= total) at = " («" + c.tutorialSteps[size_t(r.tutStep - 1)].getStr("id") + "»)";
                c.warn("обучение: автопроверка дошла до шага " + std::to_string(r.tutStep) + " из " + std::to_string(total) + at +
                       " — бот мог не найти место или условие этого шага; пройдите обучение сами (Game → карта «Обучение») "
                       "и при необходимости поправьте scripts/wizard/tutorial_steps.lua");
            }
            else if (r.ok) c.did("проверка: обучение проходится (" + std::to_string(total) + " шагов, " + std::to_string(int(r.seconds)) + " с)");
        }
        checks.push(e);
    }
    c.plan.set("checks", checks);
    int good = 0;
    for (auto& e : checks.items()) good += e.getBool("ok") && !e.has("scriptErrors");
    c.did("проверка ботами: " + std::to_string(good) + " из " + std::to_string(checks.size()) + " карт без ошибок");
}

} // namespace nemi::editor::wiz
