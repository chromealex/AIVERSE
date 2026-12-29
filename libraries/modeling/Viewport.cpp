// Modeling library: the picture in which an author works, shared by Studio, MCP and tests (docs/modeling.md, "Viewport"). The camera frames a model
// the same way for the preview and for picking. What a ray meets and what a drag does is in engine/fledge/model_place.fdg.
#include "SceneRows.h"
#include <nemilib/modeling/SculptDocument.h>
#include <algorithm>
#include <cmath>

namespace nemi::modeling {
namespace {
Json row(std::initializer_list<Json> items) {
    auto a = Json::array();
    for (const Json& x : items) a.push(x);
    return a;
}
Json exact(float3 v) { return row({same(v.x), same(v.y), same(v.z)}); }
float3 spot(const Json& j) { return {float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())}; }
Json viewOf(const Camera& c) { return row({exact(c.eye()), exact(c.target), same(c.distance), same(std::tan(c.fovY * .5f))}); }
Json rayAt(const Camera& camera, float x, float y, float aspect) {
    float3 origin{}, way{};
    camera.screenRay(x * aspect, y, aspect, 1, origin, way);
    return row({exact(origin), exact(way)});
}
} // namespace

Camera previewCamera(float3 low, float3 high, float yaw, float pitch) {
    Camera camera;
    camera.target = (low + high) * .5f;
    const float radius = std::max(.01f, length(high - low) * .5f);
    camera.distance = radius * 1.08f / std::sin(camera.fovY * .5f);
    camera.zNear = camera.distance - radius * 1.05f;
    camera.zFar = camera.distance + radius * 1.05f;
    camera.minDistance = .001f;
    camera.yaw = yaw;
    camera.pitch = std::clamp(pitch, -.9f, 1.4f);
    return camera;
}

Camera previewCamera(const Model& model, float yaw, float pitch) {
    const Json box = SceneRows(model).seen("bounds", {});
    return previewCamera(spot(box[0]), spot(box[1]), yaw, pitch);
}

PickHit pickModel(const Model& model, const Camera& camera, float x, float y, float aspect) {
    require(std::isfinite(x) && std::isfinite(y) && x >= 0 && x <= 1 && y >= 0 && y <= 1, "pick point must be 0..1");
    require(std::isfinite(aspect) && aspect > 0, "pick aspect must be positive");
    const Json found = SceneRows(model).seen("pick", {rayAt(camera, x, y, aspect)});
    if (!found.has("node")) return {};
    return {true, int(found["node"].integer()), uint32_t(found["triangle"].integer()), float(found["far"].toDouble()), spot(found["at"]), spot(found["normal"]), spot(found["own"])};
}

Json pickJson(const Model& model, const PickHit& hit) {
    auto found = Json::object();
    if (hit.hit) {
        found.set("triangle", Json::number(int64_t(hit.triangle)));
        found.set("far", same(hit.distance));
        found.set("at", exact(hit.position));
        found.set("normal", exact(hit.normal));
        found.set("own", exact(hit.localNormal));
    }
    return done("picked", {word(hit.hit ? model.nodes[size_t(hit.node)].name : std::string()), found});
}

Json gizmoEdit(const Json& document, const std::string& node, const std::string& mode, float dx, float dy, float yaw, float pitch) {
    return gizmoEdit(document, node, mode, dx, dy, yaw, pitch, Json());
}

Json gizmoEdit(const Json& document, const std::string& node, const std::string& mode, float dx, float dy, float yaw, float pitch, const Json& snap) {
    require(std::isfinite(dx) && std::isfinite(dy), "gizmo drag must be finite fractions of the view (|d| <= 4)");
    const auto built = build(document);
    return SceneRows(*built.model).seen("drag", {document, word(node), word(mode), row({same(dx), same(dy)}), viewOf(previewCamera(*built.model, yaw, pitch)), snap});
}

Json sculptScreenStroke(const Json& document, const Json& request) {
    const auto built = build(document);
    const auto camera = previewCamera(*built.model, number(request["yaw"], .65f, "yaw"), number(request["pitch"], .4f, "pitch"));
    const float aspect = number(request["aspect"], 1, "aspect");
    auto rays = Json::array();
    if (request["points"].size() <= 4096)
        for (const Json& p : request["points"].items())
            rays.push(rayAt(camera, std::clamp(float(p[0].toDouble()), 0.f, 1.f), std::clamp(float(p[1].toDouble()), 0.f, 1.f), aspect));
    return SceneRows(*built.model).seen("stroke", {request, rays, viewOf(camera)});
}

} // namespace nemi::modeling
