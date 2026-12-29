// Calls shadow_pages.fdg, shadow_wishes.fdg, sun_shadow.fdg and lamp_shadow.fdg of this folder for the headers of the virtual shadow
// maps in engine/render (SunShadow*.h, VirtualShadow*.h, SunVirtualShadows.h).
#include "engine/render/SunVirtualShadows.h"
#include "engine/render/VirtualShadowLegacyGroundDemand.h"
#include "engine/render/VirtualShadowLightRegistry.h"
#include "engine/render/VirtualShadowLocalFeedback.h"
#include "engine/render/VirtualShadowSurfaceLights.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <cstddef>
#include <numeric>

namespace nemi::gfx {

// The memory of a page cache as virtual_pages.fdg takes it.
struct VirtualTexturePageMemory {
    fl_arr_long head;
    fl_arr_PageSlot slots;
    fl_arr_int index;
    fl_arr_long changes;

    explicit VirtualTexturePageMemory(const VirtualTexturePageCache& p)
        : head{const_cast<int64_t*>(p.head_.data()), int64_t(p.head_.size())},
          slots{reinterpret_cast<::PageSlot*>(const_cast<VirtualTexturePageCache::Slot*>(p.slots_.data())), int64_t(p.slots_.size())},
          index{const_cast<int32_t*>(p.index_.data()), int64_t(p.index_.size())},
          changes{const_cast<int64_t*>(p.changes_.data()), int64_t(p.changes_.size())} {
        static_assert(sizeof(VirtualTexturePageCache::Slot) == sizeof(::PageSlot));
    }
};

} // namespace nemi::gfx

namespace nemi::render {
using namespace fledge::detail;
using Pages = gfx::VirtualTexturePageMemory;

namespace {

static_assert(offsetof(VirtualShadowLayer, kept) == offsetof(::ShadowLayer, kept) && offsetof(VirtualShadowLayer, rank) == offsetof(::ShadowLayer, rank));
static_assert(offsetof(VirtualShadowPlace, stale) == offsetof(::ShadowPlace, stale) && offsetof(VirtualShadowPlace, layer) == offsetof(::ShadowPlace, layer));
static_assert(offsetof(VirtualShadowWish, priority) == offsetof(::ShadowWish, priority) && offsetof(VirtualShadowWish, layer) == offsetof(::ShadowWish, layer));
static_assert(offsetof(VirtualShadowArea, to) == offsetof(::ShadowArea, to) && offsetof(VirtualShadowArea, maxX) == offsetof(::ShadowArea, high_x));
static_assert(offsetof(VirtualShadowWork, good) == offsetof(::ShadowJob, good) && offsetof(VirtualShadowWork, layer) == offsetof(::ShadowJob, layer));

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
float3 point(vec3 v) { return {v.x, v.y, v.z}; }
mat4 matrix(const ::mat4& m) { return std::bit_cast<mat4>(m); }
::mat4 flat(const mat4& m) { return std::bit_cast<::mat4>(m); }

bool put(const ShadowView& v, mat4& out) {
    if (v.good) out = matrix(v.matrix);
    return v.good;
}

SunAxes axes(const SunVsmProjection& p) { return {flat(p.right), flat(p.up), flat(p.towardsSun), p.minLightZ, p.maxLightZ}; }

fl_arr_long windows(const SunVsmFrame& f) {
    static_assert(sizeof f.windows == 16 * sizeof(int64_t));
    return {const_cast<int64_t*>(&f.windows[0].minX), 16};
}

SunVsmSelection selection(const SunChoice& c) {
    if (c.page.level < 0) return {};
    return {{c.page.level, c.page.x, c.page.y}, c.texel, c.sharp};
}

// Cells of the windows, zero between calls.
fl_arr_int cells(std::vector<int>& list, size_t layers) {
    if (list.size() < layers << 14) list.assign(layers << 14, 0);
    return {list.data(), int64_t(list.size())};
}

size_t limited(size_t n) { return std::min(n, kVirtualShadowMaxRequests); }

} // namespace

// ---- the pages of all shadow maps

bool VirtualShadowPages::initialize(int layers, int physicalPages) {
    if (!pages_.initialize(128, 128, 1, layers, physicalPages)) return false;
    places_.assign(size_t(physicalPages), {});
    layers_.assign(size_t(layers), {});
    for (int i = 0; i < layers; ++i) layers_[size_t(i)].rank = i;
    return true;
}

void VirtualShadowPages::clear() {
    pages_.clear();
    places_.clear();
    layers_.clear();
    best_.clear();
}

void VirtualShadowPages::show() {
    const SmallMemory memory;
    const Pages p(pages_);
    nemi_fdg_shadow_show(p.head, p.slots, p.index, p.changes, items(std::span(places_)), items(std::span(layers_)));
}

void VirtualShadowPages::forget() {
    const SmallMemory memory;
    const Pages p(pages_);
    nemi_fdg_shadow_forget_all(p.head, p.slots, p.index, p.changes, items(std::span(places_)), items(std::span(layers_)));
}

void VirtualShadowPages::forget(std::span<const VirtualShadowArea> areas) {
    if (areas.empty()) return;
    const SmallMemory memory;
    const Pages p(pages_);
    nemi_fdg_shadow_forget(p.head, p.slots, p.index, p.changes, items(std::span(places_)), items(std::span(layers_)), items(areas));
}

int VirtualShadowPages::find(const VirtualShadowWish& w) const {
    const Pages p(pages_);
    return nemi_fdg_shadow_find(p.slots, p.index, items(std::span(places_)), items(std::span(layers_)), w.layer, w.x, w.y);
}

void VirtualShadowPages::find(std::span<const VirtualShadowWish> pages, std::vector<int>& slots) const {
    slots.resize(pages.size());
    const Pages p(pages_);
    nemi_fdg_shadow_find_all(p.slots, p.index, items(std::span(places_)), items(std::span(layers_)), items(pages), items(std::span(slots)));
}

std::span<const VirtualShadowWork> VirtualShadowPages::plan(std::span<const VirtualShadowArea> excluded, std::span<const VirtualShadowWish> wishes,
                                                            size_t budget, VirtualShadowPlanStats& stats) {
    const SmallMemory memory;
    const Pages p(pages_);
    work_.resize(std::min(budget, places_.size()));
    int n[6]{};
    const int count = nemi_fdg_shadow_plan(p.head, p.slots, p.index, p.changes, items(std::span(places_)), items(std::span(layers_)), items(excluded),
                                           items(wishes), cells(best_, layers_.size()), items(std::span(work_)), items(std::span(n)));
    stats.requested = size_t(n[0]);
    stats.readyBeforePlan = size_t(n[1]);
    stats.missingBeforePlan = size_t(n[2]);
    stats.scheduled = size_t(n[3]);
    stats.invalid = size_t(n[4]);
    stats.excluded = size_t(n[5]);
    stats.deferred = stats.missingBeforePlan - stats.scheduled; // including those that wait for the GPU
    return std::span(work_).first(size_t(count));
}

void VirtualShadowPages::finish(std::span<VirtualShadowWork> work) {
    if (work.empty()) return;
    const SmallMemory memory;
    const Pages p(pages_);
    nemi_fdg_shadow_finish(p.head, p.slots, p.index, p.changes, items(std::span(places_)), items(std::span(layers_)), items(work));
}

// ---- the sun

SunVsmFrame SunVsmFrame::at(double lightX, double lightY, uint64_t revision) {
    SunVsmFrame f;
    if (!revision || !nemi_fdg_sun_windows(lightX, lightY, render::windows(f))) return {};
    f.spaceRevision = revision;
    return f;
}

SunVsmPage SunVsmFrame::pageAt(double lightX, double lightY, int level, int guard) const {
    if (!spaceRevision || level < 0 || level >= kSunVsmLevels || guard < 0 || guard >= kSunVsmPagesPerLevel / 2) return {};
    const SunSpot p = nemi_fdg_sun_page_at(render::windows(*this), lightX, lightY, level, guard);
    return p.level < 0 ? SunVsmPage{} : SunVsmPage{p.level, p.x, p.y};
}

SunVsmSelection sunVsmSelect(const SunVsmFrame& f, double x, double y, double eyeDistance, double footprint) {
    if (!f.valid()) return {};
    return selection(nemi_fdg_sun_choose(windows(f), x, y, eyeDistance, footprint));
}

bool sunVsmMoveBounds(const SunVsmWorldBounds& local, const mat4& world, SunVsmWorldBounds& out) {
    const ShadowBox b = nemi_fdg_shadow_box_moved(flat(local.lo), flat(local.hi), flat(world));
    if (b.good) out = {point(b.low), point(b.high)};
    return b.good;
}

void sunVsmLightAxes(float3 sun, const SunVsmWorldBounds& box, SunVsmProjection& out) {
    const SunAxes a = nemi_fdg_sun_axes(flat(sun), flat(box.lo), flat(box.hi));
    out.right = point(a.right), out.up = point(a.up), out.towardsSun = point(a.to_sun);
    out.minLightZ = a.low, out.maxLightZ = a.high;
}

bool SunVsmProjection::pageMatrix(SunVsmPage page, bool zeroToOne, mat4& out) const {
    return valid() && page.valid() && put(nemi_fdg_sun_page_view(axes(*this), page.level, int(page.x), int(page.y), zeroToOne), out);
}

SunVsmBounds SunVsmProjection::projectBounds(const SunVsmWorldBounds& box) const {
    if (!valid() || !box.valid()) return {1, 1, 0, 0};
    return std::bit_cast<SunVsmBounds>(nemi_fdg_sun_rect(axes(*this), flat(box.lo), flat(box.hi)));
}

bool sunVsmReconstructReceiver(const mat4& inverseViewProj, float2 uv, float depth, bool zeroToOne, float3& world) {
    const ShadowPoint p = nemi_fdg_shadow_seen_place(flat(inverseViewProj), uv.x, uv.y, depth, zeroToOne);
    if (p.good) world = point(p.at);
    return p.good;
}

SunVsmSelection sunVsmReceiverSelection(const SunVsmProjection& p, const SunVsmFrame& f, const mat4& inverseViewProj, float3 eye, float2 uv, float depth,
                                        int width, int height, bool zeroToOne) {
    if (!p.valid() || !f.valid() || p.spaceRevision != f.spaceRevision || width < 1 || height < 1 || !sunVsmFinitePoint(eye)) return {};
    return selection(nemi_fdg_sun_choose_seen(axes(p), windows(f), {flat(inverseViewProj), flat(eye), uv.x, uv.y, depth, width, height, zeroToOne}));
}

bool shadowViewInverse(const mat4& viewProj, mat4& out) { return put(nemi_fdg_shadow_undone(flat(viewProj)), out); }

float2 sunVsmReceiverGradient(const SunVsmProjection& p, float3 normal) {
    if (!p.valid()) return {};
    const vec2 g = nemi_fdg_sun_slope(axes(p), flat(normal));
    return {g.x, g.y};
}

static float storedSun(void* env, int32_t level, int32_t x, int32_t y, int32_t texel) {
    float z = 0;
    return (*static_cast<const SunVsmFetch*>(env))({{level, x, y}, texel & 127, texel >> 7}, z) ? z : -1.f;
}

SunVsmFilterResult sunVsmFilterLevel(const SunVsmFrame& f, int level, double x, double y, double depth, float2 gradient, const SunVsmFetch& fetch) {
    if (!f.valid() || !fetch) return {};
    const SunFiltered r = nemi_fdg_sun_filter(windows(f), level, x, y, depth, {gradient.x, gradient.y}, {storedSun, const_cast<SunVsmFetch*>(&fetch)});
    return {r.level, r.light};
}

SunVsmFilterResult sunVsmSample(const SunVsmDepthBinding& b, const SunVsmProjection& p, float3 world, float3 normal, double eyeDistance, double footprint,
                                float normalBiasTexels, const SunVsmFetch& fetch) {
    if (!b.valid() || !p.valid() || p.spaceRevision != b.frame.spaceRevision || !fetch) return {};
    const SunFiltered r = nemi_fdg_sun_sample(axes(p), windows(b.frame), {eyeDistance, footprint, flat(world), flat(normal), normalBiasTexels},
                                              {storedSun, const_cast<SunVsmFetch*>(&fetch)});
    return {r.level, r.light};
}

// ---- what the picture asks for

static fl_arr_Region seen(std::span<const gfx::VirtualTextureVisibleRegion> regions) {
    static_assert(sizeof(gfx::VirtualTextureVisibleRegion) == sizeof(::Region) &&
                  offsetof(gfx::VirtualTextureVisibleRegion, priority) == offsetof(::Region, priority));
    return items(regions);
}

void sunVsmExpandReceiverRequests(std::span<const gfx::VirtualTextureVisibleRegion> regions, const SunVsmFrame& captured, const SunVsmFrame& current,
                                  std::vector<SunVsmRequest>& out, SunVsmReceiverFeedbackStats& stats, SunVsmRequestScratch& scratch, size_t limit) {
    out.clear();
    stats.receiverRequests = stats.expandedRequests = stats.staleRequests = stats.duplicateRequests = stats.omittedRequests = 0;
    if (!captured.valid() || !current.valid() || captured.spaceRevision != current.spaceRevision) {
        stats.staleRequests = regions.size();
        return;
    }
    if (regions.empty()) return;
    std::array<VirtualShadowLayer, kSunVsmLevels> was, now;
    SunVsmPagePolicy::show(captured, captured, was);
    SunVsmPagePolicy::show(captured, current, now);
    const ThreadMemory memory;
    int n[5]{};
    const fl_arr_ShadowWish list = nemi_fdg_shadow_expand(seen(regions), items(std::span(was)), items(std::span(now)), {}, cells(scratch.cells, now.size()),
                                                          int(limited(limit)), items(std::span(n)));
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) out.push_back({{list.ptr[i].layer, list.ptr[i].x, list.ptr[i].y}, list.ptr[i].priority});
    stats.receiverRequests = size_t(n[0]);
    stats.expandedRequests = size_t(n[1]);
    stats.staleRequests = size_t(n[2]);
    stats.duplicateRequests = size_t(n[3]);
    stats.omittedRequests = size_t(n[4]);
}

bool sunVsmMergeViewDemand(const SunVsmProjection& projection, const SunVsmFrame& frame, std::span<const SunVsmRequest> primary,
                           const SunVsmSecondaryDemand& secondary, uint64_t fence, std::vector<SunVsmRequest>& out, SunVsmMultiViewStats& stats, size_t limit) {
    out.clear();
    stats = {};
    if (!projection.valid() || !frame.valid() || frame.spaceRevision != projection.spaceRevision || primary.size() > kSunVsmMaxRequests ||
        !secondary.bounded()) return false;
    std::vector<const SunVsmViewDemand*> sorted;
    for (const auto& v : secondary.views) sorted.push_back(&v);
    const auto view = [&](size_t i) { return sorted[i]->projection.audience.view; };
    std::sort(sorted.begin(), sorted.end(), [](auto a, auto b) { return a->projection.audience.view < b->projection.audience.view; });
    std::vector<VirtualShadowWish> wishes;
    std::vector<int> ends;
    const auto append = [&](std::span<const SunVsmRequest> list, const SunVsmFrame& source) {
        for (const auto& r : list) wishes.push_back(source.contains(r.page) ? SunVsmPagePolicy::place(r.page) : VirtualShadowWish{});
        ends.push_back(int(wishes.size()));
    };
    append(primary, frame);
    for (size_t i = 0; i < sorted.size(); ++i) {
        const auto& v = *sorted[i];
        const bool twice = (i && view(i - 1) == view(i)) || (i + 1 < sorted.size() && view(i + 1) == view(i));
        if (twice || v.requests.empty() || !sunVsmCompatibleDemand(projection, v, fence)) {
            ++stats.rejectedViews;
            continue;
        }
        append(v.requests, v.frame);
        ++stats.acceptedViews;
    }
    if (!stats.acceptedViews) return false;
    std::array<VirtualShadowLayer, kSunVsmLevels> layers;
    SunVsmPagePolicy::show(frame, frame, layers);
    static thread_local std::vector<int> scratch;
    const ThreadMemory memory;
    int n[3]{};
    const fl_arr_ShadowWish list = nemi_fdg_shadow_merge(items(std::span(layers)), items(std::span(wishes)), items(std::span(ends)), cells(scratch, layers.size()),
                                                         int(limited(limit)), items(std::span(n)));
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) out.push_back({{list.ptr[i].layer, list.ptr[i].x, list.ptr[i].y}, list.ptr[i].priority});
    stats.outsideRequests = size_t(n[0]);
    stats.duplicateRequests = size_t(n[1]);
    stats.omittedRequests = size_t(n[2]);
    return true;
}

// ---- lamps

namespace {

LampView flat(const LocalShadowProjection& p) {
    return {render::flat(p.position), render::flat(p.forward), render::flat(p.up), render::flat(p.right), p.nearPlane, p.farPlane, p.halfTangent};
}

bool put(const LampLook& l, const VirtualShadowMapIdentity& map, LocalShadowProjection& out) {
    out = {};
    if (l.good) out = {map, point(l.view.place), point(l.view.ahead), point(l.view.up), point(l.view.right), l.view.near_end, l.view.far_end, l.view.half};
    return l.good;
}

LocalShadowBounds bounds(const VirtualShadowMapIdentity& map, const ShadowRect& r) { return {map, r.low_x, r.low_y, r.high_x, r.high_y}; }

std::array<VirtualShadowLayer, kLocalShadowLayers> layers(const LocalShadowFrame& old, const LocalShadowFrame& next) {
    std::array<VirtualShadowLayer, kLocalShadowLayers> out;
    LocalShadowPagePolicy::show(old, next, out);
    return out;
}

} // namespace

void LocalShadowPagePolicy::show(const Frame& old, const Frame& next, std::span<VirtualShadowLayer> layers) {
    std::array<int, kLocalShadowLayers> order;
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return next.maps[size_t(a)] < next.maps[size_t(b)]; });
    for (int rank = 0; rank < kLocalShadowLayers; ++rank) {
        const size_t l = size_t(order[size_t(rank)]);
        const bool live = next.maps[l].valid();
        layers[l] = {1.0 / kLocalShadowTiles, 0, 0, rank, live, live && old.maps[l] == next.maps[l]};
    }
}

bool LocalShadowProjection::valid() const { return map.valid() && nemi_fdg_lamp_map_good(render::flat(*this)); }

bool LocalShadowProjection::matrix(bool zeroToOne, mat4& out) const { return map.valid() && put(nemi_fdg_lamp_map_matrix(render::flat(*this), zeroToOne), out); }

bool LocalShadowProjection::pageMatrix(LocalShadowPage page, bool zeroToOne, mat4& out) const {
    return page.valid() && page.map == map && put(nemi_fdg_lamp_map_page_view(render::flat(*this), page.x, page.y, zeroToOne), out);
}

bool LocalShadowProjection::receiver(float3 world, float2& uv, float& depth01) const {
    if (!map.valid()) return false;
    const ShadowPoint p = nemi_fdg_lamp_map_receiver(render::flat(*this), render::flat(world));
    if (p.good) uv = {p.at.x, p.at.y}, depth01 = p.at.z;
    return p.good;
}

LocalShadowCoverage LocalShadowProjection::projectBounds(const LocalShadowWorldBounds& box, LocalShadowBounds& out) const {
    out = {};
    if (!map.valid()) return LocalShadowCoverage::Invalid;
    const LampRect r = nemi_fdg_lamp_map_rect(render::flat(*this), render::flat(box.lo), render::flat(box.hi));
    if (r.how == int(LocalShadowCoverage::Intersects)) out = bounds(map, r.rect);
    return LocalShadowCoverage(r.how);
}

bool localShadowMakeProjection(VirtualShadowMapIdentity map, float3 position, float3 direction, float3 referenceUp, float nearPlane, float farPlane,
                               float halfTangent, LocalShadowProjection& out) {
    if (!map.valid()) return out = {}, false;
    return put(nemi_fdg_lamp_map_look(flat(position), flat(direction), flat(referenceUp), nearPlane, farPlane, halfTangent), map, out);
}

bool localShadowSpotProjection(VirtualShadowMapIdentity map, float3 position, float3 direction, float cosOuter, float nearPlane, float farPlane,
                               LocalShadowProjection& out) {
    if (!map.valid() || map.kind != VirtualShadowLightKind::Spot) return out = {}, false;
    return put(nemi_fdg_lamp_map_cone(flat(position), flat(direction), cosOuter, nearPlane, farPlane), map, out);
}

bool localShadowPointProjection(VirtualShadowMapIdentity map, float3 position, float nearPlane, float farPlane, LocalShadowProjection& out) {
    if (!map.valid() || map.kind != VirtualShadowLightKind::Point) return out = {}, false;
    return put(nemi_fdg_lamp_map_side(flat(position), nearPlane, farPlane, map.face), map, out);
}

int localShadowPointFace(float3 delta) { return nemi_fdg_shadow_side(flat(delta)); }

bool localShadowSameProjection(const LocalShadowProjection& a, const LocalShadowProjection& b) {
    return a.map == b.map && a.map.valid() && nemi_fdg_lamp_map_same(flat(a), flat(b));
}

bool LocalShadowProjectionSet::valid() const {
    if (!frame.valid()) return false;
    std::array<LampView, kLocalShadowLayers> views;
    size_t n = 0;
    for (size_t i = 0; i < projections.size(); ++i) {
        if (projections[i].map.valid() != frame.maps[i].valid()) return false;
        if (!frame.maps[i].valid()) continue;
        if (projections[i].map != frame.maps[i]) return false;
        views[n++] = flat(projections[i]);
    }
    static constexpr std::array<bool, kLocalShadowLayers> all{true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true};
    return nemi_fdg_lamp_map_all_good(items(std::span(views).first(n)), items(std::span(all).first(n)));
}

namespace {
// The maps of a set as lamp_choice.fdg takes them.
struct LampMaps {
    std::array<LampMap, kLocalShadowLayers> maps{};
    std::array<LampView, kLocalShadowLayers> views{};
    explicit LampMaps(const LocalShadowProjectionSet& set) {
        for (size_t i = 0; i < maps.size(); ++i) {
            const auto& m = set.frame.maps[i];
            maps[i].key = m.light, maps[i].lifetime = m.lifetime, maps[i].owner = int(m.owner), maps[i].kind = int(m.kind);
            maps[i].side = m.face, maps[i].live = m.valid();
            views[i] = flat(set.projections[i]);
        }
    }
};
vec4 layout(const LocalShadowRasterBank::Binding& b) {
    return {float(b.layout.columns), float(b.layout.rows), float(b.layout.capacity), b.renderTargetFlipY ? 1.f : 0.f};
}
bool finite(const mat4& m) {
    for (const float v : m.m) if (!std::isfinite(v)) return false;
    return true;
}
} // namespace

bool VirtualShadowLightRegistry::prepareSources(std::span<const VirtualShadowLightSource> lights, float3 focus, uint64_t worldEpoch, size_t faceBudget) {
    stats_ = {};
    stats_.submitted = lights.size();
    if (!worldEpoch || !localShadowFinite(focus) || lights.size() > LumaWeaveRegistry::kMaxSources + LightSystem::kMaxLights) return clear(), false;
    static thread_local std::vector<LampSource> sources;
    sources.clear();
    for (const auto& l : lights) {
        LampSource s;
        s.key = l.identity.key, s.lifetime = l.identity.lifetime, s.owner = int(l.identity.owner), s.kind = int(l.kind);
        s.place = flat(l.position), s.way = flat(l.direction), s.colour = flat(l.color);
        s.radius = l.radius, s.power = l.intensity, s.rank = l.rank, s.wish = l.priority, s.outer = l.cosOuter;
        sources.push_back(s);
    }
    const LocalShadowProjectionSet old = worldEpoch == worldEpoch_ ? set_ : LocalShadowProjectionSet{};
    const LampMaps before(old);
    std::array<LampSeat, kLocalShadowLayers> places;
    int32_t n[7]{};
    {
        const ThreadMemory memory;
        nemi_fdg_lamp_choose(items(std::span(sources)), flat(focus), int(std::min(faceBudget, size_t(kLocalShadowLayers))), items(std::span(before.maps)),
                             items(std::span(before.views)), items(std::span(places)), {n, 7});
    }
    stats_.eligible = size_t(n[0]), stats_.selectedLights = size_t(n[1]), stats_.duplicateKeys = size_t(n[3]);
    stats_.invalid = size_t(n[4]), stats_.budgetDeclined = size_t(n[5]), stats_.retainedFaces = size_t(n[6]);
    LocalShadowProjectionSet next;
    uint64_t fresh = 0;
    for (size_t i = 0; i < places.size(); ++i) {
        const LampSeat& p = places[i];
        if (p.source < 0) continue;
        const VirtualShadowLightSource& l = lights[size_t(p.source)];
        auto& map = next.frame.maps[i];
        map = {l.identity.key, l.identity.lifetime, p.fresh ? revision_ + uint64_t(p.fresh) : old.frame.maps[i].projectionRevision, l.kind, uint8_t(p.side),
               l.identity.owner};
        put(LampLook{p.view, true}, map, next.projections[i]);
        fresh = std::max(fresh, uint64_t(p.fresh));
    }
    revision_ += fresh;
    stats_.selectedFaces = size_t(n[2]);
    if (!n[2] || !next.valid()) return clear(), false;
    set_ = next, worldEpoch_ = worldEpoch;
    return true;
}

bool localShadowPackSampling(const LocalShadowRasterBank::Binding& b, const LocalShadowProjectionSet& set, uint64_t light, uint64_t lifetime, uint64_t fence,
                             LocalShadowSampleUniforms& out, ShadowSourceOwner owner) {
    out = {};
    if (!b.valid() || b.split() || !set.valid() || !light || !lifetime || b.frameFence != fence || b.frame.maps != set.frame.maps) return false;
    const LampMaps now(set);
    return nemi_fdg_lamp_sampling(items(std::span(now.maps)), items(std::span(now.views)), int(owner), light, lifetime, layout(b),
                                  {reinterpret_cast<vec4*>(&out), 26});
}

bool packLocalVsmSurfaceLights(std::span<const PointLight> lights, const LocalShadowRasterBank::Binding& b, const LocalShadowProjectionSet& set, uint64_t fence,
                               int spotOrdinal, const mat4& spotVP, int spotSize, bool zeroToOne, bool flipY, gfx::TextureHandle spotTexture,
                               LocalVsmSurfacePacket& out) {
    out = {};
    if (!b.valid() || b.split() || b.frameFence != fence || b.frame.maps != set.frame.maps || !set.valid() || !spotTexture.valid() || spotSize < 1 ||
        lights.empty() || lights.size() > kLocalVsmSurfaceLights || spotOrdinal < -1 || spotOrdinal >= int(lights.size()) ||
        (spotOrdinal >= 0 && !finite(spotVP)))
        return false;
    std::array<SurfaceLamp, kLocalVsmSurfaceLights> lamps{};
    for (size_t i = 0; i < lights.size(); ++i) {
        const PointLight& l = lights[i];
        SurfaceLamp& s = lamps[i];
        s.key = l.key, s.lifetime = l.virtualShadowLifetime, s.place = flat(l.pos), s.way = flat(l.dir), s.colour = flat(l.color);
        s.radius = l.radius, s.power = l.intensity, s.inner = l.cosInner, s.outer = l.cosOuter;
        s.shadows = int(l.shadowMode), s.shaped = l.sourceRadius != 0 || l.halfLength != 0;
    }
    LocalVsmSurfacePacket p;
    static_assert(offsetof(LocalVsmSurfaceUniforms, info) == 5 * 16 && offsetof(LocalVsmSurfaceUniforms, lights) == 6 * 16 && sizeof(LocalVsmSurfaceLight) == 30 * 16);
    const LampMaps now(set);
    const int mapped = nemi_fdg_lamp_surface(items(std::span(lamps).first(lights.size())), items(std::span(now.maps)), items(std::span(now.views)), spotOrdinal,
                                             layout(b), {reinterpret_cast<vec4*>(&p.uniforms), int64_t(sizeof p.uniforms / 16)});
    if (mapped < 1) return false;
    p.uniforms.spotVP = spotVP;
    p.uniforms.spotInfo = {zeroToOne ? 1.f : .5f, zeroToOne ? 0.f : .5f, flipY ? 1.f : 0.f, 1.f / spotSize};
    p.fence = fence, p.atlas = b.atlas, p.table = b.table, p.spot = spotTexture;
    if (!p.valid()) return false;
    out = p;
    return true;
}

bool localShadowProjectBoxes(const LocalShadowProjectionSet& set, std::span<const LocalShadowWorldBounds> boxes, std::vector<LocalShadowCoveredBox>& out) {
    static_assert(sizeof(LocalShadowWorldBounds) == 2 * sizeof(vec3));
    out.clear();
    std::array<LampView, kLocalShadowLayers> views;
    std::array<bool, kLocalShadowLayers> live;
    for (size_t i = 0; i < views.size(); ++i) views[i] = flat(set.projections[i]), live[i] = set.frame.maps[i].valid();
    static_assert(sizeof(LocalShadowCoveredBox) == sizeof(LampTouch) && offsetof(LocalShadowCoveredBox, layer) == offsetof(LampTouch, layer));
    const ThreadMemory memory;
    const fl_arr_LampTouch list = nemi_fdg_lamp_map_rects(items(std::span(views)), items(std::span(live)),
                                                          {reinterpret_cast<vec3*>(const_cast<LocalShadowWorldBounds*>(boxes.data())), int64_t(boxes.size() * 2)});
    if (list.len == 1 && list.ptr[0].layer < 0) return false;
    if (list.len) out.assign(reinterpret_cast<const LocalShadowCoveredBox*>(list.ptr), reinterpret_cast<const LocalShadowCoveredBox*>(list.ptr) + list.len);
    return true;
}

size_t localShadowTouching(std::span<const LocalShadowCoveredBox> covered, LocalShadowPage page, std::vector<int>& boxes) {
    boxes.clear();
    if (!page.valid()) return 0;
    static thread_local std::vector<ShadowCast> found;
    found.resize(covered.size());
    int tested = 0;
    const SmallMemory memory;
    const int count = nemi_fdg_shadow_casters_lamp_cast({}, {}, {}, {}, {}, items(covered), page.layer, page.x, page.y, 0, items(std::span(found)), {&tested, 1});
    for (int i = 0; i < count; ++i) boxes.push_back(found[size_t(i)].at);
    return size_t(tested);
}

float localShadowVisibility(const LocalShadowSampleUniforms& u, float3 world, float bias, const LocalShadowFetch& fetch) {
    if (!fetch) return -1;
    struct Env { const LocalShadowFetch& fetch; } env{fetch};
    const auto stored = [](void* e, int32_t layer, int32_t x, int32_t y, float depth) {
        float z = 0;
        return static_cast<Env*>(e)->fetch({layer, x, y, depth}, z) ? z : -1.f;
    };
    return nemi_fdg_lamp_map_reaches({reinterpret_cast<vec4*>(const_cast<float4*>(&u.position)), 26}, flat(world), bias, {stored, &env});
}

void localShadowExpandRequests(std::span<const gfx::VirtualTextureVisibleRegion> regions, const LocalShadowProjectionSet& captured,
                               const LocalShadowProjectionSet& current, std::vector<LocalShadowRequest>& out, LocalShadowFeedbackStats& stats, size_t limit) {
    out.clear();
    stats.direct = stats.expanded = stats.stale = stats.omitted = 0;
    if (!captured.valid() || !current.valid()) {
        stats.stale = regions.size();
        return;
    }
    if (regions.empty()) return;
    const auto was = layers(captured.frame, captured.frame);
    auto now = layers(captured.frame, current.frame);
    std::array<ShadowFace, kLocalShadowLayers> faces{};
    for (size_t i = 0; i < faces.size(); ++i) {
        const auto& p = current.projections[i];
        const auto& id = current.frame.maps[i];
        if (now[i].kept) now[i].kept = localShadowSameProjection(captured.projections[i], p);
        int lamp = -1;
        if (id.valid() && id.kind == VirtualShadowLightKind::Point) // the first side of the same lamp
            for (size_t j = 0; lamp < 0 && j <= i; ++j) {
                const auto& other = current.frame.maps[j];
                if (other.kind == id.kind && other.owner == id.owner && other.light == id.light && other.lifetime == id.lifetime) lamp = int(j);
            }
        faces[i] = {flat(p.right), flat(p.up), flat(p.forward), lamp, id.face};
    }
    static thread_local std::vector<int> scratch;
    const ThreadMemory memory;
    int n[5]{};
    const fl_arr_ShadowWish list = nemi_fdg_shadow_expand(seen(regions), items(std::span(was)), items(std::span(now)), items(std::span(faces)),
                                                          cells(scratch, now.size()), int(limited(limit)), items(std::span(n)));
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) {
        const ::ShadowWish& w = list.ptr[i];
        out.push_back({{current.frame.maps[size_t(w.layer)], w.layer, w.x, w.y}, w.priority});
    }
    stats.direct = size_t(n[0]);
    stats.expanded = size_t(n[1]);
    stats.stale = size_t(n[2]);
    stats.omitted = size_t(n[4]);
}

bool legacyLocalShadowGroundRequests(std::span<const PointLight> lights, const LocalShadowProjectionSet& set, float originX, float originZ, float extent,
                                     int mapSize, std::vector<LocalShadowRequest>& out) {
    out.clear();
    if (!set.valid() || lights.size() > LightSystem::kMaxLights || !std::isfinite(originX) || !std::isfinite(originZ) || !std::isfinite(extent) ||
        extent <= 0 || mapSize <= 0 || mapSize > 4096) return false;
    std::vector<LocalShadowSampleUniforms> uniforms;
    std::vector<LampGround> lamps;
    for (const auto& l : lights) {
        if (!l.key || !l.virtualShadowLifetime || !shadowModeWantsMap(l.shadowMode) || !localShadowFinite(l.pos) || !std::isfinite(l.radius) ||
            l.radius <= 0 || l.sourceRadius != 0 || l.halfLength != 0 || !std::isfinite(l.groundY)) continue;
        LocalShadowSampleUniforms u{};
        for (auto& face : u.faces) face.params.w = -1;
        unsigned mask = 0;
        bool same = true;
        const auto kind = l.spot() ? VirtualShadowLightKind::Spot : VirtualShadowLightKind::Point;
        for (size_t layer = 0; layer < set.frame.maps.size(); ++layer) {
            const auto& id = set.frame.maps[layer];
            if (!id.valid() || id.owner != ShadowSourceOwner::Legacy || id.light != l.key || id.lifetime != l.virtualShadowLifetime || id.kind != kind) continue;
            const auto& p = set.projections[layer];
            const float n = std::clamp(l.radius * .001f, .001f, .05f);
            LocalShadowProjection expected;
            const bool ok = l.spot() ? localShadowSpotProjection(id, l.pos, l.dir, l.cosOuter, n, l.radius, expected)
                                     : localShadowPointProjection(id, l.pos, n, l.radius, expected);
            if (!ok || !localShadowSameProjection(p, expected)) {
                same = false;
                break;
            }
            auto& f = u.faces[id.face];
            f.right = {p.right.x, p.right.y, p.right.z, 0};
            f.up = {p.up.x, p.up.y, p.up.z, 0};
            f.forward = {p.forward.x, p.forward.y, p.forward.z, 0};
            f.params = {p.nearPlane, p.farPlane, p.halfTangent, float(layer)};
            mask |= 1u << id.face;
        }
        if (!same || mask != (l.spot() ? 1u : 63u)) continue;
        if (std::count_if(lights.begin(), lights.end(), [&](const PointLight& other) { return other.key == l.key; }) != 1) continue;
        u.position = {l.pos.x, l.pos.y, l.pos.z, l.spot() ? 1.f : 2.f};
        uniforms.push_back(u);
        lamps.push_back({flat(l.pos), flat(l.dir), l.radius, l.cosOuter, l.groundY, l.spot()});
    }
    if (lamps.empty()) return true;
    const auto now = layers(set.frame, set.frame);
    static thread_local std::vector<int> scratch;
    const ThreadMemory memory;
    const fl_arr_ShadowWish list = nemi_fdg_lamp_map_ground({reinterpret_cast<vec4*>(uniforms.data()), int64_t(uniforms.size() * 26)}, items(std::span(lamps)),
                                                            {originX, originZ, extent, mapSize}, items(std::span(now)), cells(scratch, now.size()));
    if (size_t(list.len) > kVirtualShadowMaxRequests) return false;
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) {
        const ::ShadowWish& w = list.ptr[i];
        out.push_back({{set.frame.maps[size_t(w.layer)], w.layer, w.x, w.y}, w.priority});
    }
    return true;
}

// ---- a scene with its own shaders

namespace sun_virtual_shadows {

void gather(std::span<Cell> cells, std::vector<Block>& blocks) {
    blocks.clear();
    if (cells.empty()) return;
    static thread_local std::vector<ShadowCell> flat;
    flat.clear();
    for (const Cell& c : cells) flat.push_back({c.page.view * kSunVsmLevels + c.page.page.level, int(c.page.page.x), int(c.page.page.y), c.slot, -1, -1});
    const ThreadMemory memory;
    const fl_arr_ShadowBlock list = nemi_fdg_shadow_gather(items(std::span(flat)));
    for (size_t i = 0; i < cells.size(); ++i) cells[i].x = flat[i].at_x, cells[i].y = flat[i].at_y;
    for (int64_t i = 0; i < list.len; ++i) {
        const ShadowBlock& b = list.ptr[i];
        blocks.push_back({b.layer / kSunVsmLevels, b.layer % kSunVsmLevels, b.x0, b.y0, b.x1, b.y1, b.at_x, b.at_y});
    }
}

float fit(float coarser, double finer, double coarsest, double room) { return nemi_fdg_shadow_fit(coarser, finer, coarsest, room); }

void ask(const Frame& space, std::span<const SunVsmRequest> seen, const Ask& a, std::vector<int>& scratch, std::vector<Request>& out) {
    std::array<VirtualShadowLayer, size_t(Policy::layers)> layers;
    Policy::show(space, space, layers);
    static thread_local std::vector<VirtualShadowWish> wishes;
    wishes.clear();
    for (const auto& r : seen) wishes.push_back({r.page.level, int(r.page.x), int(r.page.y), r.priority});
    const ThreadMemory memory;
    const fl_arr_ShadowWish list = nemi_fdg_shadow_ask(items(std::span(layers)), cells(scratch, layers.size()), a.view, items(std::span(wishes)), int(a.direct),
                                                       a.eyeX, a.eyeY, a.eyes, int(std::min(a.room, kMost)), a.more);
    out.reserve(out.size() + size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) {
        const ::ShadowWish& w = list.ptr[i];
        out.push_back({Policy::page(space, w.layer, w.x, w.y), w.priority});
    }
}

SunVirtualShadowRegion region(const SunVsmProjection& light, const Block& b, const SunVirtualShadowsFrame& frame, float3 eye, bool zeroToOne) {
    const auto along = [&](float3 a) { return double(a.x) * eye.x + double(a.y) * eye.y + double(a.z) * eye.z; };
    const SunRegion r = nemi_fdg_sun_region({along(light.right), along(light.up), along(light.towardsSun), flat(frame.x), flat(frame.y), flat(frame.z),
                                             flat(light.right), flat(light.up), flat(light.towardsSun), light.minLightZ, light.maxLightZ, frame.unit, b.level,
                                             int(b.x0), int(b.y0), int(b.x1), int(b.y1), zeroToOne});
    SunVirtualShadowRegion out;
    out.clip = matrix(r.matrix);
    out.level = b.level;
    out.texel = r.texel;
    out.right = point(r.right), out.up = point(r.up), out.sun = point(r.to_sun);
    out.centreX = r.middle_x, out.centreY = r.middle_y, out.halfX = r.half_x, out.halfY = r.half_y;
    return out;
}

} // namespace sun_virtual_shadows
} // namespace nemi::render
