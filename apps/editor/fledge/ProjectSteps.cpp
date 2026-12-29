#include "ProjectSteps.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
template <class T> std::vector<fl_str> all(std::span<const T> from) {
    std::vector<fl_str> out;
    out.reserve(from.size());
    for (const auto& one : from) out.push_back(given(one));
    return out;
}
} // namespace

ProjectFile projectFileOf(std::string_view name) {
    const BriefEditorMemory memory;
    return ProjectFile(nemi_editor_fdg_project_kind(given(name)));
}

bool isSkippedFolder(std::string_view name) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_project_skipped(given(name));
}

ProjectStep projectStep(std::string_view path, std::string_view text, bool isMap, OfRules rules) {
    const EditorMemory memory;
    ProjectStep out;
    const auto found = nemi_editor_fdg_project_step(given(path), items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size())), isMap, int32_t(rules));
    for (int64_t i = 0; i + 2 < found.len; i += 3) {
        const auto kind = detail::text(found.ptr[i]);
        auto first = detail::text(found.ptr[i + 1]);
        if (kind == "change") out.changes.push_back({std::move(first), detail::text(found.ptr[i + 2])});
        else if (kind == "error") out.errors.push_back(std::move(first));
        else if (kind == "text") out.text = std::move(first), out.changed = true;
        else if (kind == "hook") out.hooks = true;
        else out.asks = true;
    }
    return out;
}

ProjectManifest projectManifest(std::string_view json) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_project_manifest(given(json), &made));
    auto lines = texts(made);
    ProjectManifest out{std::move(lines.at(0)), std::move(lines.at(1)), {}};
    out.maps.assign(lines.begin() + 2, lines.end());
    return out;
}

int projectFormatOf(std::string_view projectFile, int oldest) {
    const EditorMemory memory;
    return nemi_editor_fdg_project_format(given(projectFile), oldest);
}

std::string projectFileFor(std::string_view path, std::string_view before, int format, std::string_view engine) {
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_project_file(given(path), given(before), format, given(engine), &made));
    return text(made);
}

NewProjectFile newProjectFile(std::string_view title, int format, std::string_view engine) {
    const EditorMemory memory;
    auto made = texts(nemi_editor_fdg_project_new(given(title), format, given(engine)));
    return {std::move(made.at(0)), std::move(made.at(1))};
}

std::vector<std::string> projectNotices(int fromFormat, std::span<const std::string> hooked) {
    const EditorMemory memory;
    auto names = all(hooked);
    return texts(nemi_editor_fdg_project_notices(fromFormat, items(std::span(names))));
}

std::string projectReport(int from, int to, std::string_view api, ReportState state, std::span<const std::string_view> changes,
                          std::span<const std::string> notices, std::span<const std::string> errors) {
    const EditorMemory memory;
    auto did = all(changes), notes = all(notices), wrong = all(errors);
    return text(nemi_editor_fdg_project_report(from, to, given(api), int32_t(state), items(std::span(did)), items(std::span(notes)), items(std::span(wrong))));
}

} // namespace nemi::fledge
