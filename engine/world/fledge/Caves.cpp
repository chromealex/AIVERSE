// Calls of cave_field.fdg, cave_mesh.fdg and cave_index.fdg for engine/world/TerraWeaveCaverns*.h, which say what the numbers are.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsNavigationData.h"
#include <exception>

namespace nemi::terraweave::caverns {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::copiedAs;
using fledge::detail::items;

static_assert(sizeof(Entrance) == sizeof(CaveShaft) && offsetof(Entrance, surfaceYcm) == offsetof(CaveShaft, top) &&
              offsetof(Entrance, caveYcm) == offsetof(CaveShaft, floor) && offsetof(Entrance, radiusCm) == offsetof(CaveShaft, radius));
static_assert(sizeof(CaveSphereStamp) == sizeof(CaveBall) && offsetof(CaveSphereStamp, radiusCm) == offsetof(CaveBall, radius) &&
              offsetof(CaveSphereStamp, mode) == offsetof(CaveBall, fill) && uint8_t(CaveStampMode::Fill) == 1);

static CaveForm formOf(const Settings& s) {
    return {.seed = s.seed, .bottom = s.minYcm, .top = s.maxYcm, .cell = s.cellCm, .tunnel = s.tunnelRadiusCm, .chamber = s.chamberRadiusCm,
            .tunnels = int32_t(s.tunnelChance), .chambers = int32_t(s.chamberChance)};
}
template <class T> static fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }
static const std::vector<Entrance> kNoEntrances;
static const std::vector<CaveSphereStamp> kNoStamps;
static CavePoint pointOf(PointCm p) { return {p.x, p.y, p.z}; }

static int64_t fieldAt(const Settings& s, const std::vector<Entrance>& e, const std::vector<CaveSphereStamp>& b, std::span<const int32_t> index, PointCm p) {
    const SmallMemory memory;
    return nemi_fdg_cave_at(formOf(s), listOf(e), listOf(b), items(index), p.x, p.y, p.z);
}

bool isVoid(const Settings& s, PointCm p) {
    validate(s); validatePoint(p);
    const SmallMemory memory;
    return nemi_fdg_cave_empty(formOf(s), p.x, p.y, p.z);
}
int64_t caveFieldCmUnchecked(const Settings& s, PointCm p) { return fieldAt(s, kNoEntrances, kNoStamps, {}, p); }
int64_t combinedFieldCm(const Settings& s, const std::vector<Entrance>& entrances, PointCm p) { return fieldAt(s, entrances, kNoStamps, {}, p); }
int64_t caveSnapshotFieldCm(const CaveVolumeSnapshot& w, PointCm p) { return fieldAt(w.settings, w.entrances, w.stamps, {}, p); }
int64_t CaveSnapshotSpatialIndex::field(PointCm p) const { return fieldAt(source_->settings, source_->entrances, source_->stamps, index_, p); }

VolumeChunk generateChunk(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm) {
    validate(s);
    if (resolution == 0 || resolution > 128 || spacingCm <= 0 || spacingCm > 10000) throw std::invalid_argument("TerraWeave Caverns chunk settings");
    const int64_t span = int64_t(resolution) * spacingCm, maxKey = (kLimitCm - span) / span;
    if (key.x < -maxKey || key.x > maxKey || key.y < -maxKey || key.y > maxKey || key.z < -maxKey || key.z > maxKey)
        throw std::out_of_range("TerraWeave Caverns chunk extent");
    const ThreadMemory memory;
    return {key, resolution, spacingCm,
            copiedAs<uint8_t>(nemi_fdg_cave_cells(formOf(s), key.x * span, key.y * span, key.z * span, int32_t(resolution), spacingCm))};
}

// ---- meshes

static CaveMesh meshOf(ChunkKey3 key, const fl_arr_f32& list) {
    CaveMesh out;
    out.key = key;
    static_assert(sizeof(MeshVertex) == 6 * sizeof(float));
    const auto* first = reinterpret_cast<const MeshVertex*>(list.ptr);
    out.vertices.assign(first, first + list.len / 6);
    out.indices.resize(out.vertices.size());
    for (uint32_t i = 0; i < out.indices.size(); ++i) out.indices[i] = i;
    return out;
}
static CaveBlock blockOf(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm) {
    const PointCm o = caveMeshOrigin(s, key, resolution, spacingCm);
    return {.x = o.x, .y = o.y, .z = o.z, .n = int32_t(resolution), .size = spacingCm};
}
static CaveMesh meshOf(const Settings& s, const std::vector<Entrance>& e, const std::vector<CaveSphereStamp>& b, ChunkKey3 key, uint32_t resolution,
                       int32_t spacingCm, int32_t cap) {
    const CaveBlock block = blockOf(s, key, resolution, spacingCm);
    const ThreadMemory memory;
    return meshOf(key, nemi_fdg_cave_mesh(formOf(s), listOf(e), listOf(b), cap, block));
}
CaveMesh generateCaveMesh(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm) {
    return meshOf(s, kNoEntrances, kNoStamps, key, resolution, spacingCm, 0);
}
CaveMesh generateCaveMeshWithEntrances(const Settings& s, const std::vector<Entrance>& entrances, ChunkKey3 key, uint32_t resolution, int32_t spacingCm) {
    return meshOf(s, entrances, kNoStamps, key, resolution, spacingCm, 0);
}
CaveMesh generateCaveSnapshotMesh(const CaveVolumeSnapshot& w, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, int32_t previewCapCm) {
    return meshOf(w.settings, w.entrances, w.stamps, key, resolution, spacingCm, previewCapCm);
}

// A function that Fledge asks. What it throws goes on after the call.
template <class Fn> struct Asked {
    const Fn& fn;
    std::exception_ptr error{};
    template <class R, class... A> R operator()(R other, A... a) {
        if (error) return other;
        try { return fn(a...); } catch (...) { error = std::current_exception(); }
        return other;
    }
};
template <class Ask> int64_t askedAt(void* user, int64_t x, int64_t y, int64_t z) { return (*static_cast<Ask*>(user))(int64_t(0), PointCm{x, y, z}); }
CaveMesh generateCaveMeshSampled(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, const std::function<int64_t(PointCm)>& field) {
    const CaveBlock block = blockOf(s, key, resolution, spacingCm);
    const ThreadMemory memory;
    Asked asked{field};
    const auto list = nemi_fdg_cave_mesh_by(block, {askedAt<decltype(asked)>, &asked});
    if (asked.error) std::rethrow_exception(asked.error);
    return meshOf(key, list);
}
CaveMesh caveMeshFromEdges(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, std::span<const int32_t> edges,
                           std::span<const int32_t> triangles) {
    const CaveBlock block = blockOf(s, key, resolution, spacingCm);
    const ThreadMemory memory;
    return meshOf(key, nemi_fdg_cave_edges(formOf(s), block, items(edges), items(triangles)));
}
CaveMesh caveMeshFromEdges(const Settings& s, ChunkKey3 key, uint32_t resolution, int32_t spacingCm, const std::function<int64_t(PointCm)>& field,
                           std::span<const int32_t> edges, std::span<const int32_t> triangles) {
    const CaveBlock block = blockOf(s, key, resolution, spacingCm);
    const ThreadMemory memory;
    Asked asked{field};
    const auto list = nemi_fdg_cave_edges_by(block, {askedAt<decltype(asked)>, &asked}, items(edges), items(triangles));
    if (asked.error) std::rethrow_exception(asked.error);
    return meshOf(key, list);
}

std::vector<Entrance> generateEntrances(const Settings& caves, const EntranceSettings& e, SurfaceRectCm bounds,
                                        const std::function<int64_t(int64_t, int64_t)>& heightAt, const std::function<bool(int64_t, int64_t)>& excluded) {
    validate(caves); validateEntrances(e);
    if (bounds.maxX < bounds.minX || bounds.maxZ < bounds.minZ || bounds.minX < -kLimitCm || bounds.minZ < -kLimitCm || bounds.maxX > kLimitCm ||
        bounds.maxZ > kLimitCm)
        throw std::invalid_argument("TerraWeave Caverns entrance bounds");
    if (bounds.minX == bounds.maxX || bounds.minZ == bounds.maxZ || e.chancePermille == 0) return {};
    const int64_t nx = floorDiv(bounds.maxX - 1, e.spacingCm) - floorDiv(bounds.minX, e.spacingCm);
    const int64_t nz = floorDiv(bounds.maxZ - 1, e.spacingCm) - floorDiv(bounds.minZ, e.spacingCm);
    if (nx > 4096 || nz > 4096 || (nx + 1) * (nz + 1) > 4096) throw std::invalid_argument("TerraWeave Caverns entrance region too large");
    const ThreadMemory memory;
    struct Host { Asked<std::function<int64_t(int64_t, int64_t)>> height; Asked<std::function<bool(int64_t, int64_t)>> taken; } host{{heightAt}, {excluded}};
    const auto list = nemi_fdg_cave_shafts(formOf(caves), {.seed = e.seed, .spacing = e.spacingCm, .radius = e.radiusCm, .least = e.minDepthCm, .most = e.maxDepthCm,
        .step = e.depthStepCm, .chance = int32_t(e.chancePermille)}, bounds.minX, bounds.minZ, bounds.maxX, bounds.maxZ,
        {[](void* user, int64_t x, int64_t z) -> int64_t { return static_cast<Host*>(user)->height(int64_t(0), x, z); }, &host},
        {[](void* user, int64_t x, int64_t z) -> bool { auto& h = *static_cast<Host*>(user); return h.height.error || (h.taken.fn && h.taken(true, x, z)); }, &host});
    if (host.height.error) std::rethrow_exception(host.height.error);
    if (host.taken.error) std::rethrow_exception(host.taken.error);
    return copiedAs<Entrance>(list);
}

// ---- many edits, rays and bodies

void CaveSnapshotSpatialIndex::build() {
    const ThreadMemory memory;
    index_ = copiedAs<int32_t>(nemi_fdg_cave_index(listOf(source_->entrances), listOf(source_->stamps), config_.cellCm));
    stats_ = {source_->stamps.size(), source_->entrances.size(), size_t(index_[2]), index_.size() - size_t(index_[2]) - 4};
}
CaveSdfPointCandidates CaveSnapshotSpatialIndex::candidates(PointCm p) const {
    const SmallMemory memory;
    const auto count = [&](bool balls) { return size_t(nemi_fdg_cave_looked_at(int32_t(source_->entrances.size()), listOf(index_), p.x, p.y, p.z, balls)); };
    return {count(true), count(false)};
}

static std::optional<CaveRayHit> rayOf(const CaveVolumeSnapshot& w, std::span<const int32_t> index, CaveRayCm ray, int64_t most, int64_t step) {
    if (most < 1 || most > 100000 || step < 1 || step > 1000) throw std::invalid_argument("Caverns ray distance/step");
    validatePoint(ray.origin);
    constexpr int64_t q = 1LL << 20;
    const int64_t len2 = int64_t(ray.dxQ20) * ray.dxQ20 + int64_t(ray.dyQ20) * ray.dyQ20 + int64_t(ray.dzQ20) * ray.dzQ20;
    if (len2 < q * q - q * q / 128 || len2 > q * q + q * q / 128) throw std::invalid_argument("Caverns ray direction not normalized");
    const ThreadMemory memory;
    const int64_t t = nemi_fdg_cave_ray(formOf(w.settings), listOf(w.entrances), listOf(w.stamps), items(index), pointOf(ray.origin),
                                        {ray.dxQ20, ray.dyQ20, ray.dzQ20}, most, step);
    if (t < 0) return {};
    const PointCm p{ray.origin.x + int64_t(ray.dxQ20) * t / q, ray.origin.y + int64_t(ray.dyQ20) * t / q, ray.origin.z + int64_t(ray.dzQ20) * t / q};
    const bool inWorld = std::max({std::abs(p.x), std::abs(p.y), std::abs(p.z)}) <= kLimitCm;
    return CaveRayHit{p, t, inWorld && fieldAt(w.settings, w.entrances, w.stamps, index, p) > 0};
}
std::optional<CaveRayHit> raycastCaveSurface(const CaveVolumeSnapshot& snapshot, CaveRayCm ray, int64_t maxDistanceCm, int64_t stepCm) {
    return rayOf(snapshot, {}, ray, maxDistanceCm, stepCm);
}
std::optional<CaveRayHit> raycastCaveSurface(const CaveSnapshotSpatialIndex& indexed, CaveRayCm ray, int64_t maxDistanceCm, int64_t stepCm) {
    return rayOf(indexed.snapshot(), indexed.index(), ray, maxDistanceCm, stepCm);
}

static CaveBody bodyOf(const CaveAgentProfile& a) { return {.radius = a.radiusCm, .high = a.heightCm, .below = a.groundProbeCm, .step = a.sampleCm}; }
CaveStand caveStand(const CaveSnapshotSpatialIndex& w, PointCm p, const CaveAgentProfile& agent) {
    const ThreadMemory memory;
    const int32_t bits = nemi_fdg_cave_stand(formOf(w.snapshot().settings), listOf(w.snapshot().entrances), listOf(w.snapshot().stamps), items(w.index()),
                                             bodyOf(agent), pointOf(p));
    return {(bits & 1) != 0, (bits & 2) != 0};
}
bool caveHasFloor(const CaveSnapshotSpatialIndex& w, PointCm p, const CaveAgentProfile& agent) {
    const ThreadMemory memory;
    return nemi_fdg_cave_floor(formOf(w.snapshot().settings), listOf(w.snapshot().entrances), listOf(w.snapshot().stamps), items(w.index()), bodyOf(agent), pointOf(p));
}

} // namespace nemi::terraweave::caverns
