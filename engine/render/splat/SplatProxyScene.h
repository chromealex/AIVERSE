#pragma once
// GPU-TWIN: exempt — static mesh JSON serialization during asset export.
// No runtime connection from render data to simulation. The authored asset is
// consumed independently by physics::Scene and nav::staticMeshSceneTriangles.
#include "SplatProxy.h"
#include "engine/data/Json.h"

namespace aiverse::render::splat {

inline Json splatProxyScene(const SplatProxyMesh& mesh, const std::string& id = "scan") {
    const size_t count = mesh.positions.size() / 3;
    if (id.empty() || mesh.positions.size() % 3 || mesh.indices.empty() || mesh.indices.size() % 3)
        throw JsonError("invalid or empty scan proxy");
    if (count > 65536 || mesh.indices.size() / 3 > 131072)
        throw JsonError("scan proxy exceeds the static mesh limit, increase cell size");
    Json vertices = Json::array(), indices = Json::array();
    for (size_t i = 0; i < count; ++i) {
        Json point = Json::array();
        for (size_t k = 0; k < 3; ++k) {
            const float v = mesh.positions[i * 3 + k];
            if (!std::isfinite(v) || std::abs(v) > 100000) throw JsonError("scan proxy exceeds scene bounds");
            point.push(Json::number(double(v), 6));
        }
        vertices.push(std::move(point));
    }
    for (uint32_t index : mesh.indices) {
        if (index >= count) throw JsonError("invalid scan proxy index");
        indices.push(Json::number(int64_t(index)));
    }
    Json body = Json::object(), bodies = Json::array(), scene = Json::object();
    body.set("id", Json::string(id));
    body.set("motion", Json::string("static"));
    body.set("shape", Json::string("mesh"));
    body.set("vertices", std::move(vertices));
    body.set("indices", std::move(indices));
    bodies.push(std::move(body));
    scene.set("bodies", std::move(bodies));
    return scene;
}

} // namespace aiverse::render::splat
