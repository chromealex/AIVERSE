// Calls of cave_seam.fdg for engine/world/TerraWeaveCaverns*.h: chunks of caves that meet, welding and levels of detail.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsLodWeld.h"
#include "engine/world/TerraWeaveCavernsMixedLodPlan.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace nemi::terraweave::caverns {
using fledge::detail::ThreadMemory;
using fledge::detail::items;

namespace {
void require(bool good, const char* what) { if (!good) throw std::invalid_argument(what); }

// Chunks as the lists that Fledge reads.
struct Lists {
    std::vector<CaveChunk> chunks;
    std::vector<float> looks;
    std::vector<int32_t> faces;
    void add(const CaveMesh& m, uint32_t resolution, int32_t spacingCm, uint64_t source = 1) {
        require(resolution && resolution <= 64 && spacingCm > 0 && m.indices.size() % 3 == 0, "Caverns seam audit settings");
        for (const uint32_t i : m.indices) require(i < m.vertices.size(), "Caverns seam mesh index");
        chunks.push_back({.x = m.key.x, .y = m.key.y, .z = m.key.z, .source = int64_t(source), .n = int32_t(resolution), .size = spacingCm,
                          .corners = int32_t(looks.size() / 6), .faces = int32_t(faces.size())});
        const auto* first = reinterpret_cast<const float*>(m.vertices.data());
        looks.insert(looks.end(), first, first + m.vertices.size() * 6);
        faces.insert(faces.end(), m.indices.begin(), m.indices.end());
    }
    template <class Fn, class... A> auto ask(const Fn& fn, A... more) {
        return fn(items(std::span(chunks)), items(std::span(looks)), items(std::span(faces)), more...);
    }
};

// One chunk that was cut: its number, new corners, triangles, then all of them.
const int32_t* takeCut(const int32_t* at, CaveMesh& mesh) {
    const size_t corners = size_t(at[1]), faces = size_t(at[2]) * 3, old = mesh.vertices.size();
    at += 3;
    mesh.vertices.resize(old + corners);
    std::copy_n(reinterpret_cast<const std::byte*>(at), corners * sizeof(MeshVertex), reinterpret_cast<std::byte*>(mesh.vertices.data() + old));
    at += corners * 6;
    mesh.indices.assign(at, at + faces);
    return at + faces;
}

// The axis along which `b` is next to `a`, and on which side.
std::pair<unsigned, int> stepBetween(ChunkKey3 a, ChunkKey3 b, const char* what) {
    const std::array<int64_t, 3> d{b.x - a.x, b.y - a.y, b.z - a.z};
    unsigned axis = 3;
    for (unsigned k = 0; k < 3; ++k) {
        if (!d[k]) continue;
        require(axis == 3 && (d[k] == 1 || d[k] == -1), what);
        axis = k;
    }
    require(axis < 3, what);
    return {axis, int(d[axis])};
}
} // namespace

CaveSeamAudit auditCaveSameLodSeam(const CaveMesh& a, const CaveMesh& b, uint32_t resolution, int32_t spacingCm, unsigned axis) {
    require(axis <= 2, "Caverns seam axis/settings");
    require(stepBetween(a.key, b.key, "Caverns seam chunks are not adjacent") == std::pair(axis, 1), "Caverns seam chunks are not adjacent");
    Lists lists;
    lists.add(a, resolution, spacingCm);
    lists.add(b, resolution, spacingCm);
    const ThreadMemory memory;
    const auto r = lists.ask(nemi_fdg_cave_compare, int32_t(axis));
    return {size_t(r.ptr[0]), size_t(r.ptr[1]), size_t(r.ptr[2]), size_t(r.ptr[3])};
}

CaveTransitionResult stitchCaveCollinearBoundary(const CaveMesh& coarse, uint32_t coarseResolution, int32_t coarseSpacingCm, const CaveMesh& fine,
                                                 uint32_t fineResolution, int32_t fineSpacingCm, unsigned axis) {
    require(axis <= 2 && int64_t(coarseResolution) * coarseSpacingCm == int64_t(fineResolution) * fineSpacingCm && coarseSpacingCm >= fineSpacingCm,
            "Caverns mixed LOD input");
    const auto [along, way] = stepBetween(coarse.key, fine.key, "Caverns mixed LOD adjacency");
    require(along == axis, "Caverns mixed LOD adjacency");
    Lists lists;
    lists.add(coarse, coarseResolution, coarseSpacingCm);
    lists.add(fine, fineResolution, fineSpacingCm);
    const ThreadMemory memory;
    const auto r = lists.ask(nemi_fdg_cave_cut, int32_t(axis), way > 0 ? 3 : 0);
    CaveTransitionResult out{coarse, 0, r.len > 0};
    if (r.len <= 4) return out;
    takeCut(r.ptr, out.coarseStitched);
    out.splitTriangles = size_t(r.ptr[3 + r.ptr[1] * 6 + r.ptr[2] * 3]);
    return out;
}

CaveFaceResolution resolveCaveFaceLod(const CaveFaceSpec& q) {
    require(q.first && q.second && q.firstResolution && q.secondResolution && q.firstResolution <= 64 && q.secondResolution <= 64 && q.firstSpacingCm > 0 &&
            q.secondSpacingCm > 0, "Caverns face spec");
    const int64_t span = int64_t(q.firstResolution) * q.firstSpacingCm;
    require(span == int64_t(q.secondResolution) * q.secondSpacingCm, "Caverns face spans differ");
    const auto [axis, way] = stepBetween(q.first->key, q.second->key, "Caverns face nonadjacent chunks");
    CaveFaceResolution out;
    out.axis = axis;
    out.firstMesh = *q.first;
    out.secondMesh = *q.second;
    out.commonSpacingCm = std::min(q.firstSpacingCm, q.secondSpacingCm);
    out.commonResolution = uint32_t(span / out.commonSpacingCm);
    Lists lists;
    if (way > 0) lists.add(*q.first, q.firstResolution, q.firstSpacingCm);
    lists.add(*q.second, q.secondResolution, q.secondSpacingCm);
    if (way < 0) lists.add(*q.first, q.firstResolution, q.firstSpacingCm);
    const ThreadMemory memory;
    const auto r = lists.ask(nemi_fdg_cave_fit);
    out.decision = CaveFaceDecision(r.ptr[5]);
    if (r.len > 8) takeCut(r.ptr + 8, (r.ptr[8] == 0) == (way > 0) ? out.firstMesh : out.secondMesh);
    return out;
}

CaveMixedLodPlan planCaveMixedLodVisual(const std::vector<CaveCertifiedChunk>& residents, size_t maxChunks) {
    require(maxChunks && maxChunks <= 8192 && residents.size() <= maxChunks, "Caverns visual LOD plan budget");
    CaveMixedLodPlan plan;
    for (const auto& c : residents) {
        require(c.sourceRevision && c.renderRevision && c.resolution && c.resolution <= 64 && c.spacingCm > 0 && c.spacingCm <= 10000,
                "Caverns visual LOD source");
        require(plan.visual.emplace(c.mesh.key, c).second, "Caverns duplicate visual LOD source");
    }
    Lists lists;
    std::vector<CaveCertifiedChunk*> all;
    for (auto& [key, c] : plan.visual) {
        for (const ChunkKey3 d : {ChunkKey3{1, 0, 0}, ChunkKey3{0, 1, 0}, ChunkKey3{0, 0, 1}}) {
            const auto next = plan.visual.find({key.x + d.x, key.y + d.y, key.z + d.z});
            require(next == plan.visual.end() || int64_t(c.resolution) * c.spacingCm == int64_t(next->second.resolution) * next->second.spacingCm,
                    "Caverns mixed LOD unequal chunk span");
        }
        lists.add(c.mesh, c.resolution, c.spacingCm, c.sourceRevision);
        all.push_back(&c);
    }
    const ThreadMemory memory;
    const auto r = lists.ask(nemi_fdg_cave_fit);
    const int32_t* at = r.ptr;
    plan.sourceConflict = at[0] != 0;
    const size_t faces = size_t(at[1]);
    at += 2;
    for (size_t i = 0; i < faces; ++i, at += 4) {
        const auto &a = *all[size_t(at[0])], &b = *all[size_t(at[1])];
        const int32_t size = std::min(a.spacingCm, b.spacingCm);
        plan.faces.push_back({{a.mesh.key, b.mesh.key}, unsigned(at[2]), CaveFaceDecision(at[3]), uint32_t(int64_t(a.resolution) * a.spacingCm / size), size});
    }
    for (const auto* c : all) {
        const int32_t size = *at++;
        if (size) plan.rebuild[c->mesh.key] = {c->mesh.key, uint32_t(int64_t(c->resolution) * c->spacingCm / size), size, c->sourceRevision, 0};
    }
    while (at < r.ptr + r.len) at = takeCut(at, all[size_t(at[0])]->mesh);
    return plan;
}

WeldResult weldCaveMesh(const CaveMesh& source) {
    require(source.indices.size() % 3 == 0, "Caverns weld triangle indices");
    static_assert(sizeof(MeshVertex) == 6 * sizeof(float));
    WeldResult out{source, 0, 0};
    const std::span looks(reinterpret_cast<float*>(out.mesh.vertices.data()), out.mesh.vertices.size() * 6);
    require(std::all_of(looks.begin(), looks.end(), [](float x) { return std::isfinite(x); }), "Caverns nonfinite mesh");
    for (const uint32_t i : source.indices) require(i < source.vertices.size(), "Caverns invalid weld index");
    const ThreadMemory memory;
    const auto r = nemi_fdg_cave_weld(items(looks), fledge::detail::view(out.mesh.indices));
    out.degenerates = size_t(r.ptr[0]);
    out.merged = source.vertices.size() - size_t(r.len - 1);
    out.mesh.vertices.resize(size_t(r.len - 1));
    out.mesh.indices.resize(source.indices.size() - out.degenerates * 3);
    return out;
}

CaveLodPlan planCaveSeamSafeLod(std::vector<CaveLodEntry> entries) {
    CaveLodPlan out{std::move(entries), 0};
    std::sort(out.entries.begin(), out.entries.end(), [](const auto& a, const auto& b) { return KeyLess{}(a.key, b.key); });
    std::vector<CaveChunk> chunks;
    int64_t span = 0;
    for (const auto& e : out.entries) {
        require(e.resolution && e.resolution <= 64 && e.spacingCm > 0, "Caverns LOD settings");
        const int64_t size = int64_t(e.resolution) * e.spacingCm;
        if (!span) span = size;
        require(size == span && (chunks.empty() || !(ChunkKey3{chunks.back().x, chunks.back().y, chunks.back().z} == e.key)), "Caverns inconsistent LOD chunk");
        auto& chunk = chunks.emplace_back();
        chunk.x = e.key.x;
        chunk.y = e.key.y;
        chunk.z = e.key.z;
        chunk.n = int32_t(e.resolution);
        chunk.size = e.spacingCm;
    }
    const ThreadMemory memory;
    const auto r = nemi_fdg_cave_finest(items(std::span(chunks)));
    for (size_t i = 0; i < out.entries.size(); ++i) {
        auto& e = out.entries[i];
        const int32_t size = r.ptr[i];
        require(span % size == 0 && span / size <= 64, "Caverns LOD resolution budget");
        out.promoted += e.spacingCm != size;
        e.spacingCm = size;
        e.resolution = uint32_t(span / size);
    }
    return out;
}

} // namespace nemi::terraweave::caverns
