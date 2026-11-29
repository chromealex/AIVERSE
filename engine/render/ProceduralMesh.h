// Procedural rigid meshes written straight into a render::Model: boxes, ellipsoids, tapered
// cylinders and discs attached to a node, in that node's local space. Used for asset-free
// presentation props (mannequin bodies, markers, segment displays, impact marks) by any host.
// Every shape gets smooth normals and planar UVs; call Model::finalize() once after writing.
#pragma once
#include "engine/render/Model.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

namespace aiverse::render {

struct ProceduralMaterial {
    std::string name;
    float4 baseColor{1, 1, 1, 1};   // linear
    float metallic = 0, roughness = 0.6f;
    float3 emissive{0, 0, 0};
    float emissiveStrength = 1;
    bool castShadow = true;
};

inline int addProceduralMaterial(Model& model, const ProceduralMaterial& spec) {
    Material m;
    m.name = spec.name;
    m.baseColor = spec.baseColor;
    m.metallic = spec.metallic;
    m.roughness = spec.roughness;
    m.emissive = spec.emissive;
    m.emissiveStrength = spec.emissiveStrength;
    m.castShadow = spec.castShadow;
    m.vertexColors = false;
    model.materials.push_back(m);
    return int(model.materials.size()) - 1;
}

// Appends one mesh to `node`. Shapes are grouped in primitives by material (setMaterial
// starts a new primitive). Destruction without finish() leaves the mesh unattached.
class ProceduralMeshWriter {
public:
    ProceduralMeshWriter(Model& model, int node, std::string name) : m_(model), node_(node) {
        if (node < 0 || size_t(node) >= model.nodes.size()) throw std::invalid_argument("procedural mesh: invalid node");
        if (model.nodes[size_t(node)].mesh >= 0) throw std::invalid_argument("procedural mesh: node already has a mesh");
        mesh_.name = std::move(name);
    }
    void setMaterial(int material) {
        if (material < 0 || size_t(material) >= m_.materials.size()) throw std::invalid_argument("procedural mesh: invalid material");
        close();
        open_ = true;
        current_ = Primitive{};
        current_.material = material;
        current_.firstIndex = uint32_t(m_.indices.size());
        current_.firstVertex = uint32_t(m_.vertices.size());
    }
    // Axis-aligned in `orientation` (rotation of the box around its centre).
    void box(float3 center, float3 half, quat orientation = {}) {
        require();
        static const float3 n[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
        for (const float3& f : n) {
            const float3 u = std::abs(f.y) > 0.5f ? float3{1, 0, 0} : float3{0, 1, 0};
            const float3 v = cross(f, u);
            const float3 hs{half.x, half.y, half.z};
            auto scale = [&](float3 d) { return float3{d.x * hs.x, d.y * hs.y, d.z * hs.z}; };
            const uint32_t base = uint32_t(m_.vertices.size());
            const float3 c = scale(f);
            const float3 du = scale(u), dv = scale(v);
            for (int k = 0; k < 4; ++k) {
                const float su = (k == 1 || k == 2) ? 1.f : -1.f, sv = k >= 2 ? 1.f : -1.f;
                const float3 p = c + du * su + dv * sv;
                vertex(center + orientation.rotate(p), orientation.rotate(f), {su * 0.5f + 0.5f, sv * 0.5f + 0.5f});
            }
            tri(base, base + 1, base + 2);
            tri(base, base + 2, base + 3);
        }
    }
    // Ellipsoid with radii along the axes of `orientation`.
    void ellipsoid(float3 center, float3 radii, quat orientation = {}, int rings = 10, int segments = 16) {
        require();
        rings = std::max(rings, 3); segments = std::max(segments, 3);
        const uint32_t base = uint32_t(m_.vertices.size());
        constexpr float pi = 3.14159265358979f;
        for (int r = 0; r <= rings; ++r) {
            const float phi = pi * float(r) / float(rings);
            for (int s = 0; s <= segments; ++s) {
                const float theta = 2 * pi * float(s) / float(segments);
                const float3 unit{std::sin(phi) * std::cos(theta), std::cos(phi), std::sin(phi) * std::sin(theta)};
                const float3 p{unit.x * radii.x, unit.y * radii.y, unit.z * radii.z};
                const float3 nrm = normalize(float3{unit.x / std::max(radii.x, 1e-6f), unit.y / std::max(radii.y, 1e-6f),
                                                    unit.z / std::max(radii.z, 1e-6f)});
                vertex(center + orientation.rotate(p), orientation.rotate(nrm), {float(s) / float(segments), float(r) / float(rings)});
            }
        }
        const uint32_t row = uint32_t(segments + 1);
        for (int r = 0; r < rings; ++r)
            for (int s = 0; s < segments; ++s) {
                const uint32_t a = base + uint32_t(r) * row + uint32_t(s), b = a + row;
                tri(a, a + 1, b);
                tri(a + 1, b + 1, b);
            }
    }
    // Tapered cylinder from a (radius ra) to b (radius rb), with flat caps when `caps`.
    void frustum(float3 a, float3 b, float ra, float rb, int segments = 16, bool caps = true) {
        require();
        const float3 axis = b - a;
        const float len = length(axis);
        if (len < 1e-6f) return;
        const float3 w = axis * (1.f / len);
        const float3 helper = std::abs(w.y) < 0.9f ? float3{0, 1, 0} : float3{1, 0, 0};
        const float3 u = normalize(cross(helper, w)), v = cross(w, u);
        segments = std::max(segments, 3);
        constexpr float pi = 3.14159265358979f;
        const float slope = (ra - rb) / len;
        const uint32_t base = uint32_t(m_.vertices.size());
        for (int s = 0; s <= segments; ++s) {
            const float t = 2 * pi * float(s) / float(segments);
            const float3 radial = u * std::cos(t) + v * std::sin(t);
            const float3 nrm = normalize(radial + w * slope);
            vertex(a + radial * ra, nrm, {float(s) / float(segments), 0});
            vertex(b + radial * rb, nrm, {float(s) / float(segments), 1});
        }
        for (int s = 0; s < segments; ++s) {
            const uint32_t i = base + uint32_t(s) * 2;
            tri(i, i + 2, i + 1);
            tri(i + 1, i + 2, i + 3);
        }
        if (caps) {
            disc(a, w * -1.f, ra, segments);
            disc(b, w, rb, segments);
        }
    }
    // Flat disc facing `normal`.
    void disc(float3 center, float3 normal, float radius, int segments = 24) {
        require();
        const float3 w = normalize(normal);
        const float3 helper = std::abs(w.y) < 0.9f ? float3{0, 1, 0} : float3{1, 0, 0};
        const float3 u = normalize(cross(helper, w)), v = cross(w, u);
        segments = std::max(segments, 3);
        constexpr float pi = 3.14159265358979f;
        const uint32_t c = uint32_t(m_.vertices.size());
        vertex(center, w, {0.5f, 0.5f});
        for (int s = 0; s <= segments; ++s) {
            const float t = 2 * pi * float(s) / float(segments);
            vertex(center + (u * std::cos(t) + v * std::sin(t)) * radius, w, {0.5f + 0.5f * std::cos(t), 0.5f + 0.5f * std::sin(t)});
        }
        for (int s = 0; s < segments; ++s) tri(c, c + 1 + uint32_t(s), c + 2 + uint32_t(s));
    }
    // Attaches the mesh to the node. Returns the mesh index.
    int finish() {
        close();
        if (mesh_.primitives.empty()) throw std::logic_error("procedural mesh: no shapes");
        m_.meshes.push_back(std::move(mesh_));
        const int index = int(m_.meshes.size()) - 1;
        m_.nodes[size_t(node_)].mesh = index;
        return index;
    }

private:
    void require() const {
        if (!open_) throw std::logic_error("procedural mesh: setMaterial before adding shapes");
    }
    void vertex(float3 p, float3 n, float2 uv) {
        ModelVertex v;
        v.pos = p; v.nrm = n; v.uv = uv;
        const float3 t = std::abs(n.y) < 0.9f ? normalize(cross(float3{0, 1, 0}, n)) : float3{1, 0, 0};
        v.tangent = {t.x, t.y, t.z, 1};
        m_.vertices.push_back(v);
    }
    // Front faces are counter-clockwise seen from outside; flip triangles whose winding
    // disagrees with the vertex normals so every helper is robust to its own parameterisation.
    void tri(uint32_t a, uint32_t b, uint32_t c) {
        const auto& va = m_.vertices[a];
        const float3 face = cross(m_.vertices[b].pos - va.pos, m_.vertices[c].pos - va.pos);
        const float3 nsum = va.nrm + m_.vertices[b].nrm + m_.vertices[c].nrm;
        if (dot(face, nsum) < 0) std::swap(b, c);
        m_.indices.insert(m_.indices.end(), {a, b, c});
    }
    void close() {
        if (!open_) return;
        open_ = false;
        current_.indexCount = uint32_t(m_.indices.size()) - current_.firstIndex;
        current_.vertexCount = uint32_t(m_.vertices.size()) - current_.firstVertex;
        if (current_.indexCount) mesh_.primitives.push_back(current_);
    }
    Model& m_;
    int node_;
    MeshDef mesh_;
    Primitive current_;
    bool open_ = false;
};

} // namespace aiverse::render
