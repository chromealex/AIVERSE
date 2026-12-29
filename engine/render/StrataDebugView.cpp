// Calls engine/fledge/strata_debug.fdg.
#include "StrataDebugView.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {
static_assert(sizeof(float3) == sizeof(::vec3) && sizeof(mat4) == sizeof(::mat4));

float3 place(::vec3 p) { return {p.x, p.y, p.z}; }
fl_arr_int rows(const Asset& g) { return {reinterpret_cast<int32_t*>(const_cast<ClusterNode*>(g.nodes.data())), int64_t(g.nodes.size() * 7)}; }
fl_arr_f32 numbers(const Asset& g) { return {reinterpret_cast<float*>(const_cast<ClusterNode*>(g.nodes.data())), int64_t(g.nodes.size() * 7)}; }

struct Hierarchy {
    std::vector<uint32_t> depth;
    StrataDepths all{-1, 0.f}; // -1: the tree is wrong
    bool ready = false;
};

void measure(const Asset& g, Hierarchy& h) {
    if (std::exchange(h.ready, true) || g.nodes.size() > kMost / 7) return;
    h.depth.resize(g.nodes.size());
    h.all = nemi_fdg_strata_depths(rows(g), numbers(g), view(g.roots), view(h.depth));
}

// The counts of a frame as Fledge has them.
struct Counts {
    DebugDrawStats& stats;
    StrataDrawn now{int64_t(stats.lines), int64_t(stats.triangles), int64_t(stats.truncated), int64_t(stats.wireframeUnavailable)};
    ~Counts() {
        stats.lines = uint64_t(now.lines);
        stats.triangles = uint64_t(now.triangles);
        stats.truncated = uint64_t(now.left);
        stats.wireframeUnavailable = uint64_t(now.bare);
    }
};
void drawLine(void* sink, ::vec3 a, ::vec3 b, int64_t rgba) { static_cast<DebugSink*>(sink)->line(place(a), place(b), uint32_t(rgba)); }
void drawTriangle(void* sink, ::vec3 a, ::vec3 b, ::vec3 c, int64_t rgba) {
    static_cast<DebugSink*>(sink)->triangle(place(a), place(b), place(c), uint32_t(rgba));
}
} // namespace

bool validDebugViewOptions(const DebugViewOptions& o) {
    return std::isfinite(o.fillAlpha) && o.fillAlpha >= 0.f && o.fillAlpha <= 1.f &&
           o.maxLines <= 4u * 1024u * 1024u && o.maxTriangles <= 2u * 1024u * 1024u &&
           uint8_t(o.color) <= uint8_t(DebugColorMode::Material);
}

bool captureDebugGeometry(const Model& source, DebugGeometry& out) {
    if (source.vertices.empty()) return false; // already uploaded/released
    DebugGeometry captured;
    captured.positions.reserve(source.vertices.size());
    for (const auto& v : source.vertices) captured.positions.push_back(v.pos);
    out = std::move(captured);
    return true;
}

uint32_t debugPackRgba(float r, float g, float b, float a) { return uint32_t(nemi_fdg_strata_color(r, g, b, a)); }

uint32_t debugRouteColor(DebugRoute route) {
    switch (route) {
    case DebugRoute::StrataPortable: return debugPackRgba(.20f, .95f, .35f);
    case DebugRoute::StrataVulkanGpu: return debugPackRgba(.15f, .80f, 1.f);
    case DebugRoute::LegacyFallback: return debugPackRgba(1.f, .55f, .10f);
    case DebugRoute::Legacy: break;
    }
    return debugPackRgba(.55f, .55f, .60f, .8f);
}

uint32_t debugClusterColor(DebugColorMode mode, uint32_t primitive, uint32_t node,
                           uint32_t depth, uint32_t maxDepth, float error,
                           float maxError, float alpha) {
    return uint32_t(nemi_fdg_strata_cluster_color(int32_t(mode), int32_t(primitive), int32_t(node), int32_t(depth), int32_t(maxDepth), error, maxError, alpha));
}

void emitDebugBox(DebugSink& sink, const mat4& world, float3 mn, float3 mx, uint32_t rgba,
                  const DebugViewOptions& options, DebugDrawStats& stats) {
    const SmallMemory memory;
    Counts counts{stats};
    counts.now = nemi_fdg_strata_draw_box(std::bit_cast<::mat4>(world), {mn.x, mn.y, mn.z}, {mx.x, mx.y, mx.z}, rgba, options.maxLines, counts.now, {drawLine, &sink});
}

void emitSelectedClusters(DebugSink& sink, const ModelAsset& asset, const Model& source,
                          const DebugGeometry* geometry, const mat4& instanceWorld,
                          const std::vector<SelectedCluster>& selection,
                          const DebugViewOptions& options, DebugDrawStats& stats) {
    if (!options.enabled || selection.empty()) return;
    std::vector<Hierarchy> hierarchies(asset.primitives.size());
    const StrataLook look{options.maxLines, options.maxTriangles, int32_t(options.color), options.fillAlpha,
                          options.clusterBounds, options.clusterWireframe, options.clusterFill};
    const fl_arr_vec3 points = geometry && geometry->positions.size() <= kMost
        ? fl_arr_vec3{reinterpret_cast<::vec3*>(const_cast<float3*>(geometry->positions.data())), int64_t(geometry->positions.size())} : fl_arr_vec3{};
    std::vector<mat4> worlds;
    const ThreadMemory memory;
    Counts counts{stats};
    for (const auto& pick : selection) {
        if (pick.primitive >= asset.primitives.size()) continue;
        const auto& entry = asset.primitives[pick.primitive];
        const auto& g = entry.geometry;
        if (pick.node >= g.nodes.size() || pick.node >= g.bounds.size()) continue;
        auto& h = hierarchies[pick.primitive];
        measure(g, h);
        const int32_t depth = h.depth.empty() ? 0 : std::max(int32_t(h.depth[pick.node]), 0);
        ++stats.clusters;
        worlds.clear();
        for (size_t n = 0; n < source.nodes.size() && n < source.bindWorld.size(); ++n)
            if (source.nodes[n].mesh == int(entry.mesh)) worlds.push_back(instanceWorld * source.bindWorld[n]);
        counts.now = nemi_fdg_strata_draw({int32_t(pick.primitive), int32_t(pick.node), depth, std::max(h.all.deepest, 0), h.all.worst}, rows(g), numbers(g),
                                          {const_cast<float*>(g.bounds.data()->min), int64_t(g.bounds.size() * 6)}, view(g.indices), points,
                                          {reinterpret_cast<::mat4*>(worlds.data()), int64_t(worlds.size())}, look, counts.now, {drawLine, &sink},
                                          {drawTriangle, &sink});
    }
}

SelectionDepthSummary summarizeSelectionDepth(const ModelAsset& asset,
                                              const std::vector<SelectedCluster>& selection) {
    SelectionDepthSummary out;
    std::vector<Hierarchy> hierarchies(asset.primitives.size());
    double depthSum = 0, coarseSum = 0;
    const ThreadMemory memory;
    for (const auto& pick : selection) {
        if (pick.primitive >= asset.primitives.size()) continue;
        auto& h = hierarchies[pick.primitive];
        measure(asset.primitives[pick.primitive].geometry, h);
        if (h.all.deepest < 0 || pick.node >= h.depth.size() || h.depth[pick.node] == invalidNode) continue;
        const uint32_t depth = h.depth[pick.node];
        const uint32_t coarse = uint32_t(h.all.deepest) - depth;
        out.minDepth = out.clusters ? std::min(out.minDepth, depth) : depth;
        out.maxDepth = std::max(out.maxDepth, depth);
        out.hierarchyDepth = std::max(out.hierarchyDepth, uint32_t(h.all.deepest));
        out.maxCoarseness = std::max(out.maxCoarseness, coarse);
        depthSum += depth;
        coarseSum += coarse;
        ++out.clusters;
    }
    if (out.clusters) {
        out.meanDepth = depthSum / out.clusters;
        out.meanCoarseness = coarseSum / out.clusters;
    }
    return out;
}

} // namespace nemi::render::strata
