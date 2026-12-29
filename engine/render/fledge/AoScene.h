#pragma once
// What the wrappers of shadows in corners share: scenes and numbers as Fledge takes them.
#include "engine/render/LumaWeaveHybridAoSoftwareTrace.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::render::hybrid::given {
inline int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
inline int32_t id(gfx::ComputeHandle h) { return int32_t(h.id); }

inline AoTraceScene traced(const HybridAoSoftwareScene& s) {
    using fledge::detail::value;
    AoTraceScene t{};
    t.nodes = value(s.nodes), t.triangles = value(s.triangles), t.copies = value(s.instances), t.holes = value(s.alphaTriangles), t.texels = value(s.alphaTexels);
    t.node_count = s.nodeCount, t.triangle_count = s.triangleCount, t.visits = s.maxVisits, t.root = s.rootIndex, t.copy_count = s.instanceCount;
    t.texel_count = s.alphaTexelCount, t.source = s.historySource;
    t.origin = {s.origin[0], s.origin[1], s.origin[2]};
    t.pad = s.boundsPadding, t.error = s.distanceError, t.edge_guard = s.barycentricGuard, t.side_guard = s.parallelGuard, t.through = s.transmissionTolerance;
    t.good = s.valid(), t.fence = int64_t(s.submissionFence), t.visit_work = int64_t(s.visitWork());
    return t;
}
} // namespace nemi::render::hybrid::given
