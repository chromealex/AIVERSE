// What trees on the graphics device need and what the ways to ask cost: morton_routes.fdg, route_costs.fdg.
#include "engine/spatial/MortonBatchTrialBudget.h"
#include "engine/spatial/MortonBatchWorkload.h"
#include "engine/spatial/MortonSnapshotDelta.h"
#include "engine/fledge/HeldObject.h"
#include <bit>

namespace nemi::spatial {
using namespace fledge::detail;
using fledge::sameLayout;

namespace {
template<class T> fl_arr_f32 floats(const T* list, size_t count) { return {const_cast<float*>(reinterpret_cast<const float*>(list)), int64_t(count * sizeof(T) / 4)}; }
template<class T> fl_arr_u32 words(const T* list, size_t count) { return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(list)), int64_t(count * sizeof(T) / 4)}; }
template<class T> fl_arr_u64 longs(const T* list, size_t count) { return {const_cast<uint64_t*>(reinterpret_cast<const uint64_t*>(list)), int64_t(count * sizeof(T) / 8)}; }
template<class Array, class T> Array rows(const T* list, size_t count) {
    using Item = std::remove_pointer_t<decltype(Array::ptr)>;
    static_assert(sizeof(Item) == sizeof(T) && alignof(Item) == alignof(T));
    return {const_cast<Item*>(reinterpret_cast<const Item*>(list)), int64_t(count)};
}
template<class To, class From> To same(const From& x) {
    To out;
    static_assert(sizeof(To) == sizeof(From));
    std::memcpy(static_cast<void*>(&out), &x, sizeof(To));
    return out;
}
} // namespace

MortonSnapshotRoute chooseMortonSnapshotRoute(bool ready, const MortonSnapshotStamp& old, const MortonSnapshotUpdate& next) {
    return MortonSnapshotRoute(nemi_fdg_morton_route(ready, same<::MortonStamp>(old), same<::MortonUpdate>(next)));
}
bool proposeMortonDelta(const MortonDeltaState& old, uint64_t scene, uint64_t storage, uint64_t sourceEpoch, std::span<const MortonOrdinalIdentity> names,
                        std::span<const GpuBounds> bounds, MortonDeltaProposal& out) {
    MortonSnapshotUpdate update;
    GpuBounds domain = old.domain;
    if (bounds.size() > 4096) return false;
    std::vector<uint32_t> dirty(bounds.size());
    {
        const ThreadMemory memory;
        if (!nemi_fdg_morton_step(longs(old.identities.data(), old.identities.size()), floats(old.bounds.data(), old.bounds.size()), old.sourceEpoch,
                                  same<::MortonStamp>(old.stamp), longs(names.data(), names.size()), floats(bounds.data(), bounds.size()), sourceEpoch, scene,
                                  storage, floats(&domain, 1), words(dirty.data(), dirty.size()), sameLayout<fl_arr_MortonUpdate>(update)))
            return false;
    }
    dirty.resize(update.dirtyCount);
    // `out` may be what `names` and `bounds` lie in.
    MortonDeltaState next{update.stamp, sourceEpoch, domain, {names.begin(), names.end()}, {bounds.begin(), bounds.end()}};
    out = {std::move(next), update, std::move(dirty)};
    return true;
}

bool MortonBatchTrialLimits::valid() const { return nemi_fdg_trials_fine(same<::TrialLimits>(*this)); }
bool MortonBatchTrialBudget::reserve(uint64_t frame, uint32_t instances, uint64_t nodes, uint32_t capacity, const MortonBatchTrialLimits& limits) {
    return nemi_fdg_trial(sameLayout<fl_arr_TrialState>(state_), same<::TrialLimits>(limits), frame, instances, nodes, capacity);
}

bool MortonMeasuredRoute::prepare(const MortonTimingKey& key, uint64_t frame) {
    return nemi_fdg_way_prepare(sameLayout<fl_arr_WayKey>(key_), rows<fl_arr_WayCost>(estimates_.data(), estimates_.size()),
                                same<::WayKey>(Key{key.workload, key.epoch, frame, key.count, 0}));
}
bool MortonMeasuredRoute::record(const MortonTimingKey& key, MortonCostRoute route, uint64_t frame, double cpuMs, double gpuMs, SpatialMeasurement source) {
    return nemi_fdg_way_record(sameLayout<fl_arr_WayKey>(key_), rows<fl_arr_WayCost>(estimates_.data(), estimates_.size()),
                               same<::WayKey>(Key{key.workload, key.epoch, frame, key.count, 0}), int32_t(route), int32_t(source), cpuMs, gpuMs);
}
MortonRouteEstimate MortonMeasuredRoute::estimate(MortonCostRoute route) const {
    return same<MortonRouteEstimate>(nemi_fdg_way_estimate(same<::WayKey>(key_), rows<fl_arr_WayCost>(estimates_.data(), estimates_.size()), int32_t(route)));
}
bool MortonMeasuredRoute::prefer(MortonCostRoute route, bool parity, bool admitted) {
    return nemi_fdg_way_prefer(sameLayout<fl_arr_WayKey>(key_), rows<fl_arr_WayCost>(estimates_.data(), estimates_.size()), int32_t(route), parity && admitted);
}

bool MortonBatchWorkload::valid() const { return nemi_fdg_work_class_fine(words(this, 1)); }
bool classifyMortonBatchWorkload(std::span<const GpuBounds> bounds, const GpuQueryParams& query, const float (&vp)[16], uint32_t width, uint32_t height,
                                 MortonBatchWorkload& out) {
    const ThreadMemory memory;
    return nemi_fdg_work_class(floats(bounds.data(), bounds.size()), floats(&query, 1), words(&query, 1), view(vp), width, height, words(&out, 1));
}
MortonBatchCostBank::Entry* MortonBatchCostBank::find(const MortonBatchWorkload& key) {
    const int at = nemi_fdg_work_place(words(classes_.data(), classes_.size()), words(&key, 1));
    return at < 0 ? nullptr : &entries_[size_t(at)];
}
MortonBatchCostBank::Entry* MortonBatchCostBank::prepare(const MortonBatchWorkload& key, uint64_t frame, bool create) {
    const int at = nemi_fdg_work_use(words(classes_.data(), classes_.size()), longs(used_.data(), used_.size()), words(&key, 1), frame, create);
    if (at < 0) return nullptr;
    Entry& e = entries_[size_t(at & 255)];
    if (at > 255) e = {}; // costs of another class, or of a time that is still to come
    return e.policy.prepare(timingKey(key), frame) ? &e : nullptr;
}

bool SpatialWorkload::valid() const { return nemi_fdg_box_work_fine(same<::BoxWork>(*this)); }
bool SpatialCalibration::record(const SpatialWorkload& w, SpatialBackend backend, SpatialMeasurement source, const SpatialCostSample& s, uint64_t tick, uint64_t maxGap) {
    double cost[] = {s.buildUs, s.updateUs, s.queryUs, s.compactUs, s.transferUs, s.syncUs, s.switchUs};
    const size_t count = profiles_.size();
    if (count < capacity_) profiles_.emplace_back();
    const int got = nemi_fdg_box_measure(rows<fl_arr_BoxCost>(profiles_.data(), profiles_.size()), int32_t(count), same<::BoxWork>(w), int32_t(backend),
                                         int32_t(source), {cost, 7}, tick, maxGap);
    profiles_.resize(got < 0 ? count : size_t(got));
    return got >= 0;
}
const SpatialProfile* SpatialCalibration::find(const SpatialWorkload& w, SpatialBackend b, uint64_t now, uint32_t minimumSamples, uint64_t maxAge) const {
    const int at = nemi_fdg_box_measured(rows<fl_arr_BoxCost>(profiles_.data(), profiles_.size()), same<::BoxWork>(w), int32_t(b), now, minimumSamples, maxAge);
    return at < 0 ? nullptr : &profiles_[size_t(at)];
}

SpatialRouteDecision chooseSpatialRoute(const SpatialWorkload& w, std::span<const SpatialCandidate> candidates, const SpatialCalibration& calibration,
                                        const SpatialRoutePolicy& p, SpatialBackend current, uint64_t now, uint64_t lastSwitch) {
    std::vector<::BoxWay> ways;
    for (const SpatialCandidate& c : candidates) {
        ::BoxWay way{};
        way.cpu = c.peakCpuBytes, way.gpu = c.peakGpuBytes, way.work = c.logicalWork;
        way.backend = uint8_t(c.backend), way.usable = c.supported && c.parityCertified && c.transferSupported;
        ways.push_back(way);
    }
    ::BoxPolicy policy{};
    policy.cpu = p.maxCpuBytes, policy.gpu = p.maxGpuBytes, policy.work = p.maxWork, policy.dwell = p.minDwell, policy.age = p.maxSampleAge;
    policy.win = p.minImprovement, policy.samples = p.minimumSamples, policy.horizon = p.horizon;
    policy.allow_gpu = p.allowGpu, policy.authoritative = p.authoritative, policy.fallback = uint8_t(p.fallback);
    const auto known = calibration.profiles();
    const ::BoxRoute got = nemi_fdg_box_route(same<::BoxWork>(w), {ways.data(), int64_t(ways.size())}, rows<fl_arr_BoxCost>(known.data(), known.size()), policy,
                                               int32_t(current), now, lastSwitch);
    return {SpatialBackend(got.backend), SpatialRouteReason(got.reason), got.cost};
}

} // namespace nemi::spatial
