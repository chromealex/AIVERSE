// water_budget.fdg, ripple_plan.fdg and water_looks.fdg for the renderer.
#include "engine/fledge/Call.h"
#include "engine/gfx/GpuTier.h"
#include "engine/render/NereidCapturePolicy.h"
#include "engine/render/NereidMobileLite.h"
#include "engine/render/NereidRangeBatch.h"
#include "engine/render/NereidRangeBounds.h"
#include "engine/render/NereidRippleAtlas.h"
#include "engine/render/NereidRippleFeedback.h"
#include "engine/render/NereidSurfaceResident.h"
#include "engine/render/NereidWaterGovernor.h"
#include "engine/render/NereidWaterReflectionPolicy.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <mutex>

namespace nemi::render {
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::value;

static_assert(sizeof(NereidWaterBudget) == sizeof(WaterBudget) && offsetof(NereidWaterBudget, distantRippleCapacity) == offsetof(WaterBudget, capacity) &&
              offsetof(NereidWaterBudget, reflectionPairMaxBytes) == offsetof(WaterBudget, pair_bytes));
static NereidWaterBudget budgetOf(const WaterBudget& b) { return value(b); }
template <class T> static fledge::detail::Items one(T& item) { return items(std::span(&item, 1)); }

NereidWaterBudget nereidWaterBudget(NereidWaterTier tier) { return budgetOf(nemi_fdg_water_budget(int(tier))); }
float nereidWaterMarker(NereidWaterTier tier) { return nemi_fdg_water_mark(int(tier)); }
float nereidWaterMarker(const NereidWaterBudget& b) { return nemi_fdg_water_mark_of(b.footprintScale); }
uint64_t nereidReflectionPairBytes(int w, int h, unsigned a, unsigned b) { return nemi_fdg_water_pair_bytes(w, h, int(a), int(b)); }
bool nereidDualReflectionHeadroom(int fps, double cost, bool gpuMeasured) { return nemi_fdg_water_room_for_two(fps, cost, gpuMeasured); }

void NereidReflectionFade::reset(unsigned divisor) { nemi_fdg_water_fade_from(items(std::span(fade_)), int(std::min(divisor, 4u))); }
void NereidReflectionFade::advance(unsigned divisor) { nemi_fdg_water_fade_on(items(std::span(fade_)), int(std::min(divisor, 4u))); }
float NereidReflectionFade::weight() const { return nemi_fdg_water_fade_weight(fade_[2]); }
bool NereidReflectionFade::settled() const { return nemi_fdg_water_faded(items(std::span(fade_))); }

bool NereidWaterTransition::settled() const { return frame_ >= int(durationFrames) && nemi_fdg_water_faded(items(std::span(fade_))); }
void NereidWaterTransition::reset() { frame_ = nemi_fdg_water_still(items(std::span(way_)), items(std::span(fade_))); }
const NereidWaterBudget& NereidWaterTransition::advance(NereidWaterTier target, bool enabled, bool fadeReflection, uint64_t dualMaxBytes) {
    if (!enabled) reset();
    else frame_ = nemi_fdg_water_go(items(std::span(way_)), items(std::span(fade_)), frame_, int(target), fadeReflection, dualMaxBytes);
    return way_[0];
}

static NereidRipplePresentationBudget shareOf(const RingShare& s) { return {uint32_t(s.count), s.last}; }
NereidRipplePresentationBudget nereidRipplePresentationBudget(float capacity) { return shareOf(nemi_fdg_water_share(capacity)); }
NereidRipplePresentationBudget nereidDistantRipplePresentationBudget(const NereidWaterBudget& b, double x, double z, double minX, double maxX, double minZ,
                                                                     double maxZ) {
    return shareOf(nemi_fdg_water_share_at(b.distantRippleCapacity, b.distantRippleBudget, x, z, minX, maxX, minZ, maxZ));
}

void NereidWaterGovernor::setTargetFps(int fps) {
    static_assert(sizeof(State) == sizeof(WaterGuard) && offsetof(State, fps) == offsetof(WaterGuard, fps) && offsetof(State, tier) == offsetof(WaterGuard, tier) &&
                  offsetof(State, transitionGpuMeasured) == offsetof(WaterGuard, measured));
    nemi_fdg_water_guard_for(one(state_), fps);
}
bool NereidWaterGovernor::observe(NereidWaterFrameSample s) { return nemi_fdg_water_watch(one(state_), s.serial, s.revision, s.cpuMs, s.gpuMs, s.waterVisible); }

bool NereidWaterSampleQueue::put(int camera, const NereidWaterFrameSample& s, bool waiting) {
    static_assert(sizeof(Entry) == sizeof(WaterPicture) && offsetof(Entry, camera) == offsetof(WaterPicture, camera) &&
                  offsetof(Entry, waiting) == offsetof(WaterPicture, waits));
    if (!nemi_fdg_water_wait(items(std::span(entries_)), count_, lastSubmitted_, {s.serial, s.revision, s.cpuMs, s.gpuMs, camera, s.waterVisible, waiting})) return false;
    ++count_;
    lastSubmitted_ = s.serial;
    return true;
}
int NereidWaterSampleQueue::take(std::array<Entry, capacity + 1>& out) {
    const int n = count_ ? nemi_fdg_water_ready(items(std::span(entries_)), count_) : 0;
    std::copy_n(entries_.begin(), n, out.begin());
    if (n) std::copy(entries_.begin() + n, entries_.begin() + count_, entries_.begin());
    count_ -= n;
    return n;
}
bool NereidWaterSampleQueue::resolve(uint64_t serial, double gpuMs) { return nemi_fdg_water_told(items(std::span(entries_)), count_, serial, gpuMs); }

// Names that stay: a list of Fledge as texts of C.
static const char* nameOf(fl_arr_str (*list)(), int at) {
    static std::vector<std::pair<fl_arr_str (*)(), std::vector<std::string>>> known;
    static std::mutex door;
    const std::lock_guard lock(door);
    for (const auto& [from, names] : known)
        if (from == list) return at >= 0 && size_t(at) < names.size() ? names[size_t(at)].c_str() : "unknown";
    {
        const SmallMemory memory;
        known.reserve(8);
        known.emplace_back(list, fledge::detail::texts(list()));
    }
    const auto& names = known.back().second;
    return at >= 0 && size_t(at) < names.size() ? names[size_t(at)].c_str() : "unknown";
}

RippleSchedulerMode parseRippleSchedulerMode(std::string_view s) { const SmallMemory memory; return RippleSchedulerMode(nemi_fdg_ripple_mode(given(s))); }
bool rippleSchedulerAccepted(std::string_view device) { const SmallMemory memory; return nemi_fdg_ripple_proven(given(device)); }
bool rippleSchedulerRequestsProgram(RippleSchedulerMode mode, bool accepted) { return nemi_fdg_ripple_asks(int(mode), accepted); }
const char* rippleSchedulerModeName(RippleSchedulerMode m) { return nameOf(nemi_fdg_ripple_mode_names, int(m)); }
const char* rippleSchedulerReasonName(RippleSchedulerReason r) { return nameOf(nemi_fdg_ripple_why_names, int(r)); }
RippleSchedulerDecision chooseRippleScheduler(const RippleSchedulerInput& in) {
    const RippleWay w = nemi_fdg_ripple_way(int(in.mode), in.accepted, in.available, in.slotAvailable, {in.events, in.uniqueQueries, in.eligibleRows, in.dispatchRows},
                                            in.load.cpu, in.load.gpu);
    return {w.card, RippleSchedulerReason(w.why), w.pairs, w.bytes};
}

static_assert(sizeof(RippleFeedbackEntry) == sizeof(RippleTimes) && offsetof(RippleFeedbackEntry, gpu) == offsetof(RippleTimes, card) &&
              offsetof(RippleFeedbackEntry, lastGpu) == offsetof(RippleTimes, last_card) && offsetof(RippleFeedbackEntry, decisions) == offsetof(RippleTimes, choices));
bool RippleFeedbackHistory::record(RippleFeedbackKey key, bool gpu, double ms, uint64_t observed) {
    return nemi_fdg_ripple_record(items(std::span(entries_)), epoch_, value(key), gpu, ms, observed);
}
RippleFeedbackChoice RippleFeedbackHistory::choose(RippleFeedbackKey key, RippleSchedulerDecision baseline, bool adaptive) {
    if (!adaptive || !baseline.gpu || baseline.reason != RippleSchedulerReason::AdaptiveGpu) return {baseline};
    const RippleChoice c = nemi_fdg_ripple_choose(items(std::span(entries_)), epoch_, value(key));
    baseline.gpu = c.on_card;
    baseline.reason = RippleSchedulerReason(c.why);
    return {baseline, c.cpu_count, c.card_count, c.cpu, c.card};
}

static fledge::detail::Items numbers(const std::vector<NereidRippleTexel>& data) { return items(std::span(data.empty() ? nullptr : data[0].data(), data.size() * 4)); }
bool NereidRippleAtlas::put(const float* rings, const float* shapes, NereidRippleAtlasRange& out) {
    static_assert(sizeof(NereidRippleAtlasRange) == sizeof(RipplePart));
    const size_t used = texels_.size(), packs = packets_.size();
    if (seats_.empty()) seats_.resize(2 * maxEvents);
    texels_.resize(used + 32);
    packets_.resize(packs + 1);
    const int made = nemi_fdg_ripple_pack(items(std::span(rings, 64)), items(std::span(shapes, 64)), numbers(texels_), int(used / 2), items(std::span(packets_)),
                                          int(packs), items(std::span(seats_)), one(out));
    texels_.resize(made > 0 ? used + 2 * size_t(out.count) : used);
    packets_.resize(made > 0 ? packs + 1 : packs);
    return made >= 0;
}
bool rippleAtlasIdentical(const NereidRippleAtlasSlotState& slot, const std::vector<NereidRippleTexel>& data) {
    return slot.allocated && slot.valid && slot.shadow.size() == data.size() &&
           (data.empty() || std::memcmp(slot.shadow.data(), data.data(), data.size() * sizeof(data[0])) == 0);
}
NereidRippleAtlasSelection selectRippleAtlasSlot(std::span<const NereidRippleAtlasSlotState> slots, const std::vector<NereidRippleTexel>& data,
                                                 uint64_t submission, uint64_t completed) {
    std::array<RippleSlot, 16> facts{};
    const size_t n = std::min(slots.size(), facts.size());
    bool found = false;
    for (size_t i = 0; i < n; ++i) {
        facts[i] = {slots[i].allocated, !found && rippleAtlasIdentical(slots[i], data), slots[i].fence};
        found = found || facts[i].same;
    }
    const RippleSeat s = nemi_fdg_ripple_slot(items(std::span(facts).first(n)), submission, completed);
    if (s.slot < 0) return {};
    return {size_t(s.slot), s.same};
}
std::vector<NereidRippleAtlasSpan> rippleAtlasDirtySpans(const NereidRippleAtlasSlotState& slot, const std::vector<NereidRippleTexel>& data) {
    static_assert(sizeof(NereidRippleAtlasSpan) == sizeof(RippleSpan));
    static const std::vector<NereidRippleTexel> none;
    std::vector<NereidRippleAtlasSpan> spans((data.size() + NereidRippleAtlas::width - 1) / NereidRippleAtlas::width);
    spans.resize(size_t(nemi_fdg_ripple_changes(numbers(slot.valid ? slot.shadow : none), numbers(data), items(std::span(spans)))));
    return spans;
}

NereidWaveLodMode parseNereidWaveLodMode(std::string_view v) { const SmallMemory memory; return NereidWaveLodMode(nemi_fdg_water_mode(given(v))); }
NereidMobileLiteMode parseNereidMobileLiteMode(std::string_view v) { const SmallMemory memory; return NereidMobileLiteMode(nemi_fdg_water_mode(given(v))); }
const char* nereidWaveLodModeName(NereidWaveLodMode mode) { return nameOf(nemi_fdg_water_mode_names, int(mode)); }
const char* nereidWaveLodReasonName(NereidWaveLodReason reason) { return nameOf(nemi_fdg_water_why_names, int(reason)); }

namespace {
enum Change { Waves, Light, Both, Capture };
bool proven(Change what, std::string_view device) { const SmallMemory memory; return nemi_fdg_water_proven(what, given(device)); }
NereidWaveLodDecision chosen(Change what, NereidWaveLodMode mode, bool gles, bool diagnostic, const std::string& device) {
    return chooseNereidWaveLod(mode, gles, diagnostic, gfx::isWeakMobileGpu(device), proven(what, device));
}
} // namespace
bool nereidWaveLodAccepted(std::string_view device) { return proven(Waves, device); }
bool nereidCombinedLodAccepted(std::string_view device) { return proven(Both, device); }
NereidWaveLodDecision chooseNereidWaveLod(NereidWaveLodMode mode, bool gles, bool diagnostic, bool weakGpu, bool accepted) {
    const auto why = NereidWaveLodReason(nemi_fdg_water_why(int(mode), gles, diagnostic, weakGpu, accepted));
    return {mode, why, why == NereidWaveLodReason::AutoAccepted || why == NereidWaveLodReason::ForcedOn};
}
NereidWaveLodDecision chooseNereidWaveLodForDevice(NereidWaveLodMode m, bool gles, bool diagnostic, const std::string& d) { return chosen(Waves, m, gles, diagnostic, d); }
NereidWaveLodDecision chooseNereidOpticsLodForDevice(NereidWaveLodMode m, bool gles, bool diagnostic, const std::string& d) { return chosen(Light, m, gles, diagnostic, d); }
NereidWaveLodDecision chooseNereidCaptureForDevice(NereidWaveLodMode m, bool gles, bool diagnostic, const std::string& d) { return chosen(Capture, m, gles, diagnostic, d); }
void gateNereidCombinedLod(NereidWaveLodDecision& wave, NereidWaveLodDecision& optics, bool combinedAccepted) {
    if (!wave.requestProgram || !optics.requestProgram) return;
    const int waits = nemi_fdg_water_waits(int(wave.mode), int(optics.mode), combinedAccepted);
    if (!waits) return;
    auto& blocked = waits == 1 ? wave : optics;
    blocked.requestProgram = false;
    blocked.reason = NereidWaveLodReason::CombinedAwaitingAcceptance;
}

static_assert(sizeof(NereidMobileLitePacket) == sizeof(WaterDraw) && offsetof(NereidMobileLitePacket, foamDepth) == offsetof(WaterDraw, foam) &&
              offsetof(NereidMobileLitePacket, interiorVolumes) == offsetof(WaterDraw, inside));
bool nereidMobileLiteEligible(const NereidMobileLitePacket& p) { return nemi_fdg_water_lite(value(p)); }
std::size_t nereidPackActiveRipples(std::span<float> rings, std::span<float> shapes) {
    return size_t(nemi_fdg_ripples_to_front(items(rings), items(shapes)));
}

bool extendNereidIndexRange(uint32_t first, uint32_t& count, uint32_t nextFirst, uint32_t nextCount, uint32_t capacity) {
    if (!nemi_fdg_water_follows(first, count, nextFirst, nextCount, capacity)) return false;
    count += nextCount;
    return true;
}
bool sameWaterReflectionPlane(float surfaceY, float planarY, float tolerance) { return nemi_fdg_water_same_plane(surfaceY, planarY, tolerance); }
bool nereidRangeVisible(const NereidRangeBounds& b, const mat4& model, const mat4& vp, bool zeroToOne) {
    if (!b.valid) return true;
    const float box[6] = {b.lo.x, b.lo.y, b.lo.z, b.hi.x, b.hi.y, b.hi.z};
    return nemi_fdg_water_box_seen(items(std::span(box)), items(std::span(model.m)), items(std::span(vp.m)), zeroToOne);
}
NereidRangeBounds nereidIndexedRangeBounds(const lib::nereid::WaterSurfaceMesh& mesh, const lib::nereid::WaterTileRange& tile) {
    static_assert(sizeof(lib::nereid::WaterSurfaceVertex) == sizeof(SheetPoint));
    float b[6];
    const bool valid = nemi_fdg_water_box(items(std::span(mesh.vertices)), items(std::span(mesh.indices)), tile.firstIndex, tile.indexCount, items(std::span(b)));
    return {{b[0], b[1], b[2]}, {b[3], b[4], b[5]}, valid};
}

double nereidPatchAnchor64(double camera, double radius) { const SmallMemory memory; return nemi_fdg_scene_water_anchor(camera, radius); }
float nereidPatchAnchor(float camera, float radius) {
    const double at = nereidPatchAnchor64(camera, radius);
    return std::abs(at) <= double(std::numeric_limits<float>::max()) ? float(at) : std::numeric_limits<float>::quiet_NaN();
}
} // namespace nemi::render
