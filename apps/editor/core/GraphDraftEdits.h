// In-memory graph edits only (apps/editor/fledge/graph_drafts.fdg); native compilers remain the final authority.
#pragma once
#include "GraphPropertySchema.h"
#include <stdexcept>

namespace nemi::editor::graph_draft {
inline Json& entry(Json& graph, const std::string& list, const std::string& id) {
    auto* rows = graph.find(list);
    if (!rows || !rows->isArray() || id.empty()) throw std::invalid_argument("invalid collection or ID");
    for (auto& one : rows->itemsMut())
        if (one.getStr("id") == id) return one;
    throw std::invalid_argument("unknown graph entry");
}
// Materials and textures ("shader", "texture") and animations ("motionweave").
inline Json edited(const std::string& family, Json graph, const Json& edits) {
    Json with = Json::object();
    with.set("family", Json::string(family));
    with.set("graph", std::move(graph));
    with.set("edits", edits);
    return fledge::editorStep("graph_drafts", "edits", with);
}
inline Json actions(const Json& p) {
    if (p.has("edits")) {
        if (p.has("edit") || !p["edits"].isArray() || p["edits"].size() < 1 || p["edits"].size() > 64)
            throw std::invalid_argument("edits requires 1..64 commands; do not also supply edit");
        return p["edits"];
    }
    if (!p["edit"].isObject()) throw std::invalid_argument("edit or edits required");
    Json list = Json::array();
    list.push(p["edit"]);
    return list;
}
} // namespace nemi::editor::graph_draft
