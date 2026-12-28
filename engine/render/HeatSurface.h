// Picture of a HeatField: a smooth skin over the cells, coloured by material and temperature. Solid and liquid are separate, hot
// matter comes in steps of its own light because a draw has one glow. Presentation only.
// GPU-TWIN: exempt — a mesh of a few thousand cells, made again only when the field changed.
#pragma once
#include "engine/render/Renderer3D.h"
#include "engine/world/heat/HeatField.h"
#include <array>
#include <unordered_map>

namespace nemi::render {

struct HeatSurface {
    enum Part { Solid, Clear, Warm, Hot, White, Water, Count };       // Clear: ice and glass; Water: cool liquids that let light through
    std::array<MeshBuilder, Count> parts;
    static float glow(int part) { return part == Warm ? .35f : part == Hot ? .7f : part == White ? 1.f : 0.f; }
    static bool transparent(int part) { return part == Clear || part == Water; }
};

inline float3 heatColour(uint32_t rgb) {
    const auto c = [&](int s) { return std::pow(float(rgb >> s & 255) / 255, 2.2f); };
    return {c(16), c(8), c(0)};
}
// A film of melt is one or two cells thick: without this it shows the cells as shards. `made` tells which vertices of the
// parts stand at the same grid point; they move together, so parts of different heat stay closed.
inline void smoothMelt(HeatSurface& out, const std::array<std::unordered_map<int64_t, uint32_t>, HeatSurface::Count>& made) {
    std::unordered_map<int64_t, uint32_t> joint;
    std::vector<float3> at, sum;
    std::array<std::vector<uint32_t>, HeatSurface::Count> to;          // vertex of a part -> joint point; ~0: not melt
    for (size_t k = 0; k < made.size(); ++k) {
        to[k].assign(out.parts[k].vertexCount(), ~0u);
        for (const auto& [key, v] : made[k]) {
            const auto [it, fresh] = joint.try_emplace(key, uint32_t(at.size()));
            if (fresh) at.push_back(out.parts[k].vertices()[v].pos);
            to[k][v] = it->second;
        }
    }
    std::vector<float> weight(at.size());
    const auto edges = [&](const auto& use) {
        for (size_t k = 0; k < made.size(); ++k) {
            const auto& t = out.parts[k].indices();
            for (size_t i = 0; i + 2 < t.size(); i += 3) if (to[k][t[i]] != ~0u) use(to[k][t[i]], to[k][t[i + 1]], to[k][t[i + 2]]);
        }
    };
    for (int pass = 0; pass < 3; ++pass) {
        sum.assign(at.size(), {}); std::fill(weight.begin(), weight.end(), 0.f);
        edges([&](uint32_t a, uint32_t b, uint32_t c) {
            for (const auto& [p, q] : {std::pair{a, b}, {b, c}, {c, a}}) { sum[p] = sum[p] + at[q]; sum[q] = sum[q] + at[p]; ++weight[p]; ++weight[q]; }
        });
        for (size_t i = 0; i < at.size(); ++i) if (weight[i] > 0) {
            const bool ground = at[i].y <= 0;
            at[i] = at[i] * .4f + sum[i] * (.6f / weight[i]);
            if (ground) at[i].y = 0;
        }
    }
    sum.assign(at.size(), {});
    edges([&](uint32_t a, uint32_t b, uint32_t c) { const float3 face = cross(at[b] - at[a], at[c] - at[a]); for (uint32_t p : {a, b, c}) sum[p] = sum[p] + face; });
    for (size_t k = 0; k < made.size(); ++k) if (!made[k].empty()) {
        const auto points = out.parts[k].vertices();
        const auto triangles = out.parts[k].indices();
        out.parts[k].clear();
        for (size_t i = 0; i < points.size(); ++i) {
            const uint32_t p = to[k][i];
            const float len = p == ~0u ? 0 : std::sqrt(dot(sum[p], sum[p]));
            out.parts[k].addVertex(p == ~0u ? points[i].pos : at[p], len > 1e-12f ? sum[p] * (1 / len) : points[i].nrm, points[i].rgba);
        }
        for (size_t i = 0; i + 2 < triangles.size(); i += 3) out.parts[k].addTriangle(triangles[i], triangles[i + 1], triangles[i + 2]);
    }
}
// Metres from the corner of the field.
inline void heatSurface(const heat::HeatField& f, HeatSurface& out) {
    using P = HeatSurface;
    for (auto& p : out.parts) p.clear();
    const auto& n = f.config().size;
    const float cell = f.config().cell;
    const std::vector<int32_t> warmth = f.temperatures();
    const auto kelvin = [&](int x, int y, int z) { return float(warmth[f.index(x, y, z)]) / heat::kKelvin; };
    const int clear[]{heat::findMaterial("ice") + 1, heat::findMaterial("glass") + 1};
    const auto kind = [&](int x, int y, int z) { return !f.at(x, y, z) ? 0 : f.liquid(f.index(x, y, z)) ? 2 : 1; };
    for (const int layer : {1, 2}) {
        // solid: against everything else. liquid: against air
        const auto filled = [&](int x, int y, int z) { const int k = kind(x, y, z); return layer == 1 ? k == 1 : k > 0; };
        std::array<std::unordered_map<int64_t, uint32_t>, P::Count> made;
        const auto corner = [&](int part, int x, int y, int z) {      // the vertex between the eight cells around a grid point
            const int64_t key = int64_t(x) + int64_t(n[0] + 1) * (int64_t(y) + int64_t(n[1] + 1) * z);
            const auto it = made[size_t(part)].find(key);
            if (it != made[size_t(part)].end()) return it->second;
            bool in[8];
            float3 colour{}, normal{};
            int count = 0;
            for (int k = 0; k < 8; ++k) {
                const int cx = x - 1 + (k & 1), cy = y - 1 + (k >> 1 & 1), cz = z - 1 + (k >> 2);
                in[k] = filled(cx, cy, cz);
                if (!in[k]) { normal = normal + float3{(k & 1) ? 1.f : -1.f, (k >> 1 & 1) ? 1.f : -1.f, (k >> 2) ? 1.f : -1.f}; continue; }
                const auto& m = heat::materials()[size_t(f.at(cx, cy, cz) - 1)];
                const float t = kelvin(cx, cy, cz), light = std::clamp((t - 850) / 1500, 0.f, 1.f), melted = f.melted(f.index(cx, cy, cz));
                const float3 cold = heatColour(m.colour), wet = heatColour(m.liquidColour), ember{1.f, .10f + .55f * light * light, .02f + .22f * light * light * light};
                const float3 own = cold + (wet - cold) * melted;
                colour = colour + own + (ember - own) * light;
                ++count;
            }
            float3 p{};
            int crossings = 0;
            for (int k = 0; k < 8; ++k) for (int axis = 0; axis < 3; ++axis) {
                const int other = k | (1 << axis);
                if (other == k || in[k] == in[other]) continue;
                float3 q{(k & 1) ? .5f : -.5f, (k >> 1 & 1) ? .5f : -.5f, (k >> 2) ? .5f : -.5f};
                (&q.x)[axis] = 0;
                p = p + q; ++crossings;
            }
            p = crossings ? p * (1.f / float(crossings)) : float3{};
            if (y == 0) p.y = 0;                                       // lies on the ground
            const float c = count ? 1.f / float(count) : 0;
            const float len = std::sqrt(dot(normal, normal));
            const uint32_t v = out.parts[size_t(part)].addVertex({(float(x) + p.x) * cell, (float(y) + p.y) * cell, (float(z) + p.z) * cell}, len > 1e-4f ? normal * (1 / len) : float3{0, 1, 0},
                                                                 rgbaf({colour.x * c, colour.y * c, colour.z * c, 1}));
            made[size_t(part)].emplace(key, v);
            return v;
        };
        for (int z = 0; z < n[2]; ++z) for (int y = 0; y < n[1]; ++y) for (int x = 0; x < n[0]; ++x) {
            if (kind(x, y, z) != layer) continue;
            const float t = kelvin(x, y, z);
            const int m = f.at(x, y, z);
            const bool glassy = m == clear[0] || m == clear[1];
            const int part = t > 2050 ? P::White : t > 1350 ? P::Hot : t > 850 ? P::Warm : !glassy ? P::Solid : layer == 2 ? P::Water : P::Clear;
            const int faces[6][3]{{-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}};
            for (int d = 0; d < 6; ++d) {
                if (filled(x + faces[d][0], y + faces[d][1], z + faces[d][2])) continue;
                const int a = d / 2, u = (a + 1) % 3, w = (a + 2) % 3;
                uint32_t v[4];
                for (int k = 0; k < 4; ++k) {
                    int g[3]{x, y, z};
                    g[a] += d & 1;
                    g[u] += k == 1 || k == 2;
                    g[w] += k >= 2;
                    v[k] = corner(part, g[0], g[1], g[2]);
                }
                auto& b = out.parts[size_t(part)];
                if (d & 1) { b.addTriangle(v[0], v[1], v[2]); b.addTriangle(v[0], v[2], v[3]); }
                else { b.addTriangle(v[0], v[2], v[1]); b.addTriangle(v[0], v[3], v[2]); }
            }
        }
        if (layer == 2) smoothMelt(out, made);
    }
}

inline void dropMesh(gfx::Device& device, Mesh& m) {
    if (m.vb.valid()) device.destroyBuffer(m.vb);
    if (m.ib.valid()) device.destroyBuffer(m.ib);
    m = {};
}
// The skin on the device. Between Renderer3D::beginScene and render.
class HeatMeshes {
public:
    void update(gfx::Device& device, const heat::HeatField& field) {
        heatSurface(field, surface_);
        for (size_t i = 0; i < meshes_.size(); ++i) {
            dropMesh(device, meshes_[i]);
            meshes_[i] = surface_.parts[i].empty() ? Mesh{} : surface_.parts[i].upload(device);
        }
    }
    // roughness of the solid part; `corner`: metres, the lowest corner of the field
    void draw(Renderer3D& r, float3 corner, float roughness = .6f) const {
        using P = HeatSurface;
        for (int part = 0; part < P::Count; ++part) {
            const Mesh& m = meshes_[size_t(part)];
            if (!m.indexCount) continue;
            const bool clear = P::transparent(part);
            r.drawMesh(m, mat4::translate(corner), {1, 1, 1, part == P::Water ? .62f : part == P::Clear ? .86f : 1.f}, clear ? uint32_t(kDrawFadeDepth) : 0, part == P::Solid ? 1 - roughness : clear ? 1.f : .3f, P::glow(part));
        }
    }
    void destroy(gfx::Device& device) { for (auto& m : meshes_) dropMesh(device, m); }

private:
    HeatSurface surface_;
    std::array<Mesh, HeatSurface::Count> meshes_;
};

} // namespace nemi::render
