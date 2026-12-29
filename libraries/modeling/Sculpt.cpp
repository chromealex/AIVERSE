// Modeling library: sculpt brushes on model documents (docs/modeling.md, "Sculpting").
// The brush math is Sculpt.h (CPU reference) with its GPU twin GpuSculpt.h (catalog modeling.sculpt, Tolerance), the "sculpt"
// modifier is in engine/fledge/mesh_change.fdg. This file appends strokes to documents and turns a stroke drawn on the preview
// into node-local surface points (control code, one ray per input sample).
#include "FledgeMesh.h"
#include <nemilib/modeling/SculptDocument.h>
#include <algorithm>
#include <cmath>

namespace nemi::modeling {
namespace {
struct BrushName {
    const char *name;
    SculptBrush brush;
    float sign;
};
constexpr BrushName kBrushes[] = {{"pull", SculptBrush::Draw, 1},       {"push", SculptBrush::Draw, -1},
                                  {"smooth", SculptBrush::Smooth, 1},   {"flatten", SculptBrush::Flatten, 1},
                                  {"mask", SculptBrush::Mask, 1},       {"unmask", SculptBrush::Mask, -1},
                                  {"maskInvert", SculptBrush::MaskInvert, 1}, {"maskClear", SculptBrush::MaskClear, 1}};

float numberIn(const Json &v, float fallback, float lo, float hi, const std::string &what) {
    const float x = number(v, fallback, what);
    require(std::isfinite(x) && x >= lo && x <= hi, what + " must be in [" + std::to_string(lo) + "," + std::to_string(hi) + "]");
    return x;
}
Json num(float v) { return Json::number(double(v), 6); }
} // namespace

SculptStroke sculptStroke(const Json &j) {
    const Asked asked(j);
    const fledge::detail::ThreadMemory memory;
    fledge::BrushStroke s{};
    fl_arr_BrushPoint points{};
    need(nemi_fdg_brush_asked(asked.texts(), asked.rows(), one(s), &points));
    return {SculptBrush(s.brush), s.sign, s.radius, s.strength, s.spacing, s.symmetry, fledge::detail::copiedAs<SculptPoint>(points)};
}

Json sculptStrokeJson(const SculptStroke &s) {
    auto j = Json::object();
    for (const auto &b : kBrushes)
        if (b.brush == s.brush && b.sign == s.sign) j.set("brush", Json::string(b.name));
    if (s.brush == SculptBrush::MaskInvert || s.brush == SculptBrush::MaskClear) return j;
    j.set("radius", num(s.radius));
    j.set("strength", num(s.strength));
    j.set("spacing", num(s.spacing));
    std::string sym;
    for (int k = 0; k < 3; ++k)
        if (s.symmetry & (1u << k)) sym += char('x' + k);
    if (!sym.empty()) j.set("symmetry", Json::string(sym));
    auto pts = Json::array();
    for (const auto &p : s.points) {
        auto a = Json::array();
        for (float v : {p.position.x, p.position.y, p.position.z, p.normal.x, p.normal.y, p.normal.z, p.pressure}) a.push(num(v));
        pts.push(a);
    }
    j.set("points", pts);
    return j;
}

Json sculptDocument(const Json &document, const std::string &nodeId, const Json &stroke) {
    const auto parsed = sculptStroke(stroke);   // validates before the document changes
    Json doc = document;
    Json *target = nullptr;
    for (auto &n : doc.member("nodes").itemsMut())
        if (n.getStr("id") == nodeId) target = &n;
    require(target != nullptr, "unknown node '" + nodeId + "'");
    require(!target->has("instance"), "sculpt an instance's part nodes, not the instance node '" + nodeId + "'");
    require((*target)["geometry"].isObject(), "node '" + nodeId + "' has no geometry to sculpt");
    auto &geometry = target->member("geometry");
    if (!geometry["modifiers"].isArray()) geometry.set("modifiers", Json::array());
    auto &mods = geometry.member("modifiers");
    if (!mods.size() || mods[mods.size() - 1].getStr("kind") != "sculpt") {
        require(mods.size() < 64, "node has too many modifiers");
        auto m = Json::object();
        m.set("kind", Json::string("sculpt"));
        m.set("strokes", Json::array());
        mods.push(m);
    }
    auto &last = mods.at(mods.size() - 1);
    if (!last["strokes"].isArray()) last.set("strokes", Json::array());
    require(last["strokes"].size() < 4096, "sculpt modifier holds 4096 strokes; remesh and start a new one");
    last.member("strokes").push(sculptStrokeJson(parsed));
    return doc;
}

Json sculptScreenStroke(const Json &document, const Json &request) {
    const auto built = build(document);
    const auto &model = *built.model;
    const float yaw = number(request["yaw"], .65f, "yaw"), pitch = number(request["pitch"], .4f, "pitch");
    const float aspect = number(request["aspect"], 1, "aspect");
    const auto camera = previewCamera(model, yaw, pitch);
    const auto &pts = request["points"];
    require(pts.isArray() && pts.size() >= 1 && pts.size() <= 4096, "sculpt needs 1..4096 view points [x, y, pressure?]");
    std::string node = request.getStr("node");
    int index = node.empty() ? -1 : model.findNode(node);
    require(node.empty() || index >= 0, "unknown node '" + node + "'");
    auto out = Json::array();
    size_t dropped = 0;
    render::mat4 toLocal{};
    for (const auto &p : pts.items()) {
        require(p.isArray() && (p.size() == 2 || p.size() == 3) && p[0].isNumber() && p[1].isNumber() && (p.size() == 2 || p[2].isNumber()),
                "sculpt view point is [x, y] or [x, y, pressure]");
        const float x = std::clamp(float(p[0].toDouble()), 0.f, 1.f), y = std::clamp(float(p[1].toDouble()), 0.f, 1.f);
        const float pressure = p.size() == 3 ? std::clamp(float(p[2].toDouble()), 0.f, 1.f) : 1.f;
        const auto hit = pickModel(model, camera, x, y, aspect);
        if (!hit.hit || (index >= 0 && hit.node != index)) { ++dropped; continue; }
        if (index < 0) {
            index = hit.node;
            node = model.nodes[size_t(index)].name;
        }
        toLocal = model.bindWorld[size_t(index)].inverse();
        const auto local = toLocal.transformPoint(hit.position);
        auto a = Json::array();
        for (float v : {local.x, local.y, local.z, hit.localNormal.x, hit.localNormal.y, hit.localNormal.z, pressure}) a.push(num(v));
        out.push(a);
    }
    auto r = Json::object();
    r.set("used", Json::number(int64_t(out.size())));
    r.set("dropped", Json::number(int64_t(dropped)));
    if (out.size() == 0) {
        r.set("node", Json::string(""));
        return r;
    }
    auto stroke = Json::object();
    stroke.set("brush", Json::string(request.getStr("brush", "pull")));
    float radius = 0;
    if (request.has("radiusView")) {
        const float view = numberIn(request["radiusView"], .05f, 1e-4f, 1, "sculpt radiusView");
        const float world = view * 2 * camera.distance * std::tan(camera.fovY * .5f);
        const auto &w = model.bindWorld[size_t(index)];
        const float scale = (render::length(w.transformDir({1, 0, 0})) + render::length(w.transformDir({0, 1, 0})) +
                             render::length(w.transformDir({0, 0, 1}))) / 3.f;
        radius = world / std::max(scale, 1e-6f);
    } else
        radius = numberIn(request["radius"], .1f, 1e-5f, 1000, "sculpt radius");
    stroke.set("radius", num(radius));
    for (const char *k : {"strength", "spacing", "symmetry"})
        if (request.has(k)) stroke.set(k, request[k]);
    stroke.set("points", out);
    r.set("node", Json::string(node));
    r.set("stroke", stroke);
    return r;
}
} // namespace nemi::modeling
