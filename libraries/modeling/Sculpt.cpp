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
    const fledge::detail::ThreadMemory memory;
    static_assert(sizeof(SculptPoint) == sizeof(BrushPoint));
    const fl_str out = nemi_fdg_modeling_stroke({.brush = int32_t(s.brush), .way = s.sign, .radius = s.radius, .strength = s.strength, .spacing = s.spacing, .mirrors = int32_t(s.symmetry)}, all(s.points));
    return Json::parse(fledge::detail::text(out));
}

Json sculptDocument(const Json &document, const std::string &node, const Json &stroke) { return done("sculpt", {document, word(node), stroke}); }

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
