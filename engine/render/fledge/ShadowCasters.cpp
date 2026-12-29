// Calls shadow_casters.fdg and shadow_leaves.fdg of this folder for the headers in engine/render that say what throws shadows
// (SunShadowCasterPages.h, SunShadowStrataLeaves.h, VirtualShadowLocalCasterPages.h).
#include "engine/render/VirtualShadowLocalCasterPages.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
using namespace fledge::detail;

namespace {

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
::mat4 flat(const mat4& m) { return std::bit_cast<::mat4>(m); }
SunAxes axes(const SunVsmProjection& p) { return {flat(p.right), flat(p.up), flat(p.towardsSun), p.minLightZ, p.maxLightZ}; }
LampView flat(const LocalShadowProjection& p) {
    return {flat(p.position), flat(p.forward), flat(p.up), flat(p.right), p.nearPlane, p.farPlane, p.halfTangent};
}
SunSpot spot(SunVsmPage p) { return {p.level, int(p.x), int(p.y)}; }

// Memory that Fledge reads as another type of the same size.
template <class To, class From> auto as(const std::vector<From>& v) {
    static_assert(sizeof(From) % sizeof(std::remove_pointer_t<To>) == 0);
    return std::pair{reinterpret_cast<To>(const_cast<From*>(v.data())), int64_t(v.size() * sizeof(From) / sizeof(std::remove_pointer_t<To>))};
}
fl_arr_int ints(std::span<const uint32_t> v) { return {reinterpret_cast<int32_t*>(const_cast<uint32_t*>(v.data())), int64_t(v.size())}; }
fl_arr_vec3 corners(std::span<const SunVsmWorldBounds> v) {
    static_assert(sizeof(SunVsmWorldBounds) == 2 * sizeof(vec3));
    return {reinterpret_cast<vec3*>(const_cast<SunVsmWorldBounds*>(v.data())), int64_t(v.size() * 2)};
}
fl_arr_ShadowRect rects(std::span<const SunVsmBounds> v) {
    static_assert(sizeof(SunVsmBounds) == sizeof(ShadowRect));
    return {reinterpret_cast<ShadowRect*>(const_cast<SunVsmBounds*>(v.data())), int64_t(v.size())};
}

fl_arr_ShadowLeaf flat(std::span<const SunVsmStrataLeaf> v) {
    static_assert(sizeof(SunVsmStrataLeaf) == sizeof(ShadowLeaf) && offsetof(SunVsmStrataLeaf, node) == offsetof(ShadowLeaf, node) &&
                  offsetof(SunVsmStrataLeaf, local) == offsetof(ShadowLeaf, low));
    return items(v);
}
fl_arr_ShadowRange flat(std::span<const SunVsmStrataPageRange> v) {
    static_assert(sizeof(SunVsmStrataPageRange) == sizeof(ShadowRange));
    return items(v);
}

// A list that a call fills and that is only taken over if it answers.
std::span<SunVsmStrataPageRange> room(size_t n) {
    static thread_local std::vector<SunVsmStrataPageRange> list;
    if (list.size() < n) list.resize(n);
    return std::span(list).first(n);
}
bool take(int count, std::span<const SunVsmStrataPageRange> from, std::vector<SunVsmStrataPageRange>& out) {
    out.clear();
    if (count > 0) out.assign(from.begin(), from.begin() + count);
    return count >= 0;
}

struct Tree {
    std::pair<int32_t*, int64_t> nodes;
    std::pair<float*, int64_t> boxes;
    explicit Tree(const strata::Asset& a) : nodes(as<int32_t*>(a.nodes)), boxes(as<float*>(a.bounds)) {
        static_assert(sizeof(strata::ClusterNode) == 28 && sizeof(strata::ClusterBounds) == 24);
    }
    fl_arr_int words() const { return {nodes.first, nodes.second}; }
    fl_arr_f32 numbers() const { return {reinterpret_cast<float*>(nodes.first), nodes.second}; }
    fl_arr_f32 corners() const { return {boxes.first, boxes.second}; }
};
constexpr int kWide = int(sizeof(ModelVertex) / sizeof(float));
fl_arr_f32 numbers(std::span<const ModelVertex> v) {
    static_assert(offsetof(ModelVertex, pos) == 0);
    return {reinterpret_cast<float*>(const_cast<ModelVertex*>(v.data())), int64_t(v.size()) * kWide};
}

} // namespace

// ---- leaves

bool sunVsmBuildStrataLeaves(const strata::Asset& asset, std::span<const uint32_t> original, std::span<const ModelVertex> vertices,
                             std::vector<SunVsmStrataLeaf>& out) {
    out.clear();
    if (asset.nodes.size() > kSunVsmMaxStrataLeaves * 8 || original.size() > kSunVsmMaxStrataProofIndices || asset.indices.size() > kMost ||
        vertices.size() > kMost / size_t(kWide)) return false;
    const Tree t(asset);
    const ThreadMemory memory;
    const fl_arr_ShadowLeaf list = nemi_fdg_shadow_leaves_build(t.words(), t.numbers(), ints(asset.roots), t.corners(), ints(asset.indices), ints(original),
                                                                numbers(vertices), kWide);
    const auto* leaves = reinterpret_cast<const SunVsmStrataLeaf*>(list.ptr);
    if (list.len) out.assign(leaves, leaves + list.len);
    return list.len > 0;
}

bool sunVsmStrataParentsFit(const strata::Asset& asset, std::span<const uint32_t> original, std::span<const ModelVertex> vertices, size_t& budget) {
    if (asset.indices.size() > kMost || vertices.size() > kMost / size_t(kWide) || asset.nodes.size() != asset.bounds.size()) return false;
    const Tree t(asset);
    const ThreadMemory memory;
    const ShadowCoarse r = nemi_fdg_shadow_leaves_coarse(t.words(), t.corners(), ints(asset.indices), ints(original), numbers(vertices), kWide, int64_t(budget));
    budget = size_t(r.left);
    return r.good;
}

bool sunVsmResolveStrataRanges(const SunVsmStrataBinding& binding, std::span<const SunVsmStrataPageRange> selected, std::vector<SunVsmStrataPageRange>& out,
                               size_t maxRanges) {
    out.clear();
    if (!binding.valid()) return false;
    const auto list = room(maxRanges);
    const SmallMemory memory;
    const std::span<const SunVsmStrataPageRange> held = binding.residentRanges ? std::span(*binding.residentRanges) : std::span<const SunVsmStrataPageRange>{};
    return take(nemi_fdg_shadow_leaves_resolve(flat(std::span(*binding.leaves)), flat(held), int(binding.firstIndex), flat(selected),
                                               flat(std::span<const SunVsmStrataPageRange>(list)), int(maxRanges)), list, out);
}

bool sunVsmProjectStrataLeaves(std::span<const SunVsmStrataLeaf> leaves, const mat4& world, const SunVsmProjection& projection,
                               std::vector<SunVsmBounds>& out) {
    out.clear();
    if (leaves.empty() || leaves.size() > kSunVsmMaxStrataLeaves || !projection.valid()) return false;
    out.resize(leaves.size());
    const SmallMemory memory;
    if (nemi_fdg_shadow_leaves_sun(flat(leaves), flat(world), axes(projection), rects(out))) return true;
    out.clear();
    return false;
}

bool sunVsmSelectStrataPageRanges(std::span<const SunVsmStrataLeaf> leaves, std::span<const SunVsmBounds> projected, SunVsmPage page,
                                  std::vector<SunVsmStrataPageRange>& out) {
    out.clear();
    if (!page.valid() || leaves.size() > kSunVsmMaxStrataLeaves) return false;
    const auto list = room(leaves.size());
    const SmallMemory memory;
    return take(nemi_fdg_shadow_leaves_sun_ranges(flat(leaves), rects(projected), page.level, int(page.x), int(page.y),
                                                  flat(std::span<const SunVsmStrataPageRange>(list))), list, out);
}

bool sunVsmCollectStrataDemandHits(std::span<const SunVsmStrataLeaf> leaves, std::span<const SunVsmBounds> projected, std::span<const SunVsmRequest> requests,
                                   const SunVsmFrame& frame, size_t& remainingTests, size_t limit, std::vector<SunVsmStrataDemandHit>& out) {
    out.clear();
    if (!frame.valid() || leaves.empty() || leaves.size() != projected.size() || leaves.size() > kSunVsmMaxStrataLeaves) return false;
    std::array<SunSpot, 32> pages;
    const size_t count = std::min(requests.size(), pages.size());
    for (size_t i = 0; i < count; ++i) pages[i] = frame.contains(requests[i].page) ? spot(requests[i].page) : SunSpot{-1, 0, 0};
    int64_t left[2] = {int64_t(std::min<uint64_t>(remainingTests, uint64_t(1) << 40)), 0};
    const int64_t before = left[0];
    const ThreadMemory memory;
    const fl_arr_ShadowHit list = nemi_fdg_shadow_leaves_hits(flat(leaves), rects(projected), {const_cast<int64_t*>(&frame.windows[0].minX), 16},
                                                              items(std::span(pages).first(count)), int(std::min(limit, kMost)), {left, 2});
    remainingTests -= size_t(before - left[0]);
    static_assert(sizeof(SunVsmStrataDemandHit) == sizeof(ShadowHit) && offsetof(SunVsmStrataDemandHit, priority) == offsetof(ShadowHit, priority));
    const auto* hits = reinterpret_cast<const SunVsmStrataDemandHit*>(list.ptr);
    if (list.len) out.assign(hits, hits + list.len);
    return left[1] != 0;
}

bool SunVsmStrataPageTree::build(std::span<const SunVsmStrataLeaf> leaves, std::span<const SunVsmBounds> projected) {
    static_assert(sizeof(Node) == sizeof(ShadowTwig) && offsetof(Node, right) == offsetof(ShadowTwig, right));
    nodes_.clear();
    order_.clear();
    if (leaves.empty() || leaves.size() != projected.size() || leaves.size() > kSunVsmMaxStrataLeaves) return false;
    nodes_.resize(leaves.size() * 2);
    order_.resize(leaves.size());
    const SmallMemory memory;
    nodes_.resize(size_t(nemi_fdg_shadow_leaves_grow(flat(leaves), rects(projected), items(std::span(nodes_)), items(std::span(order_)))));
    if (nodes_.empty()) order_.clear();
    return valid();
}

bool SunVsmStrataPageTree::select(std::span<const SunVsmStrataLeaf> leaves, std::span<const SunVsmBounds> projected, SunVsmPage page,
                                  std::vector<SunVsmStrataPageRange>& out, size_t& visits, size_t maxVisits) const {
    out.clear();
    visits = 0;
    if (!valid() || !page.valid() || leaves.size() != order_.size() || projected.size() != order_.size()) return false;
    const auto list = room(leaves.size());
    int64_t seen = 0;
    const SmallMemory memory;
    const int count = nemi_fdg_shadow_leaves_tree_ranges(flat(leaves), rects(projected), items(std::span(nodes_)), items(std::span(order_)), spot(page),
                                                         flat(std::span<const SunVsmStrataPageRange>(list)), int64_t(std::min(maxVisits, kMost)), {&seen, 1});
    visits = size_t(seen);
    return take(count, list, out);
}

bool localVsmProjectStrataLeaves(std::span<const SunVsmStrataLeaf> leaves, const mat4& world, const LocalShadowProjection& projection,
                                 LocalVsmStrataProjection& out) {
    using Leaf = LocalVsmStrataProjection::Leaf;
    static_assert(sizeof(Leaf) == sizeof(LampRect) && offsetof(Leaf, how) == offsetof(LampRect, how));
    out = {};
    if (leaves.empty() || leaves.size() > kSunVsmMaxStrataLeaves || !projection.valid()) return false;
    out.leaves.resize(leaves.size());
    const SmallMemory memory;
    if (nemi_fdg_shadow_leaves_lamp(flat(leaves), flat(world), flat(projection), items(std::span(out.leaves)))) {
        out.map = projection.map;
        return true;
    }
    out = {};
    return false;
}

bool localVsmSelectStrataPageRanges(std::span<const SunVsmStrataLeaf> leaves, const LocalVsmStrataProjection& projected, LocalShadowPage page,
                                    size_t& remainingTests, std::vector<SunVsmStrataPageRange>& out) {
    out.clear();
    if (!page.valid() || page.map != projected.map || leaves.empty() || leaves.size() != projected.leaves.size() || leaves.size() > remainingTests) return false;
    remainingTests -= leaves.size();
    const auto list = room(leaves.size());
    const SmallMemory memory;
    return take(nemi_fdg_shadow_leaves_lamp_ranges(flat(leaves), items(std::span(projected.leaves)), page.x, page.y,
                                                   flat(std::span<const SunVsmStrataPageRange>(list))), list, out);
}

// ---- casters

namespace {

constexpr size_t kPacket = 1193, kLook = 40; // PACKET and LOOK of shadow_casters.fdg
static_assert(sizeof(SunVsmAnimationPacket) - offsetof(SunVsmAnimationPacket, morphTexture) == kPacket * 4 && sizeof(gfx::TextureHandle) == 4);
static_assert(offsetof(SunVsmAnimationPacket, windParameters) - offsetof(SunVsmAnimationPacket, morphTexture) == 6 * 4);
static_assert(offsetof(SunVsmAnimationPacket, bakedSample) - offsetof(SunVsmAnimationPacket, morphTexture) == 13 * 4);
static_assert(offsetof(SunVsmAnimationPacket, weights) - offsetof(SunVsmAnimationPacket, morphTexture) == 1057 * 4);
static_assert(sizeof(SunVsmCasterRecord) == sizeof(ShadowCaster) && offsetof(SunVsmCasterRecord, box) == offsetof(ShadowCaster, low) &&
              offsetof(SunVsmCasterRecord, morph) == offsetof(ShadowCaster, eye) && offsetof(SunVsmCasterRecord, vertex) == offsetof(ShadowCaster, vertex) &&
              offsetof(SunVsmCasterRecord, holeBase) == offsetof(ShadowCaster, hole_base) && offsetof(SunVsmCasterRecord, packet) == offsetof(ShadowCaster, packet) &&
              offsetof(SunVsmCasterRecord, fence) == offsetof(ShadowCaster, fence) && offsetof(SunVsmCasterRecord, world) == offsetof(ShadowCaster, world));

int ways(const SunVsmAnimationPacket& p) { return int(p.skin) | p.morph << 1 | p.baked << 2 | p.windRig << 3 | p.canopyWind << 4; }
int32_t* words(const SunVsmAnimationPacket& p) { return reinterpret_cast<int32_t*>(const_cast<gfx::TextureHandle*>(&p.morphTexture)); }

SunVsmCasterRecord flat(const SunVsmCasterDraw& d) {
    SunVsmCasterRecord r;
    r.geometry = int64_t(d.geometryRevision), r.material = int64_t(d.materialRevision), r.source = int64_t(d.sourceGeneration);
    r.stream = int64_t(d.vertexStreamRevision), r.motion = int64_t(d.animationRevision), r.instance = int64_t(d.instance);
    r.holes = int64_t(d.alphaEpoch), r.fence = int64_t(d.terrainFence);
    r.world = d.world, r.box = d.worldBox, r.morph = d.terrainMorph;
    r.vertex = int(d.vertex.id), r.index = int(d.index.id), r.first = int(d.firstIndex), r.count = int(d.indexCount), r.base = int(d.baseVertex);
    r.streamCount = int(d.vertexStreamCount), r.node = int(d.node), r.primitive = int(d.primitive), r.terrainCount = int(d.terrainVertexCount);
    r.holeBase = int(d.alphaBase.id), r.holeCover = int(d.alphaCoverage.id), r.holePipeline = int(d.alphaPipeline.id);
    r.pipeline = int(d.animationPipeline.id), r.manyPipeline = int(d.animationInstancedPipeline.id);
    r.layout = int(d.layout), r.flags = int(d.doubleSided) | d.staticCaster << 1 | d.terrainFixedBase << 2 | d.strataLeaves.valid() << 3;
    if (d.animation) r.ways = ways(*d.animation), r.canopy = d.animation->canopyVariant, r.packet = 0;
    if (d.alphaEpoch) r.look = 0;
    return r;
}

// One caster by itself, without a copy of its numbers.
struct One {
    SunVsmCasterRecord record;
    int32_t order = 0;
    fl_arr_ShadowCaster list;
    fl_arr_int first, words{};
    fl_arr_f32 numbers{}, looks{};
    explicit One(const SunVsmCasterDraw& d) : record(flat(d)), list{reinterpret_cast<ShadowCaster*>(&record), 1}, first{&order, 1} {
        if (d.animation) words = {render::words(*d.animation), int64_t(kPacket)}, numbers = {reinterpret_cast<float*>(words.ptr), words.len};
        if (d.alphaEpoch) looks = {const_cast<float*>(d.alphaU2.data()), int64_t(kLook)};
    }
    One(const One&) = delete;
    One& operator=(const One&) = delete;
};

struct All {
    fl_arr_ShadowCaster list;
    fl_arr_int order, words;
    fl_arr_f32 numbers, looks;
    explicit All(const SunVsmCasterRecords& r)
        : list{reinterpret_cast<ShadowCaster*>(const_cast<SunVsmCasterRecord*>(r.list.data())), int64_t(r.list.size())}, order(items(std::span(r.order))),
          words(items(std::span(r.packets))), numbers{reinterpret_cast<float*>(words.ptr), words.len}, looks(items(std::span(r.looks))) {}
};

void keep(const ShadowCast* from, int count, std::vector<SunVsmPageCast>& out) {
    static_assert(sizeof(ShadowCast) == sizeof(SunVsmPageCast));
    const auto* list = reinterpret_cast<const SunVsmPageCast*>(from);
    out.assign(list, list + count);
}
std::span<ShadowCast> casts(size_t n) {
    static thread_local std::vector<ShadowCast> list;
    if (list.size() < n) list.resize(n);
    return std::span(list).first(n);
}

} // namespace

#define ARGS(c) (c).list, (c).order, (c).words, (c).numbers, (c).looks
#define ARG1(c) (c).list, (c).first, (c).words, (c).numbers, (c).looks

bool SunVsmAnimationPacket::valid() const {
    const SmallMemory memory;
    return nemi_fdg_shadow_caster_moves(ways(*this), canopyVariant, {words(*this), int64_t(kPacket)}, {reinterpret_cast<float*>(words(*this)), int64_t(kPacket)});
}

bool SunVsmCasterDraw::valid() const {
    const One c(*this);
    const SmallMemory memory;
    return nemi_fdg_shadow_caster_good(*c.list.ptr, c.words, c.numbers, c.looks);
}

bool SunVsmCasterDraw::operator<(const SunVsmCasterDraw& b) const {
    const One x(*this), y(b);
    const SmallMemory memory;
    return nemi_fdg_shadow_casters_compare(ARG1(x), ARG1(y)) < 0;
}

bool sunVsmBatchableAnimation(const SunVsmCasterDraw& a) { return a.animation && nemi_fdg_shadow_caster_many(std::bit_cast<ShadowCaster>(flat(a))); }

bool sunVsmCompatibleAnimationBatch(const SunVsmCasterDraw& a, const SunVsmCasterDraw& b) {
    const One x(a), y(b);
    const SmallMemory memory;
    return nemi_fdg_shadow_casters_together(ARG1(x), ARG1(y));
}

void SunVsmCasterRecords::add(const SunVsmCasterDraw& d) {
    SunVsmCasterRecord& r = list.emplace_back(flat(d));
    order.push_back(int(list.size()) - 1);
    if (d.animation) {
        r.packet = int(packets.size());
        packets.insert(packets.end(), words(*d.animation), words(*d.animation) + kPacket);
    }
    if (d.alphaEpoch) {
        r.look = int(looks.size());
        looks.insert(looks.end(), d.alphaU2.begin(), d.alphaU2.end());
    }
}

void SunVsmCasterRecords::pop() {
    const SunVsmCasterRecord& r = list.back();
    if (r.packet >= 0) packets.resize(size_t(r.packet));
    if (r.look >= 0) looks.resize(size_t(r.look));
    list.pop_back();
    order.pop_back();
}

bool sunVsmSetCasterTransform(SunVsmCasterDraw& d, const mat4& world, float3 localMin, float3 localMax) {
    const One c(d);
    const SmallMemory memory;
    const ShadowPlaced b = nemi_fdg_shadow_caster_placed(*c.list.ptr, c.words, c.numbers, c.looks, flat(localMin), flat(localMax), flat(world));
    if (!b.how) return false;
    std::copy(std::begin(world.m), std::end(world.m), d.world.begin());
    d.worldBox = {b.low.x, b.low.y, b.low.z, b.high.x, b.high.y, b.high.z};
    return b.how > 1;
}

bool sunVsmContainsBounds(const SunVsmWorldBounds& envelope, const SunVsmWorldBounds& b) {
    return nemi_fdg_shadow_caster_within(flat(envelope.lo), flat(envelope.hi), flat(b.lo), flat(b.hi));
}

bool SunVsmCasterRoster::good(const SunVsmCasterRecords& r) {
    const All c(r);
    const SmallMemory memory;
    return nemi_fdg_shadow_caster_good(c.list.ptr[c.list.len - 1], c.words, c.numbers, c.looks);
}

bool SunVsmCasterRoster::compare(const SunVsmProjection& p, const SunVsmWorldBounds& envelope) {
    const bool known = previousRevision_ == p.spaceRevision;
    std::array<SunVsmBounds, 3 * kSunVsmMaxCasterChanges> dirty;
    int n[7]{};
    lightBounds_.resize(current_.size());
    excludedLight_.resize(excludedWorld_.size());
    {
        const ThreadMemory memory;
        if (!nemi_fdg_shadow_casters_seal(ARGS(All(records_)), ARGS(All(previous_)), known, axes(p), flat(envelope.lo), flat(envelope.hi), corners(excludedWorld_),
                                          rects(lightBounds_), rects(excludedLight_), rects(dirty), {n, 7})) return false;
    }
    std::vector<SunVsmCasterDraw> sorted;
    sorted.reserve(current_.size());
    for (const int i : records_.order) sorted.push_back(std::move(current_[size_t(i)]));
    current_.swap(sorted);
    stats_.casters = current_.size();
    stats_.excludedSources = excludedLight_.size();
    stats_.removed = size_t(n[0]), stats_.added = size_t(n[1]), stats_.unchanged = size_t(n[2]);
    stats_.staticCasters = size_t(n[3]), stats_.dynamicCasters = current_.size() - size_t(n[3]);
    const auto changes = [&](int part, std::vector<SunVsmCasterChange>& out, bool& full, size_t& count) {
        full = n[4 + part] < 0;
        for (int i = 0; i < n[4 + part]; ++i) {
            const auto& b = dirty[size_t(part) * kSunVsmMaxCasterChanges + size_t(i)];
            out.push_back({b, b});
        }
        count = out.size();
    };
    changes(0, changes_, stats_.fullInvalidation, stats_.dirtyRegions);
    changes(1, staticChanges_, stats_.staticFullInvalidation, stats_.staticDirtyRegions);
    changes(2, dynamicChanges_, stats_.dynamicFullInvalidation, stats_.dynamicDirtyRegions);
    return true;
}

size_t SunVsmCasterRoster::cast(SunVsmPage page, int domain, int limit, std::vector<SunVsmPageCast>& out) const {
    out.clear();
    if (!page.valid()) return 0;
    const auto list = casts(lightBounds_.size());
    int tested = 0;
    const SmallMemory memory;
    const int count = nemi_fdg_shadow_casters_cast(ARGS(All(records_)), rects(lightBounds_), spot(page), domain + 1, limit, items(list), {&tested, 1});
    keep(list.data(), count, out);
    return size_t(tested);
}

SunVsmCohortComparison SunVsmCasterCohort::compare(const SunVsmCasterRoster& candidate, uint64_t fence) const {
    using Result = SunVsmCohortComparison;
    if (!valid_) return Result::Unavailable;
    if (fence != fence_) return Result::Fence;
    if (candidate.stats().refusal != SunVsmCasterRefusal::None) return Result::Refused;
    if (candidate.draws().size() != records_.list.size()) return Result::Count;
    if (candidate.excludedWorldBounds().size() != exclusions_.size()) return Result::Exclusion;
    if (!eligible(candidate, fence)) return Result::InvalidRecord;
    try {
        std::vector<int32_t> order(records_.order.size());
        All other(candidate.records());
        other.order = items(std::span(order));
        const ThreadMemory memory;
        if (!nemi_fdg_shadow_casters_same(ARGS(All(records_)), ARGS(other))) return Result::Record;
        return nemi_fdg_shadow_casters_same_boxes(corners(exclusions_), corners(candidate.excludedWorldBounds())) ? Result::Match : Result::Exclusion;
    } catch (...) {
        return Result::Allocation;
    }
}

size_t sunVsmSplitStaticBudget(size_t total, bool history, size_t previousStaticMisses, size_t previousDynamicMisses, bool staticDirty, bool dynamicDirty) {
    return size_t(nemi_fdg_shadow_still_share(int(total), history, int(std::min(previousStaticMisses, kMost)), int(std::min(previousDynamicMisses, kMost)),
                                              staticDirty, dynamicDirty));
}

size_t sunVsmRemainingPageBudget(size_t total, size_t scheduled) { return size_t(nemi_fdg_shadow_rest(int(total), int(std::min(scheduled, kMost)))); }

size_t virtualShadowDirectionalQuota(size_t total, bool directional, bool local, uint64_t fence) {
    return size_t(nemi_fdg_shadow_sun_share(int(total), directional, local, fence % 2 == 0));
}

bool LocalVsmCasterRoster::update(const LocalShadowProjectionSet& set, std::span<const SunVsmCasterDraw> draws, std::span<const SunVsmWorldBounds> excludedWorld,
                                  const SunVsmWorldBounds& envelope, bool known, bool& full, size_t& changed, std::vector<Change>& changes,
                                  std::vector<LocalShadowBounds>& excluded) {
    if (accepted_) std::swap(records_, previous_);
    accepted_ = false;
    records_.clear();
    for (const auto& d : draws) records_.add(d);
    std::array<LampView, kLocalShadowLayers> views;
    std::array<bool, kLocalShadowLayers> live;
    for (size_t i = 0; i < views.size(); ++i) views[i] = flat(set.projections[i]), live[i] = set.frame.maps[i].valid();
    std::array<LampTouch, kSunVsmMaxCasterChanges> dirty;
    int n[7]{};
    bool good;
    {
        const ThreadMemory memory;
        good = nemi_fdg_shadow_casters_lamp_seal(ARGS(All(records_)), ARGS(All(previous_)), known, items(std::span(views)), items(std::span(live)),
                                                 flat(envelope.lo), flat(envelope.hi), corners(excludedWorld), items(std::span(dirty)), {n, 7});
    }
    if (good && !excludedWorld.empty()) {
        std::vector<LocalShadowWorldBounds> boxes;
        std::vector<LocalShadowCoveredBox> covered;
        for (const auto& b : excludedWorld) boxes.push_back({b.lo, b.hi});
        good = localShadowProjectBoxes(set, boxes, covered) && covered.size() <= kVirtualShadowMaxExcludedBounds;
        if (good) for (const auto& c : covered) excluded.push_back({set.frame.maps[size_t(c.layer)], c.minX, c.minY, c.maxX, c.maxY});
    }
    if (!good) return forget(), false;
    full = n[4] < 0;
    changed += size_t(n[0]) + size_t(n[1]);
    for (int i = 0; i < n[4]; ++i) {
        const LampTouch& t = dirty[size_t(i)];
        const LocalShadowBounds b{set.frame.maps[size_t(t.layer)], t.rect.low_x, t.rect.low_y, t.rect.high_x, t.rect.high_y};
        changes.push_back({b, b});
    }
    return true;
}

size_t LocalVsmCasterRoster::cast(std::span<const LocalShadowCoveredBox> covered, LocalShadowPage page, int limit, std::vector<SunVsmPageCast>& out) const {
    out.clear();
    if (!page.valid()) return 0;
    const auto list = casts(covered.size());
    int tested = 0;
    const SmallMemory memory;
    const int count = nemi_fdg_shadow_casters_lamp_cast(ARGS(All(records_)), {reinterpret_cast<LampTouch*>(const_cast<LocalShadowCoveredBox*>(covered.data())), int64_t(covered.size())},
                                                        page.layer, page.x, page.y, limit, items(list), {&tested, 1});
    keep(list.data(), count, out);
    return size_t(tested);
}

} // namespace nemi::render
