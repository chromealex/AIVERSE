// Modeling library: what a tool asks of a built model (docs/modeling.md): measures, bodies of physics, joints, pieces, snapping, weights, clips,
// copies.
// The work is in engine/fledge/scene_tools.fdg; here the model is built and handed over.
#include "SceneRows.h"
#include "engine/destruction/Asset.h"
#include <nemilib/modeling/Joints.h>
#include <cmath>

namespace nemi::modeling {
namespace {
Json whole(int64_t v) { return Json::number(v); }
Json row(std::initializer_list<Json> items) {
    auto a = Json::array();
    for (const Json& x : items) a.push(x);
    return a;
}
Json exact(float3 v) { return row({same(v.x), same(v.y), same(v.z)}); }
Json ask(const Model& model, std::string_view what, std::initializer_list<Value> values = {}) { return SceneRows(model).seen(what, values); }
// 1 for the nodes whose points do not follow the matrix of the node.
Json skinned(const Model& model) {
    auto a = Json::array();
    for (const Node& n : model.nodes) a.push(whole(n.skin >= 0));
    return a;
}
} // namespace

Json describeModel(const Model& model) { return ask(model, "describe"); }

Json collisionShapes(const Model& model, const Json& options) { return ask(model, "collision", {options}); }

Json physicsBodies(const Json& collision, const std::string& prefix, const std::string& motion, float3 origin) {
    return done("bodies", {collision, word(prefix), word(motion), exact(origin)});
}

Json fractureDocument(const Json& document, const std::string& node, int pieces, uint64_t seed) {
    const Json numbers = row({whole(pieces), whole(int64_t(seed >> 48)), whole(int64_t(seed >> 24 & 0xffffff)), whole(int64_t(seed & 0xffffff))});
    const Json all = ask(*build(document).model, "break", {document, word(node), numbers});
    return ask(*build(all["document"]).model, "broken", {all, word(node)});
}

Json destructionAsset(const Json& fractured, const std::string& node, const Json& options) {
    require(fractured["document"].isObject() && fractured["pieces"].isArray(), "expects the result of fractureDocument");
    const Json asset = ask(*build(fractured["document"]).model, "asset", {fractured, word(node), options});
    // what comes out always loads
    destruction::Asset check;
    std::string why;
    require(destruction::parseAsset(asset, check, &why), "exported destruction asset does not load: " + why);
    return asset;
}

Json jointPhysics(const Model& model, const Json& document, const Json& options) { return ask(model, "joint bodies", {document, options, skinned(model)}); }

Json jointSweep(const Json& document, const std::string& node, const Json& options, GeometryCache* cache) {
    const auto built = build(document, nullptr, cache);
    const Model& m = *built.model;
    return ask(m, "joint sweep", {document, word(node), options, skinned(m), same(length(m.boundsMax - m.boundsMin))});
}

Json snapPoint(const Model& model, float3 point, const Json& options) {
    require(std::isfinite(point.x) && std::isfinite(point.y) && std::isfinite(point.z), "snap point must be finite");
    return ask(model, "snap", {exact(point), options});
}

Json placeOnSurface(const Json& document, const std::string& node, const std::string& onto, const Json& options, GeometryCache* cache) {
    return ask(*build(document, nullptr, cache).model, "place", {document, word(node), word(onto), options});
}

Json autoWeights(const Json& document, const Json& request) {
    const Json next = done("dressed", {document, request});
    const auto built = build(next);
    const Model& m = *built.model;
    const int at = m.findNode(request.getStr("node"));
    require(at >= 0 && m.nodes[size_t(at)].mesh >= 0 && m.nodes[size_t(at)].skin >= 0, "auto weights requires skinned mesh");
    const auto& p = m.meshes[size_t(m.nodes[size_t(at)].mesh)].primitives[0];
    auto joints = Json::array();
    for (const int j : m.skins[size_t(m.nodes[size_t(at)].skin)].joints) joints.push(whole(j));
    return ask(m, "weights", {next, request, joints, row({whole(p.firstVertex), whole(p.vertexCount)})});
}

Json generateClip(const Json& document, const Json& request) {
    const auto built = build(document);
    auto rest = Json::array();
    for (const Node& n : built.model->nodes)
        rest.push(row({same(n.t.x), same(n.t.y), same(n.t.z), same(n.r.x), same(n.r.y), same(n.r.z), same(n.r.w), same(n.s.x), same(n.s.y), same(n.s.z)}));
    return ask(*built.model, "clip", {request, rest});
}

Json duplicateParts(const Json& document, const Json& request) { return ask(*build(document).model, "duplicate", {document, request}); }

} // namespace nemi::modeling
