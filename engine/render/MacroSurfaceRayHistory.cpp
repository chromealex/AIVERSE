// Receivers of reliefs in two frames and the budgets of their rays: engine/fledge/relief_history.fdg and relief_budget.fdg. This file hands
// over the numbers and says which objects are the same.
#include "MacroSurfaceRayCalls.h"
#include "MacroSurfaceRayRasterBudget.h"
#include "MacroSurfaceRayTriangleLargeResolve.h"

namespace nemi::render::macro {
using namespace nemi::fledge::detail;
namespace {

static_assert(sizeof(ReceiverReplayGovernor) == sizeof(ReceiverLoad) && offsetof(ReceiverReplayGovernor, throttled) == offsetof(ReceiverLoad, stopped));
static_assert(sizeof(SurfaceRayPlanarBudgetGovernor) == sizeof(SiteCap) && offsetof(SurfaceRayPlanarBudgetGovernor, targetMs) == offsetof(SiteCap, wish) &&
              offsetof(SurfaceRayPlanarBudgetGovernor, cap) == offsetof(SiteCap, cap) && offsetof(SurfaceRayPlanarBudgetGovernor, judged) == offsetof(SiteCap, judged));
static_assert(sizeof(SurfaceRayBudgetLimits) == sizeof(RayLimits) && offsetof(SurfaceRayBudgetLimits, memberLimit) == offsetof(RayLimits, draws) &&
              offsetof(SurfaceRayBudgetLimits, timingFresh) == offsetof(RayLimits, fresh));
static_assert(sizeof(SurfaceRayPlanarSchedule) == sizeof(SitePlan) && sizeof(ReceiverMotionMapping) == 80);

int32_t most(uint32_t v) { return int32_t(std::min(v, uint32_t(kMost))); }

// The place of an object in the list of those that were met, from 1; 0 if there is none.
template <class T> int32_t number(std::vector<const SurfaceRayHistoryProof*>& met, const SurfaceRayHistoryProof& p, T SurfaceRayHistoryProof::* field) {
    if (!(p.*field)) return 0;
    for (size_t i = 0; i < met.size(); ++i)
        if (sameSurfaceRayImmutableOwner(met[i]->*field, p.*field)) return int32_t(i + 1);
    met.push_back(&p);
    return int32_t(met.size());
}

const FlatReceivers& pair(const SurfaceRayHistoryProof& a, const SurfaceRayHistoryProof& b, const mat4& worldA, const mat4& worldB) {
    FlatReceivers& out = receivers();
    out.add(a, worldA), out.add(b, worldB);
    return out;
}

bool good(std::span<const TemporalReceiverSource> sources, bool small) noexcept {
    if (sources.empty() || sources.size() > maxTemporalReceiverSources) return false;
    FlatReceivers& flat = receivers();
    flat.add(sources);
    return nemi_fdg_receiver_table(items(std::span(flat.all)), small);
}

} // namespace

FlatReceivers& receivers() {
    static thread_local FlatReceivers list;
    list.all.clear(), list.graphs.clear(), list.charts.clear(), list.patches.clear(), list.programs.clear();
    return list;
}

void FlatReceivers::add(const SurfaceRayHistoryProof& p, const mat4& world) {
    ReliefReceiver r{};
    r.world = same<::mat4>(world), r.projection = same<::mat4>(p.projection);
    r.geometry = p.geometryRevision, r.material = p.materialRevision;
    r.ray = value(p.ray), r.feature = p.featureMetres, r.jitter = value(p.jitterUv);
    r.vertices = p.vertex.id, r.indices = p.index.id;
    r.first = int32_t(p.firstIndex), r.count = most(p.indexCount), r.start = p.baseVertex;
    r.width = most(p.width), r.height = most(p.height);
    r.graph = number(graphs, p, &SurfaceRayHistoryProof::generation);
    r.chart = number(charts, p, &SurfaceRayHistoryProof::planarChart);
    r.patch = number(patches, p, &SurfaceRayHistoryProof::trianglePatch);
    r.program = number(programs, p, &SurfaceRayHistoryProof::planarProgram);
    r.program_own = p.planarProgram && !p.planarProgram.owner_before(p.generation) && !p.generation.owner_before(p.planarProgram);
    r.parallel = p.orthographic, r.zero_to_one = p.zeroToOne, r.jittered = p.nativeJitterGrid, r.paired = p.strataPairedOnly;
    all.push_back(r);
}

void FlatReceivers::add(const TemporalReceiverSource& s) {
    add(s.graphHistory, s.world);
    ReliefReceiver& r = all.back();
    r.entity = s.key.entity, r.space = s.key.modelNamespace, r.revision = s.revision, r.owner = s.owner;
    r.node = s.key.node, r.mesh = s.key.mesh, r.primitive = s.key.primitive, r.key_first = s.key.firstIndex, r.key_count = s.key.indexCount;
    r.mode = s.mode;
    r.brief = s.key.frameLocal, r.cluster = s.key.strataCluster, r.remembers = s.historyEligible, r.graph_only = s.graphCurrentOnly;
    r.patch_named = s.key.modelNamespace == uint64_t(reinterpret_cast<uintptr_t>(s.graphHistory.trianglePatch.get()));
}

// ---- matrices

bool rigidTemporalTransform(const mat4& m) noexcept {
    return nemi_fdg_matrix_rigid(value(m));
}

bool validRigidTemporalFrame(const RigidTemporalFrame& f) noexcept {
    return f.certified && !f.identity.uncertain && !f.identity.surfaceGraphMembers && f.identity.count > 0 && f.identity.count <= maxRigidTemporalMembers &&
           f.identity.count == f.identity.depthMembers && rigidTemporalTransform(f.world);
}

namespace {
bool carried(const mat4& view, const mat4& before, const mat4& now, mat4& out) {
    const SmallMemory memory;
    const GoodMatrix r = nemi_fdg_matrix_carried(value(view), value(before), value(now));
    if (r.good) out = matrix(r.m);
    return r.good;
}
} // namespace

bool rigidMacroPreviousProjection(const RigidTemporalFrame& previous, const RigidTemporalFrame& current, const mat4& previousViewProjection, mat4& out) noexcept {
    if (!validRigidTemporalFrame(previous) || !validRigidTemporalFrame(current) || previous.identity != current.identity || sameTemporalTransform(previous.world, current.world))
        return false;
    return carried(previousViewProjection, previous.world, current.world, out);
}

// ---- points of two frames

bool validSurfaceRayNativeJitter(float2 uv, uint32_t width, uint32_t height) noexcept {
    return nemi_fdg_receiver_good_jitter(value(uv), most(width), most(height));
}

bool validSurfaceRayHistoryProof(const SurfaceRayHistoryProof& p) noexcept {
    if (!p.generation) return false;
    FlatReceivers& flat = receivers();
    flat.add(p, {});
    return nemi_fdg_receiver_proven(flat.all[0]);
}

bool sameSurfaceRayHistoryGeneration(const SurfaceRayHistoryProof& a, const SurfaceRayHistoryProof& b) noexcept {
    const mat4 any;
    const FlatReceivers& flat = pair(a, b, any, any);
    return nemi_fdg_receiver_same_relief(flat.all[0], flat.all[1]);
}

bool surfaceRayHistoryPixelShift(const SurfaceRayHistoryProof& previous, const SurfaceRayHistoryProof& current, const mat4& previousWorld, const mat4& currentWorld,
                                 float2& out) noexcept {
    const FlatReceivers& flat = pair(previous, current, previousWorld, currentWorld);
    const SmallMemory memory;
    const ReliefShift s = nemi_fdg_receiver_shift(flat.all[0], flat.all[1], value(previousWorld), value(currentWorld));
    out = {s.pixels.x, s.pixels.y};
    return s.good;
}

bool surfaceRayPointInverse(const mat4& a, mat4& inv) noexcept {
    const SmallMemory memory;
    const GoodMatrix r = nemi_fdg_matrix_back(value(a));
    if (r.good) inv = matrix(r.m);
    return r.good;
}

bool surfaceRayHistoryPointProjection(const SurfaceRayHistoryProof& previous, const SurfaceRayHistoryProof& current, const mat4& previousWorld, const mat4& currentWorld,
                                      mat4& mapped, mat4& inverse, float& tolerance, mat4* priorClip) noexcept {
    const FlatReceivers& flat = pair(previous, current, previousWorld, currentWorld);
    const SmallMemory memory;
    const PointMap m = nemi_fdg_receiver_point_map(flat.all[0], flat.all[1], value(previousWorld), value(currentWorld));
    tolerance = m.reach;
    if (!m.good) return false;
    mapped = matrix(m.mapped), inverse = matrix(m.back);
    if (priorClip) *priorClip = matrix(m.motion);
    return true;
}

bool surfaceRayPointUnproject(const mat4& inv, float2 uv, float depth, bool zeroToOne, float3& out, float* reserve) noexcept {
    const SmallMemory memory;
    const WorldPoint p = nemi_fdg_receiver_unproject(value(inv), value(uv), depth, zeroToOne);
    if (reserve) *reserve = std::max(p.unsure, 0.f);
    if (!p.good || (reserve && p.unsure < 0.f)) return false;
    out = same<float3>(p.at);
    return true;
}

bool surfaceRayHistoryPointCandidate(const mat4& currentInverse, const mat4& priorMapped, float2 currentUv, float currentDepth, bool zeroToOne, uint32_t width, uint32_t height,
                                     SurfaceRayPointCandidate& out) noexcept {
    const SmallMemory memory;
    const PointBefore p = nemi_fdg_receiver_candidate(value(currentInverse), value(priorMapped), value(currentUv), currentDepth, zeroToOne, most(width), most(height));
    out = p.good ? SurfaceRayPointCandidate{uint32_t(p.x), uint32_t(p.y), same<float2>(p.uv), p.depth} : SurfaceRayPointCandidate{};
    return p.good;
}

bool surfaceRayHistoryPointMatch(const mat4& currentInverse, const mat4& priorInverse, float2 currentUv, float2 priorUv, float currentDepth, float priorDepth, bool zeroToOne,
                                 float limit) noexcept {
    return nemi_fdg_receiver_same_point(value(currentInverse), value(priorInverse), value(currentUv), value(priorUv), currentDepth, priorDepth, zeroToOne, limit);
}

// ---- the table of receivers

bool validTemporalReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept { return good(sources, false); }
bool validCompactReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept { return good(sources, true); }

bool nativeGraphJitterFrameMatches(std::span<const TemporalReceiverSource> sources, const mat4& projection, uint32_t width, uint32_t height, float2 phase) noexcept {
    FlatReceivers& flat = receivers();
    flat.add(sources);
    return nemi_fdg_receiver_one_jitter(items(std::span(flat.all)), value(projection), most(width), most(height), value(phase));
}

bool temporalReceiverDepthMatch(float replay, float native) noexcept {
    return nemi_fdg_receiver_same_depth(replay, native);
}

const TemporalReceiverSource* decodeTemporalReceiver(float4 pixel, float nativeDepth, std::span<const TemporalReceiverSource> sources) noexcept {
    const auto* source = temporalReceiverByOwner(sources, nemi_fdg_receiver_owner_at(value(pixel), nativeDepth));
    if (!source) return nullptr;
    FlatReceivers& flat = receivers();
    flat.add(*source);
    return nemi_fdg_receiver_fits_route(flat.all[0], pixel.w) ? source : nullptr;
}

const TemporalReceiverSource* matchPreviousTemporalReceiver(const TemporalReceiverSource& current, std::span<const TemporalReceiverSource> previous) noexcept {
    FlatReceivers& flat = receivers();
    flat.add(current), flat.add(previous);
    const int32_t i = nemi_fdg_receiver_before(items(std::span(flat.all)));
    return i < 1 ? nullptr : &previous[size_t(i - 1)];
}

bool temporalReceiverPreviousProjection(const TemporalReceiverSource& previous, const TemporalReceiverSource& current, const mat4& previousViewProjection, mat4& out) noexcept {
    return matchPreviousTemporalReceiver(current, std::span(&previous, 1)) && carried(previousViewProjection, previous.world, current.world, out);
}

uint32_t buildReceiverMotionMappings(std::span<const TemporalReceiverSource> current, std::span<const TemporalReceiverSource> previous, const mat4& previousViewProjection,
                                     ReceiverMotionMappings& out, const GraphReceiverMappingContext* graph, uint32_t* graphMapped, uint32_t* pointMapped) noexcept {
    out = {};
    RowsMade made{};
    if (!current.empty() && !previous.empty() && current.size() <= maxTemporalReceiverSources && previous.size() <= maxTemporalReceiverSources) {
        FlatReceivers& flat = receivers();
        flat.add(current), flat.add(previous);
        HistoryView v{};
        v.before = same<::mat4>(previousViewProjection);
        if (graph) {
            v.graphs = true, v.points = graph->pointHistory, v.jittered = graph->nativeJitterHistory;
            v.projection = same<::mat4>(graph->projection);
            v.width = most(graph->width), v.height = most(graph->height);
            v.jitter = value(graph->currentJitterUv), v.jitter_before = value(graph->previousJitterUv);
        }
        const SmallMemory memory;
        made = nemi_fdg_receiver_rows(items(std::span(flat.all)), int32_t(current.size()), v, view(std::span<const float>(out[0].owners, out.size() * 20)));
    }
    if (graphMapped) *graphMapped = uint32_t(made.graphs);
    if (pointMapped) *pointMapped = uint32_t(made.points);
    return uint32_t(made.all);
}

bool packTemporalReceiverHistory(float4 raw, float4& out) noexcept {
    const SmallMemory memory;
    out = same<float4>(nemi_fdg_receiver_pack(value(raw)));
    return out.w != 0.f;
}

bool unpackTemporalReceiverHistory(float4 packed, float4& raw) noexcept {
    const SmallMemory memory;
    raw = same<float4>(nemi_fdg_receiver_unpack(value(packed)));
    return raw.w != 0.f;
}

void ReceiverReplayGovernor::observe(uint64_t sequence, double gpuMs, double targetMs, bool fresh) noexcept {
    const SmallMemory memory;
    *this = same<ReceiverReplayGovernor>(nemi_fdg_receiver_load(value(*this), sequence, gpuMs, targetMs, fresh));
}

// ---- budgets

SurfaceRayPlanarSchedule makeSurfaceRayPlanarSchedule(uint32_t w, uint32_t h, uint32_t cap, uint64_t ordinal, bool rotating) noexcept {
    const SmallMemory memory;
    return same<SurfaceRayPlanarSchedule>(nemi_fdg_relief_sites(w, h, cap, ordinal, rotating));
}

bool surfaceRayPlanarScheduledSite(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t stride, uint32_t phaseCode) noexcept {
    return nemi_fdg_relief_asks(x, y, w, h, stride, phaseCode);
}

bool SurfaceRayPlanarBudgetGovernor::observe(uint64_t seq, double ms, uint64_t fence, uint64_t completed, double target) noexcept {
    const SmallMemory memory;
    *this = same<SurfaceRayPlanarBudgetGovernor>(nemi_fdg_relief_site_cap(value(*this), seq, ms, fence, completed, target));
    return judged;
}

uint32_t surfaceRayTriangleLargeSiteCap(uint32_t viewCap, uint32_t faces) noexcept {
    return uint32_t(nemi_fdg_relief_patch_sites(viewCap, faces));
}

bool compactSurfaceRayTriangleMappings(const ReceiverMotionMappings& rows, SurfaceRayTriangleLargeMappings& out) noexcept {
    return nemi_fdg_relief_pack_rows(view(std::span<const float>(rows[0].owners, rows.size() * 20)), view(std::span<const float>(out[0].owners, out.size() * 20)));
}

SurfaceRayBudgetLimits fixedSurfaceRayLimits(uint64_t requested) noexcept {
    const SmallMemory memory;
    return same<SurfaceRayBudgetLimits>(nemi_fdg_relief_limits(requested));
}

SurfaceRayBudgetLimits SurfaceRayBudgetGovernor::observe(uint32_t w, uint32_t h, uint64_t authored, uint64_t frame, uint64_t sequence, double gpuMs, uint64_t readFence,
                                                         uint64_t completedFence) noexcept {
    const SmallMemory memory;
    const RayLoad r = nemi_fdg_relief_load(value(state_), most(w), most(h), authored, frame, sequence, gpuMs, readFence, completedFence);
    state_ = same<State>(r.turns);
    return same<SurfaceRayBudgetLimits>(r.limits);
}

bool SurfaceRayRasterBudget::charge(uint32_t w, uint32_t h, uint64_t indices, uint32_t members) noexcept {
    const uint64_t cost = nemi_fdg_relief_cost(w, h, indices, members, remainingSites_, remainingDraws_);
    if (!cost) {
        ++stats.budgetRejected;
        return false;
    }
    remainingSites_ -= cost, remainingDraws_ -= members;
    stats.chargedSites += cost, stats.attempts += members;
    return true;
}

bool SurfaceRayRasterBudget::admitReplay(uint64_t pixels, uint64_t samples, uint64_t indices, uint32_t members) noexcept {
    const bool fits = nemi_fdg_relief_fits_twice(pixels, samples, indices, members, remainingSites_, remainingDraws_);
    stats.replayBudgetRejected += !fits;
    return fits;
}

bool SurfaceRayRasterBudget::admitTemporalReceivers(uint64_t pixels, uint64_t indices, uint32_t members) noexcept {
    const bool fits = nemi_fdg_relief_fits_once(pixels, indices, members, remainingSites_, remainingDraws_);
    stats.temporalReceiverBudgetRejected += !fits;
    return fits;
}
} // namespace nemi::render::macro
