// selected_draws.fdg and ground_triangle.fdg for MacroSelectedCommands.h, MacroTileReplay.h and GeometryClipmapSurfaceSource.h.
#include "engine/fledge/Call.h"
#include "engine/render/GeometryClipmapSurfaceSource.h"
#include "engine/render/MacroTileReplay.h"

namespace nemi::render {
using namespace fledge::detail;
namespace macro {
namespace {
static_assert(int(SelectedOpaqueKind::CpuMdi) == 3 && int(SelectedOpaqueKind::GpuIcb) == 6 && int(SelectedOpaqueKind::CustomOpaque) == 7);

SelectedDraw drawOf(const SelectedOpaqueCommand& c) {
    SelectedDraw d{};
    d.slot = c.sourceSlot, d.owner = c.owner, d.custom = c.customOrdinal, d.member = c.instanceOrdinal;
    d.count = c.cpu.indexCount, d.instances = c.cpu.instanceCount, d.first_instance = c.cpu.firstInstance;
    d.arguments_at = int64_t(c.gpuOffset), d.draws = c.gpuDrawCount, d.stride = c.gpuStride, d.token = c.icbToken, d.ray_indices = c.surfaceRayIndexBound;
    d.kind = int(c.kind), d.mode = c.macroMode;
    d.pipeline = c.pipeline.valid(), d.vertices = c.vertex.valid(), d.indices = c.index.valid(), d.arguments = c.gpuArguments.valid();
    d.palette = c.instancePalette, d.again = c.icbSourceReplay, d.ray = bool(c.surfaceRay), d.ray_source = bool(c.surfaceRaySource);
    return d;
}
} // namespace

uint32_t selectedOpaqueOwner(bool mesh, uint32_t slot) noexcept { return uint32_t(nemi_fdg_selected_owner(mesh ? 0 : 1, slot)); }
uint32_t selectedCustomOpaqueOwner(uint32_t slot) noexcept { return uint32_t(nemi_fdg_selected_owner(int(SelectedOpaqueKind::CustomOpaque), slot)); }
bool validSelectedOpaqueCommand(const SelectedOpaqueCommand& c) noexcept { return nemi_fdg_selected_good(drawOf(c)); }

bool surfaceRayMdiIndexCount(std::span<const gfx::DrawIndexedIndirectCommand> commands, uint32_t members, uint64_t& indices) noexcept {
    const uint64_t n = nemi_fdg_selected_list_indices(items(std::span(reinterpret_cast<const uint32_t*>(commands.data()), commands.size() * 5)), members);
    if (n) indices = n;
    return n != 0;
}

bool validIcbSourceCommand(const gfx::DrawIndexedIndirectCommand& a, size_t indexBytes, size_t vertexBytes, size_t vertexStride) noexcept {
    return nemi_fdg_selected_fits(a.indexCount, a.instanceCount, a.firstIndex, a.baseVertex, a.firstInstance, int64_t(indexBytes), int64_t(vertexBytes), int64_t(vertexStride));
}

bool attachIcbSourceReplay(gfx::Device& dev, SelectedOpaqueCommand& cmd, gfx::BufferHandle arguments, uint32_t source,
                           std::span<const gfx::DrawIndexedIndirectCommand> alternatives, size_t vertexStride, bool certifiedFusedMacro) {
    if (cmd.kind != SelectedOpaqueKind::GpuIcb || cmd.icbSourceReplay || (cmd.macroMode && (!certifiedFusedMacro || alternatives.size() != 1)) || cmd.instancePalette ||
        !validSelectedOpaqueCommand(cmd) || dev.info().backend != gfx::Backend::Metal || !dev.supportsGpuAuthoredIndirectDraw() || alternatives.empty() ||
        alternatives.size() > 2 || !arguments.valid() || arguments == cmd.vertex || arguments == cmd.index)
        return false;
    gfx::BufferInfo vb{}, ib{}, args{};
    if (!dev.bufferInfo(cmd.vertex, vb) || !dev.bufferInfo(cmd.index, ib) || !dev.bufferInfo(arguments, args)) return false;
    for (const auto& a : alternatives)
        if (!validIcbSourceCommand(a, ib.logicalBytes, vb.logicalBytes, vertexStride)) return false;
    auto next = cmd;
    next.gpuArguments = arguments, next.gpuOffset = size_t(source) * sizeof(gfx::DrawIndexedIndirectCommand);
    next.gpuDrawCount = 1, next.gpuStride = sizeof(gfx::DrawIndexedIndirectCommand);
    next.icbSourceReplay = true;
    if (!nemi_fdg_selected_cost(drawOf(next), int64_t(args.logicalBytes), true, true, true)) return false;
    cmd = next;
    return true;
}

bool selectedOpaqueReplayCost(gfx::Device& dev, std::span<const SelectedOpaqueCommand> commands, uint64_t& out) {
    if (!dev.gpuHealthy() || commands.empty() || commands.size() > maxSelectedOpaqueCommands) return false;
    const bool one = dev.supportsGpuAuthoredIndirectDraw(), many = dev.supportsMultiDrawIndirect(), metal = dev.info().backend == gfx::Backend::Metal;
    uint64_t cost = 0;
    for (const auto& c : commands) {
        gfx::BufferInfo info{};
        const int64_t bytes = c.gpuSelected() && dev.bufferInfo(c.gpuArguments, info) ? int64_t(info.logicalBytes) : -1;
        const int64_t draws = nemi_fdg_selected_cost(drawOf(c), bytes, one, many, metal);
        if (!draws) return false;
        cost += uint64_t(draws);
    }
    out = cost;
    return true;
}

bool tileReplayMetadata(uint32_t owner, float depth, TileReplayPhase phase, bool eligible, float4& out) noexcept {
    const vec4 m = nemi_fdg_selected_mark(owner, depth, phase == TileReplayPhase::Candidate, eligible);
    if (m.w == 0) return false;
    out = {m.x, m.y, m.z, m.w};
    return true;
}
} // namespace macro

namespace {
GroundCorner corner(const GeometryClipmapSurfaceVertex& v) { return {v.worldXcm, v.worldZcm, v.heightMetres}; }
float3 point(vec3 v) { return {v.x, v.y, v.z}; }
float4 row(vec4 v) { return {v.x, v.y, v.z, v.w}; }
} // namespace

std::array<double, 3> geometryClipmapSurfaceNormal(const GeometryClipmapSurfaceTriangle& t) {
    std::array<double, 3> up;
    nemi_fdg_ground_triangle_up(corner(t.vertices[0]), corner(t.vertices[1]), corner(t.vertices[2]), items(std::span(up)));
    return up;
}

std::array<float, 3> geometryClipmapSurfacePosition(GeometryClipmapSurfaceVertex v, GeometryClipmapRenderOriginCm origin) {
    const vec3 p = nemi_fdg_ground_triangle_place(corner(v), {origin.x, origin.y, origin.z});
    return {p.x, p.y, p.z};
}

bool geometryClipmapSeenTriangle(const GeometryClipmapSurfaceTriangle& t, GeometryClipmapRenderOriginCm origin, const std::array<float, 16>& vp,
                                 const std::array<std::array<float, 2>, 3>& uv, GeometryClipmapSeenTriangle& out) {
    const GroundTriangle s =
        nemi_fdg_ground_triangle_seen(corner(t.vertices[0]), corner(t.vertices[1]), corner(t.vertices[2]), {uv[0][0], uv[0][1]}, {uv[1][0], uv[1][1]}, {uv[2][0], uv[2][1]},
                                      {origin.x, origin.y, origin.z}, value(vp));
    if (!s.good) return false;
    out = {{point(s.a), point(s.b), point(s.c)}, point(s.normal), point(s.tangent), {row(s.a_clip), row(s.b_clip), row(s.c_clip)}};
    return true;
}

bool geometryClipmapSeamVertexGood(const float (&v)[5]) noexcept { return nemi_fdg_ground_seam_good(v[0], v[1], v[2], v[3], v[4]); }
} // namespace nemi::render
