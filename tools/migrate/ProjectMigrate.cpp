#include "ProjectMigrate.h"
#include "apps/editor/fledge/Call.h"
#include "engine/core/ApiVersion.h"
#include "engine/data/Json.h"

namespace fs = std::filesystem;

namespace nemi::migrate {
using namespace fledge::detail;

namespace {
enum : int32_t { kTell, kWrite, kShow };   // of project_migrate.fdg

// The folder of a folder, game.json or project file, as UTF-8 with "/".
std::string folderOf(const fs::path& in) {
    std::error_code ec;
    fs::path p = fs::absolute(in, ec);
    if (fs::is_regular_file(p, ec)) p = p.parent_path();
    const auto name = p.generic_u8string();
    return {name.begin(), name.end()};
}

MigrationReport run(const fs::path& in, int32_t what, const std::string& engine, std::vector<MigrationEdit>* edits) {
    const std::string folder = folderOf(in);
    const EditorMemory memory;
    const fl_arr_str made = nemi_editor_fdg_project_migrate(given(folder), given(engine), currentProjectFormat(), kApiOldestMigratableMajor, what);
    const fl_str* at = made.ptr;
    const auto next = [&] { return text(*at++); };
    MigrationReport rep;
    rep.toFormat = currentProjectFormat();
    rep.dryRun = what != kWrite;
    rep.fromFormat = std::stoi(next());
    rep.applied = next() == "1";
    int counts[4];   // changes, notices, errors, edits
    for (int& n : counts) n = std::stoi(next());
    for (int i = 0; i < counts[0]; ++i) {
        MigrationChange c;
        for (std::string* part : {&c.step, &c.file, &c.what}) *part = next();
        rep.changes.push_back(std::move(c));
    }
    for (int i = 0; i < counts[1]; ++i) rep.notices.push_back(next());
    for (int i = 0; i < counts[2]; ++i) rep.errors.push_back(next());
    for (int i = 0; i < counts[3]; ++i) {
        MigrationEdit e;
        const std::string file = folder + "/" + next();
        e.path = fs::path(std::u8string(file.begin(), file.end()));
        e.create = next() == "new";
        e.before = next();
        e.after = next();
        edits->push_back(std::move(e));
    }
    return rep;
}

int renamed(const char* what, std::string& text, const std::string& from, const std::string& to) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_names_changed(given(what), given(text), given(from), given(to), &made));
    const int count = std::stoi(fledge::detail::text(made.ptr[0]));
    if (count) text = fledge::detail::text(made.ptr[1]);
    return count;
}

std::string report(const MigrationReport& r, bool json) {
    std::vector<fl_str> did, notes, wrong;
    for (const auto& c : r.changes) did.insert(did.end(), {given(c.step), given(c.file), given(c.what)});
    for (const auto& s : r.notices) notes.push_back(given(s));
    for (const auto& s : r.errors) wrong.push_back(given(s));
    const EditorMemory memory;
    return text(nemi_editor_fdg_project_report(json, r.fromFormat, r.toFormat, given(kApiVersionString), r.applied ? 1 : r.dryRun ? 0 : 2,
                                               items(std::span(did)), items(std::span(notes)), items(std::span(wrong))));
}
} // namespace

int currentProjectFormat() { return kApiVersionMajor; }

int projectFormat(const fs::path& in) {
    const std::string folder = folderOf(in);
    const EditorMemory memory;
    return nemi_editor_fdg_project_format(given(folder), kApiOldestMigratableMajor);
}

bool renameTopLevelKey(std::string& text, const std::string& from, const std::string& to, std::string* err) {
    try {
        return renamed("key", text, from, to) > 0;
    } catch (const std::runtime_error& problem) {
        if (err) *err = problem.what();
        return false;
    }
}
int replaceIdentifier(std::string& text, const std::string& from, const std::string& to) { return renamed("word", text, from, to); }
int renameEngine(std::string& text) { return renamed("engine", text, {}, {}); }

Json MigrationReport::toJson() const { return Json::parse(report(*this, true)); }
std::string MigrationReport::text() const { return report(*this, false); }

MigrationReport migrateProject(const fs::path& in, bool dryRun, const std::string& engineVersion) {
    return run(in, dryRun ? kTell : kWrite, engineVersion, nullptr);
}

MigrationPlan reviewProject(const fs::path& dir, const std::string& engineVersion) {
    MigrationPlan plan;
    plan.report = run(dir, kShow, engineVersion, &plan.edits);
    return plan;
}

} // namespace nemi::migrate
