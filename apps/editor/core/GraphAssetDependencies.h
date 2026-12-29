// Read-only authoring references (apps/editor/fledge/graph_links.fdg). No asset loading, execution or writes.
#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"
#include <filesystem>

namespace nemi::editor::graph_dependencies {
inline Json resolve(const std::string& family, const Json& graph, const std::string& project) {
    namespace fs = std::filesystem;
    std::error_code ec;
    const auto root = project.empty() ? fs::path{} : fs::weakly_canonical(project, ec);
    const bool hasRoot = !project.empty() && !ec;
    const auto status = [&](const std::string& file) {
        if (!hasRoot) return "project-unavailable";
        std::error_code error;
        const auto path = fs::weakly_canonical(root / file, error);
        const auto relative = path.lexically_relative(root);
        if (error) return "unresolved";
        if (relative.empty() || relative.is_absolute() || *relative.begin() == "..") return "outside-project";
        const bool isFile = fs::is_regular_file(path, error);
        return error ? "unresolved" : isFile ? "file-present" : "file-missing";
    };
    Json with = Json::object();
    with.set("family", Json::string(family));
    with.set("graph", graph);
    Json result = fledge::editorStep("graph_links", "references", with);
    for (auto& one : result.member("references").itemsMut())
        if (one.getStr("status").empty()) one.set("status", Json::string(status(one.getStr("reference"))));
    result.set("scope", Json::string("literal owner-schema references and embedded animation recursion; file existence only; not importer, dynamic parameter or transitive external asset validation"));
    return result;
}
} // namespace nemi::editor::graph_dependencies
