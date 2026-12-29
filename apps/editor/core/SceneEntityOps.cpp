#include "SceneEntityOps.h"

#include "engine/render/RenderLightingSettings.h"

#include <stdexcept>

namespace nemi::editor {
namespace {
Json nodes(const MapDoc& map, const Json& wanted) {
    Json out = Json::array();
    for (const auto& node : enumerateDocumentSceneNodes(map)) {
        const auto id = documentEntityId(map, node.ref);
        if (wanted.isString() && id != wanted.str()) continue;
        Json one = Json::object();
        one.set("kind", Json::string(documentKind(node.ref)));
        one.set("index", Json::number(int64_t(node.ref.index)));
        one.set("id", Json::string(id));
        one.set("name", Json::string(node.label));
        one.set("of", documentObject(map, node.ref));
        out.push(std::move(one));
        if (wanted.isString()) break;
    }
    return out;
}
} // namespace

DocumentEntityRef resolveSceneEntity(const Workspace& ws, const Json& params) {
    if (!params["entityId"].isString()) throw std::runtime_error("entityId is required");
    for (const auto& node : enumerateDocumentSceneNodes(ws.map))
        if (documentEntityId(ws.map, node.ref) == params.getStr("entityId")) return node.ref;
    throw std::runtime_error("Unknown scene entity ID");
}

std::optional<Json> sceneAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "scene.nodes") return nodes(ws.map, with);
    if (what == "scene.fits") return Json::fromBool(authoredFits(float(with["x"].toDouble()), float(with["z"].toDouble()), with["components"]));
    if (what == "scene.lighting")
        return with.has("patch") ? render::patchRenderLightingSettings(with["now"], with["patch"]) : render::renderLightingSettings(with["now"]);
    return {};
}

} // namespace nemi::editor
