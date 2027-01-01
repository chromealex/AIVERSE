// SHATTER D6: shard geometry for presentation (engine/fledge/splinters.fdg). Exact convex polyhedra of runtime split pieces (the same sites and
// cells as the D5 split, Split.h) with interior faces marked, flat normals and planar UVs, plus convex shapes of
// authored chunks (a box, or the planes of a convex mesh such as a modeling fracture piece).
//
// Units: metres, double precision. Sites of a split chunk map from grid units u (0..G*32) to lo + u / (G*32) * extent
// per axis; the split's anisotropic metric (weight = 256 * extent / max extent) is the Euclidean metric in metres up to
// the integer rounding of the weights, so the bisector planes of the world-space sites give the cells. The
// simulation keeps integer piece boxes (sample bounding boxes); these meshes are what a renderer draws for them.
//
// GPU-TWIN: exempt — presentation geometry, built once per split event (rare) and never read by the simulation.
#pragma once
#include "engine/destruction/Destruction.h"
#include <functional>
#include <map>
#include <optional>

namespace nemi::destruction {

using ShardVec = std::array<double, 3>;
struct ShardFace {
    std::vector<ShardVec> loop;  // convex polygon, any winding
    ShardVec normal{};           // outward unit normal
    bool interior = false;       // a fracture surface (cut by a cell plane), not the original outside
};
struct ConvexShape {
    std::vector<ShardFace> faces;
    bool valid() const { return faces.size() >= 4; }
};
struct ShardMesh {
    std::vector<float> positions, normals, uvs;  // 3, 3 and 2 floats per vertex
    std::vector<std::uint32_t> exterior, interior;  // triangles (counter-clockwise seen from outside)
};

namespace shard_detail {
inline double toMetres(Real v) { return v.toDouble(); }
// A solid as the list of numbers that the functions take, and back (engine/fledge/Rubble.h).
inline std::vector<double> packed(const ConvexShape& s) {
    std::vector<double> out{double(s.faces.size())};
    for (const auto& f : s.faces) {
        out.insert(out.end(), {double(f.loop.size()), f.interior ? 1.0 : 0.0, f.normal[0], f.normal[1], f.normal[2]});
        for (const auto& p : f.loop) out.insert(out.end(), p.begin(), p.end());
    }
    return out;
}
inline ConvexShape unpacked(const std::vector<double>& from, std::size_t& at) {
    ConvexShape s;
    s.faces.resize(std::size_t(from[at++]));
    for (auto& f : s.faces) {
        f.loop.resize(std::size_t(from[at]));
        f.interior = from[at + 1] != 0;
        f.normal = {from[at + 2], from[at + 3], from[at + 4]};
        at += 5;
        for (auto& p : f.loop) {
            p = {from[at], from[at + 1], from[at + 2]};
            at += 3;
        }
    }
    return s;
}
inline ConvexShape unpacked(const std::vector<double>& from) {
    std::size_t at = 0;
    return unpacked(from, at);
}
}  // namespace shard_detail

inline ConvexShape boxShape(const ShardVec& lo, const ShardVec& hi) { return shard_detail::unpacked(fledge::solidBox(lo, hi)); }
inline ConvexShape boxShape(const world::Bounds& b) {
    using shard_detail::toMetres;
    return boxShape({toMetres(b.min.x), toMetres(b.min.y), toMetres(b.min.z)}, {toMetres(b.max.x), toMetres(b.max.y), toMetres(b.max.z)});
}

// Keep the part with dot(n, p) <= d; the new cap face gets `interior`. Returns false when nothing solid is left.
inline bool clipShape(ConvexShape& s, const ShardVec& n, double d, bool interior) {
    s = shard_detail::unpacked(fledge::clipSolid(shard_detail::packed(s), n, d, interior));
    return s.valid();
}

// Convex shape from a mesh assumed convex (a modeling fracture piece of a convex node): the intersection of its
// triangle planes. Faces stay exterior; for a concave mesh this is its convex hull (an approximation).
inline ConvexShape shapeFromMesh(const std::vector<float>& positions, const std::vector<std::uint32_t>& indices) {
    return shard_detail::unpacked(fledge::solidFromMesh(positions, indices));
}

// Mark the faces of an authored piece that are not on the surface of the whole it was cut from as interior (the cut
// faces of a modeling fracture piece): a face is exterior when its plane matches a face plane of `whole`.
inline void markCutFaces(ConvexShape& piece, const ConvexShape& whole, double tolerance = 1e-4) {
    piece = shard_detail::unpacked(fledge::markSolidCuts(shard_detail::packed(piece), shard_detail::packed(whole), tolerance));
}

// Voronoi cells of `parent` around world-space sites (cell k keeps the points nearer to site k).
inline std::vector<ConvexShape> voronoiShards(const ConvexShape& parent, const std::vector<ShardVec>& sites) {
    static_assert(sizeof(ShardVec) == 24);
    const auto numbers = fledge::solidCells(shard_detail::packed(parent), {reinterpret_cast<const double*>(sites.data()), sites.size() * 3});
    std::vector<ConvexShape> cells;
    for (std::size_t at = 0; at < numbers.size();) cells.push_back(shard_detail::unpacked(numbers, at));
    return cells;
}

// World-space sites of a split chunk (SplitRecord on the parent, its box at the split).
inline std::vector<ShardVec> splitSitesWorld(const SplitRecord& r, const world::Bounds& box) {
    using shard_detail::toMetres;
    const double lo[3] = {toMetres(box.min.x), toMetres(box.min.y), toMetres(box.min.z)};
    const double ext[3] = {toMetres(box.max.x) - lo[0], toMetres(box.max.y) - lo[1], toMetres(box.max.z) - lo[2]};
    const double span = double(r.grid) * 32;
    std::vector<ShardVec> out;
    for (const auto& s : splitSites(r.key, r.grid, r.pieces, r.focusRadius ? &r.focus : nullptr, r.focusRadius))
        out.push_back({lo[0] + s[0] / span * ext[0], lo[1] + s[1] / span * ext[1], lo[2] + s[2] / span * ext[2]});
    return out;
}

// Shapes of chunks in the authored (spawn) frame, cached. `authored` may give the shape of a chunk that was not made
// by a runtime split (for example the mesh of a modeling piece); otherwise its box is used.
class ShardShapes {
    std::map<std::uint64_t, ConvexShape> shapes_;
    std::map<std::uint64_t, std::vector<ConvexShape>> cells_;

public:
    std::function<std::optional<ConvexShape>(const World&, Entity)> authored;

    const ConvexShape& shape(const World& world, Entity chunk) {
        auto it = shapes_.find(chunk.packed());
        if (it != shapes_.end()) return it->second;
        ConvexShape s;
        const auto* c = world.tryGetConst<Chunk>(chunk);
        const auto* piece = world.tryGetConst<SplitPiece>(chunk);
        const auto* record = piece && world.alive(piece->parent) ? world.tryGetConst<SplitRecord>(piece->parent) : nullptr;
        if (piece && record) {
            auto cit = cells_.find(piece->parent.packed());
            if (cit == cells_.end()) {
                const auto& parentShape = shape(world, piece->parent);
                const auto* pc = world.tryGetConst<Chunk>(piece->parent);
                cit = cells_.emplace(piece->parent.packed(), voronoiShards(parentShape, splitSitesWorld(*record, pc->box))).first;
            }
            if (piece->cell < cit->second.size()) s = cit->second[piece->cell];
        }
        if (!s.valid() && authored)
            if (auto a = authored(world, chunk)) s = std::move(*a);
        if (!s.valid() && c) s = boxShape(c->box);
        return shapes_.emplace(chunk.packed(), std::move(s)).first->second;
    }
};

// Triangles of a shape with flat normals; UVs are planar (metres / uvScale) along the face's dominant axis.
inline ShardMesh shardMesh(const ConvexShape& s, double uvScale = 1) {
    ShardMesh m;
    std::size_t vertices = 0, triangles[2]{};
    for (const auto& f : s.faces) {
        if (f.loop.size() < 3) continue;
        vertices += f.loop.size();
        triangles[f.interior] += f.loop.size() - 2;
    }
    m.positions.resize(3 * vertices);
    m.normals.resize(3 * vertices);
    m.uvs.resize(2 * vertices);
    m.exterior.resize(3 * triangles[0]);
    m.interior.resize(3 * triangles[1]);
    fledge::solidMesh(shard_detail::packed(s), uvScale, m.positions, m.normals, m.uvs, m.exterior, m.interior);
    return m;
}

// Signed volume (m^3) of a shape, for checks.
inline double shapeVolume(const ConvexShape& s) { return fledge::solidVolume(shard_detail::packed(s)); }

// Pose of a debris body for presentation: world = pos + R * (p - origin), in metres; identity when not debris.
struct ShardPose {
    std::array<double, 9> rotation{1, 0, 0, 0, 1, 0, 0, 0, 1};
    ShardVec origin{}, position{};
    ShardVec apply(const ShardVec& p) const {
        const ShardVec d{p[0] - origin[0], p[1] - origin[1], p[2] - origin[2]};
        return {position[0] + rotation[0] * d[0] + rotation[1] * d[1] + rotation[2] * d[2],
                position[1] + rotation[3] * d[0] + rotation[4] * d[1] + rotation[5] * d[2],
                position[2] + rotation[6] * d[0] + rotation[7] * d[1] + rotation[8] * d[2]};
    }
    ShardVec rotate(const ShardVec& n) const {
        return {rotation[0] * n[0] + rotation[1] * n[1] + rotation[2] * n[2], rotation[3] * n[0] + rotation[4] * n[1] + rotation[5] * n[2],
                rotation[6] * n[0] + rotation[7] * n[1] + rotation[8] * n[2]};
    }
};
inline ShardPose chunkPose(const World& world, Entity chunk) {
    ShardPose p;
    const auto* piece = world.alive(chunk) ? world.tryGetConst<DebrisPiece>(chunk) : nullptr;
    const auto* body = piece && world.alive(piece->body) ? world.tryGetConst<DebrisBody>(piece->body) : nullptr;
    if (!body) return p;
    const auto m = debrisMatrix(body->rotation);
    for (int i = 0; i < 9; ++i) p.rotation[std::size_t(i)] = m[std::size_t(i)] / 16384.0;
    for (int a = 0; a < 3; ++a) {
        p.origin[std::size_t(a)] = body->origin[std::size_t(a)] / 256.0;
        p.position[std::size_t(a)] = body->state.pos[std::size_t(a)] / 256.0;
    }
    return p;
}

}  // namespace nemi::destruction
