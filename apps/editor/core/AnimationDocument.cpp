// Animation graphs of the editor; the work is in apps/editor/fledge/graph_drafts.fdg.
#include "AnimationDocument.h"
#include "apps/editor/fledge/EditorOps.h"

namespace nemi::editor::animation {
namespace {
Json step(const char* name, std::initializer_list<std::pair<const char*, const std::string*>> texts) {
    Json with = Json::object();
    for (const auto& [key, text] : texts) with.set(key, Json::string(*text));
    return fledge::editorStep("graph_drafts", name, with);
}
void edit(Json& graph, const char* action, const std::string& id = {}, const std::string& to = {}, const std::string& port = {}) {
    Json with = Json::object();
    with.set("action", Json::string(action));
    with.set("id", Json::string(id));
    with.set("to", Json::string(to));
    with.set("port", Json::string(port));
    with.set("graph", graph);
    graph = fledge::editorStep("graph_drafts", "animation", with);
}
} // namespace

Json makeGraph() { return step("new_graph", {}); }
Json makeNode(const std::string& kind, const std::string& id, const std::string& input) {
    return step("new_node", {{"kind", &kind}, {"id", &id}, {"input", &input}});
}
Json makeContacts(const std::string& root, const std::string& foot) { return step("new_contacts", {{"root", &root}, {"foot", &foot}}); }
Json makeUnit(const std::string& op) { return step("new_unit", {{"op", &op}}); }
Json rigItemPresets() { return step("rig_items", {}); }
void sort(Json& graph) { edit(graph, "sort"); }
void connect(Json& graph, const std::string& source, const std::string& target, const std::string& port) { edit(graph, "connect", source, target, port); }
void rename(Json& graph, const std::string& from, const std::string& to) { edit(graph, "rename", from, to); }
void remove(Json& graph, const std::string& id) { edit(graph, "remove", id); }
void renameState(Json& graph, const std::string& id, const std::string& name) { edit(graph, "renameState", id, name); }
void removeState(Json& graph, const std::string& id) { edit(graph, "removeState", id); }
} // namespace nemi::editor::animation
