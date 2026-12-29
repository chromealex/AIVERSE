#include "AssetMoves.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {

struct Chain {
    std::vector<fl_str> from, to, digest, parent, before, after;
    std::vector<int32_t> folder;
    Chain(std::span<const AssetMove> moves, bool all) {
        for (const AssetMove& m : moves) {
            from.push_back(given(m.from));
            to.push_back(given(m.to));
            if (!all) continue;
            digest.push_back(given(m.digest));
            parent.push_back(given(m.parent));
            before.push_back(given(m.before));
            after.push_back(given(m.after));
        }
        for (const AssetMove& m : moves) folder.push_back(m.directory);
    }
};

fl_arr_str list(std::vector<fl_str>& of) { return items(std::span(of)); }

std::vector<fl_str> givenAll(std::span<const std::string> from) {
    std::vector<fl_str> out;
    out.reserve(from.size());
    for (const std::string& s : from) out.push_back(given(s));
    return out;
}

} // namespace

void checkFileName(std::string_view name) {
    const BriefEditorMemory memory;
    need(nemi_editor_fdg_move_name(given(name)));
}

void checkContentPath(std::string_view path, bool settings) {
    const BriefEditorMemory memory;
    need(nemi_editor_fdg_move_content(given(path), settings));
}

void checkMove(std::string_view from, std::string_view to, bool trash) {
    const BriefEditorMemory memory;
    need(nemi_editor_fdg_move_ends(given(from), given(to), trash));
}

void checkReplacements(std::span<const AssetMove> moves) {
    Chain c(moves, true);
    const EditorMemory memory;
    need(nemi_editor_fdg_move_replacements(list(c.from), list(c.to), list(c.digest)));
}

std::string movedFile(std::string_view path, std::span<const AssetMove> moves) {
    Chain c(moves, false);
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_move_destination(given(path), list(c.from), list(c.to), &out));
    return text(out);
}

std::vector<std::string> followedFiles(std::span<const std::string> paths, std::span<const AssetMove> moves) {
    if (paths.empty()) return {};
    auto all = givenAll(paths);
    Chain c(moves, false);
    const EditorMemory memory;
    return texts(nemi_editor_fdg_move_followed(list(all), list(c.from), list(c.to), items(std::span(c.folder))));
}

bool pathsNested(std::span<const std::string> paths) {
    auto all = givenAll(paths);
    const EditorMemory memory;
    return nemi_editor_fdg_move_crossing(list(all), {}, false);
}

bool pathsCross(std::span<const std::string> a, std::span<const std::string> b) {
    auto these = givenAll(a), those = givenAll(b);
    const EditorMemory memory;
    return nemi_editor_fdg_move_crossing(list(these), list(those), true);
}

MoveTimeline moveTimeline(std::span<const AssetMove> moves) {
    Chain c(moves, true);
    MoveTimeline out;
    out.rows.resize((moves.size() + 1) * 2 * moves.size());
    int32_t count = 0;
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_move_timeline(list(c.from), list(c.to), list(c.digest), list(c.parent), list(c.before), list(c.after),
                                       items(std::span(c.folder)), items(std::span(out.rows)), items(std::span(&count, 1)), &made));
    out.states = texts(made);
    out.paths.assign(out.states.begin(), out.states.begin() + count);
    out.states.erase(out.states.begin(), out.states.begin() + count);
    out.rows.resize((moves.size() + 1) * size_t(count));
    return out;
}

std::string importKind(std::string_view path) {
    const BriefEditorMemory memory;
    return text(nemi_editor_fdg_import_kind(given(path)));
}

std::string importSettings(std::string_view kind) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_import_usual(given(kind)));
}

void checkImportSetting(std::string_view kind, std::string_view key, const JsonRows& value) {
    const EditorMemory memory;
    const fl_arr_u8 all = items(std::span(reinterpret_cast<const uint8_t*>(value.texts.data()), value.texts.size()));
    need(nemi_editor_fdg_import_check(given(kind), given(key), all,
                                      {const_cast<int32_t*>(&value.rows.data()->kind), int64_t(value.rows.size() * 4)}));
}

bool isEditorSidecar(std::string_view name) { return nemi_editor_fdg_own_sidecar(given(name)); }

} // namespace nemi::fledge
