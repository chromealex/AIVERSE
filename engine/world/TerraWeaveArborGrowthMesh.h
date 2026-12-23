// TerraWeave: meshes of grown trees (TerraWeaveArborGrowth.h) covered with sprigs (TerraWeaveLeafSprig.h).
// One skeleton feeds every level: near levels keep each sprig at its real size, far ones keep an even
// selection of the same sprigs and enlarge them, so the crown holds its outline and its gaps.
// Vertex colour: r,g,b how open the place is to the sky (1 outside, dark inside the crown), a how freely it
// moves in the wind (0 at the trunk, 1 at the tips). Presentation only, centimetres.
#pragma once
#include "engine/world/TerraWeaveArborGrownTree.h"
#include "engine/world/TerraWeaveArborMesh.h"
#include <cmath>

namespace aiverse::terraweave {

struct ArborSprigPlace {
    arbor_detail::V3 at{}, along{0, 1, 0}, face{0, 0, 1}, soft{0, 1, 0};
    float open = 1;      // light that reaches it
    float scale = 1;
    uint32_t variant = 0;
    int32_t owner = 0;   // structural branch of growthSkeleton()
    float fold = 0;      // Palm: how far the edges of the card hang below its middle, against its half width
};

struct GrownTierSettings {
    float thinnestCm = .35f;  // wood below this radius is left to the sprigs' own stems
    float drawnCm = 0;        // no wood is drawn thinner than this radius
    uint32_t sides = 12;      // around the trunk
    uint32_t stride = 1;      // every n-th ring
    uint32_t sprigs = 0;      // 0: all of them
    float sprigCm = 43;       // size of a card at scale 1
    uint32_t cells = 2;       // cells x cells pictures in the atlas
    uint32_t bends = 1;       // card segments along the stem
    uint32_t columns = 3;     // vertices across a folded card (Palm), 2 = flat
    float grow = .88f;        // how much of the lost area enlarged cards give back
    float thinnestShare = 1;  // the same limit as a share of the trunk's radius; the smaller one holds
};

// shoots: how many the plant has, 0 unknown; far levels of a small bush thin out in step with those of a tree.
inline GrownTierSettings grownTier(TreeLOD tier, float sprigCm, size_t shoots = 0) {
    GrownTierSettings s;
    s.sprigCm = sprigCm;
    if (tier == TreeLOD::High) { s.thinnestCm = 2.4f; s.sides = 9; s.stride = 3; s.sprigs = 5600; }
    if (tier == TreeLOD::Medium) { s.thinnestCm = 3.6f; s.sides = 5; s.stride = 5; s.sprigs = 1500; }
    if (tier == TreeLOD::Low || tier == TreeLOD::Impostor) { s.thinnestCm = 8.f; s.sides = 3; s.stride = 9; s.sprigs = 180; s.columns = 2; s.thinnestShare = .2f; s.grow = .95f; }
    if (shoots && tier != TreeLOD::High) s.sprigs = std::max(24u, std::min(s.sprigs, uint32_t(shoots * (tier == TreeLOD::Medium ? 40 : 15) / 100)));
    return s;
}
// Vertices of one card: every card of a mesh has as many.
inline uint32_t sprigCardColumns(const GrownTierSettings& s, ArborCrown crown) { return crown == ArborCrown::Palm ? s.columns : 2; }
// Wood alone, for a tree that has shed its leaves.
inline GrownTierSettings bareTier(TreeLOD tier, float trunkCm) {
    GrownTierSettings s = grownTier(tier, 0);
    s.thinnestCm = trunkCm * (tier == TreeLOD::High ? .022f : tier == TreeLOD::Medium ? .045f : .10f);
    s.drawnCm = trunkCm * (tier == TreeLOD::High ? .028f : tier == TreeLOD::Medium ? .06f : .14f);
    return s;
}

namespace grown_detail {
using namespace arbor_detail;
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 flat(V3 v, V3 n) { return normalize(v - n * dot(v, n)); }
inline float unit(uint64_t h, uint32_t k) { return float(detail::mix64(h + uint64_t(k) * 0x9e3779b97f4a7c15ULL) >> 40) * (1.f / 16777216.f); }
inline V3 at(const ArborGrowth& g, int32_t i) { const auto& n = g.nodes[size_t(i)]; return {n.x * .1f, n.y * .1f, n.z * .1f}; }
inline float radius(const ArborGrowth& g, int32_t i) { return float(g.nodes[size_t(i)].radiusUm) * .0001f; }
inline uint32_t rgba(float open, float sway) {
    const auto b = [](float v) { return uint32_t(std::clamp(v * 255.f + .5f, 0.f, 255.f)); };
    return b(open) * 0x010101u | b(sway) << 24;
}
} // namespace grown_detail

namespace grown_detail {
inline constexpr float kFrondPieceCm = 110; // LeafSprig "palm" at scale 1
// Leaves of a palm: overlapping pieces along every frond, narrow at the bare stalk and at the tip.
inline std::vector<ArborSprigPlace> frondSprigs(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, uint32_t variants) {
    std::vector<ArborSprigPlace> out;
    for (size_t c = 1; c < g.chains.size(); ++c) {
        const auto& chain = g.chains[c];
        std::vector<V3> path; std::vector<float> run{0};
        for (size_t k = 1; k < chain.size(); ++k) { path.push_back(at(g, chain[k])); if (k > 1) run.push_back(run.back() + length(path.back() - path[path.size() - 2])); }
        if (path.size() < 3) continue;
        const float total = run.back(), bare = .17f * total;
        const auto on = [&](float s) { size_t i = 0; while (i + 2 < path.size() && run[i + 1] < s) ++i; return path[i] + (path[i + 1] - path[i]) * ((s - run[i]) / (run[i + 1] - run[i])); };
        const uint64_t h = detail::mix64(g.seed ^ uint64_t(c) * 0x9e3779b97f4a7c15ULL);
        const float roll = (unit(h, 1) - .5f) * .7f, twist = (unit(h, 2) - .5f) * 1.1f, hang = .22f + .38f * unit(h, 3);
        const V3 start = normalize(V3{path.back().x - path[0].x, 0, path.back().z - path[0].z}), across = normalize(cross(start, V3{0, 1, 0}));
        uint32_t piece = 0;
        for (float s = bare; s < total - .04f * total; ++piece) {
            const float t = (s - bare) / (total - bare), wide = std::min({1.f, .62f + 1.6f * t, .40f + 1.15f * (1 - t)});
            const float size = float(g.form.twigCm) * wide * (.94f + .12f * unit(h, 9 + piece));
            ArborSprigPlace q; q.at = on(s); q.along = normalize(on(std::min(total, s + size * .62f)) - q.at);
            const float turn = roll + twist * t;
            q.face = flat(normalize(cross(across, q.along)) * std::cos(turn) + across * std::sin(turn), q.along);
            if (dot(q.face, cross(across, q.along)) < 0 && std::abs(turn) < 1.5f) q.face = q.face * -1.f;
            q.scale = size / kFrondPieceCm; q.fold = hang; q.variant = uint32_t(detail::mix64(h + piece) % std::max(1u, variants)); q.owner = chainOwner.empty() ? 0 : chainOwner[c];
            q.soft = q.face;
            out.push_back(q);
            s += size * .60f;
        }
    }
    return out;
}
} // namespace grown_detail

// Where leaves sit: along the thin outer wood, one sprig at every tip.
inline std::vector<ArborSprigPlace> growthSprigs(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, uint32_t variants = 4) {
    using namespace grown_detail;
    std::vector<ArborSprigPlace> out;
    const float H = float(g.form.heightCm), R = float(g.form.crownRadiusCm);
    const float base = H * float(g.form.crownBasePermille) * .001f;
    const V3 centre{0, (H + base) * .5f, 0};
    const bool flatCrown = g.form.crown == ArborCrown::Umbrella, whorled = g.form.crown == ArborCrown::Whorled;
    if (g.form.crown == ArborCrown::Palm) out = frondSprigs(g, chainOwner, variants);
    else for (size_t i = 1; i < g.nodes.size(); ++i) {
        const auto& n = g.nodes[i];
        if (n.load > (whorled ? 14 : 2) || n.parent < 0 || n.y < 0) continue;
        const uint64_t h = detail::mix64(g.seed ^ uint64_t(i) * 0x9e3779b97f4a7c15ULL);
        if (!whorled && n.load > 1 && n.children > 1) continue;
        ArborSprigPlace s;
        s.at = at(g, int32_t(i));
        const V3 dir = normalize(s.at - at(g, n.parent));
        const V3 away = s.at - centre;
        const V3 outward = normalize(V3{away.x / R, away.y / std::max(1.f, (H - base) * .5f) * (flatCrown ? 2.f : 1.f), away.z / R});
        const V3 loose{unit(h, 1) - .5f, unit(h, 2) - .5f, unit(h, 3) - .5f};
        const float hand = (i + g.chains[size_t(n.chain)].size()) % 2 ? -1.f : 1.f;
        const V3 across = normalize(cross(dir, V3{0, 1, 0}));
        s.along = normalize(dir + across * (n.children ? hand * .9f : 0.f) + loose * .7f + outward * .25f);
        s.face = whorled ? normalize(V3{0, 1, 0} + loose * .7f + outward * .15f) : normalize(V3{0, flatCrown ? 1.1f : .62f, 0} + outward * .6f + loose * 1.1f);
        s.face = flat(s.face, s.along);
        s.soft = normalize(s.face * .5f + outward * .7f + V3{0, .2f, 0});
        s.scale = (whorled ? 1.15f : .85f) + .3f * unit(h, 5);
        s.variant = uint32_t(unit(h, 6) * float(variants)) % std::max(1u, variants);
        s.owner = chainOwner.empty() ? 0 : chainOwner[size_t(n.chain)];
        out.push_back(s);
    }
    // Light: sprigs in a coarse grid, attenuated towards the sky and outwards.
    if (out.empty()) return out;
    const float cell = std::max(8.f, R / 14);
    const int nx = int(2 * R * 1.5f / cell) + 3, ny = int(H * 1.2f / cell) + 3;
    std::vector<float> dense(size_t(nx) * ny * nx);
    const auto index = [&](V3 p) -> int64_t {
        const int x = int(p.x / cell + nx * .5f), y = int(p.y / cell + 1), z = int(p.z / cell + nx * .5f);
        return x < 0 || y < 0 || z < 0 || x >= nx || y >= ny || z >= nx ? -1 : (int64_t(z) * ny + y) * nx + x;
    };
    for (const auto& s : out) if (const auto k = index(s.at); k >= 0) dense[size_t(k)] += 1;
    std::vector<float> filled; for (float v : dense) if (v > 0) filled.push_back(v);
    std::nth_element(filled.begin(), filled.begin() + std::ptrdiff_t(filled.size() / 2), filled.end());
    const float usual = std::max(1.f, filled[filled.size() / 2]);
    const V3 rays[] = {{0, 1, 0}, {.7f, .7f, 0}, {-.7f, .7f, 0}, {0, .7f, .7f}, {0, .7f, -.7f}, {.95f, .2f, .3f}, {-.95f, .2f, -.3f}, {.3f, .2f, -.95f}, {-.3f, .2f, .95f}, {0, -1, 0}};
    const float weight[] = {.2f, .13f, .13f, .13f, .13f, .06f, .06f, .06f, .06f, .04f};
    for (auto& s : out) {
        float light = 0;
        for (int r = 0; r < 10; ++r) {
            float depth = 0;
            for (int k = 1; k < 14; ++k) { const auto q = index(s.at + rays[r] * (cell * (float(k) - .3f))); if (q < 0) break; depth += dense[size_t(q)] / usual; }
            light += weight[r] * std::exp(-depth * .42f);
        }
        s.open = std::clamp(.14f + 1.05f * std::pow(light, .62f), 0.f, 1.f);
    }
    return out;
}

// An even selection. Of every run the best lit sprig stays: it is the one that was seen. It grows towards its
// stem, not outwards, so the crown keeps its outline;
// a cone (height and foot radius given) has less room for a card the nearer it is to the top.
inline std::vector<ArborSprigPlace> thinSprigs(const std::vector<ArborSprigPlace>& all, uint32_t count, float grow, float sprigCm, float coneCm = 0, float coneRadiusCm = 0) {
    if (!count || all.size() <= count) return all;
    // Order along a space-filling curve, then every n-th.
    std::vector<std::pair<uint64_t, uint32_t>> order;
    for (size_t i = 0; i < all.size(); ++i) {
        uint64_t key = 0; const uint32_t q[3] = {uint32_t(all[i].at.x + 8192), uint32_t(all[i].at.y + 512), uint32_t(all[i].at.z + 8192)};
        for (int b = 14; b >= 0; --b) for (uint32_t v : q) key = key << 1 | ((v >> b) & 1);
        order.push_back({key, uint32_t(i)});
    }
    std::sort(order.begin(), order.end());
    std::vector<ArborSprigPlace> out; out.reserve(count);
    const float scale = 1 + (std::sqrt(float(all.size()) / float(count)) - 1) * grow;
    for (uint32_t k = 0; k < count; ++k) {
        const size_t first = size_t(uint64_t(k) * all.size() / count), last = size_t(uint64_t(k + 1) * all.size() / count);
        uint32_t best = order[first].second;
        float light = 0;
        for (size_t i = first; i < last; ++i) { light += all[order[i].second].open; if (all[order[i].second].open > all[best].open) best = order[i].second; }
        auto q = all[best];
        q.open = q.open * .22f + light / float(last - first) * .78f; // one card stands in for the shaded ones too
        const float room = (1.45f * coneRadiusCm * std::max(0.f, 1 - q.at.y / coneCm) + 130) / (sprigCm * q.scale);
        const float own = coneCm > 0 ? std::clamp(room, 1.f, std::max(1.f, scale)) : scale;
        q.at = q.at - q.along * (sprigCm * q.scale * (own - 1));
        q.scale *= own;
        out.push_back(q);
    }
    return out;
}

inline void appendGrownWood(ArborMesh& out, const ArborGrowth& g, const std::vector<int32_t>& chainOwner, const GrownTierSettings& s) {
    using namespace grown_detail;
    const float H = float(g.form.heightCm), R = float(g.form.crownRadiusCm), trunk = float(g.form.trunkRadiusCm);
    const bool stems = g.form.crown == ArborCrown::Bush, palm = g.form.crown == ArborCrown::Palm;
    const uint32_t roots = 5 + uint32_t(detail::mix64(g.seed) % 3);
    const float phase = 6.2831853f * unit(g.seed, 11);
    for (size_t ci = 0; ci < (palm ? 1 : g.chains.size()); ++ci) {
        const auto& chain = g.chains[ci];
        std::vector<V3> p; std::vector<float> r;
        for (size_t k = 0; k < chain.size(); ++k) {
            const float own = radius(g, chain[k]);
            if (k > 1 && own < s.thinnestCm) break;
            if (k <= 1 && radius(g, chain[std::min<size_t>(1, chain.size() - 1)]) < s.thinnestCm) break;
            p.push_back(at(g, chain[k])); r.push_back(std::max(own, s.drawnCm));
        }
        if (p.size() < 2) continue;
        if (ci) r[0] = std::min(r[0] * .92f, r[1] * 1.25f); // the collar where a branch leaves its parent
        for (int pass = 0; pass < 2; ++pass) for (size_t k = 1; k + 1 < p.size(); ++k) { p[k] = p[k] * .5f + (p[k - 1] + p[k + 1]) * .25f; r[k] = r[k] * .5f + (r[k - 1] + r[k + 1]) * .25f; }
        // Extra rings where the foot widens.
        if (!ci && !stems && s.stride < 4) {
            std::vector<V3> q; std::vector<float> w;
            for (size_t k = 0; k < p.size(); ++k) {
                q.push_back(p[k]); w.push_back(r[k]);
                if (k + 1 < p.size() && p[k].y < trunk * 5) for (int j = 1; j < 4; ++j) { q.push_back(p[k] + (p[k + 1] - p[k]) * (j * .25f)); w.push_back(r[k] + (r[k + 1] - r[k]) * j * .25f); }
            }
            p.swap(q); r.swap(w);
        }
        std::vector<size_t> keep;
        for (size_t k = 0; k < p.size(); ++k) if (k % s.stride == 0 || k + 1 == p.size() || (!ci && p[k].y < trunk * 3 && k % 2 == 0)) keep.push_back(k);
        const uint32_t sides = std::clamp<uint32_t>(uint32_t(std::lround(float(s.sides) * (ci ? 1.f : 1.6f) * std::sqrt(r[1] / trunk))), 3, ci ? s.sides : s.sides * 2);
        const uint32_t base = uint32_t(out.vertices.size()), w = sides + 1;
        const float turns = std::max(1.f, std::round(6.2831853f * r[1] / 120.f * (r[1] < 6 ? 2.5f : 1.f)));
        V3 x{}; float along = 100.f * unit(g.seed, uint32_t(ci) + 50);
        for (size_t q = 0; q < keep.size(); ++q) {
            const size_t k = keep[q];
            const V3 d = normalize(p[keep[std::min(q + 1, keep.size() - 1)]] - p[keep[q ? q - 1 : 0]]);
            x = q ? flat(x, d) : normalize(cross(d, std::abs(d.x) < .8f ? V3{1, 0, 0} : V3{0, 0, 1}));
            const V3 y = cross(d, x);
            if (q) along += length(p[k] - p[keep[q - 1]]);
            const float foot = !ci && !stems ? std::exp(-std::max(0.f, p[k].y) / (trunk * 1.5f)) : 0.f;
            const V3 off{p[k].x / R, (p[k].y - H * .55f) / (H * .45f), p[k].z / R};
            const float inside = std::clamp(length(off), 0.f, 1.f);
            const float open = p[k].y < H * float(g.form.crownBasePermille) * .001f ? .80f - .25f * foot : .34f + .5f * inside * inside;
            const float bend = std::clamp(p[k].y / H, 0.f, 1.f), sway = std::clamp(.35f * bend * bend + .45f * std::clamp(1 - r[k] / (trunk * .12f), 0.f, 1.f), 0.f, 1.f);
            for (uint32_t a = 0; a <= sides; ++a) {
                const float t = 6.2831853f * float(a % sides) / float(sides);
                float lobes = 0;
                if (foot > .02f && !palm) for (uint32_t j = 0; j < roots; ++j)
                    lobes += (.6f + .8f * unit(g.seed, 20 + j)) * std::pow(std::max(0.f, std::cos((t - phase - 6.2831853f * (float(j) + .4f * unit(g.seed, 30 + j)) / float(roots)) * .5f)), 40.f);
                const float ridge = r[k] > 6 ? .035f * std::sin(3 * t + phase + p[k].y * .010f) + .025f * std::sin(5 * t + 1.7f * phase - p[k].y * .017f) : 0.f;
                const float rr = r[k] * (1 + ridge + (palm ? .55f : .22f) * foot + 1.15f * foot * foot * lobes);
                const V3 n = x * std::cos(t) + y * std::sin(t);
                ArborVertex v; const V3 pos = p[k] + n * rr - V3{0, foot * trunk * .12f * lobes, 0};
                v.x = pos.x; v.y = pos.y; v.z = pos.z;
                v.u = float(a) / float(sides) * turns; v.v = along / 120.f * (r[1] < 6 ? 2.5f : 1.f);
                v.material = 0; v.owner = chainOwner[ci]; v.color = rgba(open, sway);
                out.vertices.push_back(v);
            }
        }
        const size_t first = out.indices.size();
        for (uint32_t i = 0; i + 1 < keep.size(); ++i) for (uint32_t a = 0; a < sides; ++a) {
            const uint32_t q = base + i * w + a;
            addTriangle(out, q, q + 1, q + w); addTriangle(out, q + 1, q + w + 1, q + w);
        }
        std::vector<V3> normals(out.vertices.size() - base);
        const auto pos = [&](uint32_t i) { const auto& v = out.vertices[i]; return V3{v.x, v.y, v.z}; };
        for (size_t i = first; i < out.indices.size(); i += 3) {
            const V3 n = cross(pos(out.indices[i + 1]) - pos(out.indices[i]), pos(out.indices[i + 2]) - pos(out.indices[i]));
            for (int k = 0; k < 3; ++k) normals[out.indices[i + size_t(k)] - base] = normals[out.indices[i + size_t(k)] - base] + n;
        }
        for (size_t i = 0; i < keep.size(); ++i) { const V3 seam = normals[i * w] + normals[i * w + sides]; normals[i * w] = normals[i * w + sides] = seam; }
        for (size_t i = 0; i < normals.size(); ++i) { const V3 n = normalize(normals[i]); auto& v = out.vertices[base + i]; v.nx = n.x; v.ny = n.y; v.nz = n.z; }
    }
}

// Leaf stalks and fruit of a palm. They are leaf tissue: their pictures are the stalk in the middle of the sprig.
inline void appendFrondStalks(ArborMesh& out, const ArborGrowth& g, const std::vector<int32_t>& chainOwner, const GrownTierSettings& s) {
    using namespace grown_detail;
    const float H = float(g.form.heightCm), step = 1.f / float(std::max(1u, s.cells));
    const float half = .30f / kFrondPieceCm * step; // of the stalk's own picture
    const auto put = [&](V3 p, V3 n, float u, float v, float open, float sway, int32_t owner) {
        ArborVertex q; q.x = p.x; q.y = p.y; q.z = p.z; q.nx = n.x; q.ny = n.y; q.nz = n.z;
        q.u = step * .5f + half * u; q.v = step * (.93f - .30f * v); q.material = 1; q.owner = owner; q.color = rgba(open, sway); out.vertices.push_back(q); };
    const uint32_t sides = std::max(3u, s.sides * 2 / 3);
    for (size_t c = 1; c < g.chains.size(); ++c) {
        const auto& chain = g.chains[c];
        std::vector<uint32_t> keep; for (uint32_t k = 1; k < chain.size(); ++k) if ((k - 1) % std::max(1u, s.stride / 2) == 0 || k + 1 == chain.size()) keep.push_back(k);
        if (s.stride > 5 && keep.size() > 2) keep.resize(2); // far away only the bare foot, the sprigs show the rest
        if (keep.size() < 2) continue;
        const uint32_t base = uint32_t(out.vertices.size()); V3 x{};
        for (size_t i = 0; i < keep.size(); ++i) {
            const V3 p = at(g, chain[keep[i]]), d = normalize(at(g, chain[keep[std::min(i + 1, keep.size() - 1)]]) - at(g, chain[keep[i ? i - 1 : 0]]));
            x = i ? flat(x, d) : normalize(cross(d, V3{0, 1, 0}));
            const V3 y = cross(x, d); const float t = float(keep[i] - 1) / float(chain.size() - 2), r = std::max(s.drawnCm, radius(g, chain[keep[i]]));
            for (uint32_t a = 0; a <= sides; ++a) {
                const float w = 6.2831853f * float(a % sides) / float(sides); const V3 n = normalize(x * std::cos(w) + y * std::sin(w));
                // Wide and hollow above where it clasps the trunk.
                put(p + x * (std::cos(w) * r * (1 + .5f * std::max(0.f, 1 - t * 6))) + y * (std::sin(w) * r * .8f), n, std::cos(w), t, .42f + .5f * t, .35f * std::clamp(p.y / H, 0.f, 1.f) + .6f * t, chainOwner[c]);
            }
        }
        for (uint32_t i = 0; i + 1 < keep.size(); ++i) for (uint32_t a = 0; a < sides; ++a) { const uint32_t q = base + i * (sides + 1) + a; addTriangle(out, q, q + sides + 1, q + 1); addTriangle(out, q + 1, q + sides + 1, q + sides + 2); }
    }
    if (s.sprigCm <= 0 || s.stride > 5) return;
    // Nuts hang in the axils of the older fronds.
    const uint32_t count = 5 + uint32_t(unit(g.seed, 71) * 8), rings = s.stride > 3 ? 3 : 6, around = s.stride > 3 ? 5 : 9;
    const V3 heart = at(g, g.chains[0][g.chains[0].size() - std::min<size_t>(9, g.chains[0].size())]); const float trunk = float(g.form.trunkRadiusCm);
    for (uint32_t i = 0; i < count; ++i) {
        const float turn = 6.2831853f * (float(i / 4) * .37f + .055f * float(i % 4) + unit(g.seed, 72)), r = trunk * (.62f + .12f * unit(g.seed, 80 + i));
        const V3 away{std::cos(turn), 0, std::sin(turn)}, centre = heart + away * (trunk * .75f + r * (.75f + .5f * float(i % 2))) - V3{0, trunk * (.5f + .55f * float(i % 4) * .8f + .4f * unit(g.seed, 100 + i)), 0};
        const uint32_t base = uint32_t(out.vertices.size());
        for (uint32_t a = 0; a <= rings; ++a) for (uint32_t b = 0; b <= around; ++b) {
            const float th = 3.14159265f * float(a) / float(rings), ph = 6.2831853f * float(b % around) / float(around);
            const V3 n{std::sin(th) * std::cos(ph), std::cos(th), std::sin(th) * std::sin(ph)};
            put(centre + V3{n.x * r, n.y * r * (1.12f + (n.y > 0 ? .12f : 0.f)), n.z * r}, n, std::cos(ph), float(a) / float(rings), .45f + .2f * n.y, .12f, 0);
        }
        for (uint32_t a = 0; a < rings; ++a) for (uint32_t b = 0; b < around; ++b) { const uint32_t q = base + a * (around + 1) + b; addTriangle(out, q, q + 1, q + around + 1); addTriangle(out, q + 1, q + around + 2, q + around + 1); }
    }
}

// Cards: atlas picture `variant` in a cells x cells grid, stem at the bottom edge of the cell.
inline void appendSprigCards(ArborMesh& out, const std::vector<ArborSprigPlace>& sprigs, const GrownTierSettings& s, uint32_t columns = 2) {
    using namespace grown_detail;
    const float inset = .004f, step = 1.f / float(std::max(1u, s.cells));
    for (size_t i = 0; i < sprigs.size(); ++i) {
        const auto& q = sprigs[i];
        const float size = s.sprigCm * q.scale;
        const uint32_t variant = q.variant % (s.cells * s.cells);
        const float u0 = float(variant % s.cells) * step, v0 = float(variant / s.cells) * step;
        const bool mirror = detail::mix64(uint64_t(i) * 31 + variant) & 1;
        const V3 across = normalize(cross(q.along, q.face));
        const uint32_t base = uint32_t(out.vertices.size());
        const float sag = q.fold > 0 ? .05f : .16f;
        for (uint32_t k = 0; k <= s.bends; ++k) {
            const float t = float(k) / float(s.bends);
            const V3 mid = q.at + q.along * (size * (t - .02f)) + V3{0, -sag * size * t * t * (s.bends > 1 ? 1.f : .3f), 0};
            for (uint32_t c = 0; c < columns; ++c) {
                const float side = 2 * float(c) / float(columns - 1) - 1;
                const V3 p = mid + across * (side * size * .5f) - q.face * (q.fold * size * .5f * (columns > 2 ? std::abs(side) : .5f));
                const V3 n = normalize(q.soft + across * (side * (q.fold > 0 ? q.fold : .28f)) + q.along * (.3f * (t - .5f)));
                ArborVertex v; v.x = p.x; v.y = p.y; v.z = p.z; v.nx = n.x; v.ny = n.y; v.nz = n.z;
                const float su = .5f + (mirror ? -.5f : .5f) * side;
                v.u = u0 + inset + (step - 2 * inset) * su; v.v = v0 + step - inset - (step - 2 * inset) * t;
                v.material = 1; v.owner = q.owner; v.color = rgba(q.open * (.93f + .07f * t), .55f + .45f * t);
                out.vertices.push_back(v);
            }
        }
        for (uint32_t k = 0; k < s.bends; ++k) for (uint32_t c = 0; c + 1 < columns; ++c) { const uint32_t a = base + columns * k + c; addTriangle(out, a, a + 1, a + columns + 1); addTriangle(out, a, a + columns + 1, a + columns); }
    }
}

// Cards first among the leaf vertices, the stalks of a palm after them.
inline ArborMesh buildGrownMesh(const ArborGrowth& g, const std::vector<int32_t>& chainOwner, const std::vector<ArborSprigPlace>& sprigs, GrownTierSettings s) {
    ArborMesh out;
    s.thinnestCm = std::min(s.thinnestCm, float(g.form.trunkRadiusCm) * s.thinnestShare); // limbs of a slender tree must reach its crown
    appendGrownWood(out, g, chainOwner, s);
    if (g.form.crown == ArborCrown::Palm) { // every piece of every frond at all distances: they are few
        appendSprigCards(out, sprigs, s, sprigCardColumns(s, g.form.crown));
        appendFrondStalks(out, g, chainOwner, s);
        return out;
    }
    appendSprigCards(out, thinSprigs(sprigs, s.sprigs, s.grow, s.sprigCm, g.form.crown == ArborCrown::Whorled ? float(g.form.heightCm) : 0.f, float(g.form.crownRadiusCm)), s);
    return out;
}

} // namespace aiverse::terraweave
