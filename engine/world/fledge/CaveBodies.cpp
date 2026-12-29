// Calls of cave_body.fdg for engine/world/TerraWeaveCaverns*.h: walls of caves as solid bodies, and blocks that get the collar of a hole.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsOwnedRimGroup.h"
#include <algorithm>
#include <climits>
#include <stdexcept>

namespace nemi::terraweave::caverns {
using fledge::detail::ThreadMemory;
using fledge::detail::items;
using fledge::detail::value;
#define CALL(name) fledge::detail::pick<Real>(nemi_fdg_cave_##name, nemi_fdg_cave_##name##_float)

namespace {
using Triangles = std::span<const world::Triangle>;
static_assert(sizeof(MeshVertex) == 24 && sizeof(world::Triangle) == 9 * sizeof(Real) && sizeof(SurfaceEdgeKey) == 48);

void require(bool good, const char* what) { if (!good) throw std::invalid_argument(what); }
// Numbers of cave_body.fdg as exceptions.
void good(int64_t state, const char* what) {
    if (state == 1) throw std::length_error(what);
    require(!state, what);
}
template <class T> fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }
std::span<const Real> numbers(Triangles list) { return {reinterpret_cast<const Real*>(list.data()), list.size() * 9}; }
CaveShaft shaftOf(const Entrance& e) { return {.id = e.id, .x = e.xCm, .z = e.zCm, .top = e.surfaceYcm, .floor = e.caveYcm, .radius = e.radiusCm}; }
Vec3 corner(ChunkKey3 k, int64_t spanCm) { return {Real::fromRatio(k.x * spanCm, 100), Real::fromRatio(k.y * spanCm, 100), Real::fromRatio(k.z * spanCm, 100)}; }
std::vector<int64_t> edgesOf(const std::set<SurfaceEdgeKey>& edges) {
    std::vector<int64_t> out;
    out.reserve(edges.size() * 6);
    for (const auto& [a, b] : edges) out.insert(out.end(), {a[0], a[1], a[2], b[0], b[1], b[2]});
    return out;
}
void place(physics::BodyDesc& body, uint32_t userData) {
    body.motion = physics::Motion::Static;
    body.shape = physics::ShapeKind::Mesh;
    body.category = physics::kCategoryStatic;
    body.userData = userData;
}
} // namespace

CaveCollisionPrepared prepareCaveVolumeCollision(const CaveMesh& mesh, uint32_t resolution, int32_t spacingCm, uint64_t revision, uint32_t userData,
                                                 CaveVolumeCollisionLimits limits) {
    require(revision && resolution && resolution <= 64 && spacingCm > 0 && spacingCm <= 10000 && limits.maxTriangles && limits.maxTriangles <= 65534 &&
            limits.maxVertices && limits.maxVertices <= 65535 && mesh.indices.size() % 3 == 0 && mesh.indices.size() / 3 <= limits.maxTriangles,
            "Caverns volume collision source/budget");
    const int64_t span = int64_t(resolution) * spacingCm;
    const int64_t at[]{mesh.key.x * span, mesh.key.y * span, mesh.key.z * span};
    // Places far away have no exact number in the physics.
    for (const auto x : at) if (x < -10000000 || x > 10000000 - span) throw std::out_of_range("Caverns collision physics world bounds");
    for (const auto x : {mesh.key.x, mesh.key.y, mesh.key.z}) if (x < INT32_MIN || x > INT32_MAX) throw std::out_of_range("Caverns collision physics world bounds");
    CaveCollisionPrepared out;
    out.revision = revision;
    out.cell = {int32_t(mesh.key.x), int32_t(mesh.key.y), int32_t(mesh.key.z)};
    auto& body = out.body;
    place(body, userData);
    body.position = {float(double(at[0]) / 100.), float(double(at[1]) / 100.), float(double(at[2]) / 100.)};
    // No walls, no body: the caller takes the one from before away.
    if (mesh.indices.empty()) {
        require(mesh.vertices.empty(), "Caverns empty mesh has unused vertices");
        return out;
    }
    const ThreadMemory memory;
    const auto r = nemi_fdg_cave_solid(items(std::span(reinterpret_cast<const float*>(mesh.vertices.data()), mesh.vertices.size() * 6)),
                                       items(std::span(reinterpret_cast<const int32_t*>(mesh.indices.data()), mesh.indices.size())), items(std::span(at)), span,
                                       int32_t(limits.maxVertices));
    good(r.ptr[0], "Caverns degenerate or outside authoritative triangle, or Box3D mesh vertex budget");
    const size_t n = size_t(r.ptr[1]);
    const int64_t* p = r.ptr + 2;
    std::vector<Vec3> places(n);
    body.vertices.resize(n);
    for (size_t i = 0; i < n; ++i, p += 3) {
        places[i] = {Real::fromRatio(at[0] + p[0], 100), Real::fromRatio(at[1] + p[1], 100), Real::fromRatio(at[2] + p[2], 100)};
        body.vertices[i] = {float(double(p[0]) / 100.), float(double(p[1]) / 100.), float(double(p[2]) / 100.)};
    }
    body.indices.assign(p, p + mesh.indices.size());
    out.triangles.reserve(mesh.indices.size() / 3);
    for (size_t i = 0; i < mesh.indices.size(); i += 3) out.triangles.push_back({places[size_t(p[i])], places[size_t(p[i + 1])], places[size_t(p[i + 2])]});
    return out;
}

CaveMesh exactCaveMesh(CaveCollisionPrepared& collision, Vec3 origin, uint32_t userData) {
    if (!collision.revision || collision.triangles.size() > 65534) throw std::invalid_argument("Caverns exact payload budget");
    auto& body = collision.body;
    place(body, userData);
    float at[3];
    const Real from[]{origin.x, origin.y, origin.z};
    for (int k = 0; k < 3; ++k) {
        if (std::abs(from[k].toDouble()) > 100000.) throw std::out_of_range("Caverns rim physics origin");
        at[k] = float(from[k].toDouble());
        require(std::llround(double(at[k]) * kQ16One) == q16(from[k]), "Caverns rim body origin float precision");
    }
    body.position = {at[0], at[1], at[2]};
    CaveMesh mesh;
    if (collision.triangles.empty()) return mesh;
    const size_t n = collision.triangles.size() * 3;
    std::vector<int32_t> corners(n);
    int32_t state = 0;
    const ThreadMemory memory;
    const auto r = CALL(exact)(items(numbers(collision.triangles)), items(std::span(from)), items(std::span(corners)), items(std::span(&state, 1)));
    good(state, "Caverns rim vertex budget, float precision or degenerate triangle");
    const auto* first = reinterpret_cast<const MeshVertex*>(r.ptr);
    mesh.vertices.assign(first, first + n);
    mesh.indices.resize(n);
    for (size_t i = 0; i < n; ++i) {
        mesh.indices[i] = uint32_t(i);
        if (size_t(corners[i]) == body.vertices.size()) body.vertices.push_back({first[i].x, first[i].y, first[i].z});
    }
    body.indices.insert(body.indices.end(), corners.begin(), corners.end());
    return mesh;
}

std::vector<world::Triangle> trimCaveShaft(Triangles source, std::span<int32_t> first, Real plane, Vec3 low, Vec3 high, const Entrance& e) {
    const int64_t box[]{q16(low.x), q16(low.y), q16(low.z), q16(high.x), q16(high.y), q16(high.z)};
    int32_t state = 0;
    const ThreadMemory memory;
    const auto r = CALL(trim_blocks)(items(numbers(source)), items(first), value(plane), items(std::span(box)), shaftOf(e), items(std::span(&state, 1)));
    good(state, "Caverns trim would alter unrelated geometry or an exterior face");
    const auto* t = reinterpret_cast<const world::Triangle*>(r.ptr);
    return {t, t + r.len / 9};
}
bool caveRimInside(const CaveSurfaceRim& rim, Vec3 low, Vec3 high, const Entrance& e) {
    const int64_t box[]{q16(low.x), q16(low.y), q16(low.z), q16(high.x), q16(high.y), q16(high.z)};
    if (rim.ring.empty()) return true;
    const ThreadMemory memory;
    return nemi_fdg_cave_holds(items(std::span(rim.ring.front().data(), rim.ring.size() * 3)), items(std::span(box)), shaftOf(e));
}
bool caveRimCloses(Triangles triangles, const CaveRimTransition& collar) {
    const auto ground = edgesOf(collar.terrainBoundary), walls = edgesOf(collar.volumeBoundary);
    const ThreadMemory memory;
    return CALL(closes)(items(numbers(triangles)), listOf(ground), listOf(walls));
}

std::vector<CaveOwnedRimRequest> selectOwnedRimRequests(const CaveSurfaceGroupPlan& surface, const CaveVolumeSnapshot& snapshot,
                                                        const std::map<uint64_t, Real>& lowerPlanes, uint32_t resolution, int32_t spacingCm, size_t maxSlots) {
    require(resolution && resolution <= 64 && spacingCm > 0 && spacingCm <= 10000 && maxSlots && maxSlots <= 64 && lowerPlanes.size() == surface.rims.size(),
            "Caverns automatic rim slot budget");
    std::vector<CaveOwnedRimRequest> result;
    std::set<ChunkKey3, KeyLess> occupied;
    for (const auto& rim : surface.rims) {
        const auto e = std::find_if(snapshot.entrances.begin(), snapshot.entrances.end(), [&](const auto& item) { return item.id == rim.entranceId; });
        const auto plane = lowerPlanes.find(rim.entranceId);
        require(e != snapshot.entrances.end() && plane != lowerPlanes.end(), "Caverns automatic rim selection identity");
        require(plane->second >= Real::fromRatio(e->caveYcm, 100) && plane->second < Real::fromRatio(e->surfaceYcm, 100), "Caverns automatic rim plane outside shaft");
        const ThreadMemory memory;
        const auto r = nemi_fdg_cave_blocks(shaftOf(*e), q16(plane->second), int64_t(resolution) * spacingCm, spacingCm);
        const int64_t* b = r.ptr;
        const uint64_t nx = uint64_t(b[3] - b[0] + 1), ny = uint64_t(b[4] - b[1] + 1), nz = uint64_t(b[5] - b[2] + 1);
        if (nx > maxSlots || ny > maxSlots || nz > maxSlots || nx * ny * nz > maxSlots - result.size())
            throw std::length_error("Caverns automatic shaft exceeds slot budget");
        for (int64_t z = b[2]; z <= b[5]; ++z) for (int64_t y = b[1]; y <= b[4]; ++y) for (int64_t x = b[0]; x <= b[3]; ++x) {
            require(occupied.insert({x, y, z}).second, "Caverns automatic shaft owner groups overlap");
            result.push_back({{x, y, z}, rim.entranceId, plane->second});
        }
    }
    return result;
}

CaveOwnedRimGroup prepareOwnedRimGroup(std::span<const CaveCertifiedChunk> sources, const CaveOwnedRimGroupRequest& request, const CaveSurfaceGroupPlan& surface,
                                       const CaveVolumeSnapshot& snapshot) {
    require(!sources.empty() && sources.size() <= 64 && sources.size() == request.keys.size() && surface.surfaceEpoch && surface.authorityRevision,
            "Caverns owned rim group budget");
    const auto entrance = std::find_if(snapshot.entrances.begin(), snapshot.entrances.end(), [&](const auto& e) { return e.id == request.entranceId; });
    const auto rim = std::find_if(surface.rims.begin(), surface.rims.end(), [&](const auto& r) { return r.entranceId == request.entranceId; });
    require(entrance != snapshot.entrances.end() && rim != surface.rims.end(), "Caverns missing group rim");
    const auto res = sources.front().resolution;
    const auto spacing = sources.front().spacingCm;
    require(res && res <= 64 && spacing > 0 && spacing <= 10000, "Caverns group lattice");
    const int64_t spanCm = int64_t(res) * spacing;
    require((spanCm * kQ16One) % 100 == 0, "Caverns slot span not exactly representable in Q16");
    // In order of their keys, as the triangles below.
    std::map<ChunkKey3, const CaveCertifiedChunk*, KeyLess> slots;
    for (const auto& k : request.keys) require(slots.emplace(k, nullptr).second, "Caverns duplicate group slot");
    auto lo = request.keys.front(), hi = lo;
    std::map<ChunkKey3, std::vector<world::Triangle>, KeyLess> walls;
    size_t count = 0;
    for (const auto& s : sources) {
        const auto k = s.mesh.key;
        const auto it = slots.find(k);
        require(it != slots.end() && !it->second && s.sourceRevision == snapshot.sourceRevision && s.resolution == res && s.spacingCm == spacing,
                "Caverns mismatched owned group source");
        it->second = &s;
        auto& list = walls[k] = prepareCaveVolumeCollision(s.mesh, res, spacing, s.sourceRevision).triangles;
        count += list.size();
        if (count > 32767) throw std::length_error("Caverns group original triangle budget");
        lo = {std::min(lo.x, k.x), std::min(lo.y, k.y), std::min(lo.z, k.z)};
        hi = {std::max(hi.x, k.x), std::max(hi.y, k.y), std::max(hi.z, k.z)};
    }
    require(hi.x - lo.x < 64 && hi.y - lo.y < 64 && hi.z - lo.z < 64 && (hi.x - lo.x + 1) * (hi.y - lo.y + 1) * (hi.z - lo.z + 1) == int64_t(slots.size()),
            "Caverns group must contain complete rectangular slots");
    const auto low = corner(lo, spanCm), high = corner({hi.x + 1, hi.y + 1, hi.z + 1}, spanCm);
    require(request.lowerPlane > low.y && request.lowerPlane < high.y, "Caverns group trim plane");
    require(caveRimInside(*rim, low, high, *entrance), "Caverns rim outside group envelope");

    std::vector<world::Triangle> before;
    std::vector<int32_t> firstBefore{0};
    std::vector<int64_t> corners;
    before.reserve(count);
    for (const auto& [key, list] : walls) {
        before.insert(before.end(), list.begin(), list.end());
        firstBefore.push_back(int32_t(before.size()));
        const auto o = corner(key, spanCm);
        corners.insert(corners.end(), {q16(o.x), q16(o.y), q16(o.z)});
    }
    auto first = firstBefore;
    const auto kept = trimCaveShaft(before, first, request.lowerPlane, low, high, *entrance);
    auto collar = buildCaveRimTransition(*rim, *entrance, kept, request.lowerPlane, surface.surfaceEpoch, surface.authorityRevision);

    std::vector<world::Triangle> after;
    const int64_t size = q16(Real::fromRatio(spanCm, 100));
    {
        std::vector<int64_t> steps;
        steps.reserve(collar.triangles.size() * 9);
        for (const auto x : numbers(collar.triangles)) steps.push_back(q16(x));
        const ThreadMemory memory;
        const auto r = nemi_fdg_cave_share(listOf(steps), listOf(corners), size);
        good(r.ptr[0], "Caverns invalid partitioned collar fragment or partition triangle budget");
        const int64_t* p = r.ptr + 1 + slots.size();
        after.reserve(kept.size() + size_t(r.len) / 9);
        for (size_t b = 0; b < slots.size(); ++b) {
            const int32_t from = first[b];
            first[b] = int32_t(after.size());
            after.insert(after.end(), kept.begin() + from, kept.begin() + first[b + 1]);
            for (int64_t t = 0; t < r.ptr[b + 1]; ++t, p += 9) {
                const auto at = [&](int i) { return Vec3{fromQ16(p[i]), fromQ16(p[i + 1]), fromQ16(p[i + 2])}; };
                after.push_back({at(0), at(3), at(6)});
            }
        }
        first.back() = int32_t(after.size());
        require(CALL(fits)(items(numbers(before)), listOf(firstBefore), items(numbers(after)), listOf(first), listOf(corners), size),
                "Caverns owned group face certification failed");
    }
    require(caveRimCloses(after, collar), "Caverns partition changes terrain or retained rim edge");

    CaveOwnedRimGroup result;
    result.entranceId = entrance->id;
    result.collar = std::move(collar);
    size_t b = 0;
    for (const auto& [key, source] : slots) {
        CaveOwnedRimSlot slot;
        slot.candidate = *source;
        slot.collision.revision = snapshot.sourceRevision;
        slot.collision.cell = {int32_t(key.x), int32_t(key.y), int32_t(key.z)};
        slot.collision.triangles.assign(after.begin() + first[b], after.begin() + first[b + 1]);
        auto mesh = exactCaveMesh(slot.collision, corner(key, spanCm));
        slot.candidate.mesh.vertices = std::move(mesh.vertices);
        slot.candidate.mesh.indices = std::move(mesh.indices);
        result.slots.push_back(std::move(slot));
        ++b;
    }
    return result;
}
#undef CALL
} // namespace nemi::terraweave::caverns
