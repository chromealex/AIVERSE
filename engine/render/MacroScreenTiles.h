#pragma once
// Sparse view-local MACRO scheduling. Demands come from the renderer's
// visibility owner, not from material count or a persistent point cloud.
#include "MacroScreenResolve.h"
#include "MacroReplayFairness.h"
#include <algorithm>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace aiverse::render::macro {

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
inline bool makeScreenTile(uint32_t w,uint32_t h,uint32_t id,uint32_t rate,
                           ScreenTile& out) noexcept {
    if(!validScreenTileExtent(w,h)||(rate!=1&&rate!=2&&rate!=4))return false;
    const uint32_t cols=screenTileColumns(w),rows=screenTileColumns(h);
    if(id>=uint64_t(cols)*rows)return false;
    ScreenTile t;
    t.id=id;t.x=(id%cols)*screenTileSide;t.y=(id/cols)*screenTileSide;
    t.width=std::min(screenTileSide,w-t.x);t.height=std::min(screenTileSide,h-t.y);
    t.samplesPerAxis=rate;
    out=t;return true;
}
inline bool validScreenTile(const ScreenGrid& grid,const ScreenTile& tile) {
    ScreenTile canonical;
    if(grid.stridePixels!=1||grid.samplesPerAxis!=tile.samplesPerAxis||
       !makeScreenTile(grid.width,grid.height,tile.id,tile.samplesPerAxis,canonical))return false;
    uint64_t id=0;
    return tile.x==canonical.x&&tile.y==canonical.y&&tile.width==canonical.width&&
           tile.height==canonical.height&&screenPixelSampleId(grid,0,0,id);
}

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
inline uint32_t limitScreenTileReplayJobs(uint32_t jobs,uint64_t drawsPerPass,
                                          uint64_t drawBudget) noexcept {
    return drawsPerPass?uint32_t(std::min<uint64_t>(jobs,drawBudget/3u/drawsPerPass)):0u;
}

// Squared distance in doubled native pixel coordinates (exact integer
// arithmetic, including clipped right/bottom tiles). No time-varying
// phase or RNG: a stationary demand set retains exactly the same order.
inline uint64_t screenTileCentreDistance(uint32_t w,uint32_t h,uint32_t id) noexcept {
    ScreenTile t;
    if(!makeScreenTile(w,h,id,2,t))return UINT64_MAX;
    const int64_t dx=int64_t(2u*t.x+t.width)-int64_t(w);
    const int64_t dy=int64_t(2u*t.y+t.height)-int64_t(h);
    return uint64_t(dx*dx+dy*dy);
}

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
    bool encoded(const ScreenTile& tile){
        ScreenTile t;
        if(!active_||staged_.size()>=maxScreenTileJobs||
           (tile.samplesPerAxis!=2&&tile.samplesPerAxis!=4)||
           !makeScreenTile(width_,height_,tile.id,tile.samplesPerAxis,t)||
           tile.x!=t.x||tile.y!=t.y||tile.width!=t.width||tile.height!=t.height||
           std::any_of(staged_.begin(),staged_.end(),[&](const auto& p){return p.id==tile.id;}))return false;
        uint32_t age=0;
        if(tile.samplesPerAxis==2){
            const auto it=std::lower_bound(previous_.begin(),previous_.end(),tile.id,
                [](const auto& p,uint32_t id){return p.id<id;});
            age=it!=previous_.end()&&it->id==tile.id&&it->rate==2?
                std::min(screenTilePromotionFrames,it->lowRateFrames+1u):1u;
        }
        staged_.push_back({tile.id,tile.samplesPerAxis,age});return true;
    }
    void finish(){
        if(!active_){clear();return;}
        std::sort(staged_.begin(),staged_.end(),[](const auto& a,const auto& b){return a.id<b.id;});
        previous_.swap(staged_);staged_.clear();active_=false;
    }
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
inline bool planScreenTiles(uint32_t w,uint32_t h,std::span<const ScreenTileDemand> demands,
        uint64_t budget,uint32_t maxJobs,ScreenTilePlan& out,
        ScreenTileOrder order=ScreenTileOrder::Scanline,
        std::span<const ScreenTilePreference> history={},
        ScreenTileQualityPolicy quality=ScreenTileQualityPolicy::QualityFirst) {
    if((quality!=ScreenTileQualityPolicy::QualityFirst&&quality!=ScreenTileQualityPolicy::CoverageFirst)||
       (order!=ScreenTileOrder::Scanline&&order!=ScreenTileOrder::CentreFirst)||
       !validScreenTileExtent(w,h)||demands.size()>maxScreenTileDemands||
       budget>maxScreenTileSampleBudget||maxJobs>maxScreenTileJobs)return false;
    if(history.size()>maxScreenTileJobs)return false;
    struct RankedDemand {
        ScreenTileDemand demand;
        const ScreenTilePreference* prior=nullptr;
        uint64_t distance=0;
    };
    std::vector<RankedDemand> pending;
    pending.reserve(demands.size());
    const uint64_t tileCount=uint64_t(screenTileColumns(w))*screenTileColumns(h);
    uint32_t previousId=0;bool firstHistory=true;
    for(const auto& h:history){
        if(h.id>=tileCount||(h.rate!=2&&h.rate!=4)||h.lowRateFrames>screenTilePromotionFrames||
           (h.rate==4&&h.lowRateFrames)||(!firstHistory&&h.id<=previousId))return false;
        firstHistory=false;previousId=h.id;
    }
    const auto preference=[&](uint32_t id)->const ScreenTilePreference*{
        const auto it=std::lower_bound(history.begin(),history.end(),id,
            [](const auto& h,uint32_t key){return h.id<key;});
        return it!=history.end()&&it->id==id?&*it:nullptr;
    };
    for(const auto& d:demands){
        if(d.id>=tileCount||(d.samplesPerAxis!=2&&d.samplesPerAxis!=4))return false;
        pending.push_back({d});
    }
    std::sort(pending.begin(),pending.end(),[](const auto& a,const auto& b){return a.demand.id<b.demand.id;});
    size_t unique=0;
    for(const auto& item:pending){
        const auto& d=item.demand;
        if(unique&&pending[unique-1].demand.id==d.id){
            auto& current=pending[unique-1].demand;
            current.priority=std::max(current.priority,d.priority);
            current.samplesPerAxis=std::max(current.samplesPerAxis,d.samplesPerAxis);
        }else pending[unique++]=item;
    }
    pending.resize(unique);
    for(auto& c:pending){
        c.prior=preference(c.demand.id);
        if(order==ScreenTileOrder::CentreFirst){
            c.distance=screenTileCentreDistance(w,h,c.demand.id);
            if(c.prior)c.distance-=std::min(c.distance,screenTileRetentionBias);
        }
    }
    std::sort(pending.begin(),pending.end(),[](const auto& a,const auto& b){
        if(a.demand.priority!=b.demand.priority)return a.demand.priority>b.demand.priority;
        if(a.distance!=b.distance)return a.distance<b.distance;
        return a.demand.id<b.demand.id;
    });
    ScreenTilePlan p;
    p.width=w;p.height=h;p.uniqueDemands=uint32_t(unique);
    p.tiles.reserve(std::min<size_t>(unique,maxJobs));
    const bool coverageFirst=quality==ScreenTileQualityPolicy::CoverageFirst;
    std::vector<size_t> upgrades;
    if(coverageFirst)upgrades.reserve(std::min<size_t>(unique,maxJobs));
    for(const auto& c:pending){
        const auto& d=c.demand;
        if(p.tiles.size()>=maxJobs){++p.skippedTiles;continue;}
        ScreenTile t;
        if(!makeScreenTile(w,h,d.id,d.samplesPerAxis,t))return false;
        const auto* prior=c.prior;
        // Only hold a previously encoded lower rate. A new demand keeps
        // the normal quality policy; higher material priority always wins.
        const bool defer=prior&&prior->rate==2&&d.samplesPerAxis==4&&
            prior->lowRateFrames<screenTilePromotionFrames;
        if(defer||coverageFirst)t.samplesPerAxis=2;
        if(t.sampleCount()>budget-p.sampleCount&&t.samplesPerAxis==4)t.samplesPerAxis=2;
        if(t.sampleCount()>budget-p.sampleCount){++p.skippedTiles;continue;}
        if(t.samplesPerAxis!=d.samplesPerAxis)++p.downgradedTiles;
        if(defer)++p.deferredPromotions;
        if(prior)++p.retainedTiles;
        if(coverageFirst&&!defer&&d.samplesPerAxis==4)upgrades.push_back(p.tiles.size());
        p.sampleCount+=t.sampleCount();p.tiles.push_back(t);
    }
    for(const size_t index:upgrades){
        auto& t=p.tiles[index];
        const uint64_t extra=t.pixelCount()*12u; // 16 - 4 samples per pixel
        if(extra>budget-p.sampleCount)continue;
        t.samplesPerAxis=4;p.sampleCount+=extra;--p.downgradedTiles;
    }
    p.budgetLimited=p.skippedTiles||p.downgradedTiles;
    out=std::move(p);return true;
}

} // namespace aiverse::render::macro
