// Modeling library stage M10 (docs/modeling.md, "Edges, symmetry and snapping"): bevelEdges (chamfer / round fillet
// of sharp edges on any manifold mesh), symmetrize and reflect modifiers, snapping a point to a built model (vertex,
// edge, face, grid) and placing a node on another node's surface.
// GPU-TWIN: exempt — bevelEdges / symmetrize / reflect are topology construction (control code, linear in the input,
// run once per build), snapPoint and placeOnSurface are interactive single queries (like pickModel).
#include <nemilib/modeling/Modeling.h>
#include "engine/fledge/Bevel.h"
#include "engine/fledge/Solids.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace nemi::modeling {
using render::float3;
using render::quat;
namespace {
constexpr float kPi = 3.14159265358979f;
Json array3(float3 v) {
    auto a = Json::array();
    for (float c : {v.x, v.y, v.z}) a.push(Json::number(double(c), 6));
    return a;
}
Json quatJson(quat q) {
    auto a = Json::array();
    for (float c : {q.x, q.y, q.z, q.w}) a.push(Json::number(double(c), 6));
    return a;
}
int axisIndex(const std::string &axis, const char *what) {
    require(axis == "x" || axis == "y" || axis == "z", std::string(what) + " axis must be x, y or z");
    return axis[0] - 'x';
}
float &component(float3 &v, int i) { return i == 0 ? v.x : i == 1 ? v.y : v.z; }
float componentOf(float3 v, int i) { return i == 0 ? v.x : i == 1 ? v.y : v.z; }

} // namespace

// ---- bevelEdges: {amount, segments (1 = chamfer), angle (degrees, sharpness threshold), convex, concave, min, max}
// Each sharp edge is replaced by a strip: the faces on both sides pull back from the edge by `amount` (per corner
// "wedge" of faces between sharp edges), the strip follows a circular arc (rational Bezier) between them, and corners
// where three or more sharp edges meet get a fan patch. Sharp edges that end inside a smooth region taper to zero.
// The work is done by engine/fledge/Bevel.h.
void bevelEdges(Mesh &m, const Json &op) {
    float amount = number(op["amount"], .05f, "bevelEdges amount");
    const int segments = int(number(op["segments"], 1, "bevelEdges segments"));
    const float angle = number(op["angle"], 30, "bevelEdges angle");
    require(amount > 0 && amount <= 100, "bevelEdges amount must be in (0,100] metres");
    require(segments >= 1 && segments <= 16 && float(segments) == number(op["segments"], 1, "bevelEdges segments"),
            "bevelEdges segments must be an integer in [1,16]");
    require(angle >= 0 && angle < 180, "bevelEdges angle must be in [0,180) degrees");
    const bool convex = op["convex"].isNull() || op["convex"].boolean(), concave = op["concave"].isNull() || op["concave"].boolean();
    const float3 lo = vector3(op["min"], {-1e9f, -1e9f, -1e9f}, "bevelEdges min"), hi = vector3(op["max"], {1e9f, 1e9f, 1e9f}, "bevelEdges max");
    std::vector<fledge::BevelPlace> places;
    std::vector<float> uv;
    places.reserve(m.vertices.size());
    uv.reserve(m.vertices.size() * 2);
    for (const auto &v : m.vertices) {
        places.push_back({v.pos.x, v.pos.y, v.pos.z});
        uv.insert(uv.end(), {v.uv.x, v.uv.y});
    }
    const auto result = fledge::bevelMesh(places, uv, m.indices,
                                          {amount, std::cos(angle * kPi / 180.f), segments, convex, concave, {lo.x, lo.y, lo.z}, {hi.x, hi.y, hi.z}});
    require(result.failure.empty(), result.failure);
    if (result.indices.empty()) return;
    Mesh out;
    out.indices = result.indices;
    out.vertices.reserve(result.vertices.size());
    for (const auto &v : result.vertices) {
        ModelVertex mv{};
        mv.pos = {v.position.x, v.position.y, v.position.z};
        mv.nrm = {v.normal.x, v.normal.y, v.normal.z};
        mv.uv = {v.u, v.v};
        out.vertices.push_back(mv);
    }
    m = std::move(out);
}

// ---- symmetrize {axis, keep: "positive"|"negative", at}: cut at the plane, keep one side, mirror it over.
void symmetrize(Mesh &m, const Json &op) {
    const int ax = axisIndex(op.getStr("axis", "x"), "symmetrize");
    const auto keep = op.getStr("keep", "positive");
    require(keep == "positive" || keep == "negative", "symmetrize keep must be positive or negative");
    const float at = number(op["at"], 0, "symmetrize at"), side = keep == "positive" ? 1.f : -1.f;
    float extent = 0;
    for (auto &v : m.vertices) extent = std::max({extent, std::fabs(v.pos.x), std::fabs(v.pos.y), std::fabs(v.pos.z)});
    const float eps = std::max(1e-6f, extent * 1e-6f);
    std::vector<fledge::SolidCorner> corners;
    corners.reserve(m.indices.size());
    for (size_t i = 0; i < m.indices.size() / 3 * 3; ++i) {
        const auto &v = m.vertices[m.indices[i]];
        corners.push_back({{v.pos.x, v.pos.y, v.pos.z}, {v.nrm.x, v.nrm.y, v.nrm.z}, {v.uv.x, v.uv.y}, int32_t(m.indices[i])});
    }
    Mesh half;
    for (const auto &c : fledge::cutHalf(corners, ax, at, side, eps)) {
        auto v = m.vertices[size_t(c.source)];
        v.pos = {c.position[0], c.position[1], c.position[2]};
        v.nrm = {c.normal[0], c.normal[1], c.normal[2]};
        v.uv = {c.uv[0], c.uv[1]};
        half.indices.push_back(uint32_t(half.vertices.size()));
        half.vertices.push_back(v);
    }
    require(!half.indices.empty(), "symmetrize kept nothing (is the mesh on the other side of the plane?)");
    Mesh outMesh = half;
    const uint32_t base = uint32_t(outMesh.vertices.size());
    for (auto v : half.vertices) {
        component(v.pos, ax) = 2 * at - componentOf(v.pos, ax);
        component(v.nrm, ax) = -componentOf(v.nrm, ax);
        v.tangent.w = -v.tangent.w;
        outMesh.vertices.push_back(v);
    }
    for (size_t i = 0; i < half.indices.size(); i += 3)
        outMesh.indices.insert(outMesh.indices.end(), {base + half.indices[i], base + half.indices[i + 2], base + half.indices[i + 1]});
    require(outMesh.vertices.size() <= 500000, "symmetrize exceeds the vertex budget");
    m = std::move(outMesh);
}

// ---- reflect {axis}: mirror in place (winding flipped so faces stay outward); used for mirrored node copies.
void reflect(Mesh &m, const Json &op) {
    const int ax = axisIndex(op.getStr("axis", "x"), "reflect");
    for (auto &v : m.vertices) {
        component(v.pos, ax) = -componentOf(v.pos, ax);
        component(v.nrm, ax) = -componentOf(v.nrm, ax);
        v.tangent.w = -v.tangent.w;
    }
    for (size_t i = 0; i + 2 < m.indices.size(); i += 3) std::swap(m.indices[i + 1], m.indices[i + 2]);
}

// ---- snapping
namespace {
float3 closestOnSegment(float3 p, float3 a, float3 b) {
    const float3 e = b - a;
    const float l = render::dot(e, e);
    const float t = l > 0 ? std::clamp(render::dot(p - a, e) / l, 0.f, 1.f) : 0.f;
    return a + e * t;
}
// Ericson, Real-Time Collision Detection 5.1.5.
float3 closestOnTriangle(float3 p, float3 a, float3 b, float3 c) {
    const float3 ab = b - a, ac = c - a, ap = p - a;
    const float d1 = render::dot(ab, ap), d2 = render::dot(ac, ap);
    if (d1 <= 0 && d2 <= 0) return a;
    const float3 bp = p - b;
    const float d3 = render::dot(ab, bp), d4 = render::dot(ac, bp);
    if (d3 >= 0 && d4 <= d3) return b;
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) return a + ab * (d1 / (d1 - d3));
    const float3 cp = p - c;
    const float d5 = render::dot(ab, cp), d6 = render::dot(ac, cp);
    if (d6 >= 0 && d5 <= d6) return c;
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0) return a + ac * (d2 / (d2 - d6));
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
    const float denom = 1.f / (va + vb + vc);
    return a + ab * (vb * denom) + ac * (vc * denom);
}
template <class F> void forEachTriangle(const Model &model, const std::string &only, const std::string &skip, F &&f) {
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        const auto &node = model.nodes[i];
        if (node.mesh < 0) continue;
        if (!only.empty() && node.name != only) continue;
        if (!skip.empty() && node.name == skip) continue;
        const auto &world = model.bindWorld[i];
        for (const auto &primitive : model.meshes[size_t(node.mesh)].primitives)
            for (uint32_t j = 0; j + 2 < primitive.indexCount; j += 3) {
                const uint32_t *ix = &model.indices[primitive.firstIndex + j];
                f(int(i), world.transformPoint(model.vertices[ix[0]].pos), world.transformPoint(model.vertices[ix[1]].pos),
                  world.transformPoint(model.vertices[ix[2]].pos));
            }
    }
}
} // namespace

Json snapPoint(const Model &model, float3 point, const Json &options) {
    require(std::isfinite(point.x) && std::isfinite(point.y) && std::isfinite(point.z), "snap point must be finite");
    const float radius = number(options["radius"], .05f, "snap radius");
    const float grid = number(options["grid"], 0, "snap grid");
    require(radius >= 0 && grid >= 0, "snap radius and grid must not be negative");
    std::vector<std::string> targets{"vertex", "edge", "face", "grid"};
    if (options["targets"].isArray()) {
        targets.clear();
        for (auto &t : options["targets"].items()) {
            const auto s = t.str();
            require(s == "vertex" || s == "edge" || s == "face" || s == "grid", "snap targets are vertex, edge, face, grid");
            targets.push_back(s);
        }
    }
    const std::string only = options.getStr("node"), skip = options.getStr("exclude");
    struct Best { float d = std::numeric_limits<float>::max(); float3 p{}, n{}; int node = -1; } best[3];
    forEachTriangle(model, only, skip, [&](int node, float3 a, float3 b, float3 c) {
        const float3 n = render::normalize(render::cross(b - a, c - a));
        auto offer = [&](int kind, float3 q) {
            const float d = render::length(q - point);
            if (d < best[kind].d) best[kind] = {d, q, n, node};
        };
        for (float3 q : {a, b, c}) offer(0, q);
        offer(1, closestOnSegment(point, a, b));
        offer(1, closestOnSegment(point, b, c));
        offer(1, closestOnSegment(point, c, a));
        offer(2, closestOnTriangle(point, a, b, c));
    });
    auto r = Json::object();
    for (auto &t : targets) {
        const int kind = t == "vertex" ? 0 : t == "edge" ? 1 : t == "face" ? 2 : 3;
        if (kind == 3) {
            if (grid <= 0) continue;
            const float3 q{std::round(point.x / grid) * grid, std::round(point.y / grid) * grid, std::round(point.z / grid) * grid};
            r.set("kind", Json::string("grid"));
            r.set("position", array3(q));
            r.set("distance", Json::number(double(render::length(q - point)), 6));
            return r;
        }
        if (best[kind].node < 0 || best[kind].d > radius) continue;
        r.set("kind", Json::string(t));
        r.set("position", array3(best[kind].p));
        r.set("normal", array3(best[kind].n));
        r.set("node", Json::string(model.nodes[size_t(best[kind].node)].name));
        r.set("distance", Json::number(double(best[kind].d), 6));
        return r;
    }
    r.set("kind", Json::string("none"));
    r.set("position", array3(point));
    r.set("distance", Json::number(int64_t(0)));
    return r;
}

// Rotation turning +Y to `up` with `forward` (projected) as +Z; quaternion from the basis columns.
quat basisRotation(float3 up, float3 forward) {
    const float3 y = render::normalize(up);
    float3 z = forward - y * render::dot(forward, y);
    if (render::length(z) < 1e-5f) {
        const float3 alt = std::fabs(y.y) < .9f ? float3{0, 1, 0} : float3{0, 0, 1};
        z = alt - y * render::dot(alt, y);
    }
    z = render::normalize(z);
    const float3 x = render::cross(y, z);
    const float m00 = x.x, m11 = y.y, m22 = z.z, trace = m00 + m11 + m22;
    quat q{};
    if (trace > 0) {
        const float s = std::sqrt(trace + 1) * 2;
        q = {(y.z - z.y) / s, (z.x - x.z) / s, (x.y - y.x) / s, s * .25f};
    } else if (m00 > m11 && m00 > m22) {
        const float s = std::sqrt(1 + m00 - m11 - m22) * 2;
        q = {s * .25f, (y.x + x.y) / s, (z.x + x.z) / s, (y.z - z.y) / s};
    } else if (m11 > m22) {
        const float s = std::sqrt(1 + m11 - m00 - m22) * 2;
        q = {(y.x + x.y) / s, s * .25f, (z.y + y.z) / s, (z.x - x.z) / s};
    } else {
        const float s = std::sqrt(1 + m22 - m00 - m11) * 2;
        q = {(z.x + x.z) / s, (z.y + y.z) / s, s * .25f, (x.y - y.x) / s};
    }
    return render::qnormalize(q);
}

// ---- placeOnSurface: options {origin, direction (ray; default: closest point to origin), offset, align, spin,
// forward}. Sets the node's translation (and rotation when align) in its parent's space; returns the new document.
Json placeOnSurface(const Json &document, const std::string &nodeId, const std::string &onto, const Json &options,
                    GeometryCache *cache) {
    require(nodeId != onto, "a node cannot be placed on itself");
    Json doc = document;
    Json *target = nullptr;
    for (auto &n : doc.member("nodes").itemsMut())
        if (n.getStr("id") == nodeId) target = &n;
    require(target != nullptr, "unknown node '" + nodeId + "'");
    const auto built = build(document, nullptr, cache);
    const auto &model = *built.model;
    require(model.findNode(onto) >= 0, "unknown surface node '" + onto + "'");
    const int index = model.findNode(nodeId);
    require(index >= 0, "node is not part of the built model");
    const float3 origin = vector3(options["origin"], {0, 0, 0}, "place origin");
    bool found = false;
    float3 position{}, normal{};
    if (options.has("direction")) {
        const float3 dir = render::normalize(vector3(options["direction"], {0, -1, 0}, "place direction"));
        float best = std::numeric_limits<float>::max();
        forEachTriangle(model, onto, "", [&](int, float3 a, float3 b, float3 c) {
            const float3 e1 = b - a, e2 = c - a, pv = render::cross(dir, e2);
            const float det = render::dot(e1, pv);
            if (std::fabs(det) < 1e-12f) return;
            const float inv = 1.f / det;
            const float3 tv = origin - a;
            const float u = render::dot(tv, pv) * inv;
            if (u < 0 || u > 1) return;
            const float3 qv = render::cross(tv, e1);
            const float v = render::dot(dir, qv) * inv;
            if (v < 0 || u + v > 1) return;
            const float t = render::dot(e2, qv) * inv;
            if (t <= 0 || t >= best) return;
            best = t;
            found = true;
            position = origin + dir * t;
            normal = render::normalize(render::cross(e1, e2));
            if (render::dot(normal, dir) > 0) normal = -normal;
        });
        require(found, "place ray misses '" + onto + "'");
    } else {
        auto opts = Json::object();
        opts.set("node", Json::string(onto));
        opts.set("radius", Json::number(1e6));
        auto targets = Json::array();
        targets.push(Json::string("face"));
        opts.set("targets", targets);
        auto s = snapPoint(model, origin, opts);
        require(s.getStr("kind") == "face", "surface node '" + onto + "' has no faces");
        position = vector3(s["position"], {}, "position");
        normal = vector3(s["normal"], {0, 1, 0}, "normal");
        // Closed surfaces: face the side the origin is on.
        if (render::length(origin - position) > 1e-6f && render::dot(origin - position, normal) < 0) normal = -normal;
    }
    const float offset = number(options["offset"], 0, "place offset");
    const int parent = model.nodes[size_t(index)].parent;
    const render::mat4 parentInverse = parent >= 0 ? model.bindWorld[size_t(parent)].inverse() : render::mat4{};
    auto toParentDir = [&](float3 v) { return parentInverse.transformPoint(v) - parentInverse.transformPoint({}); };
    target->set("translation", array3(parentInverse.transformPoint(position + normal * offset)));
    if (options["align"].isNull() || options["align"].boolean()) {
        const float3 forward = vector3(options["forward"], {0, 0, 1}, "place forward");
        quat q = basisRotation(render::normalize(toParentDir(normal)), toParentDir(forward));
        const float spin = number(options["spin"], 0, "place spin");
        if (spin != 0) q = render::qnormalize(q * quat::axisAngle({0, 1, 0}, spin * kPi / 180.f));
        target->set("rotation", quatJson(q));
    }
    return doc;
}

// ---- mirrorNode: a copy of a top-level node reflected across its parent's plane axis = 0. Translation and rotation
// are reflected (S R S keeps a proper rotation) and the geometry gets a reflect modifier in local space; children are
// not copied (mirror them one by one).
Json mirrorNode(const Json &document, const std::string &nodeId, const std::string &newId, const std::string &axis) {
    const int ax = axisIndex(axis, "mirror");
    require(!newId.empty() && newId != nodeId, "mirror needs a new node id");
    Json doc = document;
    const Json *source = nullptr;
    for (auto &n : doc["nodes"].items()) {
        require(n.getStr("id") != newId, "node '" + newId + "' already exists");
        if (n.getStr("id") == nodeId) source = &n;
    }
    require(source != nullptr, "unknown node '" + nodeId + "'");
    require(!source->has("instance"), "mirror an instance by mirroring its pattern or part instead");
    Json copy = *source;
    copy.set("id", Json::string(newId));
    if (copy["translation"].isArray()) {
        Json t = copy["translation"];
        require(t.size() == 3 && t[size_t(ax)].isNumber(), "mirror needs a plain numeric translation");
        t.itemsMut()[size_t(ax)] = Json::number(-t[size_t(ax)].toDouble(), 8);
        copy.set("translation", t);
    }
    if (copy["rotation"].isArray()) {
        Json r = copy["rotation"];
        for (int k = 0; k < 3; ++k)
            if (k != ax) {
                require(r.size() == 4 && r[size_t(k)].isNumber(), "mirror needs a plain numeric rotation");
                r.itemsMut()[size_t(k)] = Json::number(-r[size_t(k)].toDouble(), 8);
            }
        copy.set("rotation", r);
    }
    if (copy["geometry"].isObject()) {
        Json g = copy["geometry"];
        Json mods = g["modifiers"].isArray() ? g["modifiers"] : Json::array();
        auto m = Json::object();
        m.set("kind", Json::string("reflect"));
        m.set("axis", Json::string(axis));
        mods.push(m);
        g.set("modifiers", mods);
        copy.set("geometry", g);
    }
    doc.member("nodes").push(copy);
    return doc;
}
} // namespace nemi::modeling
