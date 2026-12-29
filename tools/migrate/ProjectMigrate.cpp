#include "ProjectMigrate.h"
#include "apps/editor/fledge/OldNames.h"
#include "apps/editor/fledge/ProjectSteps.h"

#include "engine/core/ApiVersion.h"
#include "engine/data/Json.h"
#include "engine/data/JsonCompose.h"
#include "engine/data/ProjectKeys.h"

#include <algorithm>
#include <fstream>
#include <map>
#include <set>
#include <string_view>
#include <system_error>

namespace fs = std::filesystem;

namespace nemi::migrate {

namespace {

bool readText(const fs::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    const auto size = f.tellg();
    if (size < 0) return false;
    out.resize(size_t(size));
    f.seekg(0);
    f.read(out.data(), size);
    out.resize(size_t(f.gcount()));
    return true;
}

bool writeText(const fs::path& p, const std::string& text) {
    const fs::path tmp = p.string() + ".migrate-tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) return false;
        f << text;
        if (!f) return false;
    }
    std::error_code ec;
    fs::rename(tmp, p, ec);
    if (ec) { fs::remove(tmp, ec); return false; }
    return true;
}

std::string rel(const fs::path& root, const fs::path& p) {
    std::error_code ec;
    fs::path r = fs::relative(p, root, ec);
    return (ec ? p.filename() : r).generic_string();
}

fledge::ProjectFile kindOf(const fs::path& p) { return fledge::projectFileOf(p.filename().string()); }

std::vector<fs::path> projectFiles(const fs::path& root, MigrationReport& rep) {
    std::vector<fs::path> out;
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(root, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        const auto status = it->symlink_status(ec);
        if (ec) break;
        const auto& path = it->path();
        if (fs::is_directory(status)) {
            if (fledge::isSkippedFolder(path.filename().string())) it.disable_recursion_pending();
        } else if (fs::is_regular_file(status)) {
            out.push_back(path);
        } else if (fs::is_symlink(status) && kindOf(path) >= fledge::ProjectFile::Document) {
            rep.errors.push_back("Use a regular file instead of a link: " + path.lexically_relative(root).generic_string());
        }
    }
    if (ec) rep.errors.push_back("Cannot inspect all project files. Check folder permissions.");
    std::sort(out.begin(), out.end());   // deterministic report order
    return out;
}

// Of several the one with the newest ending, and of these the first by name.
fs::path findProjectFile(const fs::path& dir) {
    std::pair<fledge::ProjectFile, fs::path> best;
    std::error_code ec;
    for (const auto& e : fs::directory_iterator(dir, ec)) {
        const std::pair one{kindOf(e.path()), e.path()};
        if (one.first >= fledge::ProjectFile::First && (best.second.empty() || one < best) && e.is_regular_file(ec)) best = one;
    }
    return best.second;
}

fs::path resolveDir(const fs::path& in) {
    std::error_code ec;
    fs::path p = fs::absolute(in, ec);
    if (fs::is_regular_file(p, ec)) p = p.parent_path();
    return p;
}

} // namespace

int currentProjectFormat() { return kApiVersionMajor; }

int projectFormat(const fs::path& in) {
    const fs::path pf = findProjectFile(resolveDir(in));
    std::string text;
    return !pf.empty() && readText(pf, text) ? fledge::projectFormatOf(text, kApiOldestMigratableMajor) : kApiOldestMigratableMajor;
}

bool renameTopLevelKey(std::string& text, const std::string& from, const std::string& to, std::string* err) {
    try {
        return fledge::renameJsonKey(text, from, to) > 0;
    } catch (const std::runtime_error& problem) {
        if (err) *err = problem.what();
        return false;
    }
}

int replaceIdentifier(std::string& text, const std::string& from, const std::string& to) { return fledge::renameWord(text, from, to); }

int renameEngine(std::string& text) { return fledge::renameEngineInCode(text); }

Json MigrationReport::toJson() const {
    Json r = Json::object();
    r.set("fromFormat", Json::number(int64_t(fromFormat)));
    r.set("toFormat", Json::number(int64_t(toFormat)));
    r.set("apiVersion", Json::string(kApiVersionString));
    r.set("dryRun", Json::fromBool(dryRun));
    r.set("applied", Json::fromBool(applied));
    Json ch = Json::array();
    for (const auto& c : changes) {
        Json j = Json::object();
        j.set("step", Json::string(c.step));
        j.set("file", Json::string(c.file));
        j.set("what", Json::string(c.what));
        ch.push(std::move(j));
    }
    r.set("changes", std::move(ch));
    Json no = Json::array();
    for (const auto& s : notices) no.push(Json::string(s));
    r.set("notices", std::move(no));
    Json er = Json::array();
    for (const auto& s : errors) er.push(Json::string(s));
    r.set("errors", std::move(er));
    return r;
}

std::string MigrationReport::text() const {
    std::vector<std::string_view> did;
    for (const auto& c : changes) did.insert(did.end(), {c.step, c.file, c.what});
    const auto state = dryRun ? fledge::ReportState::DryRun : applied ? fledge::ReportState::Applied : fledge::ReportState::Refused;
    return fledge::projectReport(fromFormat, toFormat, kApiVersionString, state, did, notices, errors);
}

static MigrationReport runMigration(const fs::path& in, bool dryRun, const std::string& engineVersion,
                                    std::vector<MigrationEdit>* review) {
    MigrationReport rep;
    rep.dryRun = dryRun;
    rep.toFormat = currentProjectFormat();
    const fs::path root = resolveDir(in);
    std::error_code ec;
    if (!fs::is_directory(root, ec) || !fs::is_regular_file(root / "game.json", ec)) {
        rep.errors.push_back("not a project folder (no game.json): " + root.filename().string());
        return rep;
    }
    const auto files = projectFiles(root, rep);
    if (!rep.errors.empty()) return rep;
    rep.fromFormat = projectFormat(root);
    if (rep.fromFormat > rep.toFormat) {
        rep.errors.push_back("project format " + std::to_string(rep.fromFormat) + " is newer than this engine (" +
                             std::to_string(rep.toFormat) + ")");
        return rep;
    }

    // New text of every file a step edits; written once, at the end, when no step failed.
    std::map<fs::path, std::string> edits;
    std::map<fs::path, std::string> originals;
    // Native hooks and hook functions of Lua twins are gone; they need a port by hand (docs/native-modules.md "Gameplay data").
    std::vector<std::string> hooked;

    fledge::ProjectManifest game;
    try {
        std::string text;
        if (!readText(root / "game.json", text)) throw std::runtime_error("cannot read it");
        game = fledge::projectManifest(text);
    } catch (const std::exception&) {
        rep.errors.push_back("Cannot parse project manifest game.json");
        return rep;
    }
    std::set<fs::path> maps;
    for (const auto& map : game.maps) maps.insert((root / map).lexically_normal());
    const auto rules = (root / game.rules).lexically_normal();
    std::set<fs::path> controls{root / "game.json"};
    // Follow the same include graph as the loader. Never follow an unlisted
    // path, even if a project references a symlink or an external file.
    bool checkedRules = false;
    auto inspectRules = [&] {
        checkedRules = true;
        if (!std::binary_search(files.begin(), files.end(), rules)) return;
        auto read = [&](const std::string& name, std::string& out) {
            const auto path = (root / name).lexically_normal();
            if (!std::binary_search(files.begin(), files.end(), path)) return false;
            controls.insert(path);
            return readText(path, out);
        };
        try {
            const auto data = composeJson(rules.lexically_relative(root).generic_string(), read);
            if (data.has(project_keys::oldControl) && data.has(project_keys::directControl))
                rep.errors.push_back(rel(root, rules) + ": composed rules contain both topDown and directControl");
        } catch (const JsonError&) {
            rep.errors.push_back(rel(root, rules) + ": cannot compose rules for review");
        }
    };

    for (const fs::path& p : files) {
        const auto kind = kindOf(p);
        if (kind == fledge::ProjectFile::Other || kind >= fledge::ProjectFile::First) continue;
        std::string text;
        const std::string name = rel(root, p);
        if (!readText(p, text)) {
            rep.errors.push_back("Cannot read " + name);
            continue;
        }
        const bool map = maps.count(p) > 0;
        const auto isOfRules = [&] { return controls.count(p) ? fledge::OfRules::Yes : checkedRules ? fledge::OfRules::No : fledge::OfRules::Unknown; };
        auto step = fledge::projectStep(name, text, map, checkedRules ? isOfRules() : fledge::OfRules::Unknown);
        if (step.asks) {
            inspectRules();
            step = fledge::projectStep(name, text, map, isOfRules());
        }
        for (auto& c : step.changes) rep.changes.push_back({std::move(c.step), name, std::move(c.what)});
        rep.errors.insert(rep.errors.end(), step.errors.begin(), step.errors.end());
        if (step.hooks) hooked.push_back(name);
        if (step.changed) {
            originals.emplace(p, std::move(text));
            edits.emplace(p, std::move(step.text));
        }
    }

    // Project file last: format and engine version, or a new <name>.nemi when the project has none.
    const fs::path pf = findProjectFile(root);
    if (pf.empty()) {
        auto made = fledge::newProjectFile(game.title, rep.toFormat, engineVersion);
        rep.changes.push_back({"project-file", made.name, "new project file, format " + std::to_string(rep.toFormat)});
        edits[root / made.name] = std::move(made.text);
    } else if (rep.fromFormat < rep.toFormat) {
        const std::string name = rel(root, pf);
        std::string source;
        if (!readText(pf, source)) {
            rep.errors.push_back("Cannot read " + name);
            return rep;
        }
        try {
            edits[pf] = fledge::projectFileFor(name, source, rep.toFormat, engineVersion);
        } catch (const std::runtime_error& problem) {
            rep.errors.push_back(problem.what());
            return rep;
        }
        originals.emplace(pf, std::move(source));
        rep.changes.push_back({"project-file", name, "format " + std::to_string(rep.fromFormat) + " -> " + std::to_string(rep.toFormat) +
                                                         ", engine " + engineVersion});
    }
    rep.notices = fledge::projectNotices(rep.fromFormat, hooked);

    if (!rep.errors.empty() || (dryRun && !review)) return rep;
    for (auto& [p, text] : edits) {
        auto o = originals.find(p);
        if (o != originals.end() && o->second == text) continue;   // step found nothing to change
        if (review) {
            const bool create = o == originals.end();
            review->push_back({p, create ? std::string{} : std::move(o->second), std::move(text), create});
            continue;
        }
        if (!writeText(p, text)) {
            rep.errors.push_back("cannot write " + rel(root, p));
            return rep;
        }
    }
    rep.applied = !dryRun;
    return rep;
}

MigrationReport migrateProject(const fs::path& in, bool dryRun, const std::string& engineVersion) {
    return runMigration(in, dryRun, engineVersion, nullptr);
}

MigrationPlan reviewProject(const fs::path& dir, const std::string& engineVersion) {
    MigrationPlan plan;
    plan.report = runMigration(dir, true, engineVersion, &plan.edits);
    return plan;
}

} // namespace nemi::migrate
