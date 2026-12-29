// Calls ao_sources.fdg: where the triangles for shadows in corners come from.
#include "engine/render/LumaWeaveHybridAoGpuSources.h"
#include "engine/render/LumaWeaveHybridAoGeometryCooker.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <cstring>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(HybridAoAlphaPage) == sizeof(AoPage) && offsetof(HybridAoAlphaPage, certified) == offsetof(AoPage, certified));
static_assert(sizeof(ModelVertex) == 60 && offsetof(ModelVertex, uv) == 24);

namespace {
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
std::optional<HybridAoGpuIndexedSource> source(gfx::Device& d, const AoShapeOf& shape, const float (&world)[16], bool storage, uint32_t first, const HybridAoAlphaSource& alpha) {
    ::mat4 m;
    static_assert(sizeof m == sizeof world);
    std::memcpy(&m, world, sizeof m);
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    HybridAoGpuIndexedSource out{};
    if (!nemi_fdg_ao_source_of(door.door(), shape, m, storage, first, value(alpha), items(std::span(&out, 1)))) return std::nullopt;
    return out;
}
} // namespace

std::optional<HybridAoAlphaSource> makeHybridAoModelAlphaSource(const Material& m, const HybridAoAlphaPage& page, uint32_t texels, bool fractional, float drawOpacity) {
    const AoSkin skin{.alpha = uint8_t(m.alpha), .team = uint8_t(m.team), .shading = uint8_t(m.shading), .under = uint8_t(m.subsurface.mode),
                      .clear = m.transparent, .fringe = bool(m.coverageFringe), .graph = bool(m.shaderGraph), .coloured = m.vertexColors, .shaded = m.vertexOcclusion,
                      .strands = m.humanProfile.x, .thin = m.thinTransmission, .thin_under = m.subsurface.thinTransmission,
                      .opacity = m.baseColor.w, .edge = m.alphaCutoff, .turn = m.uvRotation, .scale = {m.uvScale.x, m.uvScale.y}, .shift = {m.uvOffset.x, m.uvOffset.y}};
    const HybridAoAlphaSource a = value(nemi_fdg_ao_holes_of(skin, value(page), texels, fractional, drawOpacity));
    return a.enabled ? std::optional(a) : std::nullopt;
}

std::optional<HybridAoGpuIndexedSource> makeHybridAoGpuIndexedSource(gfx::Device& d, const gfx::AccelTriangleGeometry& g, const float (&world)[16], bool storageBindable,
                                                                     uint32_t firstValidVertex, const HybridAoAlphaSource& alpha) {
    return source(d, {.vertices = g.vertexBuffer.id, .indices = g.indexBuffer.id, .vertex_at = most(g.vertexOffset), .index_at = most(g.indexOffset),
                      .stride = g.vertexStride, .points = g.vertexCount, .corners = g.indexCount, .floats = g.positionFormat == gfx::VertexFormat::Float3,
                      .words = g.indexType == gfx::IndexType::UInt32, .solid = g.opaque}, world, storageBindable, firstValidVertex, alpha);
}

std::optional<HybridAoGpuIndexedSource> makeHybridAoGpuStableModelSource(gfx::Device& d, const Model& from, uint32_t meshIndex, uint32_t primitiveIndex, const mat4& world,
                                                                         bool storageBindable) {
    if (meshIndex >= from.meshes.size() || primitiveIndex >= from.meshes[meshIndex].primitives.size()) return std::nullopt;
    const auto& p = from.meshes[meshIndex].primitives[primitiveIndex];
    if (p.morphTargets || !p.jointPalette.empty()) return std::nullopt;
    const AoShapeOf shape = nemi_fdg_ao_still({.vertices = from.vb.id, .indices = from.ib.id, .first_point = p.firstVertex, .points = p.vertexCount, .first_corner = p.firstIndex,
                                               .corners = p.indexCount, .base_point = from.gpuBaseVertex, .base_corner = from.gpuFirstIndex, .shared = bool(from.geometryPoolPage),
                                               .shared_points = from.gpuPoolVertexBytes, .shared_corners = from.gpuPoolIndexBytes});
    return source(d, shape, world.m, storageBindable, p.firstVertex, {});
}

bool hybridAoStorageBindable(gfx::Device& d, gfx::BufferHandle h) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_bindable(door.door(), h.id);
}

// ---- triangles that the processor puts in order

bool appendHybridAoIndexedTriangles(std::vector<SdfTriangle>& out, std::span<const SdfVec3> positions, std::span<const uint32_t> indices, uint64_t triangleBudget) {
    const size_t n = indices.size() / 3, had = out.size();
    if (had > triangleBudget || n > triangleBudget - had || n > out.max_size() - had) return false;
    const auto points = reinterpret_cast<const space_Vec*>(positions.data());
    if (!nemi_fdg_ao_corners_good(items(std::span(points, positions.size())), items(indices))) return false;
    try { out.resize(had + n); } catch (...) { return false; }
    nemi_fdg_ao_take_triangles(items(std::span(points, positions.size())), items(indices), items(std::span(reinterpret_cast<space_Triangle*>(out.data() + had), n)));
    return true;
}

namespace {
AoCooked cooked(const std::shared_ptr<const SdfGpuBvhPacket>& p, uint64_t source, uint64_t topology, uint64_t revision, uint64_t packetRevision, SdfVec3 origin) {
    AoCooked k{.world = source, .order = topology, .revision = revision, .tree_revision = packetRevision, .origin = value(origin), .error = 0, .bytes = 0, .triangles = 0};
    if (p) k.error = p->coordinateError, k.bytes = int64_t(p->nodes.size() * sizeof(SdfGpuNode) + p->triangles.size() * sizeof(SdfGpuTriangle)), k.triangles = int64_t(p->triangles.size());
    return k;
}
AoCook cook(uint64_t source, uint64_t topology, const HybridAoSoftwareCertificate& c, SdfVec3 origin, size_t triangles, uint64_t work, uint64_t bytes) {
    return {.world = source, .order = topology, .about = value(c), .origin = value(origin), .triangles = int64_t(triangles), .work = most(work), .bytes = most(bytes)};
}
} // namespace

std::optional<HybridAoGeometrySnapshot> HybridAoGeometryCooker::cached(uint64_t source, uint64_t topology, size_t count, SdfVec3 origin, const HybridAoSoftwareCertificate& cert,
                                                                       uint64_t packetBudget) const {
    if (!nemi_fdg_ao_cook(cooked(packet_, source_, topology_, revision_, packetRevision_, packetOrigin_), cook(source, topology, cert, origin, count, 1, packetBudget), 0))
        return std::nullopt;
    return HybridAoGeometrySnapshot{packet_, source, cert};
}

std::optional<HybridAoGeometrySnapshot> HybridAoGeometryCooker::prepareWorldSnapshot(uint64_t source, uint64_t topology, const GiChunkedGeometrySnapshot& world, SdfVec3 origin,
                                                                                     const HybridAoSoftwareCertificate& cert, uint64_t triangleBudget, uint64_t buildBudget,
                                                                                     uint64_t packetBudget, bool allowRebuild) {
    const auto count = world.triangleCount();
    if (!count || count > triangleBudget || count > SIZE_MAX / sizeof(SdfTriangle)) return std::nullopt;
    if (packet_ && packetRevision_ == cert.geometryRevision) return cached(source, topology, count, origin, cert, packetBudget);
    std::vector<SdfTriangle> triangles;
    try {
        triangles.reserve(count);
        world.forEachTriangle([&](const StaticShadowGeometry::Triangle& t, float3) {
            triangles.push_back({{t.a.x, t.a.y, t.a.z}, {t.b.x, t.b.y, t.b.z}, {t.c.x, t.c.y, t.c.z}});
        });
    } catch (...) { return std::nullopt; }
    if (triangles.size() != count) return std::nullopt;
    return prepare(source, topology, triangles, origin, cert, buildBudget, packetBudget, allowRebuild);
}

std::optional<HybridAoGeometrySnapshot> HybridAoGeometryCooker::prepare(uint64_t source, uint64_t topology, const std::vector<SdfTriangle>& worldTriangles, SdfVec3 origin,
                                                                        const HybridAoSoftwareCertificate& certificate, uint64_t buildBudget, uint64_t packetBudget,
                                                                        bool allowRebuild) {
    const AoCook a = cook(source, topology, certificate, origin, worldTriangles.size(), buildBudget, packetBudget);
    const int how = nemi_fdg_ao_cook(cooked(packet_, source_, topology_, revision_, packetRevision_, packetOrigin_), a, 1);
    if (how == 1) return HybridAoGeometrySnapshot{packet_, source, certificate};
    if (!how) return std::nullopt;
    const auto revision = certificate.geometryRevision;
    try {
        if (controller_.update(worldTriangles, topology, revision, buildBudget, allowRebuild) == SdfBvhUpdate::Rejected) return std::nullopt;
        source_ = source, topology_ = topology, revision_ = revision;
        auto p = controller_.bvh().exportGpu(origin, packetBudget);
        if (!p) return std::nullopt;
        auto next = std::make_shared<const SdfGpuBvhPacket>(std::move(*p));
        if (!nemi_fdg_ao_cook(cooked(next, source, topology, revision, revision, origin), a, 2)) return std::nullopt;
        packet_ = std::move(next), packetRevision_ = revision, packetOrigin_ = origin;
        return HybridAoGeometrySnapshot{packet_, source, certificate};
    } catch (...) { return std::nullopt; }
}
} // namespace nemi::render::hybrid
