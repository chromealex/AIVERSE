#pragma once
// Presentation only. Marching cubes on a bounded lattice, one shared vertex
// per grid edge, in Fledge (engine/fledge/liquid_mesh.fdg). The simulation
// never reads the mesh or any render floats.
#include "Liqua.h"
#include "engine/spatial/FloatVector.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <vector>

namespace nemi::fluid {
struct LiquaMeshGrid {
    uint32_t nx = 0, ny = 0, nz = 0; // samples, one more than cells
    render::float3 origin{};
    float step = 0.05f, iso = 0.3f;
};
struct LiquaMeshParticle {
    render::float3 position;
    float radius;
    render::float3 velocity;
    float stretch; // seconds per metre. Zero selects an isotropic kernel.
};
struct LiquaMeshSample { render::float3 outward; float density; };
struct LiquaMeshVertex { render::float3 position; float active; render::float3 normal; float pad; };
using LiquaMeshTriangles = std::array<uint32_t,31>; // count, up to 10 index triples per node
static_assert(sizeof(LiquaMeshParticle)==32 && sizeof(LiquaMeshSample)==16 && sizeof(LiquaMeshVertex)==32);

inline fledge::LiquidMeshGrid liquaMeshNumbers(const LiquaMeshGrid& g) {
    return {{g.nx,g.ny,g.nz},{g.origin.x,g.origin.y,g.origin.z},g.step,g.iso};
}
inline uint32_t liquaMeshNodes(const LiquaMeshGrid& g, size_t particles) { return fledge::liquidMeshNodes(liquaMeshNumbers(g),particles); }

template<class S>
inline std::vector<LiquaMeshParticle> liquaMeshParticles(const BasicLiquaSolver<S>& s, float radius,
                                                        float stretch, uint32_t material = 0) {
    const auto vec = [](BasicVec3<S> v) {
        return render::float3{float(v.x.toDouble()),float(v.y.toDouble()),float(v.z.toDouble())};
    };
    std::vector<LiquaMeshParticle> out;
    for (size_t i = 0; i < s.size(); ++i)
        if (s.materials()[i] == material)
            out.push_back({vec(s.worldPosition(i)), radius, vec(s.worldVelocity(i)), stretch});
    return out;
}

// Rows of the 256 cases: how many triangles, then each as three edges of 4 bits.
inline const auto& liquaMeshCases() {
    static const auto cases = fledge::liquidMeshCases();
    return cases;
}

struct LiquaMesh {
    std::vector<LiquaMeshVertex> vertices;
    std::vector<LiquaMeshTriangles> cells;

    // CPU reference and GPU readback use the same layout. Only referenced
    // vertices are appended to render::MeshBuilder, with no simulation writes.
    template<class Builder> bool append(Builder& out, uint32_t color) const {
        if (vertices.size() != cells.size()*3) return false;
        for (const auto& cell : cells) {
            if (cell[0] > 10) return false;
            for (uint32_t j = 1; j <= 3*cell[0]; ++j) {
                if (cell[j] >= vertices.size()) return false;
                const auto& v = vertices[cell[j]];
                if (v.active != 1 || !std::isfinite(render::dot(v.position,v.position)) ||
                    !(std::abs(render::dot(v.normal,v.normal)-1.f) < 1e-3f)) return false;
            }
        }
        std::vector<uint32_t> ids(vertices.size(),UINT32_MAX);
        for (const auto& cell : cells) for (uint32_t j = 0; j < cell[0]; ++j) {
            uint32_t tri[3]{};
            for (uint32_t k = 0; k < 3; ++k) {
                const uint32_t index = cell[1+3*j+k];
                const auto& v = vertices[index];
                if (ids[index] == UINT32_MAX) ids[index] = out.addVertex(v.position,v.normal,color);
                tri[k] = ids[index];
            }
            out.addTriangle(tri[0],tri[1],tri[2]);
        }
        return true;
    }
};

inline bool buildLiquaMesh(const LiquaMeshGrid& g, std::span<const LiquaMeshParticle> particles, LiquaMesh& out) {
    const auto n = liquaMeshNodes(g,particles.size());
    if (!n) return false;
    std::vector<LiquaMeshVertex> vertices(3*size_t(n));
    std::vector<LiquaMeshTriangles> cells(n);
    if (!fledge::buildLiquidMesh(liquaMeshNumbers(g), {reinterpret_cast<const float*>(particles.data()),particles.size()*8}, liquaMeshCases(),
                                 {&vertices[0].position.x,vertices.size()*8}, {cells[0].data(),cells.size()*31})) return false;
    out.vertices = std::move(vertices);
    out.cells = std::move(cells);
    return true;
}
} // namespace nemi::fluid
