// Modeling library M8: collision shapes for the Box3D physics wrapper (engine/physics, docs/physics.md).
//
// collisionShapes fits one primitive per visible node (box in the node frame, sphere or capsule along the longest
// box axis; the smallest of them by volume) and one primitive for the whole model, and can return the welded world
// triangle mesh for static bodies. physicsBodies turns them into "bodies" entries of the physics scene JSON. Fitting
// runs once per authoring request (rare, authoring-time), so it is out of the GPU twin rule's scope.
#include "engine/fledge/Shapes.h"
#include <nemilib/modeling/Modeling.h>
#include <algorithm>
#include <cmath>
#include <map>
#include <tuple>
namespace nemi::modeling {
namespace {
fledge::EditPlace place(float3 v) { return {v.x, v.y, v.z}; }
Json vec(float3 v) {
    auto a = Json::array();
    for (float c : {v.x, v.y, v.z}) a.push(Json::number(double(c), 5));
    return a;
}
Json quatJson(quat q) {
    auto a = Json::array();
    for (float c : {q.x, q.y, q.z, q.w}) a.push(Json::number(double(c), 6));
    return a;
}
Json fitJson(std::span<const fledge::EditPlace> points, const float3 (&axis)[3]) {
    const fledge::EditPlace axes[3] = {place(axis[0]), place(axis[1]), place(axis[2])};
    const auto f = fledge::fitShape(points, axes);
    const double meshVolume = fledge::volumeOf(points);
    auto j = Json::object();
    j.set("shape", Json::string(f.kind == f.Box ? "box" : f.kind == f.Ball ? "sphere" : "capsule"));
    j.set("position", vec({f.at.x, f.at.y, f.at.z}));
    j.set("rotation", quatJson({f.x, f.y, f.z, f.w}));
    if (f.kind == f.Box) j.set("size", vec({f.size.x, f.size.y, f.size.z}));
    else j.set("radius", Json::number(double(f.radius), 5));
    if (f.kind == f.Capsule) j.set("halfHeight", Json::number(double(f.half), 5));
    j.set("volume", Json::number(double(f.volume), 6));
    // How much larger the shape is than the closed mesh it wraps (0 = exact); null for open meshes.
    if (meshVolume > 1e-12) j.set("excess", Json::number(double(f.volume) / meshVolume - 1, 3));
    return j;
}
} // namespace

Json collisionShapes(const Model &model, const Json &options) {
    const auto mode = options.getStr("mode", "primitives");
    require(mode == "primitives" || mode == "mesh", "collision mode is primitives or mesh");
    auto shapes = Json::array();
    std::vector<fledge::EditPlace> all;
    for (size_t i = 0; i < model.nodes.size(); ++i) {
        const auto &node = model.nodes[i];
        if (node.mesh < 0) continue;
        std::vector<fledge::EditPlace> triangles;
        const auto &w = model.bindWorld[i];
        for (const auto &p : model.meshes[size_t(node.mesh)].primitives)
            for (uint32_t j = 0; j < p.indexCount; ++j)
                triangles.push_back(place(w.transformPoint(model.vertices[model.indices[p.firstIndex + j]].pos)));
        if (triangles.empty()) continue;
        // Node frame axes (rotation of the node, scale removed) give tight boxes for rotated parts.
        float3 axis[3];
        for (int k = 0; k < 3; ++k) {
            const float3 col = w.transformPoint(float3{k == 0 ? 1.f : 0.f, k == 1 ? 1.f : 0.f, k == 2 ? 1.f : 0.f}) -
                               w.transformPoint({});
            axis[k] = length(col) > 1e-8f ? normalize(col) : float3{k == 0 ? 1.f : 0.f, k == 1 ? 1.f : 0.f, k == 2 ? 1.f : 0.f};
        }
        if (dot(cross(axis[0], axis[1]), axis[2]) < 0) axis[2] = axis[2] * -1.f; // mirrored node: keep a rotation
        auto j = fitJson(triangles, axis);
        j.set("node", Json::string(node.name));
        shapes.push(j);
        all.insert(all.end(), triangles.begin(), triangles.end());
    }
    require(!all.empty(), "model has no geometry to collide with");
    auto out = Json::object();
    out.set("shapes", shapes);
    const float3 world[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    out.set("whole", fitJson(all, world));
    if (mode == "mesh") {
        // Welded world triangles (exact positions) for a static mesh body; Box3D meshes allow 65536 vertices.
        std::map<std::tuple<float, float, float>, int64_t> index;
        auto vertices = Json::array(), indices = Json::array();
        for (auto p : all) {
            auto [it, added] = index.emplace(std::make_tuple(p.x, p.y, p.z), int64_t(index.size()));
            if (added) vertices.push(vec({p.x, p.y, p.z}));
            indices.push(Json::number(it->second));
        }
        require(vertices.size() <= 65536 && indices.size() / 3 <= 131072,
                "collision mesh exceeds 65536 vertices / 131072 triangles; decimate or use primitives");
        auto mesh = Json::object();
        mesh.set("vertices", vertices);
        mesh.set("indices", indices);
        out.set("mesh", mesh);
    }
    return out;
}

Json physicsBodies(const Json &collision, const std::string &prefix, const std::string &motion, float3 origin) {
    require(motion == "static" || motion == "dynamic" || motion == "kinematic", "motion is static, dynamic or kinematic");
    auto bodies = Json::array();
    auto body = [&](const Json &s, const std::string &id) {
        auto b = Json::object();
        b.set("id", Json::string(id));
        b.set("motion", Json::string(motion));
        b.set("shape", s["shape"]);
        const float3 p{float(s["position"][0].toDouble()), float(s["position"][1].toDouble()), float(s["position"][2].toDouble())};
        b.set("position", vec(p + origin));
        // The physics scene format takes an axis and an angle.
        quat q{float(s["rotation"][0].toDouble()), float(s["rotation"][1].toDouble()), float(s["rotation"][2].toDouble()),
               float(s["rotation"][3].toDouble())};
        if (q.w < 0) q = {-q.x, -q.y, -q.z, -q.w};
        const float sn = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z);
        if (sn > 1e-6f) {
            b.set("axis", vec(float3{q.x, q.y, q.z} * (1 / sn)));
            b.set("angle", Json::number(double(2 * std::atan2(sn, q.w)), 6));
        }
        if (s.has("size")) b.set("size", s["size"]);
        if (s.has("radius")) b.set("radius", s["radius"]);
        if (s.has("halfHeight")) b.set("halfHeight", s["halfHeight"]);
        bodies.push(b);
    };
    if (motion == "static" && collision["mesh"].isObject()) {
        auto b = Json::object();
        b.set("id", Json::string(prefix));
        b.set("motion", Json::string("static"));
        b.set("shape", Json::string("mesh"));
        b.set("position", vec(origin));
        b.set("vertices", collision["mesh"]["vertices"]);
        b.set("indices", collision["mesh"]["indices"]);
        bodies.push(b);
    } else if (motion == "static") {
        // Static scenery: one body per part keeps the real outline (chair legs, table top).
        for (auto &s : collision["shapes"].items()) body(s, prefix + "." + s.getStr("node"));
    } else {
        // A moving object is one body: the physics wrapper has one shape per body.
        body(collision["whole"], prefix);
    }
    return bodies;
}
} // namespace nemi::modeling
