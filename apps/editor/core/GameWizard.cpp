// The host of the game wizard (apps/editor/fledge/wizard_work.fdg): downloads, pictures, matches with bots and the open project.
#include "GameWizard.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include "PackageTool.h"
#include "ProjectFile.h"
#include "Projects.h"
#include "SimTools.h"
#include "apps/editor/fledge/EditorOps.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include "engine/platform/TemplatesDir.h"
#include "engine/sim/Simulation.h"
#include "tools/branding/BrandImage.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

using Facts = std::initializer_list<std::pair<const char*, Json>>;
Json facts(Facts all) {
    Json out = Json::object();
    for (const auto& [key, value] : all) out.set(key, value);
    return out;
}
Json str(const std::string& s) { return Json::string(s); }
Json whole(int64_t n) { return Json::number(n); }
Json worked(const char* name, const Json& params) { return fledge::editorStep("wizard_work", name, params)["result"]; }
Json templates(const std::string& engineDir) { return str(platform::templatesDir(engineDir)); }

std::string today() {
    char text[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(text, sizeof text, "%Y-%m-%d", std::gmtime(&now));
    return text;
}

Json sizes(const Json& files) {
    Json out = Json::array();
    for (const auto& file : files.items()) {
        branding::Image picture;
        Json size = Json::array();
        if (branding::loadImageFile(file.str(), picture)) {
            size.push(whole(picture.width));
            size.push(whole(picture.height));
        }
        out.push(std::move(size));
    }
    return out;
}

// The icon: a square from the picture for it. The colour at the edges of the key art.
Json brand(const Json& with) {
    Json out = Json::object();
    branding::Image picture;
    if (const auto icon = with.getStr("icon"); !icon.empty() && branding::loadImageFile(icon, picture)) {
        std::string wrong;
        if (branding::writePng(with.getStr("to"), branding::fitCover(picture, 1024, 1024), &wrong)) out.set("icon", Json::fromBool(true));
        else out.set("wrong", str(wrong));
    }
    if (const auto key = with.getStr("key"); !key.empty() && branding::loadImageFile(key, picture)) {
        const auto edge = branding::edgeColor(picture);
        Json color = Json::array();
        for (float v : {edge.r, edge.g, edge.b}) color.push(whole(int64_t(v * 255)));
        out.set("edge", std::move(color));
    }
    return out;
}

Json skin(const Json& with) {
    branding::Image picture;
    if (!branding::loadImageFile(with.getStr("picture"), picture)) return Json::object();
    const auto small = branding::resize(picture, 48, 48);
    const std::string_view px(reinterpret_cast<const char*>(small.px(0, 0)), size_t(small.width) * size_t(small.height) * 4);
    return fledge::editorStep("wizard_work", "skin", with, Json::object(), px)["result"];
}

// One match of bots, or the tutorial that plays itself.
Json match(const Workspace& ws, const Json& with) {
    Json out = facts({{"ok", Json::fromBool(false)}, {"seconds", Json::number(0.0, 1)}, {"winner", whole(0)}, {"step", whole(0)}});
    try {
        Json map = Json::parseFile(ws.project.dir + "/" + with.getStr("map"));
        if (with.getBool("tutorial")) map.set("initialVars", facts({{"wiz_tutorial_auto", whole(1)}}));
        const Json simMap = mapForSim(map, ws.project.dir);
        SimConfig config;
        config.seed = uint64_t(with.getInt("seed"));
        Simulation sim(config, std::make_unique<game::GameCore>());
        sim.setup(ws.project.simRules(simMap), simMap);
        auto& module = sim.module().as<game::GameCore>();
        game::AIConfig ai;
        ai.thinkTicks = 10;
        std::vector<game::ComputerPlayer> bots;
        for (const auto& player : sim.players()) bots.emplace_back(player.slot, config.seed, ai);
        const uint32_t limit = uint32_t(with.getInt("seconds")) * sim.tickRate();
        while (sim.tick() < limit && sim.result() == 0) {
            for (auto& bot : bots) bot.update(sim);
            sim.step();
        }
        const double seconds = double(sim.tick()) / sim.tickRate();
        int faults = 0;
        if (auto* scripts = module.scripts())
            for (const auto& line : scripts->log())
                if (line.error && !faults++) out.set("fault", str(line.text));
        const auto& vars = game::triggerState(sim.world()).vars;
        if (const auto at = vars.find("wiz_tutorial_step"); at != vars.end()) out.set("step", whole(at->second.toInt()));
        out.set("winner", whole(sim.result()));
        out.set("seconds", Json::number(seconds, 1));
        out.set("whole", whole(int64_t(seconds)));
        out.set("faults", whole(faults));
        out.set("ok", Json::fromBool(true));
    } catch (const std::exception& e) {
        out.set("error", str(e.what()));
    }
    return out;
}

} // namespace

Json wizardAnswers(const Json& given) { return worked("answers", given); }

Json wizardStudioAnswers(const std::string& engineDir, const Json& given, const std::string& approvedArt) {
    return worked("studio answers", facts({{"answers", given}, {"art", str(approvedArt)}, {"templates", templates(engineDir)}}));
}

Json wizardCatalog(const std::string& engineDir) { return worked("catalog", facts({{"templates", templates(engineDir)}})); }

Json planGame(const std::string& engineDir, const Json& answers) {
    return worked("plan", facts({{"spec", answers}, {"templates", templates(engineDir)}}));
}

std::string wizardStagingDir() {
    const char* home = std::getenv("HOME");
    if (!home) home = std::getenv("USERPROFILE");
    return (fs::path(home ? home : ".") / ".nemi" / "wizard").string();
}

std::string fetchWizardArt(const std::string& engineDir, const std::string& url, const std::string& dir, std::string* err) {
    fs::path stage;
    try {
        fs::create_directories(dir);
        // Reserve a fresh directory even for concurrent imports into the same staging root.
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        for (unsigned i = 0; ; ++i) {
            const auto candidate = fs::path(dir) / ("import-" + std::to_string(stamp) + "-" + std::to_string(i));
            if (fs::create_directory(candidate)) { stage = candidate; break; }
        }
#if !defined(_WIN32)
        fs::permissions(stage, fs::perms::owner_all);
#endif
        const auto request = stage / "request.json";
        std::ofstream file(request, std::ios::binary);
        file << facts({{"url", str(url)}}).dump();
        file.close();
        if (!file) throw std::runtime_error("Could not prepare artwork download");
        runPythonJsonTool(engineDir, "tools/wizard/fetch_art.py", {request.string()});
        fs::remove(request);
        return (stage / "content").string();
    } catch (const std::exception& e) {
        std::error_code ec;
        if (!stage.empty()) fs::remove_all(stage, ec);
        if (err) *err = e.what();
        return {};
    }
}

GameMaker::GameMaker(Workspace& ws, const Json& answers) : ws_(ws) {
    work_ = worked("begin", facts({{"spec", answers}, {"templates", templates(ws.engineDir)}, {"today", str(today())}, {"location", str(defaultProjectsDir())},
                                 {"kit", str((fs::path(ws.engineDir) / "tools" / "wizard" / "kit").string())}}));
}

Json GameMaker::find(const std::string& what, const Json& with) {
    std::string wrong;
    if (what == "fetch") {
        const auto dir = fetchWizardArt(ws_.engineDir, with.getStr("url"), with.getStr("dir"), &wrong);
        if (dir.empty()) throw std::runtime_error(wrong);
        return facts({{"dir", str(dir)}});
    }
    if (what == "create") {
        const auto title = with.getStr("title"), dir = createProject(ws_.engineDir, with.getStr("template"), title, with.getStr("parent"), "", &wrong);
        if (dir.empty()) throw std::runtime_error(wrong);
        return facts({{"dir", str(dir)}, {"file", str((fs::path(dir) / projectFileName(title)).string())}});
    }
    if (what == "sizes") return sizes(with);
    if (what == "brand") return brand(with);
    if (what == "skin") return skin(with);
    if (what == "call") return ws_.call(with.getStr("name"), with["with"], "wizard");
    if (what == "open") return ws_.openGame(with.str(), &wrong) ? Json::object() : facts({{"error", str(wrong)}});
    if (what != "matches") throw std::logic_error("the wizard asks for " + what);
    Json out = Json::array();
    for (const auto& one : with.items()) out.push(match(ws_, one));
    return out;
}

bool GameMaker::step() {
    if (done()) return false;
    Json got = Json::array(), made;
    try {
        for (;;) {
            made = fledge::editorStep("wizard_work", "go", work_, facts({{"got", got}}));
            if (!made.has("ask")) break;
            got.push(find(made["ask"][0].str(), made["ask"][1]));
        }
    } catch (const std::exception& e) {
        work_.set("error", str(current() + ": " + e.what()));
        return false;
    }
    for (const auto& [name, value] : made["result"].members()) work_.set(name, value);
    return !done();
}

Json GameMaker::report() const { return worked("report", work_); }

Json GameMaker::runAll() {
    while (step()) {}
    return report();
}

std::optional<Json> wizardAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "wizard.templates") return templates(ws.engineDir);
    if (what != "wizard.make") return {};
    Json answers = with;
    if (!with.getStr("artUrl").empty() && with.getStr("artDir").empty()) {
        std::string wrong;
        const auto dir = fetchWizardArt(ws.engineDir, with.getStr("artUrl"), wizardStagingDir(), &wrong);
        if (dir.empty()) throw std::runtime_error(wrong);
        answers.set("artDir", str(dir));
    }
    GameMaker maker(ws, answers);
    Json report = maker.runAll();
    if (maker.failed()) throw std::runtime_error(report.getStr("error"));
    ws.log("wizard", "Сделана игра: " + maker.projectFile());
    ws.note({Change::Project, 0, 0, -1, -1, -1, "новая игра мастером"});
    return report;
}

} // namespace nemi::editor
