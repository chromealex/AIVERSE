// What a camera sees of a scan, its solid ground and its light: the work is in Fledge (engine/fledge/splat_view.fdg, splat_picture.fdg,
// splat_ground.fdg). Points that are seen have a colour of 4 bytes in place of a float, so they go to Fledge as floats and as whole numbers.
#include "SplatLight.h"
#include "SplatPreview.h"
#include "SplatRender.h"
#include "engine/fledge/Call.h"

#include <bit>
#include <cstring>

namespace nemi::render::splat {
using namespace fledge::detail;

namespace {

using Row = ::SplatChunk; // of the generated header
static_assert(sizeof(SplatViewParams) == sizeof(SplatLook));

fl_arr_f32 list(const std::vector<float>& from) { return view(std::span<const float>(from)); }
fl_arr_int list(const std::vector<uint32_t>& from) { return view(std::span<const uint32_t>(from)); }
template <class T> fl_arr_f32 floats(std::span<const T> from) {
    return {const_cast<float*>(reinterpret_cast<const float*>(from.data())), int64_t(from.size_bytes() / 4)};
}
template <class T> fl_arr_int wholes(std::span<const T> from) {
    return {const_cast<int32_t*>(reinterpret_cast<const int32_t*>(from.data())), int64_t(from.size_bytes() / 4)};
}
::vec3 vec(const float* v) { return {v[0], v[1], v[2]}; }

std::vector<SplatGpuRecord> records(const SplatCloud& c, const std::vector<uint32_t>& order, std::span<const SplatChunk> chunks) {
    std::vector<SplatGpuRecord> out(size_t(c.count) + chunks.size());
    const ThreadMemory memory;
    nemi_fdg_splat_records(c.shDegree, list(c.position), list(c.scale), list(c.rotation), list(c.opacity), list(c.shDc), list(order),
                           {reinterpret_cast<Row*>(const_cast<SplatChunk*>(chunks.data())), int64_t(chunks.size())},
                           floats(std::span<const SplatGpuRecord>(out)));
    return out;
}

SplatGrid gridOf(const SplatProxyGrid& g) {
    SplatGrid out{};
    out.x = g.originX;
    out.z = g.originZ;
    out.cell = g.cell;
    out.low = g.baseY;
    out.wide = int32_t(g.nx);
    out.deep = int32_t(g.nz);
    return out;
}

} // namespace

std::vector<SplatGpuRecord> packSplatRecords(const SplatCloud& c) { return records(c, {}, {}); }
std::vector<SplatGpuRecord> packSplatRecordsChunked(const SplatCloud& c, const SplatChunkOrder& o) { return records(c, o.order, o.chunks); }

std::vector<float> packSplatShChunked(const SplatCloud& c, const SplatChunkOrder& o) {
    std::vector<float> sh(std::max<size_t>(size_t(c.count) * c.restPerSplat(), 1), 0.0f);
    const ThreadMemory memory;
    nemi_fdg_splat_ordered_more(c.shDegree, list(c.shRest), list(o.order), list(sh));
    return sh;
}

std::vector<float> packSplatSh(const SplatCloud& c) { return c.shRest.empty() ? std::vector<float>(1, 0.0f) : c.shRest; }

SplatViewParams makeSplatViewParams(const float matrix[16], const float cameraObject[3], float fx, float fy, float width, float height, float nearCull,
                                    const SplatBounds& b, uint32_t count, uint32_t shDegree, uint32_t restPerSplat, bool antialiased) {
    SplatViewParams p;
    std::memcpy(p.view, matrix, sizeof p.view);
    for (int k = 0; k < 3; ++k) p.camera[k] = cameraObject[k];
    const float focal[4] = {fx, fy, width, height};
    std::memcpy(p.focal, focal, sizeof focal);
    p.depth[0] = nearCull;
    const uint32_t info[4] = {count, shDegree, restPerSplat, antialiased ? 1u : 0u};
    std::memcpy(p.info, info, sizeof info);
    const float past = 1e30f; // of no points
    const ::vec3 low = b.valid ? vec(b.lo.data()) : ::vec3{past, past, past}, high = b.valid ? vec(b.hi.data()) : low;
    const ThreadMemory memory;
    return std::bit_cast<SplatViewParams>(nemi_fdg_splat_looking(std::bit_cast<SplatLook>(p), low, high));
}

SplatViewParams makeSplatViewParams(const float matrix[16], const float cameraObject[3], float fx, float fy, float width, float height, float nearCull,
                                    const SplatCloud& c) {
    return makeSplatViewParams(matrix, cameraObject, fx, fy, width, height, nearCull, splatBounds(c), c.count, c.shDegree, uint32_t(c.restPerSplat()),
                               c.antialiased);
}

void projectAndSortSplatsCpu(std::span<const SplatGpuRecord> all, std::span<const float> sh, const SplatViewParams& p, SplatCpuProjection& out) {
    const uint32_t n = std::min<uint32_t>(p.info[0], uint32_t(all.size()));
    out.projected.resize(n);
    out.order.resize(n);
    const std::span<const SplatProjected> seen(out.projected);
    const ThreadMemory memory;
    out.visible = uint32_t(nemi_fdg_splat_project(floats(all), view(sh), std::bit_cast<SplatLook>(p), floats(seen), wholes(seen),
                                                  wholes(std::span<const SplatSortKey>(out.order))));
}

void gatherSplatsCpu(std::span<const SplatProjected> projected, std::span<const SplatSortKey> order, std::vector<SplatProjected>& out) {
    const size_t n = std::min(projected.size(), order.size());
    out.assign(size_t(splatDrawRows(uint32_t(n))) * kSplatsPerDrawRow, SplatProjected{});
    const ThreadMemory memory;
    nemi_fdg_splat_gather(wholes(projected), wholes(order.first(n)), wholes(std::span<const SplatProjected>(out)));
}

void rasterizeSplatsCpu(std::span<const SplatProjected> gathered, uint32_t count, int width, int height, std::vector<float>& rgba) {
    rgba.assign(size_t(width) * size_t(height) * 4u, 0.0f);
    const ThreadMemory memory;
    nemi_fdg_splat_paint(floats(gathered), wholes(gathered), int32_t(std::min<size_t>(count, gathered.size())), width, height, list(rgba));
}

void splatAlphaDepthCpu(std::span<const SplatProjected> gathered, uint32_t count, int width, int height, float cut, std::vector<float>& depth) {
    depth.resize(size_t(width) * size_t(height));
    const ThreadMemory memory;
    nemi_fdg_splat_depths(floats(gathered), wholes(gathered), int32_t(std::min<size_t>(count, gathered.size())), width, height, cut, list(depth));
}

SplatPreviewResult renderSplatPreviewCpu(const SplatCloud& c, const SplatPreviewView& v) {
    SplatPreviewResult out;
    SplatShot shot{};
    shot.wide = std::max(1, v.width);
    shot.high = std::max(1, v.height);
    shot.yaw = v.yawDeg;
    shot.pitch = v.pitchDeg;
    shot.far = v.distance;
    shot.open = v.fovYDeg;
    shot.ground = std::bit_cast<int32_t>(v.background);
    out.rgba.resize(size_t(shot.wide) * size_t(shot.high) * 4u);
    const std::vector<SplatProjected> seen(c.count), ordered(c.count);
    const std::span<const SplatProjected> a(seen), b(ordered);
    const ThreadMemory memory;
    out.visible = uint32_t(nemi_fdg_splat_preview(c.shDegree, c.antialiased, list(c.position), list(c.scale), list(c.rotation), list(c.opacity), list(c.shDc),
                                                  list(c.shRest), shot, floats(a), wholes(a), floats(b), wholes(b), {out.rgba.data(), int64_t(out.rgba.size())}));
    return out;
}

std::vector<SplatProxySource> packSplatProxySources(const SplatCloud& c) {
    std::vector<SplatProxySource> out(c.count);
    const ThreadMemory memory;
    nemi_fdg_splat_sources(list(c.position), list(c.scale), list(c.rotation), list(c.opacity), floats(std::span<const SplatProxySource>(out)));
    return out;
}

bool makeSplatProxyGrid(const SplatCloud& c, const SplatProxyParams& p, SplatProxyGrid& g, SplatProxyUniforms& u) {
    const ThreadMemory memory;
    const SplatGrid made = nemi_fdg_splat_grid(list(c.position), p.cellSize, p.maxCells);
    if (!made.wide) return false;
    g = SplatProxyGrid{};
    g.nx = uint32_t(made.wide);
    g.nz = uint32_t(made.deep);
    g.originX = made.x;
    g.originZ = made.z;
    g.cell = made.cell;
    g.baseY = made.low;
    g.top.assign(size_t(g.nx) * g.nz, 0u);
    g.count.assign(size_t(g.nx) * g.nz, 0u);
    u = {{g.originX, g.originZ, 1.0f / g.cell, g.baseY}, {p.minOpacity, p.extentSigma, 0, 0}, {c.count, g.nx, g.nz, 0}};
    return true;
}

void buildSplatProxyCpu(std::span<const SplatProxySource> src, const SplatProxyUniforms& u, SplatProxyGrid& g) {
    const ThreadMemory memory;
    nemi_fdg_splat_cells(floats(src), gridOf(g), u.frame[2], u.shape[0], u.shape[1], list(g.top), list(g.count));
}

void finishSplatProxy(SplatProxyGrid& g, uint32_t minSplats) {
    const ThreadMemory memory;
    nemi_fdg_splat_settle(list(g.top), list(g.count), minSplats);
}

bool buildSplatProxy(const SplatCloud& c, const SplatProxyParams& p, SplatProxyGrid& g) {
    SplatProxyUniforms u;
    if (!makeSplatProxyGrid(c, p, g, u)) return false;
    buildSplatProxyCpu(packSplatProxySources(c), u, g);
    finishSplatProxy(g, p.minSplats);
    return true;
}

SplatProxyMesh splatProxyMesh(const SplatProxyGrid& g) {
    SplatProxyMesh m;
    if (!g.valid()) return m;
    const ThreadMemory memory;
    const fl_arr_f32 places = nemi_fdg_splat_mesh(gridOf(g), list(g.top));
    m.positions.assign(places.ptr, places.ptr + places.len);
    m.indices.resize(m.positions.size() / 2); // 6 corners for 4 places of 3 numbers
    nemi_fdg_splat_corners(list(m.indices));
    return m;
}

std::vector<float> packSplatLightColours(const SplatCloud& c) {
    std::vector<float> out(size_t(c.count) * 4);
    const ThreadMemory memory;
    nemi_fdg_splat_shades(list(c.shDc), list(out));
    return out;
}

std::array<float, 12> finishSplatLight(std::span<const float> lanes, uint32_t laneCount, float* totalWeight) {
    std::array<float, 12> out{};
    const ThreadMemory memory;
    const float all = nemi_fdg_splat_light_sum(view(lanes), int32_t(laneCount), view(std::span<const float>(out)));
    if (totalWeight) *totalWeight = all;
    return out;
}

std::array<float, 12> splatLightProbeCpu(const SplatCloud& c, const float probe[3], float* totalWeight) {
    const auto sources = packSplatProxySources(c);
    const auto colours = packSplatLightColours(c);
    std::vector<float> lanes(size_t(kSplatLightLanes) * 16);
    {
        const ThreadMemory memory;
        nemi_fdg_splat_light(floats(std::span<const SplatProxySource>(sources)), list(colours), int32_t(c.count), vec(probe), int32_t(kSplatLightLanes), list(lanes));
    }
    return finishSplatLight(lanes, kSplatLightLanes, totalWeight);
}

std::array<float, 3> splatLightIrradiance(const std::array<float, 12>& c, const float n[3]) {
    const ThreadMemory memory;
    const ::vec3 out = nemi_fdg_splat_light_on(view(std::span<const float>(c)), vec(n));
    return {out.x, out.y, out.z};
}

} // namespace nemi::render::splat
