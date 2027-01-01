#pragma once
// Sparse view-local MACRO scheduling. Demands come from the renderer's
// visibility owner, not from material count or a persistent point cloud.
// Computed in engine/fledge/screen_tiles.fdg.
#include "MacroScreenResolve.h"
#include "MacroReplayFairness.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render::macro {

constexpr uint32_t screenTileSide=32;
constexpr uint32_t maxScreenTileDemands=65536;
constexpr uint32_t maxScreenTileJobs=2048;
constexpr uint64_t maxScreenTileSampleBudget=64ull*1024*1024;

// Tile IDs use the full output viewport's row-major 32x32 tile lattice.
// Partial right/bottom tiles are clipped; an ID never describes two tiles.
struct ScreenTile {
    uint32_t id=0,x=0,y=0,width=0,height=0,samplesPerAxis=0;
    uint64_t pixelCount()const noexcept{return uint64_t(width)*height;}
    uint64_t sampleCount()const noexcept{return pixelCount()*samplesPerAxis*samplesPerAxis;}
};
inline uint32_t screenTileColumns(uint32_t width) noexcept {
    return width/screenTileSide+uint32_t(width%screenTileSide!=0);
}
inline bool validScreenTileExtent(uint32_t w,uint32_t h) noexcept {
    return w&&h&&w<=maxScreenDimension&&h<=maxScreenDimension;
}
bool makeScreenTile(uint32_t w,uint32_t h,uint32_t id,uint32_t rate,ScreenTile& out) noexcept;
bool validScreenTile(const ScreenGrid& grid,const ScreenTile& tile);

// Logical full-viewport grid descriptor only; local work is charged by
// the clipped tile's sites, never the hypothetical full grid.
inline bool makeTileScreenGrid(uint32_t w,uint32_t h,uint32_t rate,
                               bool zeroToOne,ScreenGrid& out) {
    ScreenConfig c;
    c.width=w;c.height=h;c.detail=DetailLevel::Macro3;c.samplesPerAxis=rate;
    c.sampleBudget=maxScreenSamples;c.clipDepthZeroToOne=zeroToOne;
    return rate!=0&&makeScreenGrid(c,out);
}
inline bool screenTilePixelId(const ScreenGrid& grid,const ScreenTile& tile,
                               uint32_t localPixel,uint64_t& out) {
    if(!validScreenTile(grid,tile)||localPixel>=tile.pixelCount())return false;
    out=uint64_t(tile.y+localPixel/tile.width)*grid.width+tile.x+localPixel%tile.width;
    return true;
}
inline bool screenTileSampleId(const ScreenGrid& grid,const ScreenTile& tile,
                                uint32_t localPixel,uint32_t lane,uint64_t& out) {
    uint64_t pixel=0;
    return screenTilePixelId(grid,tile,localPixel,pixel)&&screenPixelSampleId(grid,pixel,lane,out);
}
inline bool resolveScreenTilePixelAt(const ScreenGrid& grid,const ScreenTile& tile,
        uint32_t localPixel,std::span<const ScreenResolveSample> samples,ScreenResolvedPixel& out) {
    uint64_t pixel=0;
    return screenTilePixelId(grid,tile,localPixel,pixel)&&resolveScreenPixelAt(grid,pixel,samples,out);
}

// An externally established demand for a potentially visible MACRO tile.
// Priority is an opaque renderer-provided quality score; larger wins.
// It is NOT visibility proof. Exact base and candidate samples must still
// be produced for every lane, including ordinary occluders and background.
struct ScreenTileDemand {
    uint32_t id=0,priority=0,samplesPerAxis=2;
};
enum class ScreenTileOrder : uint8_t { Scanline, CentreFirst };
enum class ScreenTileQualityPolicy : uint8_t { QualityFirst, CoverageFirst };

// A full tile always replays the exact opaque inventory three times.
// Divide before multiplying: even untrusted UINT64_MAX costs are safe.
// A zero cost is not a valid sealed opaque inventory.
uint32_t limitScreenTileReplayJobs(uint32_t jobs,uint64_t drawsPerPass,uint64_t drawBudget) noexcept;

// Squared distance in doubled native pixel coordinates (exact integer
// arithmetic, including clipped right/bottom tiles). No time-varying
// phase or RNG: a stationary demand set retains exactly the same order.
uint64_t screenTileCentreDistance(uint32_t w,uint32_t h,uint32_t id) noexcept;

struct ScreenTilePlan {
    uint32_t width=0,height=0;
    std::vector<ScreenTile> tiles;
    uint64_t sampleCount=0;
    uint32_t uniqueDemands=0,skippedTiles=0,downgradedTiles=0;
    uint32_t retainedTiles=0,deferredPromotions=0;
    bool budgetLimited=false;
};

// CPU scheduling history only. No colour, depth, resource handle or owner
// survives a view. Retention affects priority among CURRENT demands;
// a vanished demand is never replayed using historical visibility.
struct ScreenTilePreference {
    uint32_t id=0,rate=0,lowRateFrames=0;
};
constexpr uint32_t screenTilePromotionFrames=2;
constexpr uint64_t screenTileRetentionBias=4ull*screenTileSide*screenTileSide;

class ScreenTileHistory {
public:
    // The host supplies a per-view, monotonic CPU frame serial. This is
    // scheduling evidence ONLY, never a GPU completion token.
    void begin(uint64_t frame,uint32_t w,uint32_t h){
        const bool consecutive=!active_&&frame&&lastFrame_&&frame>lastFrame_&&
            frame-lastFrame_==1&&width_==w&&height_==h;
        if(!consecutive||!validScreenTileExtent(w,h))previous_.clear();
        staged_.clear();lastFrame_=frame;width_=w;height_=h;
        active_=frame&&validScreenTileExtent(w,h);
    }
    void clear()noexcept{previous_.clear();staged_.clear();lastFrame_=0;width_=height_=0;active_=false;replayGovernor_.reset();}
    AdaptiveReplayGovernor& replayGovernor()noexcept{return replayGovernor_;}
    uint64_t replayViewIdentity()noexcept{return replayIdentity_.get();}
    std::span<const ScreenTilePreference> preferences()const noexcept{
        return active_?std::span<const ScreenTilePreference>(previous_):std::span<const ScreenTilePreference>{};
    }
    // Called only after all three tile passes and composition encode
    // successfully. Failed or merely planned tiles never become sticky.
    bool encoded(const ScreenTile& tile);
    void finish();
private:
    uint64_t lastFrame_=0;
    uint32_t width_=0,height_=0;
    bool active_=false;
    std::vector<ScreenTilePreference> previous_,staged_;
    AdaptiveReplayGovernor replayGovernor_;
    ReplayViewIdentity replayIdentity_;
};

// Bounded sparse planning: O(D log D + D log H), O(D) storage, no
// scan of the viewport. Cache centre/history ranking once per unique tile.
// Merge duplicate demands with max priority and max rate; schedule by
// descending priority, optional centre distance and tile ID.
// QualityFirst retains the original greedy requested-rate policy.
// CoverageFirst admits whole tiles at 2x2 before spending remaining
// budget on 4x4 upgrades in the same ranked order, respecting history.
// On malformed input preserve out. On budget exhaustion retain a valid
// partial set of whole tiles, with no overlapping or partially sampled tile.
bool planScreenTiles(uint32_t w,uint32_t h,std::span<const ScreenTileDemand> demands,
        uint64_t budget,uint32_t maxJobs,ScreenTilePlan& out,
        ScreenTileOrder order=ScreenTileOrder::Scanline,
        std::span<const ScreenTilePreference> history={},
        ScreenTileQualityPolicy quality=ScreenTileQualityPolicy::QualityFirst);

} // namespace nemi::render::macro
