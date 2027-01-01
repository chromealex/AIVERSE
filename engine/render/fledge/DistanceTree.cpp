// Calls distance_tree.fdg for LumaWeaveHybridSdfBvh.h and LumaWeaveHybridSdfBvhController.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/LumaWeaveHybridSdfBvhController.h"
#include <array>
#include <limits>

namespace nemi::render::hybrid {
using namespace lit;

static_assert(sizeof(SdfVec3) == sizeof(space_Vec) && sizeof(SdfTriangle) == sizeof(space_Triangle));
static_assert(sizeof(SdfGpuNode) == sizeof(DistRow) && sizeof(SdfGpuTriangle) == sizeof(DistTri));

static space_Vec point(SdfVec3 v) { return {v.x, v.y, v.z}; }

bool SdfBvh::build(const std::vector<SdfTriangle>& triangles, uint64_t budget) {
    static_assert(sizeof(Node) == sizeof(DistNode));
    const uint64_t n = triangles.size();
    if (!n || n > uint64_t(std::numeric_limits<int32_t>::max()) / 2 || n > budget / (sizeof(SdfTriangle) + sizeof(uint32_t) + 2 * sizeof(Node))) return false;
    std::vector<Node> nodes(size_t(2 * n));
    std::vector<uint32_t> order(size_t(n), 0u);
    const ThreadMemory memory;
    const int32_t made = nemi_fdg_distance_tree(listAs<fl_arr_space_Triangle>(triangles), listAs<fl_arr_DistNode>(nodes), listAs<fl_arr_int>(order));
    if (made <= 0) return false;
    triangles_ = triangles;
    nodes.resize(size_t(made));
    nodes_.swap(nodes);
    order_.swap(order);
    return true;
}

double SdfBvh::qualityCost() const {
    return nemi_fdg_distance_cost(listAs<fl_arr_DistNode>(nodes_), int32_t(triangles_.size()));
}

bool SdfBvh::refit(const std::vector<SdfTriangle>& triangles) {
    if (nodes_.empty() || triangles.size() != triangles_.size()) return false;
    if (!nemi_fdg_distance_refit(listAs<fl_arr_space_Triangle>(triangles), listAs<fl_arr_DistNode>(nodes_), listAs<fl_arr_int>(order_))) return false;
    std::copy(triangles.begin(), triangles.end(), triangles_.begin());
    return true;
}

std::optional<SdfGpuBvhPacket> SdfBvh::exportGpu(SdfVec3 origin, uint64_t budget) const {
    const uint64_t nodeBytes = uint64_t(nodes_.size()) * sizeof(SdfGpuNode), triBytes = uint64_t(triangles_.size()) * sizeof(SdfGpuTriangle);
    if (nodes_.empty() || nodeBytes > budget || triBytes > budget - nodeBytes) return std::nullopt;
    SdfGpuBvhPacket p;
    p.origin = origin;
    p.originKnown = true;
    p.nodes.resize(nodes_.size());
    p.triangles.resize(triangles_.size());
    p.coordinateError = nemi_fdg_distance_pack(listAs<fl_arr_DistNode>(nodes_), listAs<fl_arr_space_Triangle>(triangles_), listAs<fl_arr_int>(order_), point(origin),
                                               listAs<fl_arr_DistRow>(p.nodes), listAs<fl_arr_DistTri>(p.triangles));
    if (p.coordinateError < 0) return std::nullopt;
    return p;
}

std::optional<double> SdfBvh::nearest(SdfVec3 p, uint32_t visitLimit) const {
    std::array<int32_t, 64> stack;
    std::array<double, 64> ways;
    const double d = nemi_fdg_distance_nearest(listAs<fl_arr_DistNode>(nodes_), listAs<fl_arr_space_Triangle>(triangles_), listAs<fl_arr_int>(order_), point(p), int64_t(visitLimit),
                                               fl_arr_int{stack.data(), int64_t(stack.size())}, fl_arr_f64{ways.data(), int64_t(ways.size())});
    return d < 0 ? std::nullopt : std::optional<double>(d);
}

SdfBvhUpdate SdfBvhController::update(const std::vector<SdfTriangle>& triangles, uint64_t topology, uint64_t geometry, uint64_t buildBudget, bool allowRebuild, double ratio) {
    const DistState old{int64_t(topology_), int64_t(geometry_), baseline_, 0, rebuildPending_};
    const auto next = nemi_fdg_distance_follow(old, listAs<fl_arr_space_Triangle>(triangles), listAs<fl_arr_DistNode>(bvh_.nodes_), listAs<fl_arr_int>(bvh_.order_),
                                               int64_t(topology), int64_t(geometry), allowRebuild, ratio);
    const bool moved = topology == topology_ && next.geometry != old.geometry;
    if (moved) bvh_.triangles_ = triangles;
    geometry_ = uint64_t(next.geometry);
    rebuildPending_ = next.late;
    if (next.step != int32_t(SdfBvhUpdate::Rebuilt)) return SdfBvhUpdate(next.step);
    if (!bvh_.build(triangles, buildBudget)) return topology == topology_ ? SdfBvhUpdate::DeferredRebuild : SdfBvhUpdate::Rejected;
    topology_ = topology;
    geometry_ = geometry;
    baseline_ = bvh_.qualityCost();
    rebuildPending_ = false;
    return SdfBvhUpdate::Rebuilt;
}
}
