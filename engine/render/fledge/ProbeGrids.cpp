// Calls probe_grids.fdg for LumaWeaveDdgi*.h.
#include "engine/render/LumaWeaveDdgiAdaptiveBudget.h"
#include "engine/render/LumaWeaveDdgiCascades.h"
#include "engine/render/LumaWeaveDdgiScroll.h"
#include "engine/render/fledge/LitScene.h"
#include <cstddef>

namespace nemi::render::hybrid {
using namespace lit;
static_assert(sizeof(DdgiProbe) == sizeof(GridProbe) && offsetof(DdgiProbe, confidence) == offsetof(GridProbe, trust) &&
              offsetof(DdgiProbe, revisionHigh) == offsetof(GridProbe, revision_high));

// Numbers that do not fit are too large anyway.
static int32_t some(uint64_t v) { return int32_t(std::min<uint64_t>(v, INT32_MAX)); }
static int64_t bytes(uint64_t v) { return int64_t(std::min<uint64_t>(v, INT64_MAX)); }
static GridPlace place(const DdgiVolumeDesc& d) {
    return {d.grid, d.volume, d.origin[0], d.origin[1], d.origin[2], d.spacing, some(d.dimensions[0]), some(d.dimensions[1]), some(d.dimensions[2]), int32_t(d.cascade)};
}
static GridPicture picture(const DdgiAtlasLayout& a) {
    return {bytes(a.bytes), some(a.probes), some(a.resolution), some(a.stride), some(a.columns), some(a.rows), some(a.width), some(a.height), true};
}
static DdgiAtlasLayout layout(const GridPicture& p) {
    return {uint32_t(p.probes), uint32_t(p.side), uint32_t(p.stride), uint32_t(p.columns), uint32_t(p.rows), uint32_t(p.width), uint32_t(p.height), uint64_t(p.bytes)};
}
static fl_arr_GridProbe rows(const std::vector<DdgiProbe>& probes) { return listAs<fl_arr_GridProbe>(probes); }
static fl_arr_int words(const std::vector<DdgiProbe>& probes) {
    return {reinterpret_cast<int32_t*>(const_cast<DdgiProbe*>(probes.data())), int64_t(probes.size() * 8)};
}

bool DdgiVolume::initialize(const DdgiVolumeDesc& d, uint64_t metadataBudget) {
    const size_t n = size_t(nemi_fdg_grid_place(place(d)));
    if (!n || n > metadataBudget / sizeof(DdgiProbe)) return false;
    probes_.assign(n, DdgiProbe{});
    desc_ = d;
    revision_ = offsetRevision_ = 0;
    return true;
}

bool DdgiVolume::position(uint32_t i, std::array<double, 3>& out) const {
    if (i >= probes_.size()) return false;
    const GridPoint p = nemi_fdg_grid_point(place(desc_), int32_t(i));
    out = {p.x, p.y, p.z};
    return true;
}

bool DdgiVolume::advanceRevision(uint64_t revision) {
    if (!revision || revision < revision_) return false;
    if (revision != revision_) nemi_fdg_grid_forget(rows(probes_));
    revision_ = revision;
    return true;
}

bool DdgiVolume::setOffset(uint32_t i, const std::array<double, 3>& offset) {
    if (i >= probes_.size() || offsetRevision_ == UINT64_MAX) return false;
    const int done = nemi_fdg_grid_put_off(rows(probes_), int32_t(i), desc_.spacing, offset[0], offset[1], offset[2]);
    if (done == 2) ++offsetRevision_;
    return done != 0;
}

bool DdgiVolume::remap(const DdgiVolumeDesc& next, const std::vector<uint32_t>& previous) {
    if (offsetRevision_ == UINT64_MAX) return false;
    std::vector<DdgiProbe> data(probes_.size());
    if (!nemi_fdg_grid_carry(place(desc_), place(next), rows(probes_), listAs<fl_arr_int>(previous), rows(data))) return false;
    probes_.swap(data);
    desc_ = next;
    ++offsetRevision_;
    return true;
}

uint32_t DdgiVolume::uninitialized() const { return uint32_t(nemi_fdg_grid_fresh(rows(probes_))); }

std::array<size_t, 2> DdgiVolume::changedSince(const std::vector<DdgiProbe>& shadow) const {
    const GridSpan s = nemi_fdg_grid_changed(words(shadow), words(probes_));
    return {size_t(s.first), size_t(s.end)};
}

bool DdgiAtlasLayout::tile(uint32_t probe, uint32_t& x, uint32_t& y) const {
    const int64_t at = nemi_fdg_grid_square(picture(*this), some(probe));
    if (at < 0) return false;
    x = uint32_t(at);
    y = uint32_t(at >> 32);
    return true;
}

bool planDdgiAtlas(uint32_t probes, uint32_t resolution, uint32_t maxExtent, uint64_t budget, DdgiAtlasLayout& out) {
    const GridPicture p = nemi_fdg_grid_picture(some(probes), some(resolution), some(maxExtent), bytes(budget));
    if (p.good) out = layout(p);
    return p.good;
}

bool validDdgiAtlas(const DdgiAtlasLayout& a) { return nemi_fdg_grid_good_picture(picture(a)); }

bool planDdgiCascades(uint64_t grid, uint64_t firstVolume, const std::array<double, 3>& eye, std::array<uint32_t, 3> dims, double baseSpacing, uint32_t levels,
                      uint32_t irrRes, uint32_t visRes, uint32_t maxExtent, uint64_t budget, std::vector<DdgiCascadePlan>& out) {
    std::array<GridLevel, 16> plan;
    if (levels > plan.size()) return false;
    if (!nemi_fdg_grid_levels({grid, firstVolume, eye[0], eye[1], eye[2], baseSpacing, bytes(budget), some(dims[0]), some(dims[1]), some(dims[2]), some(irrRes),
                               some(visRes), some(maxExtent)},
                              {plan.data(), int64_t(levels)}))
        return false;
    out.clear();
    for (uint32_t i = 0; i < levels; ++i) {
        const auto& l = plan[i];
        out.push_back({{grid, l.place.volume, {l.place.x, l.place.y, l.place.z}, dims, l.place.spacing, i}, layout(l.light), layout(l.depth), uint64_t(l.bytes)});
    }
    return true;
}

double ddgiCascadeWeight(const DdgiVolumeDesc& v, const std::array<double, 3>& p, double fadeCells) {
    return nemi_fdg_grid_weight(place(v), p[0], p[1], p[2], fadeCells);
}

bool planDdgiScroll(const DdgiVolumeDesc& old, const DdgiVolumeDesc& next, uint64_t budget, DdgiScrollPlan& out) {
    uint64_t count = 1;
    for (const uint64_t n : old.dimensions) {
        if (!n || count > INT32_MAX / n) return false;
        count *= n;
    }
    if (count > budget / sizeof(uint32_t)) return false;
    DdgiScrollPlan p;
    p.previous.resize(size_t(count));
    const GridMove m = nemi_fdg_grid_shift(place(old), place(next), listAs<fl_arr_int>(p.previous));
    if (!m.good) return false;
    p.delta = {m.x, m.y, m.z};
    p.reused = uint32_t(m.kept);
    p.fresh = uint32_t(m.fresh);
    out = std::move(p);
    return true;
}

DdgiUpdateBatch DdgiUpdateCursor::next(uint32_t count, uint32_t rays, uint64_t budget, uint32_t maxProbes) {
    const GridTurn t = nemi_fdg_grid_turn(int32_t(cursor_), some(count), some(rays), budget, some(maxProbes));
    cursor_ = uint32_t(t.next);
    return {uint32_t(t.first), uint32_t(t.probes), uint32_t(t.rays)};
}

DdgiBudgetGovernor::DdgiBudgetGovernor(uint64_t minimum, uint64_t maximum) {
    const RayBudget b = nemi_fdg_grid_budget(minimum, maximum);
    minimum_ = b.least, maximum_ = b.most, current_ = b.now;
}

uint64_t DdgiBudgetGovernor::observe(double gpuMs, double targetMs, bool thermal) {
    const RayBudget b = nemi_fdg_grid_measured({minimum_, maximum_, current_, ema_, cool_, 0}, gpuMs, targetMs, thermal);
    current_ = b.now, ema_ = b.time, cool_ = b.calm;
    return current_;
}

std::vector<DdgiBudgetGrant> distributeDdgiBudget(const std::vector<DdgiBudgetRequest>& requests, uint64_t budget, uint32_t frame) {
    if (requests.empty() || requests.size() > 256) return {};
    std::array<GridAsk, 256> asks;
    std::array<int32_t, 256> given;
    for (size_t i = 0; i < requests.size(); ++i) {
        const auto& r = requests[i];
        asks[i] = {r.volume, some(r.cascade), some(r.probeCount), some(r.raysPerProbe), some(r.maxProbes), some(r.newProbes), 0};
    }
    const int64_t n = int64_t(requests.size());
    const SmallMemory memory;
    if (!nemi_fdg_grid_share({asks.data(), n}, budget, frame, {given.data(), n})) return {};
    std::vector<DdgiBudgetGrant> grants;
    grants.reserve(requests.size());
    for (size_t i = 0; i < requests.size(); ++i) grants.push_back({requests[i].volume, uint32_t(given[i]), requests[i].raysPerProbe});
    return grants;
}
} // namespace nemi::render::hybrid
