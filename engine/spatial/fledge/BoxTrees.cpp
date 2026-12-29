// Boxes, trees over them, floods and neighbours on the CPU: box_tests.fdg, box_trees.fdg, jump_flood.fdg, near_points.fdg.
#include "engine/spatial/AffineWorldBounds.h"
#include "engine/spatial/LegacyClipEnvelope.h"
#include "engine/spatial/GpuCandidateMaskTypes.h"
#include "engine/spatial/GpuMortonMaintenanceTypes.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include "engine/spatial/GpuRayQuery.h"
#include "engine/spatial/JumpFlood.h"
#include "engine/spatial/SpatialSimd.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::spatial {
using namespace fledge::detail;

namespace {
template<class T> fl_arr_f32 floats(std::span<T> list) { return {const_cast<float*>(reinterpret_cast<const float*>(list.data())), int64_t(list.size_bytes() / 4)}; }
template<class T> fl_arr_u32 words(std::span<T> list) { return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(list.data())), int64_t(list.size_bytes() / 4)}; }
template<class T> fl_arr_long longs(std::span<T> list) { return {const_cast<int64_t*>(reinterpret_cast<const int64_t*>(list.data())), int64_t(list.size_bytes() / 8)}; }
template<class T> std::span<const T> one(const T& x) { return {&x, 1}; }
#define QUESTION(p) floats(one(p)), words(one(p))

template<class Out> void take(std::vector<Out>& out, const uint32_t* from, size_t count) {
    static_assert(sizeof(Out) % 4 == 0 && std::is_trivially_copyable_v<Out>);
    out.resize(count / (sizeof(Out) / 4));
    if (count) std::memcpy(static_cast<void*>(out.data()), from, count * 4);
}

// The trees that an export gives; false if it refused.
template<class Entry, class Node> bool trees(const fl_arr_u32& got, std::vector<Entry>& entries, std::vector<Node>& nodes, uint32_t* roots) {
    if (!got.len) return false;
    if (roots) *roots = got.ptr[1];
    take(entries, got.ptr + 3, got.ptr[2]);
    take(nodes, got.ptr + 3 + got.ptr[2], size_t(got.len) - 3 - got.ptr[2]);
    return true;
}
} // namespace

bool validGpuBounds(const GpuBounds& b) { return nemi_fdg_box_sane(floats(one(b))); }
bool validGpuQuery(const GpuQueryParams& p) {
    const SmallMemory memory;
    return nemi_fdg_box_question(QUESTION(p));
}
bool gpuQueryVisible(const GpuBounds& b, const GpuQueryParams& p) {
    const SmallMemory memory;
    return nemi_fdg_box_seen(floats(one(b)), QUESTION(p));
}
bool gridBlockVisible(const GpuGridBlock& b, const GpuQueryParams& p) {
    const SmallMemory memory;
    return nemi_fdg_box_may_hold(floats(one(b.bounds)), b.info[2] != 0, QUESTION(p));
}
void spatialQueryFlags(std::span<const GpuBounds> bounds, const GpuQueryParams& p, std::span<uint8_t> flags) {
    const SmallMemory memory;
    nemi_fdg_box_flags(floats(bounds), QUESTION(p), items(flags));
}
uint32_t spatialQueryCollect(std::span<const GpuBounds> bounds, const GpuQueryParams& p, std::vector<uint32_t>& out) {
    const size_t before = out.size();
    out.resize(before + bounds.size());
    const SmallMemory memory;
    const auto got = nemi_fdg_box_collect(floats(bounds), QUESTION(p), words(std::span(out).subspan(before)));
    out.resize(before + size_t(got.count));
    return uint32_t(got.wrong);
}
bool affineWorldBounds(const GpuBounds& local, const float (&m)[16], GpuBounds& out) {
    const SmallMemory memory;
    return nemi_fdg_box_moved(floats(one(local)), view(m), floats(std::span(&out, 1)));
}
bool legacyClipEnvelope(const float (&vp)[16], std::span<const LegacyClipInstance> instances, GpuQueryParams& out) {
    if (instances.empty() || instances.size() > 4096) return false;
    std::vector<GpuBounds> boxes;
    std::vector<float> worlds;
    for (const auto& i : instances) {
        boxes.push_back(i.local);
        worlds.insert(worlds.end(), i.objectToWorld, i.objectToWorld + 16);
    }
    const ThreadMemory memory;
    return nemi_fdg_view_question(view(vp), floats(std::span<const GpuBounds>(boxes)), view(worlds), floats(std::span(&out, 1)));
}
std::vector<uint32_t> candidateMaskCpu(uint32_t count, std::span<const uint32_t> indices, const GpuQueryCounters& counters) {
    if (count > kMaxGpuQueryEntries) return {};
    std::vector<uint32_t> mask(size_t(count) + 1);
    nemi_fdg_mask(words(indices), words(one(counters)), words(std::span(mask)));
    return mask;
}

GpuGridPacket buildGpuGrid(std::span<const GpuBounds> input, GpuGridConfig c) {
    GpuGridPacket out;
    const ThreadMemory memory;
    if (!trees(nemi_fdg_box_trees(floats(input), words(input), 0, c.baseSize, c.levels), out.entries, out.blocks, nullptr))
        throw std::invalid_argument("invalid GPU grid configuration");
    return out;
}
GpuWidePacket buildGpuWideBvh(std::span<const GpuBounds> input, uint32_t width, GpuGridConfig c) {
    if (width != 4 && width != 8) throw std::invalid_argument("invalid wide BVH fanout");
    GpuWidePacket out;
    out.width = width;
    const ThreadMemory memory;
    if (!trees(nemi_fdg_box_trees(floats(input), words(input), int32_t(width), c.baseSize, c.levels), out.entries, out.nodes, &out.roots))
        throw std::invalid_argument("invalid GPU grid configuration");
    return out;
}

uint32_t quantizeAxis(float lo, float hi, float rootLo, float rootHi) { return uint32_t(nemi_fdg_box_side(lo, hi, rootLo, rootHi)); }
GpuWideNode decodeQuantizedNode(const GpuQuantizedNode& node, const GpuBounds& root) {
    GpuWideNode out{};
    out.info = node.b;
    const SmallMemory memory;
    if (!nemi_fdg_box_unpack(words(one(node)), floats(one(root)), floats(std::span(&out.bounds, 1)))) out.info[3] = node.b[3] ? node.b[3] : 1;
    return out;
}
GpuQuantizedPacket quantizeTrustedWidePacket(GpuWidePacket wide) {
    GpuQuantizedPacket out;
    out.entries = std::move(wide.entries);
    out.roots = wide.roots, out.width = wide.width;
    const ThreadMemory memory;
    const auto made = nemi_fdg_box_small(words(std::span(wide.nodes)), int32_t(wide.roots));
    take(out.nodes, made.ptr, size_t(made.len));
    return out;
}
QuantizedCpuStats queryQuantizedBvhCpu(const GpuQuantizedPacket& packet, const GpuQueryParams& p, std::vector<uint32_t>& out) {
    int64_t tally[3] = {};
    fl_arr_u32 list{};
    const ThreadMemory memory;
    if (nemi_fdg_box_ask_small(words(std::span(packet.entries)), floats(std::span(packet.entries)), words(std::span(packet.nodes)), int32_t(packet.roots),
                               int32_t(packet.width), QUESTION(p), {tally, 3}, &list))
        throw std::invalid_argument(nemi_fdg_error());
    take(out, list.ptr, size_t(list.len));
    return {size_t(tally[0]), size_t(tally[1]), size_t(tally[2])};
}

uint32_t mortonRootNodes(uint32_t leaves) { return uint32_t(nemi_fdg_curve_tree_nodes(int32_t(leaves))); }
MortonBvhPlan planMortonBvh(uint32_t entries) {
    const auto p = nemi_fdg_curve_plan(entries);
    return {uint32_t(p.entries), uint32_t(p.leaves), uint32_t(p.roots), uint32_t(p.nodes), uint32_t(p.rounds), uint64_t(p.scratch), uint64_t(p.output),
            uint64_t(p.build), uint64_t(p.refit), p.valid};
}
MortonKey mortonKey(const GpuBounds& b, const GpuBounds& domain, uint32_t index) {
    const int64_t k = nemi_fdg_curve_key(floats(one(b)), floats(one(domain)), index);
    return {uint32_t(k), uint32_t(uint64_t(k) >> 32)};
}
void mergeMortonRound(std::span<const MortonKey> in, std::span<MortonKey> out, uint32_t width) {
    if (in.data() == out.data() || !nemi_fdg_curve_round(longs(in), longs(out), width)) throw std::invalid_argument("invalid Morton merge");
}
std::vector<MortonKey> sortMortonCpu(std::span<const GpuBounds> rows, const GpuBounds& domain) {
    if (rows.size() > kMortonMaxEntries || !validGpuBounds(domain)) throw std::invalid_argument("invalid Morton source");
    const ThreadMemory memory;
    return copiedAs<MortonKey>(nemi_fdg_curve_sorted(floats(rows), floats(one(domain))));
}
GpuWidePacket buildMortonBvhCpu(std::span<const GpuBounds> rows, std::span<const MortonKey> keys) {
    if (rows.size() != keys.size() || rows.size() > kMortonMaxEntries) throw std::invalid_argument("invalid Morton permutation size");
    GpuWidePacket out;
    const ThreadMemory memory;
    if (!trees(nemi_fdg_curve_trees(floats(rows), words(rows), longs(keys)), out.entries, out.nodes, &out.roots)) throw std::invalid_argument("invalid Morton permutation");
    return out;
}
uint32_t mortonLeafNode(const MortonBvhPlan& p, uint32_t leaf) { return uint32_t(nemi_fdg_curve_leaf_node(int32_t(p.entries), int32_t(leaf))); }
std::vector<uint32_t> mortonInverseCpu(std::span<const MortonKey> keys) {
    if (keys.size() > kMortonMaxEntries) throw std::invalid_argument("invalid inverse size");
    std::vector<uint32_t> inverse(keys.size());
    if (!nemi_fdg_curve_inverse(longs(keys), words(std::span(inverse)))) throw std::invalid_argument("invalid inverse permutation");
    return inverse;
}
MortonDirtyStats refitMortonDirtyCpu(GpuWidePacket& packet, std::span<const GpuBounds> source, std::span<const uint32_t> inverse, std::span<const uint32_t> dirty) {
    if (source.size() > kMortonMaxEntries || inverse.size() != source.size() || packet.entries.size() != source.size() || dirty.size() > source.size())
        throw std::invalid_argument("invalid dirty source");
    const auto p = planMortonBvh(uint32_t(source.size()));
    if (packet.width != 8 || packet.roots != p.roots || packet.nodes.size() != p.nodes) throw std::invalid_argument("invalid Morton topology");
    const ThreadMemory memory;
    const auto got = nemi_fdg_curve_mend(words(std::span(packet.entries)), words(std::span(packet.nodes)), floats(source), words(source), words(inverse), words(dirty));
    if (got.leaves < 0) throw std::invalid_argument("invalid trusted entry");
    return {uint32_t(got.leaves), uint32_t(got.parents), uint32_t(got.roots), got.all};
}

std::vector<GpuRayHit> gpuRayReference(std::span<const GpuBounds> boxes, std::span<const GpuRay> rays) {
    std::vector<GpuRayHit> out(rays.size());
    nemi_fdg_ray_hits(floats(boxes), floats(rays), longs(std::span(out)));
    return out;
}

std::vector<uint32_t> jumpFloodSteps(const JumpFloodGrid& g, JumpFloodVariant v) {
    const ThreadMemory memory;
    return copied(nemi_fdg_flood_steps(g.nx, g.ny, g.nz, FloodExtra(v)));
}
static JumpFloodResult emptyFlood(const JumpFloodGrid& g, size_t seeds) {
    JumpFloodResult r;
    r.valid = validJumpFloodGrid(g) && seeds < kMost / 4;
    if (r.valid) r.ids.resize(g.cells()), r.dist2.resize(g.cells());
    return r;
}
JumpFloodResult jumpFloodReference(const JumpFloodGrid& g, std::span<const GpuJumpFloodSeed> seeds, JumpFloodVariant v) {
    auto r = emptyFlood(g, seeds.size());
    const ThreadMemory memory;
    if (r.valid) nemi_fdg_flood(g.nx, g.ny, g.nz, words(seeds), FloodExtra(v), words(std::span(r.ids)), words(std::span(r.dist2)));
    return r;
}
JumpFloodResult nearestSeedBruteForce(const JumpFloodGrid& g, std::span<const GpuJumpFloodSeed> seeds) {
    auto r = emptyFlood(g, seeds.size());
    if (r.valid) nemi_fdg_flood_nearest(g.nx, g.ny, g.nz, words(seeds), words(std::span(r.ids)), words(std::span(r.dist2)));
    return r;
}
JumpFloodErrorStats compareJumpFlood(const JumpFloodResult& a, const JumpFloodResult& b) {
    if (!a.valid || !b.valid || a.ids.size() != b.ids.size()) return {};
    const auto e = nemi_fdg_flood_errors(words(std::span(a.ids)), words(std::span(a.dist2)), words(std::span(b.ids)), words(std::span(b.dist2)));
    return {uint64_t(e.cells), uint64_t(e.distances), uint64_t(e.seeds), e.most, e.mean};
}

bool validGpuNeighborParams(const GpuNeighborParams& p) {
    const SmallMemory memory;
    return nemi_fdg_near(words(one(p)), {}, false, {});
}
uint32_t gpuNeighborKeyBits(const GpuNeighborParams& p) { return uint32_t(nemi_fdg_near_key_bits(p.dims[3])); }
void gpuNeighborReferenceInto(const std::vector<std::array<int32_t, 4>>& points, const GpuNeighborParams& p, std::vector<uint32_t>& out, bool nearest) {
    out.clear();
    if (points.size() != p.info[0] || (nearest && p.info[3] > kGpuNeighborMaxNearest) || !validGpuNeighborParams(p)) return;
    out.resize(points.size() * (p.info[3] + 1));
    const ThreadMemory memory;
    nemi_fdg_near(words(one(p)), {const_cast<int32_t*>(points[0].data()), int64_t(points.size() * 4)}, nearest, words(std::span(out)));
}

} // namespace nemi::spatial
