#pragma once
// Sparse view-local MACRO scheduling. Demands come from the renderer's
// visibility owner, not from material count or a persistent point cloud.
#include "MacroScreenResolve.h"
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
    bool budgetLimited=false;
};

// Bounded sparse planning, O(D log D) time and O(D) storage, no scan of
// the viewport. Merge duplicate demands with max priority and max rate;
// schedule by descending priority then optional centre distance and tile ID. Admit whole
// tiles at 4x4, downgrade to 2x2 if necessary, otherwise leave native.
// On malformed input preserve out. On budget exhaustion retain a valid
// partial set of whole tiles, with no overlapping or partially sampled tile.
inline bool planScreenTiles(uint32_t w,uint32_t h,std::span<const ScreenTileDemand> demands,
        uint64_t budget,uint32_t maxJobs,ScreenTilePlan& out,
        ScreenTileOrder order=ScreenTileOrder::Scanline) {
    if((order!=ScreenTileOrder::Scanline&&order!=ScreenTileOrder::CentreFirst)||
       !validScreenTileExtent(w,h)||demands.size()>maxScreenTileDemands||
       budget>maxScreenTileSampleBudget||maxJobs>maxScreenTileJobs)return false;
    std::vector<ScreenTileDemand> pending;
    pending.reserve(demands.size());
    const uint64_t tileCount=uint64_t(screenTileColumns(w))*screenTileColumns(h);
    for(const auto& d:demands){
        if(d.id>=tileCount||(d.samplesPerAxis!=2&&d.samplesPerAxis!=4))return false;
        pending.push_back(d);
    }
    std::sort(pending.begin(),pending.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    size_t unique=0;
    for(const auto& d:pending){
        if(unique&&pending[unique-1].id==d.id){
            auto& current=pending[unique-1];
            current.priority=std::max(current.priority,d.priority);
            current.samplesPerAxis=std::max(current.samplesPerAxis,d.samplesPerAxis);
        }else pending[unique++]=d;
    }
    pending.resize(unique);
    std::sort(pending.begin(),pending.end(),[&](const auto& a,const auto& b){
        if(a.priority!=b.priority)return a.priority>b.priority;
        if(order==ScreenTileOrder::CentreFirst){
            const auto da=screenTileCentreDistance(w,h,a.id),db=screenTileCentreDistance(w,h,b.id);
            if(da!=db)return da<db;
        }
        return a.id<b.id;
    });
    ScreenTilePlan p;
    p.width=w;p.height=h;p.uniqueDemands=uint32_t(unique);
    p.tiles.reserve(std::min<size_t>(unique,maxJobs));
    for(const auto& d:pending){
        if(p.tiles.size()>=maxJobs){++p.skippedTiles;continue;}
        ScreenTile t;
        if(!makeScreenTile(w,h,d.id,d.samplesPerAxis,t))return false;
        if(t.sampleCount()>budget-p.sampleCount&&t.samplesPerAxis==4)t.samplesPerAxis=2;
        if(t.sampleCount()>budget-p.sampleCount){++p.skippedTiles;continue;}
        if(t.samplesPerAxis!=d.samplesPerAxis)++p.downgradedTiles;
        p.sampleCount+=t.sampleCount();p.tiles.push_back(t);
    }
    p.budgetLimited=p.skippedTiles||p.downgradedTiles;
    out=std::move(p);return true;
}

} // namespace aiverse::render::macro
