#include "WorldTree.h"
#include "Call.h"
#include "EditorOps.h"

namespace nemi::fledge {
using namespace detail;

static fl_arr_u8 bytes(std::string_view s) { return items(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }

Json scriptData(std::string_view blob) { return editorStep("world_tree", "data", Json::object(), Json::object(), blob); }

std::vector<std::pair<std::string, std::string>> scriptValues(std::string_view blob) {
    const BriefEditorMemory memory;
    const fl_arr_str found = nemi_editor_fdg_world_values(bytes(blob));
    std::vector<std::pair<std::string, std::string>> out;
    out.reserve(size_t(found.len / 2));
    for (int64_t i = 0; i + 1 < found.len; i += 2) out.emplace_back(text(found.ptr[i]), text(found.ptr[i + 1]));
    return out;
}

void WorldRowTexts::start(const std::string& query) {
    texts_.clear();
    ends_.clear();
    if (query == query_) return;   // the same for all objects of a list
    query_ = query;
    const BriefEditorMemory memory;
    needs_ = nemi_editor_fdg_world_needs(bytes(query));
}

bool WorldRowTexts::match(int components) const {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_world_found(bytes(query_), bytes(texts_), items(std::span(ends_)), components);
}

} // namespace nemi::fledge
