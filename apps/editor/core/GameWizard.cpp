// Game wizard: the spec, the catalog of templates the window offers, the choice of a template from the idea
// (planGame), the download of an art link, and the step list of GameMaker. The steps live in GameWizard*.cpp.
#include "engine/platform/TemplatesDir.h"
#include "GameWizardImpl.h"
#include "apps/editor/fledge/Wizard.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "ProjectFile.h"
#include "PackageTool.h"
#include <chrono>
#include "WizardAgent.h"
#include "Projects.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace wiz {

bool isText(const std::filesystem::path& file) {
    std::string ext = file.extension().string();
    for (char& c : ext) c = char(std::tolower((unsigned char)c));
    return ext == ".md" || ext == ".txt";
}

Json readJsonFile(const std::string& path) {
    try { return Json::parseFile(path); } catch (...) { return Json(); }
}

std::string readText(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    std::stringstream ss; ss << f.rdbuf();
    return ss.str();
}

bool writeText(const std::string& path, const std::string& text, std::string* err) {
    std::error_code ec;
    fs::create_directories(fs::path(path).parent_path(), ec);
    std::ofstream f(path, std::ios::binary);
    if (!f) { if (err) *err = "не удалось записать " + path; return false; }
    f << text;
    return bool(f);
}

std::string slugOf(const std::string& title) {
    std::string o;
    for (unsigned char c : title) {
        if (std::isalnum(c)) o += char(std::tolower(c));
        else if ((c == ' ' || c == '-' || c == '_') && !o.empty() && o.back() != '_') o += '_';
    }
    while (!o.empty() && o.back() == '_') o.pop_back();
    if (o.empty() || std::isdigit((unsigned char)o[0])) o = "game" + o;
    return o;
}

Json askWizard(const char* part, const Json& game) {
    JsonRows rows;
    rows.add(game);
    return Json::parse(fledge::wizardPart(part, rows));
}

} // namespace wiz

using namespace wiz;

// ---------------------------------------------------------------------------------------------------- spec

namespace {
Json strings(const std::vector<std::string>& v) { Json a = Json::array(); for (auto& s : v) a.push(Json::string(s)); return a; }
std::vector<std::string> stringsOf(const Json& j, std::vector<std::string> def) {
    if (!j.isArray()) return def;
    std::vector<std::string> o;
    for (auto& s : j.items()) if (s.isString() && !s.str().empty()) o.push_back(s.str());
    return o;
}
} // namespace

Json WizardSpec::toJson() const {
    Json j = Json::object();
    auto S = [&](const char* k, const std::string& v) { j.set(k, Json::string(v)); };
    auto B = [&](const char* k, bool v) { j.set(k, Json::fromBool(v)); };
    auto I = [&](const char* k, int v) { j.set(k, Json::number(int64_t(v))); };
    S("title", title); S("location", location); S("studio", studio); S("version", version);
    S("artDir", artDir); S("artUrl", artUrl); S("idea", idea); S("metaIdea", metaIdea);
    S("genre", genre); j.set("features", strings(features)); S("orientation", orientation);
    j.set("languages", strings(languages)); j.set("platforms", strings(platforms)); I("seed", seed);
    S("tutorial", tutorial); B("tutorialForced", tutorialForced); B("tutorialSkippable", tutorialSkippable); B("tutorialDim", tutorialDim);
    I("levels", levels); S("mapPreset", mapPreset); S("mapSize", mapSize); I("bossEvery", bossEvery);
    S("difficultyCurve", difficultyCurve); B("keepTemplateMaps", keepTemplateMaps); B("verifyLevels", verifyLevels);
    I("startResourcesPercent", startResourcesPercent);
    j.set("currencies", strings(currencies));
    B("upgrades", upgrades); B("shop", shop); B("daily", daily); B("hints", hints); B("profileScreen", profileScreen);
    I("xpPerLevel", xpPerLevel);
    B("ads", ads); I("interstitialEvery", interstitialEvery); B("purchases", purchases); j.set("stores", strings(stores));
    B("paletteFromArt", paletteFromArt); B("brandingFromArt", brandingFromArt);
    B("agent", agent); S("agentClient", agentClient);
    if (ai.isObject() && ai.size()) j.set("ai", ai);
    return j;
}

WizardSpec WizardSpec::fromJson(const Json& j) {
    WizardSpec s;
    auto S = [&](const char* k, std::string& v) { if (j[k].isString()) v = j[k].str(); };
    auto B = [&](const char* k, bool& v) { if (j[k].type() == Json::Type::Bool) v = j[k].boolean(); };
    auto I = [&](const char* k, int& v) { if (j[k].isNumber()) v = int(j[k].integer()); };
    S("title", s.title); S("location", s.location); S("studio", s.studio); S("version", s.version);
    S("artDir", s.artDir); S("artUrl", s.artUrl); S("idea", s.idea); S("metaIdea", s.metaIdea);
    S("genre", s.genre); s.features = stringsOf(j["features"], s.features); S("orientation", s.orientation);
    s.languages = stringsOf(j["languages"], s.languages); s.platforms = stringsOf(j["platforms"], s.platforms); I("seed", s.seed);
    S("tutorial", s.tutorial); B("tutorialForced", s.tutorialForced); B("tutorialSkippable", s.tutorialSkippable); B("tutorialDim", s.tutorialDim);
    I("levels", s.levels); S("mapPreset", s.mapPreset); S("mapSize", s.mapSize); I("bossEvery", s.bossEvery);
    S("difficultyCurve", s.difficultyCurve); B("keepTemplateMaps", s.keepTemplateMaps); B("verifyLevels", s.verifyLevels);
    I("startResourcesPercent", s.startResourcesPercent);
    s.currencies = stringsOf(j["currencies"], s.currencies);
    B("upgrades", s.upgrades); B("shop", s.shop); B("daily", s.daily); B("hints", s.hints); B("profileScreen", s.profileScreen);
    I("xpPerLevel", s.xpPerLevel);
    B("ads", s.ads); I("interstitialEvery", s.interstitialEvery); B("purchases", s.purchases); s.stores = stringsOf(j["stores"], s.stores);
    B("paletteFromArt", s.paletteFromArt); B("brandingFromArt", s.brandingFromArt);
    B("agent", s.agent); S("agentClient", s.agentClient);
    if (j["ai"].isObject()) s.ai = j["ai"];
    s.levels = std::clamp(s.levels, 0, 40);
    s.bossEvery = std::clamp(s.bossEvery, 0, 40);
    s.startResourcesPercent = std::clamp(s.startResourcesPercent, 10, 1000);
    s.xpPerLevel = std::clamp(s.xpPerLevel, 10, 100000);
    if (s.languages.empty()) s.languages = {"en"};
    return s;
}

// ---------------------------------------------------------------------------------------------------- catalog

namespace {
std::map<std::string, fs::path> installedTemplates(const std::string& engineDir) {
    std::map<std::string, fs::path> out;
    std::error_code ec;
    for (auto it = fs::directory_iterator(nemi::platform::templatesDir(engineDir), ec); !ec && it != fs::directory_iterator(); it.increment(ec))
        if (fs::exists(it->path() / "game.json")) out[it->path().filename().string()] = it->path();
    return out;
}
} // namespace

Json wizardCatalog(const std::string& engineDir) {
    Json manifests = Json::object();
    for (auto& [id, dir] : installedTemplates(engineDir)) manifests.set(id, readJsonFile((dir / "game.json").string()));
    Json game = Json::object();
    game.set("manifests", manifests);
    Json r = askWizard("catalog", game)["catalog"];
    r.set("defaults", WizardSpec().toJson());
    return r;
}

// ---------------------------------------------------------------------------------------------------- plan

namespace {

std::string ideaFromFolder(const std::string& dir) {
    std::string out;
    if (dir.empty()) return out;
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        if (isText(it->path()) && it->file_size(ec) < 512 * 1024) {
            out += readText(it->path().string()) + "\n";
            if (out.size() > 200000) break;
        }
    }
    return out;
}

} // namespace

Json planGame(const std::string& engineDir, const WizardSpec& s) {
    const auto templates = installedTemplates(engineDir);
    Json installed = Json::array();
    for (auto& [id, dir] : templates) installed.push(Json::string(id));
    Json game = Json::object();
    game.set("spec", s.toJson());
    game.set("idea", Json::string(s.idea + "\n" + ideaFromFolder(s.artDir)));
    game.set("installed", installed);
    game.set("plan", askWizard("pick", game)["plan"]);
    const fs::path dir = templates.at(game["plan"].getStr("template"));
    const Json manifest = readJsonFile((dir / "game.json").string());
    game.set("manifest", manifest);
    game.set("rules", readComposedJson((dir / manifest.getStr("rules", "rules.json")).string(), fileReader()));
    return askWizard("plan", game)["plan"];
}

// ---------------------------------------------------------------------------------------------------- download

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
        Json data = Json::object(); data.set("url", Json::string(url));
        if (!writeText(request.string(), data.dump())) throw std::runtime_error("Could not prepare artwork download");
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

// ---------------------------------------------------------------------------------------------------- the maker

void GameMaker::Ctx::saveManifest() {
    std::string err;
    if (!writeText(dir + "/game.json", manifest.dump() + "\n", &err)) throw std::runtime_error(err);
}

void GameMaker::Ctx::saveRules() {
    std::string err;
    if (rulesOrigin.files.empty()) rulesOrigin.files.push_back(dir + "/" + manifest.getStr("rules", "rules.json"));
    for (auto& [file, part] : splitComposed(rules, rulesOrigin))
        if (!writeText(file, part.dump() + "\n", &err)) throw std::runtime_error(err);
}

Json GameMaker::Ctx::ask(const char* part) const {
    JsonRows g;   // as they are: a copy of the rules for each part would take most of the time
    const size_t game = g.object();
    const auto put = [&](const char* name, const auto& value) {
        g.member(game, name);
        g.add(value);
    };
    put("spec", spec.toJson());
    put("plan", plan);
    put("template", templ); put("idea", idea); put("lang", mainLang); put("mapFile", baseMapFile);
    put("rules", rules);
    put("manifest", manifest);
    g.member(game, "map");   // maps are large: only what the wizard reads
    const size_t map = g.object();
    for (const char* name : {"size", "players", "entities", "scripts", "viewScripts"})
        if (baseMap.has(name)) {
            g.member(map, name);
            g.add(baseMap[name]);
        }
    put("hasMap", Json::fromBool(baseMap.size() > 0));
    put("tutorialMap", Json::number(int64_t(tutorialMap)));
    put("levels", levels);
    std::set<std::string> langs(spec.languages.begin(), spec.languages.end());
    langs.insert({"ru", "en"});
    const auto putLangs = [&](const char* name, const std::string& folder) {
        g.member(game, name);
        const size_t all = g.object();
        for (const auto& lang : langs) {
            g.member(all, lang);
            g.add(readJsonFile(folder + "/lang/" + lang + ".json"));
        }
    };
    putLangs("langs", dir);
    if (std::string_view(part) == "languages") putLangs("kitLangs", kitDir);
    g.member(game, "texts");
    const size_t all = g.object();
    for (const auto& [key, by] : texts) {
        g.member(all, key);
        const size_t one = g.object();
        for (const auto& [lang, text] : by) {
            g.member(one, lang);
            g.add(text);
        }
    }
    put("profile", readJsonFile(path("ui/profile.json")));
    put("did", done);
    put("warned", warnings);
    put("assigned", assigned);
    put("audio", readJsonFile(path("audio.json")));
    put("files", files);
    put("art", art);
    put("icon", icon);
    put("edge", edge);
    return Json::parse(fledge::wizardPart(part, g));
}

void GameMaker::Ctx::apply(const Json& r) {
    auto write = [&](const std::string& file, const std::string& text) {
        std::string err;
        if (!writeText(path(file), text, &err)) throw std::runtime_error(err);
    };
    for (auto& [file, doc] : r["files"].members()) write(file, doc.isString() ? doc.str() : doc.dump() + "\n");
    for (auto& [file, changes] : r["maps"].members()) {
        Json m = baseMap;
        for (auto& [name, value] : changes.members())
            if (value.isNull()) m.erase(name);
            else m.set(name, value);
        write(file, m.dump() + "\n");
    }
    for (auto& [name, value] : r["rules"].members()) rules.set(name, value);
    if (r["rules"].size()) saveRules();
    for (auto& [name, value] : r["manifest"].members()) manifest.set(name, value);
    if (r["manifest"].size()) saveManifest();
    texts.clear();
    for (auto& [key, by] : r["texts"].members())
        for (auto& [lang, text] : by.members()) texts[key][lang] = text.str();
    for (auto& d : r["done"].items()) done.push(d);
    for (auto& w : r["warnings"].items()) warnings.push(w);
    if (r.has("steps")) tutorialSteps = r["steps"];
    if (r.has("levels")) levels = r["levels"];
    tutorialMap = int(r.getInt("tutorialMap", tutorialMap));
}

Json GameMaker::Ctx::run(const char* part) {
    Json r = ask(part);
    apply(r);
    return r;
}

GameMaker::GameMaker(Workspace& ws, WizardSpec spec) : ws_(ws), spec_(std::move(spec)), ctx_(std::make_shared<Ctx>()) {
    Ctx& c = *ctx_;
    c.engineDir = ws_.engineDir;
    c.kitDir = (fs::path(ws_.engineDir) / "tools" / "wizard" / "kit").string();
    c.spec = spec_;
    if (c.spec.location.empty()) c.spec.location = defaultProjectsDir();
    if (!c.spec.languages.empty()) c.mainLang = c.spec.languages[0];

    steps_.push_back({"Подбираю жанр и шаблон", [this] {
        Ctx& c = *ctx_;
        if (!c.spec.artUrl.empty() && c.spec.artDir.empty()) {   // the window downloads on a thread before; MCP / tests here
            std::string err;
            c.spec.artDir = fetchWizardArt(c.engineDir, c.spec.artUrl, (fs::path(c.spec.location) / ".wizard-download").string(), &err);
            if (c.spec.artDir.empty()) throw std::runtime_error(err);
        }
        c.sourceDir = c.spec.artDir;
        c.plan = planGame(c.engineDir, c.spec);
        c.templ = c.plan.getStr("template");
        c.did("шаблон: " + c.plan.getStr("summary"));
    }});
    steps_.push_back({"Создаю проект", [this] {
        Ctx& c = *ctx_;
        std::string err;
        c.dir = createProject(c.engineDir, c.templ, c.spec.title, c.spec.location, "", &err);
        if (c.dir.empty()) throw std::runtime_error(err);
        dir_ = c.dir;
        file_ = (fs::path(c.dir) / projectFileName(c.spec.title)).string();
        c.manifest = readJsonFile(c.dir + "/game.json");
        c.rules = composeJson(c.dir + "/" + c.manifest.getStr("rules", "rules.json"), fileReader(), &c.rulesOrigin);
        if (c.manifest["maps"].size() > 0) {
            c.baseMapFile = c.manifest["maps"][0].getStr("file");
            c.baseMap = readJsonFile(c.path(c.baseMapFile));
        }
        if (c.baseMap.isNull()) c.baseMap = Json::object();
        // identity
        const std::string slug = slugOf(c.spec.title.empty() ? "game" : c.spec.title);
        std::string studio = slugOf(c.spec.studio.empty() ? "mystudio" : c.spec.studio);
        c.manifest.set("id", Json::string("com." + studio + "." + slug));
        c.manifest.set("version", Json::string(c.spec.version.empty() ? "0.1.0" : c.spec.version));
        c.manifest.set("build", Json::number(int64_t(1)));
        if (!c.spec.idea.empty()) c.manifest.set("description", Json::string(utf8Prefix(c.spec.idea, 300)));
        c.manifest.set("orientation", Json::string(c.plan.getStr("orientation", "landscape")));
        c.manifest.set("languages", strings(c.spec.languages));
        c.manifest.set("sourceLanguage", Json::string(c.mainLang));
        c.manifest.erase("template");
        c.manifest.set("template", Json::string(c.templ));
        c.saveManifest();
        c.did("проект: " + c.dir);
    }});
    steps_.push_back({"Читаю арт, музыку и контент", [this] { scanSources(*ctx_); }});
    steps_.push_back({"Переношу арт, модели, звуки и шрифты", [this] { importContent(*ctx_); }});
    steps_.push_back({"Правила и экономика", [this] {
        Ctx& c = *ctx_;
        if (c.spec.startResourcesPercent != 100) {
            for (auto& [id, r] : c.rules.member("resources").membersMut()) {
                (void)id;
                if (r.isObject() && r.has("start")) r.set("start", Json::number(r["start"].integer() * c.spec.startResourcesPercent / 100));
            }
            c.did("стартовые ресурсы: " + std::to_string(c.spec.startResourcesPercent) + "%");
        }
        c.saveRules();
    }});
    steps_.push_back({"Имена из идеи (ИИ)", [this] { ctx_->run("names"); }});
    steps_.push_back({"Копирую набор мастера (обучение, мета, подсказки)", [this] { copyKit(*ctx_); }});
    steps_.push_back({"Обучение: карта и шаги", [this] { ctx_->run("tutorial"); }});
    steps_.push_back({"Подсказки в бою", [this] { ctx_->run("hints"); }});
    steps_.push_back({"Уровни и сложность", [this] { ctx_->run("levels"); }});
    steps_.push_back({"Мета: меню, профиль, улучшения, магазин", [this] { ctx_->run("meta"); }});
    steps_.push_back({"Тексты игры из идеи (ИИ)", [this] { ctx_->run("texts"); }});
    steps_.push_back({"Монетизация", [this] { ctx_->run("money"); }});
    steps_.push_back({"Тексты и языки", [this] { ctx_->run("languages"); }});
    steps_.push_back({"Открываю проект в редакторе", [this] {
        Ctx& c = *ctx_;
        std::string err;
        if (!ws_.openGame(file_.empty() ? c.dir : file_, &err)) throw std::runtime_error("проект создан, но не открылся: " + err);
    }});
    steps_.push_back({"Иконка, заставка и цвета из арта", [this] { applyBranding(ws_, *ctx_); applyPalette(*ctx_); }});
    steps_.push_back({"Проверка: обучение и уровни ботами", [this] { verifyGame(ws_, *ctx_); }});
    steps_.push_back({"Отчёт и файл проекта", [this] {
        Ctx& c = *ctx_;
        c.run("report");
        // the task for the agent step: the description verbatim + how to keep the wizard's parts consistent
        writeText(c.path("WIZARD_TASK.md"), wizardAgentTask(c.spec, c.dir, c.templ, c.idea));
        report_.set("task", Json::string(c.path("WIZARD_TASK.md")));
        // .nemi: what the wizard was asked (unknown keys are kept by the editor), so "make again" can start from it
        Json pf = readJsonFile(file_);
        if (!pf.isObject()) pf = Json::object();
        Json w = Json::object();
        w.set("spec", c.spec.toJson());
        w.set("template", Json::string(c.templ));
        w.set("made", Json::string([] { char b[32]; std::time_t t = std::time(nullptr); std::strftime(b, sizeof b, "%Y-%m-%d", std::gmtime(&t)); return std::string(b); }()));
        pf.set("wizard", w);
        std::string err;
        writeText(file_, pf.dump() + "\n", &err);
        ws_.openGame(file_, &err);   // reload: the report and the last files are in the project now
    }});
}

std::string GameMaker::current() const { return next_ < steps_.size() ? steps_[next_].label : "Готово"; }

bool GameMaker::step() {
    if (done()) return false;
    Step& s = steps_[next_];
    try {
        s.fn();
    } catch (const std::exception& e) {
        failed_ = true;
        report_.set("error", Json::string(s.label + ": " + e.what()));
    }
    ++next_;
    Ctx& c = *ctx_;
    report_.set("ok", Json::fromBool(!failed_));
    report_.set("dir", Json::string(dir_));
    report_.set("file", Json::string(file_));
    report_.set("template", Json::string(c.templ));
    report_.set("plan", c.plan);
    report_.set("done", c.done);
    report_.set("warnings", c.warnings);
    report_.set("assets", c.assigned);
    if (done()) {
        report_.set("summary", Json::string(failed_ ? "Не получилось: " + report_.getStr("error")
                                                    : "Игра готова: " + file_ + " (шаблон " + c.templ + ")"));
    }
    return !done();
}

Json GameMaker::runAll() {
    while (step()) {}
    return report_;
}

} // namespace nemi::editor
