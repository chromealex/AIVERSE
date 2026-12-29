#include "engine/spatial/fledge/RayTree.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<RayNode> rayNodes(std::span<RayTri> tris) {
    const ThreadMemory memory;
    return copiedAs<RayNode>(nemi_fdg_ray_tree(items(tris)));
}

void RayTree::build(std::vector<RayTri> tris) {
    tris_ = std::move(tris);
    nodes_ = rayNodes(tris_);
}

RayHit RayTree::first(render::float3 from, render::float3 way, float most, float least) const {
    const SmallMemory memory;
    const auto h = nemi_fdg_ray_trace(items(std::span(nodes_)), items(std::span(tris_)), value(from), value(way), least, most, false);
    return {h.t, h.u, h.v, h.id, h.back};
}

bool RayTree::any(render::float3 from, render::float3 way, float most, float least) const {
    const SmallMemory memory;
    return nemi_fdg_ray_trace(items(std::span(nodes_)), items(std::span(tris_)), value(from), value(way), least, most, true).id >= 0;
}

} // namespace nemi::fledge
