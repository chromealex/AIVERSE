// The host of apps/editor/fledge/project_rules.fdg: real paths of folders, the clock and the catalog of packages.
#include "Projects.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include "PackageTool.h"
#include "ProjectFile.h"
#include "apps/editor/fledge/EditorOps.h"
#include "engine/platform/TemplatesDir.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

fs::path home() {
    if (const char* h = std::getenv("HOME"); h && *h) return h;
    if (const char* h = std::getenv("USERPROFILE"); h && *h) return h;
    std::error_code ec;
    return fs::current_path(ec);
}

std::string canonical(const std::string& dir) {
    std::error_code ec;
    fs::path p = fs::weakly_canonical(fs::absolute(dir, ec), ec);
    return p.lexically_normal().string();
}

using Facts = std::initializer_list<std::pair<const char*, Json>>;
Json facts(Facts all) {
    Json out = Json::object();
    for (const auto& [key, value] : all) out.set(key, value);
    return out;
}
Json step(const char* name, const Json& params) { return fledge::editorStep("project_rules", name, params)["result"]; }
Json str(const std::string& s) { return Json::string(s); }

std::vector<TemplateInfo> templates(const Json& list) {
    std::vector<TemplateInfo> out;
    for (const auto& t : list.items())
        out.push_back({t.getStr("id"), t.getStr("dir"), t.getStr("name"), t.getStr("description"), t.getStr("genre"), t.getStr("preview"), int(t.getInt("maps")),
                       t.getStr("source", "engine"), t.getBool("official"), t.getStr("version"), t.getStr("engineTemplate"), (long long)(t.getInt("size")), t.getStr("previewUrl")});
    return out;
}

void remember(Json asked) {
    const Json where = facts({{"home", str(home().string())}});
    Json real = Json::array();
    const Json listed = step("folders", where);
    for (const auto& dir : listed.items()) real.push(str(canonical(dir.str())));
    asked.set("home", where["home"]);
    asked.set("real", std::move(real));
    step("remember", asked);
}

} // namespace

std::vector<TemplateInfo> listTemplates(const std::string& engineDir) {
    return templates(step("templates", facts({{"dir", str(platform::templatesDir(engineDir))}})));
}

bool isCatalogTemplate(const std::string& templateId) { return templateId.starts_with("pkg:"); }

std::vector<TemplateInfo> catalogTemplates(const std::string& engineDir, bool all, const std::string& query,
                                           bool cachedOnly, bool refresh, std::string* error) {
    std::vector<std::string> args;
    const Json words = step("catalog asked", facts({{"all", Json::fromBool(all)}, {"query", str(query)}, {"cached", Json::fromBool(cachedOnly)}, {"refresh", Json::fromBool(refresh)}}));
    for (const auto& a : words.items()) args.push_back(a.str());
    try {
        return templates(step("catalog", facts({{"packages", runPackageTool(engineDir, args)}})));
    } catch (const std::exception& ex) {
        if (error) *error = ex.what();
        return {};
    }
}

std::vector<TemplateInfo> hubTemplates(const std::string& engineDir, bool cachedOnly, std::string* catalogError) {
    auto engine = listTemplates(engineDir);
    const auto catalog = catalogTemplates(engineDir, false, "", cachedOnly, false, catalogError);
    std::vector<TemplateInfo> out;
    out.push_back(engine.front());   // "empty"
    out.insert(out.end(), catalog.begin(), catalog.end());
    for (size_t i = 1; i < engine.size(); ++i) {
        const bool replaced = std::any_of(catalog.begin(), catalog.end(),
                                          [&](const TemplateInfo& c) { return c.engineTemplate == engine[i].id; });
        if (!replaced) out.push_back(engine[i]);
    }
    return out;
}

std::string projectsRegistry() { return step("registry", facts({{"home", str(home().string())}})).str(); }
std::string defaultProjectsDir() { return (home() / "NemiProjects").string(); }

std::vector<ProjectInfo> recentProjects() {
    std::vector<ProjectInfo> out;
    const Json all = step("recent", facts({{"home", str(home().string())}}));
    for (const auto& p : all.items())
        out.push_back({p.getStr("dir"), p.getStr("name"), p.getStr("file"), (long long)(p.getInt("opened")), p.getBool("exists")});
    return out;
}

void rememberProject(const std::string& dir, const std::string& name, const std::string& file) {
    remember(facts({{"dir", str(canonical(dir))}, {"name", str(name)}, {"file", str(file.empty() ? file : canonical(file))}, {"now", Json::number(int64_t(std::time(nullptr)))}}));
}

void forgetProject(const std::string& dir) { remember(facts({{"dir", str(canonical(dir))}})); }

std::string projectFolderName(const std::string& title) { return step("folder", facts({{"title", str(title)}})).str(); }

std::string createProject(const std::string& engineDir, const std::string& templateId, const std::string& title,
                          const std::string& parentDir, const std::string& folder, std::string* error) {
    const auto fail = [&](const std::string& m) { if (error) *error = m; return std::string(); };
    try {
        const Json name = step("asked", facts({{"title", str(title)}, {"parent", str(parentDir)}, {"folder", str(folder)}}));
        const fs::path dst = fs::absolute(fs::path(parentDir) / name.str());
        const Json dir = str(dst.string());
        step("vacant", facts({{"dir", dir}}));
        if (isCatalogTemplate(templateId)) {
            // nemi_pkg.py downloads the package or has it already, checks and unpacks it, and adds those that its game.json lists
            try {
                runPackageTool(engineDir, {"create", templateId.substr(4), dst.string()});
            } catch (const std::exception& e) {
                return fail("шаблон из каталога '" + templateId.substr(4) + "': " + e.what());
            }
        }
        step("create", facts({{"dir", dir}, {"name", name}, {"title", str(title)}, {"template", str(templateId)}, {"templates", str(platform::templatesDir(engineDir))},
                              {"materials", str((fs::path(engineDir) / "engine/assets/materials/terrain").string())}}));
        const std::string file = (dst / projectFileName(title)).string();
        ProjectFile made;
        made.name = title;
        std::string wrong;
        if (!writeProjectFile(file, made, &wrong)) return fail(wrong);
        rememberProject(dst.string(), title, file);
        return dst.lexically_normal().string();
    } catch (const std::exception& e) {
        return fail(e.what());
    }
}

} // namespace nemi::editor
