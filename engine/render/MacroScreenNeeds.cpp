// Calls engine/fledge/screen_needs.fdg for MacroScreenDemand.h and MacroProjectedDetail.h.
#include "MacroFlat.h"
#include "MacroProjectedDetail.h"
#include "MacroScreenDemand.h"
#include <algorithm>
#include <cstring>

namespace nemi::render::macro {
using namespace fledge::detail;
static vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
static ::mat4 flat(const mat4& m) {
    ::mat4 out;
    static_assert(sizeof out == sizeof m.m);
    std::memcpy(&out, &m.m, sizeof out);
    return out;
}

ScreenDemandProjection projectScreenDemand(const mat4& clipFromLocal, float3 lo, float3 hi, uint32_t width, uint32_t height, bool zeroToOne, ScreenDemandRect& out) noexcept {
    const NeedRect r = nemi_fdg_need_rect(flat(clipFromLocal), flat(lo), flat(hi), whole(width), whole(height), zeroToOne);
    const auto kind = ScreenDemandProjection(r.kind);
    if (kind == ScreenDemandProjection::Bounded) out = {uint32_t(r.left), uint32_t(r.top), uint32_t(r.right), uint32_t(r.bottom)};
    return kind;
}

bool makeScreenTileRasterView(const ScreenGrid& grid, const ScreenTile& tile, ScreenTileRasterView& out) {
    if (!validScreenTile(grid, tile)) return false;
    const vec4 v = nemi_fdg_need_crop(whole(grid.width), whole(grid.height), {tile.id, tile.x, tile.y, tile.width, tile.height, tile.samplesPerAxis});
    out = {tile, tile.width * tile.samplesPerAxis, tile.height * tile.samplesPerAxis, {v.x, v.y, v.z, v.w}};
    return true;
}

float4 tileRasterClip(const ScreenTileRasterView& view, float4 clip) noexcept {
    const float4 by = view.scaleBias;
    const vec4 v = nemi_fdg_need_cropped({by.x, by.y, by.z, by.w}, {clip.x, clip.y, clip.z, clip.w});
    return {v.x, v.y, v.z, v.w};
}

bool ScreenDemandCollector::begin(uint32_t width, uint32_t height, uint32_t demandCap, uint32_t visitCap) {
    if (!validScreenTileExtent(width, height) || demandCap > maxScreenTileDemands || visitCap > maxScreenDemandVisits) return false;
    clear();
    const size_t squares = size_t(screenTileColumns(width)) * screenTileColumns(height);
    at_.assign(squares, 0);
    demands_.resize(std::min<size_t>(squares, demandCap));
    width_ = width, height_ = height, demandCap_ = demandCap, visitCap_ = visitCap;
    return true;
}

bool ScreenDemandCollector::add(const mat4& clipFromLocal, float3 lo, float3 hi, bool zeroToOne, uint32_t priority, uint32_t rate) {
    if (!active() || (rate != 2 && rate != 4)) return false;
    static_assert(sizeof(ScreenDemandStats) == sizeof(NeedCount) && offsetof(ScreenDemandStats, skippedRegions) == offsetof(NeedCount, skipped) &&
                  offsetof(ScreenDemandStats, truncated) == offsetof(NeedCount, cut) && sizeof(ScreenTileDemand) == sizeof(TileWish));
    const uint32_t wrong = stats_.invalid;
    stats_ = std::bit_cast<ScreenDemandStats>(nemi_fdg_need_add(
        flat(clipFromLocal), flat(lo), flat(hi), zeroToOne, {priority, int32_t(width_), int32_t(height_), int32_t(demandCap_), int32_t(visitCap_), int32_t(rate), 0},
        std::bit_cast<NeedCount>(stats_), {at_.data(), int64_t(at_.size())}, {reinterpret_cast<TileWish*>(demands_.data()), int64_t(demands_.size())}));
    return stats_.invalid == wrong;
}

bool ScreenDemandCollector::plan(uint64_t sampleBudget, uint32_t maxJobs, ScreenTilePlan& out, ScreenTileOrder order, std::span<const ScreenTilePreference> history,
                                 ScreenTileQualityPolicy quality) const {
    if (!active()) return false;
    ScreenTilePlan p;
    if (!planScreenTiles(width_, height_, std::span(demands_).first(stats_.uniqueTiles), sampleBudget, maxJobs, p, order, history, quality)) return false;
    p.budgetLimited |= stats_.truncated;
    out = std::move(p);
    return true;
}

double projectedDetailPixelsPerMetre(const mat4& viewProjection, const mat4& world, float3 lo, float3 hi, int width, int height) noexcept {
    return nemi_fdg_need_pixels(flat(viewProjection), flat(world), flat(lo), flat(hi), width, height);
}

uint8_t projectedDetailMask(const MaterialProfile& p, double pixelsPerMetre, int heightWidth, int heightHeight) noexcept {
    return p.mode == MaterialMode::Off ? 0 : uint8_t(nemi_fdg_need_parts(flatMaterial(p), pixelsPerMetre, heightWidth, heightHeight));
}
} // namespace nemi::render::macro
