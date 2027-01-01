// Properties of a node that may be set one by one (apps/editor/fledge/graph_drafts.fdg). Native compilers remain authoritative.
#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"
#include <string>
#include <utility>

namespace nemi::editor::graph_properties {
inline Json schema(const std::string& family, const Json& node) {
    Json with = Json::object();
    with.set("family", Json::string(family));
    with.set("node", node);
    return fledge::editorStep("graph_drafts", "fields", with);
}
inline void set(const std::string& family, Json& node, const Json& edit) {
    Json with = Json::object();
    with.set("family", Json::string(family));
    with.set("node", node);
    with.set("edit", edit);
    node = fledge::editorStep("graph_drafts", "property", with);
}
} // namespace nemi::editor::graph_properties
