#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"

namespace nemi::editor {

// Rules of packaging.files with the largest sizes at which pictures fit into an atlas: apps/editor/fledge/build_window.fdg.
inline Json atlasSizeFixRules(const Json& existing, const Json& excluded) {
    Json lists = Json::object();
    lists.set("rules", existing);
    lists.set("excluded", excluded);
    return Json::parse(fledge::editorOpStep("build_window", "size_rules", lists.dump(-1), "{}", {}));
}

} // namespace nemi::editor
