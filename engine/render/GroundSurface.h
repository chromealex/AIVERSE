// Picture of soft ground and soft bodies (engine/world/ground): a GroundField in tiles, of which only the changed ones are made again.
// GPU-TWIN: exempt — meshes of the few tiles that changed. Presentation only.
#pragma once
#include "engine/render/HeatSurface.h"
#include "engine/world/ground/SoftBody.h"
#include <vector>

namespace aiverse::render {

// Cells [x0, x1] x [z0, z1] of the field, vertices in the middle of the cells, sides down to the hard floor at the edge of the field.
inline void groundTile(const ground::GroundField& f, int tx, int tz, MeshBuilder& out) {
    constexpr int kTile = ground::GroundField::kTile;
    const auto [w, d] = f.config().size;
    const float cell = f.config().cell;
    const auto& m = f.material();
    const float3 fresh = heatColour(m.colour), firm = heatColour(m.packedColour);
    const float full = std::max(.03f, 40000 / m.stiff);        // pressed that deep it has the packed colour
    const int x0 = tx * kTile, z0 = tz * kTile, x1 = std::min(x0 + kTile, w - 1), z1 = std::min(z0 + kTile, d - 1);
    if (x1 <= x0 || z1 <= z0) return;
    const auto h = [&](int x, int z) { return float(f.at(std::clamp(x, 0, w - 1), std::clamp(z, 0, d - 1))) / float(ground::kMetre); };
    const auto colour = [&](int x, int z) {
        const float t = std::min(1.f, f.pressed(x, z) / full);
        // matter in a dent sees less of the sky
        const float around = (h(x - 3, z) + h(x + 3, z) + h(x, z - 3) + h(x, z + 3)) / 4 - h(x, z), dark = 1 - std::clamp(around / (8 * cell), 0.f, .35f);
        const float3 c = (fresh + (firm - fresh) * t) * dark;
        return rgbaf({c.x, c.y, c.z, 1});
    };
    const auto place = [&](int x, int z) { return float3{x == 0 ? 0 : x == w - 1 ? float(w) * cell : (float(x) + .5f) * cell, h(x, z), z == 0 ? 0 : z == d - 1 ? float(d) * cell : (float(z) + .5f) * cell}; };
    std::vector<uint32_t> id;
    for (int z = z0; z <= z1; ++z) for (int x = x0; x <= x1; ++x)
        id.push_back(out.addVertex(place(x, z), normalize(float3{h(x - 1, z) - h(x + 1, z), 2 * cell, h(x, z - 1) - h(x, z + 1)}), colour(x, z)));
    const int n = x1 - x0 + 1;
    for (int z = 0; z < z1 - z0; ++z) for (int x = 0; x < x1 - x0; ++x) {
        const uint32_t a = id[size_t(z * n + x)], b = id[size_t(z * n + x + 1)], c = id[size_t((z + 1) * n + x)], e = id[size_t((z + 1) * n + x + 1)];
        out.addTriangle(a, c, b); out.addTriangle(b, c, e);
    }
    const auto side = [&](int ax, int az, int bx, int bz, float3 nrm) {
        const float3 a = place(ax, az), b = place(bx, bz);
        const uint32_t k = out.addVertex(a, nrm, colour(ax, az)), l = out.addVertex(b, nrm, colour(bx, bz)), p = out.addVertex({a.x, 0, a.z}, nrm, colour(ax, az)), q = out.addVertex({b.x, 0, b.z}, nrm, colour(bx, bz));
        out.addTriangle(k, l, p); out.addTriangle(l, q, p);
        out.addTriangle(k, p, l); out.addTriangle(l, p, q);
    };
    if (z0 == 0) for (int x = x0; x < x1; ++x) side(x, 0, x + 1, 0, {0, 0, -1});
    if (z1 == d - 1) for (int x = x0; x < x1; ++x) side(x, d - 1, x + 1, d - 1, {0, 0, 1});
    if (x0 == 0) for (int z = z0; z < z1; ++z) side(0, z, 0, z + 1, {-1, 0, 0});
    if (x1 == w - 1) for (int z = z0; z < z1; ++z) side(w - 1, z, w - 1, z + 1, {1, 0, 0});
}
inline void softBodySurface(const ground::SoftBody& b, MeshBuilder& out) {
    const auto& n = b.config().cells;
    const float3 c = heatColour(b.material().colour);
    const auto at = [&](std::array<int, 3> p) { const auto q = b.point(b.index(p[0], p[1], p[2])); return float3{q[0], q[1], q[2]}; };
    for (int axis = 0; axis < 3; ++axis) for (const int end : {0, 1}) {
        const int u = (axis + 1) % 3, v = (axis + 2) % 3;
        const auto p = [&](int i, int k) { std::array<int, 3> q{}; q[size_t(axis)] = end ? n[size_t(axis)] : 0; q[size_t(u)] = std::clamp(i, 0, n[size_t(u)]); q[size_t(v)] = std::clamp(k, 0, n[size_t(v)]); return at(q); };
        std::vector<uint32_t> id;
        for (int k = 0; k <= n[size_t(v)]; ++k) for (int i = 0; i <= n[size_t(u)]; ++i) {
            const float3 nrm = cross(p(i + 1, k) - p(i - 1, k), p(i, k + 1) - p(i, k - 1)), dir = dot(nrm, nrm) > 0 ? normalize(nrm) : float3{0, 1, 0};
            id.push_back(out.addVertex(p(i, k), end ? dir : dir * -1.f, rgbaf({c.x, c.y, c.z, 1})));
        }
        const int row = n[size_t(u)] + 1;
        for (int k = 0; k < n[size_t(v)]; ++k) for (int i = 0; i < n[size_t(u)]; ++i) {
            const uint32_t a = id[size_t(k * row + i)], q = id[size_t(k * row + i + 1)], r = id[size_t((k + 1) * row + i)], s = id[size_t((k + 1) * row + i + 1)];
            if (end) { out.addTriangle(a, q, r); out.addTriangle(q, s, r); } else { out.addTriangle(a, r, q); out.addTriangle(q, r, s); }
        }
    }
}

class GroundMeshes {
public:
    // At most `most` tiles in one call, so a slope that slides for long costs little per frame.
    void update(gfx::Device& device, const ground::GroundField& field, int most = 1 << 20) {
        const auto [w, d] = field.tiles();
        if (tiles_.size() != size_t(w) * size_t(d)) { destroy(device); tiles_.resize(size_t(w) * size_t(d)); }
        for (size_t k = 0; k < tiles_.size() && most > 0; ++k) {
            const size_t i = (next_ + k) % tiles_.size();
            const int x = int(i) % w, z = int(i) / w;
            uint32_t v = 0;                                    // a vertex looks three cells into the neighbours
            for (int a = std::max(0, z - 1); a <= std::min(d - 1, z + 1); ++a) for (int b = std::max(0, x - 1); b <= std::min(w - 1, x + 1); ++b) v = std::max(v, field.tileVersion(b, a));
            if (tiles_[i].version == v) continue;
            MeshBuilder b;
            groundTile(field, x, z, b);
            dropMesh(device, tiles_[i].mesh);
            if (!b.empty()) tiles_[i].mesh = b.upload(device);
            tiles_[i].version = v;
            if (!--most) next_ = i + 1;
        }
    }
    void draw(Renderer3D& r, float3 corner) const { for (const auto& t : tiles_) if (t.mesh.indexCount) r.drawMesh(t.mesh, mat4::translate(corner), {1, 1, 1, 1}, 0, .12f); }
    void destroy(gfx::Device& device) { for (auto& t : tiles_) dropMesh(device, t.mesh); tiles_.clear(); next_ = 0; }

private:
    struct Tile { Mesh mesh; uint32_t version = 0; };
    std::vector<Tile> tiles_;
    size_t next_ = 0;
};

} // namespace aiverse::render
