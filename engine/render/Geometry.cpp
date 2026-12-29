// Calls engine/fledge/mesh_clusters.fdg and engine/fledge/screen_box.fdg.
#include "Geometry.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace nemi::render {
using namespace fledge::detail;
GeometryPolicy parseGeometryPolicy(const Json& j) {
    GeometryPolicy p;
    if (j.isNull()) return p;
    if (!j.isObject()) throw std::runtime_error("geometry: expected an object");
    for (auto& [k, v] : j.members()) {
        if (k == "errorPixels" || k == "shadowErrorPixels") {
            if (!v.isNumber() || !std::isfinite(v.toDouble()) || v.toDouble() < .1 || v.toDouble() > 16)
                throw std::runtime_error("geometry."+k+": expected 0.1..16");
            if(k=="errorPixels")p.errorPixels = float(v.toDouble());else p.shadowErrorPixels=float(v.toDouble());
        } else if (k == "clusters" || k == "occlusion" || k == "occluder" || k == "shadowClusters") {
            if (v.type() != Json::Type::Bool) throw std::runtime_error("geometry." + k + ": expected boolean");
            if (k == "shadowClusters") p.shadowClusters = v.boolean();
            if (k == "clusters") p.clusters = v.boolean();
            if (k == "occlusion") p.occlusion = v.boolean();
            if (k == "occluder") p.occluder = v.boolean();
        } else throw std::runtime_error("geometry: unknown key '" + k + "'");
    }
    return p;
}
namespace {
static_assert(sizeof(GeometryCluster) == 44 && sizeof(::mat4) == sizeof(mat4) && sizeof(std::array<float3, 3>) == 36);
::mat4 given(const mat4& m) {
    ::mat4 out;
    std::memcpy(&out, m.m, sizeof out);
    return out;
}
fl_arr_mat4 there(const mat4& m) { return {reinterpret_cast<::mat4*>(const_cast<float*>(m.m)), 1}; }
::vec3 given(float3 v) { return {v.x, v.y, v.z}; }

} // namespace

void prepareGeometry(Model& m, uint32_t size) {
    if (m.geometry || m.vb.valid() || m.vertices.empty()) return;
    for (const auto& v : m.vertices)
        if (!std::isfinite(v.pos.x) || !std::isfinite(v.pos.y) || !std::isfinite(v.pos.z)) throw std::runtime_error("geometry: nonfinite vertex");
    size = std::clamp(size, 32u, 256u);
    if (m.vertices.size() > kMost / 15 || m.indices.size() > kMost / 4) throw std::runtime_error("geometry: the model is too large");
    size_t base = 0;
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives) base = std::max(base, size_t(p.firstIndex) + p.indexCount);
    auto data = std::make_shared<GeometryData>();
    std::vector<uint32_t> added; // indices of all clusters, for after the model's own
    for (const auto& mesh : m.meshes) for (const auto& p : mesh.primitives) {
        auto& rows = data->primitives.emplace_back();
        auto& occluders = data->occluders.emplace_back();
        if (!p.jointPalette.empty() || p.morphTargets || !m.skins.empty() || !m.clips.empty()) continue;
        if (uint64_t(p.firstIndex) + p.indexCount > m.indices.size() || p.indexCount % 3) throw std::runtime_error("geometry: invalid primitive index range");
        const std::span<const uint32_t> own(m.indices.data() + p.firstIndex, p.indexCount);
        for (const uint32_t i : own)
            if (i >= m.vertices.size()) throw std::runtime_error("geometry: invalid vertex index");
        // A bounded subset still provides valid coverage; omitting triangles cannot hide an object.
        for (size_t i = 0; i < own.size() && i < 1024 * 3; i += 3)
            occluders.push_back({m.vertices[own[i]].pos, m.vertices[own[i + 1]].pos, m.vertices[own[i + 2]].pos});
        if (own.size() / 3 < size * 2) continue;
        const ThreadMemory memory;
        void* vertices = m.vertices.data();
        const auto words = int64_t(m.vertices.size() * 15);
        const fl_arr_int made = nemi_fdg_mesh_clusters({static_cast<float*>(vertices), words}, {static_cast<uint32_t*>(vertices), words}, view(own), int32_t(size));
        if (made.len < 1) throw std::runtime_error(std::string("geometry: ") + nemi_fdg_error());
        const size_t count = size_t(made.ptr[0]);
        rows.resize(count);
        std::memcpy(static_cast<void*>(rows.data()), made.ptr + 1, count * sizeof(GeometryCluster));
        const uint32_t start = uint32_t(base + added.size());
        for (auto& c : rows) {
            c.firstIndex += start;
            c.coarseFirst += start;
        }
        added.insert(added.end(), made.ptr + 1 + count * 11, made.ptr + made.len);
    }
    m.indices.resize(base);
    m.indices.insert(m.indices.end(), added.begin(), added.end());
    m.geometry = std::move(data);
}

bool geometryBoxVisible(const mat4& clip, float3 low, float3 high) {
    const SmallMemory memory;
    return !nemi_fdg_screen_outside(there(clip), given(low), given(high));
}

float geometryErrorPixels(const mat4& clip, float3 low, float3 high, float error, int width, int height, bool zeroToOne) {
    const SmallMemory memory;
    return nemi_fdg_screen_pixels(there(clip), given(low), given(high), error, float(width), float(height), zeroToOne);
}

GeometryChoice chooseClusters(std::span<const GeometryCluster> clusters, const mat4& clip, int width, int height, float errorPixels, bool coarse, bool zeroToOne,
                              const GeometryOcclusion* behind) {
    GeometryChoice out;
    ClusterAsk ask{};
    ask.clip = given(clip);
    ask.width = float(width);
    ask.height = float(height);
    ask.error = errorPixels;
    ask.coarse = coarse;
    ask.behind = behind != nullptr;
    ask.zero = zeroToOne;
    void* rows = const_cast<GeometryCluster*>(clusters.data());
    const auto words = int64_t(clusters.size() * 11);
    static_assert(sizeof out.runs == 8 * sizeof(int32_t));
    const SmallMemory memory;
    const ClusterDraw draw = nemi_fdg_mesh_clusters_choose({static_cast<int32_t*>(rows), words}, {static_cast<float*>(rows), words}, ask,
                                                           behind ? view(behind->depth()) : fl_arr_f32{}, {reinterpret_cast<int32_t*>(out.runs.data()), 8});
    out.count = draw.runs;
    out.culled = uint32_t(draw.culled);
    out.coarser = uint32_t(draw.coarser);
    out.indices = uint64_t(draw.indices);
    return out;
}

void GeometryOcclusion::clear(bool zeroToOne) {
    zeroToOne_ = zeroToOne;
    depth_.fill(std::numeric_limits<float>::infinity());
}

void GeometryOcclusion::triangles(const mat4& clip, std::span<const std::array<float3, 3>> list, bool doubleSided) {
    const SmallMemory memory;
    nemi_fdg_screen_cover(there(clip), {reinterpret_cast<float*>(const_cast<std::array<float3, 3>*>(list.data())), int64_t(list.size() * 9)}, zeroToOne_, doubleSided,
                          view(depth_));
}

bool GeometryOcclusion::hidden(const mat4& clip, float3 low, float3 high) const {
    const SmallMemory memory;
    return nemi_fdg_screen_hidden(there(clip), given(low), given(high), zeroToOne_, view(depth_));
}
}
