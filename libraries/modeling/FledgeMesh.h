#pragma once
// Meshes of the modeling library as the Fledge parts take and give them. Only for the .cpp files of this folder.
#include <engine/fledge/Shapes.h>
#include <nemilib/modeling/Modeling.h>
#include <cstddef>

namespace nemi::modeling {

static_assert(sizeof(ModelVertex) == sizeof(fledge::FullVertex) && offsetof(ModelVertex, uv) == offsetof(fledge::FullVertex, u) &&
              offsetof(ModelVertex, color) == offsetof(fledge::FullVertex, color) && sizeof(float3) == sizeof(fledge::EditPlace));

inline fledge::EditPlace place(float3 v) { return {v.x, v.y, v.z}; }

inline std::vector<fledge::EditPlace> places(const Mesh& m) {
    std::vector<fledge::EditPlace> out;
    out.reserve(m.vertices.size());
    for (const auto& v : m.vertices) out.push_back(place(v.pos));
    return out;
}

// The vertices themselves, to change them in place.
inline std::span<fledge::FullVertex> full(std::vector<ModelVertex>& vertices) {
    return {reinterpret_cast<fledge::FullVertex*>(vertices.data()), vertices.size()};
}

inline Mesh meshOf(fledge::SurfaceMesh made) {
    require(made.failure.empty(), made.failure);
    Mesh m;
    m.vertices.reserve(made.vertices.size());
    for (const auto& p : made.vertices) {
        ModelVertex v{};
        v.pos = {p.position.x, p.position.y, p.position.z};
        v.nrm = {p.normal.x, p.normal.y, p.normal.z};
        v.uv = {p.u, p.v};
        m.vertices.push_back(v);
    }
    m.indices = std::move(made.indices);
    return m;
}

// UVs, colours and the rest are those of the vertex that each one comes from.
inline void take(Mesh& m, fledge::EditedMesh made) {
    require(made.failure.empty(), made.failure);
    std::vector<ModelVertex> vertices;
    vertices.reserve(made.vertices.size());
    for (const auto& p : made.vertices) {
        auto v = p.source < 0 ? ModelVertex{} : m.vertices[size_t(p.source)];
        v.pos = {p.position.x, p.position.y, p.position.z};
        v.nrm = {p.normal.x, p.normal.y, p.normal.z};
        vertices.push_back(v);
    }
    m.vertices = std::move(vertices);
    m.indices = std::move(made.indices);
}

} // namespace nemi::modeling
