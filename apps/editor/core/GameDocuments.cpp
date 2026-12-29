#include "GameDocuments.h"
#include "ProjectFile.h"
#include "Projects.h"
#include "engine/core/ApiVersion.h"
#include "engine/pack/FileCopy.h"
#include "tools/migrate/ProjectMigrate.h"

#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {
namespace {

Json str(const std::string& s) { return Json::string(s); }
Json whole(int64_t n) { return Json::number(n); }

// ---- rules.json and game.json

Json partOf(Workspace& ws, const Json& with) {
    const bool rules = with.getStr("document") == "rules";
    const Json& document = rules ? ws.project.rulesJson : ws.project.manifest;
    const std::string member = with.getStr("member");
    Json out = Json::object(), part = Json::object(), files = Json::array();
    const Json resolved = rules && with.getBool("resolved") && needsExtends(document) ? resolveExtends(document) : Json();
    const Json& from = resolved.isObject() ? resolved : document;
    if (member.empty()) part = from;
    else if (from.has(member)) part.set(member, from[member]);
    out.set("part", std::move(part));
    if (rules && ws.project.rulesOrigin.files.size() > 1) for (const auto& file : ws.project.rulesFiles()) files.push(str(file));
    out.set("files", files);
    return out;
}

// Puts a part back and saves; a document that the game cannot load, or that cannot be written, stays as it was.
void put(Workspace& ws, const Json& with) {
    Project& project = ws.project;
    const bool rules = with.getStr("document") == "rules", dirty = project.rulesDirty;
    const std::string member = with.getStr("member"), history = with.getStr("history");
    Json& document = rules ? project.rulesJson : project.manifest;
    Json before = document;
    if (member.empty()) document = with["value"];
    else if (with.has("value")) document.set(member, with["value"]);
    else document.erase(member);
    std::string error;
    if (rules) {
        project.rulesDirty = true;
        if (project.reloadRules()) project.saveRules(&error, history);
        else error = "rules rejected by the loader: " + project.rulesError;
    } else project.saveManifest(&error, history);
    if (error.empty()) return;
    document = std::move(before);
    if (rules) {
        project.reloadRules();
        project.rulesDirty = dirty;
    }
    throw std::runtime_error(error);
}

Json typesOf(const game::Rules& rules) {
    Json out = Json::object(), resources = Json::array(), types = Json::array(), techs = Json::array();
    for (const auto& r : rules.resources) resources.push(str(r.id));
    for (const auto& t : rules.techs) techs.push(str(t.id));
    for (const auto& t : rules.types) {
        Json one = Json::object(), cost = Json::array();
        one.set("id", str(t.id));
        one.set("name", str(t.name));
        one.set("kind", str(t.structure ? "structure" : t.resourceNode >= 0 ? "resource" : t.speed > Real{} ? "unit" : "object"));
        for (const auto& c : t.cost) {
            cost.push(whole(c.value.toInt()));
            cost.push(str(rules.resources[c.res].id));
        }
        one.set("cost", cost);
        types.push(std::move(one));
    }
    out.set("resources", resources);
    out.set("types", types);
    out.set("techs", techs);
    return out;
}

Json counts(const Project& project) {
    Json out = Json::object(), all = Json::object();
    all.set("resources", whole(int64_t(project.rules.resources.size())));
    all.set("types", whole(int64_t(project.rules.types.size())));
    all.set("techs", whole(int64_t(project.rules.techs.size())));
    all.set("factions", whole(int64_t(project.rules.factions.size())));
    out.set("counts", all);
    out.set("error", str(project.rulesError));
    return out;
}

Json original(const Project& project, const std::string& file) {
    Json out = Json::object();
    std::error_code ec;
    const fs::path path = fs::path(project.dir) / file;
    const auto bytes = fs::is_regular_file(path, ec) ? fs::file_size(path, ec) : 0;
    out.set("text", str(project.manifest.dump()));
    out.set("bytes", whole(ec ? 0 : int64_t(bytes)));
    return out;
}

Json history(Project& project, const Json& step) {
    std::string error;
    if (step.isArray() && !project.historyStep(step[size_t(0)].str() == "redo", step[size_t(1)].str(), &error)) throw std::runtime_error(error);
    return project.historyStatus();
}

// ---- folders

Json known(const Workspace& ws) {
    Json out = Json::object(), projects = Json::array(), templates = Json::array();
    for (const auto& p : recentProjects()) {
        Json one = Json::object();
        one.set("name", str(p.name));
        one.set("dir", str(p.dir));
        one.set("exists", Json::fromBool(p.exists));
        if (!p.file.empty()) one.set("file", str(p.file));
        one.set("open", Json::fromBool(p.dir == ws.project.dir));
        projects.push(std::move(one));
    }
    for (const auto& t : hubTemplates(ws.engineDir, true)) { // those of the catalog, and of the engine what the catalog does not replace
        Json one = Json::object();
        one.set("id", str(t.id));
        one.set("name", str(t.name));
        one.set("genre", str(t.genre));
        one.set("source", str(t.source));
        if (!t.version.empty()) one.set("version", str(t.version));
        if (!t.description.empty()) one.set("description", str(t.description));
        if (!t.dir.empty()) one.set("dir", str(t.dir));
        one.set("maps", whole(t.maps));
        templates.push(std::move(one));
    }
    out.set("projects", projects);
    out.set("templates", templates);
    out.set("defaultLocation", str(defaultProjectsDir()));
    return out;
}

Json opened(const Project& project) {
    Json out = Json::object();
    out.set("dir", str(project.dir));
    out.set("file", str(project.file));
    out.set("name", str(project.manifest.getStr("name")));
    return out;
}

Json open(Workspace& ws, const std::string& game) {
    std::string error;
    if (!ws.openGame(game, &error, Workspace::DescriptorPolicy::DeferUntilMigration)) throw std::runtime_error(error);
    return opened(ws.project);
}

Json create(Workspace& ws, const Json& with) {
    std::string error;
    const std::string dir = createProject(ws.engineDir, with.getStr("template"), with.getStr("name"),
                                          with.has("location") ? with.getStr("location") : defaultProjectsDir(), with.getStr("folder"), &error);
    if (dir.empty() || !ws.openGame(dir, &error)) throw std::runtime_error(error);
    Json out = opened(ws.project);
    out.set("dir", str(dir));
    return out;
}

Json migrate(const Workspace& ws, bool dry) {
    static_assert(kApiVersionMajor == 5, "project_migrate says format 5: change its words with the major version");
    const auto report = migrate::migrateProject(ws.project.dir, dry, engineVersion());
    Json out = report.toJson();
    out.set("ok", Json::fromBool(report.errors.empty()));
    out.set("summary", str(report.text()));
    return out;
}

Json state(Workspace& ws) {
    Json out = Json::object();
    out.set("template", Json::fromBool(ws.isTemplateProject()));
    out.set("busy", Json::fromBool(ws.map.dirty || ws.project.manifestDirty || ws.project.rulesDirty || ws.building()));
    return out;
}

void copyInto(const Workspace& ws, const std::string& from, const std::string& to) {
    const fs::path file = fs::path(ws.project.dir) / to;
    if (!fs::weakly_canonical(file).string().starts_with(fs::weakly_canonical(ws.project.dir).string())) throw std::runtime_error("dest must stay inside the game folder");
    fs::create_directories(file.parent_path());
    std::error_code ec;
    if (!pack::copyFileReplace(from, file, ec)) throw std::runtime_error("copy " + from + ": " + ec.message());
}

Json assets(const Workspace& ws, const std::string& folder) {
    constexpr size_t kMost = 2000;
    Json out = Json::array();
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(fs::path(ws.project.dir) / folder, ec); it != fs::recursive_directory_iterator() && out.size() <= kMost; it.increment(ec)) {
        if (!it->is_regular_file()) continue;
        Json one = Json::object();
        one.set("path", str(ws.relative(it->path().string())));
        one.set("bytes", whole(int64_t(it->file_size())));
        out.push(std::move(one));
    }
    return out;
}

// ---- builds

Json buildLog(Workspace& ws, size_t tail) {
    std::string log = ws.buildLog();
    if (log.size() > tail) log = "..." + log.substr(log.size() - tail);
    Json out = Json::object();
    out.set("running", Json::fromBool(ws.building()));
    out.set("exitCode", whole(ws.buildResult()));
    out.set("cancelled", Json::fromBool(ws.buildCancelled()));
    out.set("log", str(log));
    return out;
}

Json cancelBuild(Workspace& ws) {
    Json out = Json::object();
    out.set("cancelled", Json::fromBool(ws.cancelBuild()));
    out.set("running", Json::fromBool(ws.building()));
    return out;
}

} // namespace

std::optional<Json> gameAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("game.")) return {};
    const std::string part = what.substr(5);
    if (part == "part") return partOf(ws, with);
    if (part == "put") { put(ws, with); return Json::fromBool(true); }
    if (part == "types") return typesOf(ws.project.rules);
    if (part == "counts") return counts(ws.project);
    if (part == "original") return original(ws.project, with.str());
    if (part == "history") return history(ws.project, with);
    if (part == "known") return known(ws);
    if (part == "open") return open(ws, with.str());
    if (part == "create") return create(ws, with);
    if (part == "state") return state(ws);
    if (part == "migrate") return migrate(ws, with.boolean());
    if (part == "copy") { copyInto(ws, with[size_t(0)].str(), with[size_t(1)].str()); return Json::fromBool(true); }
    if (part == "assets") return assets(ws, with.str());
    if (part == "build") { ws.startBuild(with[size_t(0)].str(), with[size_t(1)].str(), with[size_t(2)].str()); return Json::fromBool(true); }
    if (part == "log") return buildLog(ws, size_t(with.integer()));
    if (part == "cancel") return cancelBuild(ws);
    return {};
}

} // namespace nemi::editor
