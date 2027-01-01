// Calls engine/fledge/screen_tiles.fdg.
#include "MacroScreenTiles.h"
#include "MacroFlat.h"
#include <algorithm>
#include <bit>
#include <limits>

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

static_assert(sizeof(ScreenTile) == sizeof(PlacedTile) && sizeof(ScreenTileDemand) == sizeof(TileWish) && sizeof(ScreenTilePreference) == sizeof(TileBefore));
static_assert(sizeof(ScreenResolveSample) == sizeof(TileSample) && offsetof(ScreenResolveSample, sites) == offsetof(TileSample, sites));
static_assert(sizeof(ScreenResolvedPixel) == sizeof(TilePixel) && offsetof(ScreenResolvedPixel, masks) == offsetof(TilePixel, masks));
static_assert(int(ReplayLoadTier::Low) == 0 && int(ReplayLoadTier::Burst) == 3);

int64_t large(uint64_t v) { return int64_t(std::min(v, uint64_t(std::numeric_limits<int64_t>::max()))); }

fl_arr_TileSample flat(std::span<const ScreenResolveSample> s) { return items(s); }
TileSample flat(const ScreenResolveSample& s) { return value(s); }

bool took(const TilePixel& p, ScreenResolvedPixel& out) {
    if (p.masks.z) out = std::bit_cast<ScreenResolvedPixel>(p);
    return p.masks.z != 0;
}

} // namespace

uint32_t limitAdaptiveScratchJobs(uint32_t available, uint32_t occupied, uint32_t submissionLimit) noexcept {
    return uint32_t(nemi_fdg_tile_room(whole(available), whole(occupied), whole(submissionLimit)));
}

void AdaptiveReplayGovernor::observe(uint64_t frame, uint64_t sequence, double gpuMs, uint64_t readFence, uint64_t completedFence) noexcept {
    static_assert(sizeof(State) == sizeof(ReplayState) && offsetof(State, pause) == offsetof(ReplayState, pause) &&
                  offsetof(State, fresh) == offsetof(ReplayState, fresh));
    state_ = std::bit_cast<State>(nemi_fdg_tile_measured(std::bit_cast<ReplayState>(state_), frame, sequence, gpuMs, readFence, completedFence));
}

ReplayFairGrant ReplayViewScheduler::claim(uint64_t fence, uint64_t identity, uint32_t wanted, uint32_t stableAvailable, uint32_t burstAvailable) noexcept {
    static_assert(sizeof(State) == sizeof(ViewTurns) && offsetof(State, reserved) == offsetof(ViewTurns, kept));
    if (!fence || !wanted) return {};
    const SmallMemory memory;
    const ViewTurn t = nemi_fdg_tile_turn(std::bit_cast<ViewTurns>(state_), items(std::span(views_)), fence, identity, whole(wanted), whole(stableAvailable),
                                          whole(burstAvailable));
    state_ = std::bit_cast<State>(t.state);
    return {uint32_t(t.jobs), uint32_t(t.before), t.put_off, t.twice, t.full};
}

bool validResolveBase(const ScreenResolveSample& s) noexcept { return nemi_fdg_tile_good_base(flat(s)); }
bool selectResolveCandidate(const ScreenResolveSample& s) noexcept { return nemi_fdg_tile_takes_fine(flat(s)); }

bool resolveScreenPixel(std::span<const ScreenResolveSample> samples, ScreenResolvedPixel& out) noexcept {
    return took(nemi_fdg_tile_resolved(flat(samples)), out);
}

bool screenPixelSampleId(const ScreenGrid& grid, uint64_t pixel, uint32_t localSample, uint64_t& out) {
    const int64_t id = nemi_fdg_tile_site(flatGrid(grid), large(pixel), whole(localSample));
    if (id >= 0) out = uint64_t(id);
    return id >= 0;
}

bool resolveScreenPixelAt(const ScreenGrid& grid, uint64_t pixel, std::span<const ScreenResolveSample> samples, ScreenResolvedPixel& out) {
    return took(nemi_fdg_tile_resolved_at(flatGrid(grid), large(pixel), flat(samples)), out);
}

bool makeScreenTile(uint32_t w, uint32_t h, uint32_t id, uint32_t rate, ScreenTile& out) noexcept {
    const PlacedTile t = nemi_fdg_tile(whole(w), whole(h), id, whole(rate));
    if (t.each) out = std::bit_cast<ScreenTile>(t);
    return t.each != 0;
}

bool validScreenTile(const ScreenGrid& grid, const ScreenTile& tile) {
    ScreenTile own;
    uint64_t id = 0;
    return grid.stridePixels == 1 && grid.samplesPerAxis == tile.samplesPerAxis && makeScreenTile(grid.width, grid.height, tile.id, tile.samplesPerAxis, own) &&
           tile.x == own.x && tile.y == own.y && tile.width == own.width && tile.height == own.height && screenPixelSampleId(grid, 0, 0, id);
}

uint32_t limitScreenTileReplayJobs(uint32_t jobs, uint64_t drawsPerPass, uint64_t drawBudget) noexcept {
    return uint32_t(nemi_fdg_tile_within(whole(jobs), drawsPerPass, drawBudget));
}

uint64_t screenTileCentreDistance(uint32_t w, uint32_t h, uint32_t id) noexcept {
    return uint64_t(nemi_fdg_tile_from_middle(whole(w), whole(h), id)); // -1 is the largest number
}

bool ScreenTileHistory::encoded(const ScreenTile& tile) {
    if (!active_) return false;
    const SmallMemory memory;
    const TileBefore b = nemi_fdg_tile_drawn(whole(width_), whole(height_), std::bit_cast<PlacedTile>(tile), items(std::span(previous_)), items(std::span(staged_)));
    if (b.each) staged_.push_back({b.id, b.each, b.low_frames});
    return b.each != 0;
}

void ScreenTileHistory::finish() {
    if (!active_) return clear();
    const SmallMemory memory;
    nemi_fdg_tile_by_number(items(std::span(staged_)));
    previous_.swap(staged_);
    staged_.clear();
    active_ = false;
}

bool planScreenTiles(uint32_t w, uint32_t h, std::span<const ScreenTileDemand> demands, uint64_t budget, uint32_t maxJobs, ScreenTilePlan& out,
                     ScreenTileOrder order, std::span<const ScreenTilePreference> history, ScreenTileQualityPolicy quality) {
    if ((quality != ScreenTileQualityPolicy::QualityFirst && quality != ScreenTileQualityPolicy::CoverageFirst) ||
        (order != ScreenTileOrder::Scanline && order != ScreenTileOrder::CentreFirst) || maxJobs > maxScreenTileJobs || demands.size() > maxScreenTileDemands)
        return false;
    const SmallMemory memory;
    ScreenTilePlan p;
    p.tiles.resize(std::min<size_t>(demands.size(), maxJobs));
    const TileCount c = nemi_fdg_tile_choose(whole(w), whole(h), items(demands), large(budget), whole(maxJobs), order == ScreenTileOrder::CentreFirst,
                                             quality == ScreenTileQualityPolicy::CoverageFirst, items(history), items(std::span(p.tiles)));
    if (c.tiles < 0) return false;
    p.width = w, p.height = h;
    p.tiles.resize(size_t(c.tiles));
    p.sampleCount = uint64_t(c.samples);
    p.uniqueDemands = uint32_t(c.unique), p.skippedTiles = uint32_t(c.skipped), p.downgradedTiles = uint32_t(c.lowered);
    p.retainedTiles = uint32_t(c.kept), p.deferredPromotions = uint32_t(c.put_off);
    p.budgetLimited = c.skipped || c.lowered;
    out = std::move(p);
    return true;
}

} // namespace nemi::render::macro
