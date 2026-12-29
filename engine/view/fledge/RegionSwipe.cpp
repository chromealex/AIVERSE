// Calls of region_swipe.fdg: regions of a map that belong together, the units that a line sends, and its arrows.
#include "engine/view/game/RegionSwipe.h"
#include "engine/fledge/Call.h"

namespace nemi::game {
using namespace fledge::detail;

void RegionSwipe::groupRegions(const std::function<int(int)>& target) {
    const ThreadMemory memory;
    const fl_fn_int__int ask{[](void* self, int32_t cell) -> int32_t { return (*static_cast<const std::function<int(int)>*>(self))(cell); },
                             const_cast<std::function<int(int)>*>(&target)};
    const size_t count = regions_.size();
    const fl_arr_int all = nemi_fdg_swipe_grouped(grid_->w, grid_->h, items(std::span(regions_)), items(std::span(grid_->territory)), ask);
    regions_.assign(all.ptr, all.ptr + count);
    canonicalRegions_.assign(all.ptr + count, all.ptr + count * 2);
    originalRegionKeys_.assign(all.ptr + count * 2, all.ptr + all.len);
}

void RegionSwipe::joinTerritory() {
    const ThreadMemory memory;
    const fl_arr_int all = nemi_fdg_swipe_joined(grid_->w, grid_->h, items(std::span(regions_)), items(std::span(grid_->territory)));
    regions_.assign(all.ptr, all.ptr + all.len);
}

bool RegionSwipe::reaches(const std::vector<int>& own, int target) const {
    const ThreadMemory memory;
    return nemi_fdg_swipe_reaches(grid_->w, grid_->h, items(std::span(regions_)), items(std::span(own)), items(std::span(sources)), target);
}

void RegionSwipe::choose(int target) const {
    std::vector<SwipeUnit> units;
    std::vector<Real> places;
    units.reserve(units_.size());
    places.reserve(units_.size() * 2);
    for (const PreviewUnit& u : units_) {
        units.push_back({int64_t(u.entity.packed()), u.region, u.cell, u.orderRegion, u.groupEligible});
        places.push_back(u.x);
        places.push_back(u.z);
    }
    const int here = region(cursor.x, cursor.z);
    std::vector<SwipeSource> from;
    for (const int source : sources) {
        SwipeSource s{source, -1, -1, -1};
        if (source != here) {
            const auto start = arrowStart(source);
            s.start = previewRegion(start.x, start.z);
        }
        if (const auto count = reserveCounts_.find(source); count != reserveCounts_.end()) s.reserve = count->second;
        if (const auto route = reserveOrigins_.find({source, target}); route != reserveOrigins_.end()) s.origin = route->second;
        from.push_back(s);
    }
    const auto& before = scriptedGroups_ ? canonicalRegions_ : regions_;
    const ThreadMemory memory;
    const fl_arr_int got = pick<Real>(nemi_fdg_swipe_chosen, nemi_fdg_swipe_chosen_float)(
        grid_->w, grid_->h, items(std::span(regions_)), items(std::span(before)), items(std::span(grid_->territory)), me_, items(std::span(units)),
        items(std::span(places)), items(std::span(from)), SwipeAim{target, here, ratio, scriptedGroups_});
    for (int64_t i = 0; i + 1 < got.len; ++i) preview_.push_back(units_[size_t(got.ptr[i])]);
    previewCount_ = got.ptr[got.len - 1];
}

int RegionSwipe::flagCell(const Anchor& a) const {
    const ThreadMemory memory;
    return nemi_fdg_swipe_flag(grid_->w, grid_->h, items(std::span(regions_)), items(std::span(grid_->territory)), a.region, a.owner);
}

std::vector<RegionSwipe::Stroke> RegionSwipe::strokes(const render::Camera& camera, float w, float h, double time,
                                                      const std::function<float(float, float)>& groundHeight) {
    std::erase_if(arrows, [&](const Arrow& a) { return a.until <= time; });
    if (w <= 0 || h <= 0) return {};
    std::vector<SwipeArrow> rows;
    const auto add = [&](render::float3 from, render::float3 to, double until) {
        rows.push_back({time - (until - 1.4), until - time, {from.x, from.y, from.z}, {to.x, to.y, to.z}});
    };
    for (const Arrow& a : arrows) add(a.from, a.to, a.until);
    if (dragging) {
        if (singleUnit()) add(gestureStart_, cursor, time + 1.4);
        else for (const int r : sources) if (anchors.count(r)) add(arrowStart(r), cursor, time + 1.4);
    }
    if (rows.empty()) return {};
    const fl_fn_f32_f32__f32 ground{[](void* self, float x, float z) {
        const auto& height = *static_cast<const std::function<float(float, float)>*>(self);
        return height ? height(x, z) : 0.0f;
    }, const_cast<std::function<float(float, float)>*>(&groundHeight)};
    const auto view = camera.proj(w / h, false) * camera.view();
    const ThreadMemory memory;
    const fl_arr_SwipeStroke got = nemi_fdg_swipe_strokes(items(std::span(rows)), int(arrows.size()), value(view), w, h, float(std::fmod(time * .65, 1.0)), ground);
    std::vector<Stroke> out;
    out.reserve(size_t(got.len));
    for (const SwipeStroke& s : std::span(got.ptr, size_t(got.len))) out.push_back({{s.ax, s.ay}, {s.bx, s.by}, s.width, s.alpha, s.light, s.shadow != 0});
    return out;
}

} // namespace nemi::game
