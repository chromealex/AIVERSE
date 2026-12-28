#include "OldNames.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
size_t place(int32_t at) { return at < 0 ? std::string::npos : size_t(at); }

// A place behind the text is no place in it.
int32_t within(std::string_view text, size_t at) { return int32_t(std::min(at, text.size())); }

std::vector<fl_str> all(std::span<const std::string_view> names) {
    std::vector<fl_str> out;
    for (const auto name : names) out.push_back(given(name));
    return out;
}

// The memory of the edits belongs to the caller.
int apply(std::string& to, const fl_arr_int& edits, std::span<const std::string_view> names) {
    if (edits.len == 0) return 0;
    const auto made = all(names);
    to = text(nemi_editor_fdg_names_edited(given(to), edits, items(std::span(made))));
    return int(edits.len / 3);
}
} // namespace

size_t jsonNext(std::string_view json, size_t at) {
    const EditorMemory memory;
    return place(nemi_editor_fdg_json_next(given(json), within(json, at)));
}

size_t jsonTextEnd(std::string_view json, size_t at) {
    const EditorMemory memory;
    return place(nemi_editor_fdg_json_text_end(given(json), within(json, at)));
}

size_t jsonMember(std::string_view json, std::string_view name) {
    const EditorMemory memory;
    return place(nemi_editor_fdg_json_member(given(json), given(name)));
}

size_t jsonObjectEnd(std::string_view json, size_t at) {
    const EditorMemory memory;
    return place(nemi_editor_fdg_json_object_end(given(json), within(json, at)));
}

int renameJsonKey(std::string& json, std::string_view from, std::string_view to) {
    const EditorMemory memory;
    fl_arr_int edits{};
    need(nemi_editor_fdg_names_key(given(json), given(from), given(to), &edits));
    return apply(json, edits, std::span(&to, 1));
}

int renameWord(std::string& text, std::string_view from, std::string_view to) {
    const EditorMemory memory;
    return apply(text, nemi_editor_fdg_names_words(given(text), given(from)), std::span(&to, 1));
}

int renameEngineInCode(std::string& code) {
    const EditorMemory memory;
    const auto edits = nemi_editor_fdg_names_engine(given(code));
    if (edits.len > 0) code = text(nemi_editor_fdg_names_engine_edited(given(code), edits));
    return int(edits.len / 3);
}

std::vector<int> renameTargets(std::string& cmake, std::span<const std::string_view> from, std::span<const std::string_view> to) {
    const EditorMemory memory;
    const auto old = all(from);
    const auto edits = nemi_editor_fdg_names_targets(given(cmake), items(std::span(old)));
    std::vector<int> counts(from.size());
    for (int64_t i = 2; i < edits.len; i += 3) ++counts[size_t(edits.ptr[i])];
    apply(cmake, edits, to);
    return counts;
}

bool definesLuaFunction(std::string_view lua, std::string_view name) {
    const EditorMemory memory;
    return nemi_editor_fdg_lua_defines(given(lua), given(name));
}

} // namespace nemi::fledge
