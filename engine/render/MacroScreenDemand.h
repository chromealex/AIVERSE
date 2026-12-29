#pragma once
// Conservative projected demand from existing selected/encoded geometry.
// This is NOT a frontmost visibility buffer or permission to replace depth.
#include "MacroScreenTiles.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_map>

namespace nemi::render::macro {

struct ScreenDemandRect {
    uint32_t left=0,top=0,right=0,bottom=0; // half-open native pixel bounds
};
enum class ScreenDemandProjection : uint8_t { Invalid, Outside, Bounded };

// AABB vertices bound the projective image as long as all homogeneous w
// are positive. If the box crosses the eye plane, use the whole viewport
// conservatively (subject to the same sparse work budget). Cull only when
// all eight vertices are outside the SAME homogeneous frustum plane.
// No world expansion needed for the current same-ray, source-coverage path.
inline ScreenDemandProjection projectScreenDemand(const mat4& clipFromLocal,
        float3 lo,float3 hi,uint32_t width,uint32_t height,bool zeroToOne,
        ScreenDemandRect& out) noexcept {
    if(!validScreenTileExtent(width,height))return ScreenDemandProjection::Invalid;
    const auto finite=[](float3 v){
        return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
    };
    if(!finite(lo)||!finite(hi)||lo.x>hi.x||lo.y>hi.y||lo.z>hi.z)
        return ScreenDemandProjection::Invalid;
    for(float f:clipFromLocal.m)if(!std::isfinite(f))return ScreenDemandProjection::Invalid;
    uint32_t commonOutside=63u;
    bool positiveW=true;
    double minX=1.,minY=1.,maxX=-1.,maxY=-1.;
    for(uint32_t corner=0;corner<8;++corner){
        const double v[4]={corner&1u?hi.x:lo.x,corner&2u?hi.y:lo.y,
                           corner&4u?hi.z:lo.z,1.};
        double q[4]{};
        for(int r=0;r<4;++r)for(int c=0;c<4;++c)
            q[r]+=double(clipFromLocal.at(r,c))*v[c];
        const double x=q[0],y=q[1],z=q[2],w=q[3];
        const double eps=1e-7*std::max({std::abs(x),std::abs(y),std::abs(z),std::abs(w),1e-20});
        uint32_t outside=0;
        if(x+w< -eps)outside|=1u;
        if(w-x< -eps)outside|=2u;
        if(y+w< -eps)outside|=4u;
        if(w-y< -eps)outside|=8u;
        if((zeroToOne?z:z+w)< -eps)outside|=16u;
        if(w-z< -eps)outside|=32u;
        commonOutside&=outside;
        if(w<=eps){positiveW=false;continue;}
        const double nx=std::clamp(x/w,-1.,1.);
        const double ny=std::clamp(y/w,-1.,1.);
        minX=std::min(minX,nx);maxX=std::max(maxX,nx);
        minY=std::min(minY,ny);maxY=std::max(maxY,ny);
    }
    if(commonOutside)return ScreenDemandProjection::Outside;
    if(!positiveW){out={0,0,width,height};return ScreenDemandProjection::Bounded;}
    // One-pixel conservative pad for raster/subpixel edge rounding.
    const auto low=[](double p,uint32_t n){
        return uint32_t(std::clamp(std::floor(p)-1.,0.,double(n)));
    };
    const auto high=[](double p,uint32_t n){
        return uint32_t(std::clamp(std::ceil(p)+1.,0.,double(n)));
    };
    ScreenDemandRect r{low((minX+1.)*.5*width,width),
                       low((1.-maxY)*.5*height,height),
                       high((maxX+1.)*.5*width,width),
                       high((1.-minY)*.5*height,height)};
    if(r.left>=r.right||r.top>=r.bottom)return ScreenDemandProjection::Outside;
    out=r;return ScreenDemandProjection::Bounded;
}

// Crop the CURRENT full-view clip coordinates after the existing vertex
// shader computes them. This preserves z/w, projection jitter, the camera
// ray, selected source LOD and all world-space shading inputs. A future
// renderer-owned tile pass must replay all occluders, not only MACRO draws.
struct ScreenTileRasterView {
    ScreenTile tile{};
    uint32_t rasterWidth=0,rasterHeight=0;
    float4 scaleBias{}; // xy = clip scales, zw = biases multiplied by clip.w
};
inline bool makeScreenTileRasterView(const ScreenGrid& grid,const ScreenTile& tile,
                                      ScreenTileRasterView& out) {
    if(!validScreenTile(grid,tile))return false;
    ScreenTileRasterView q;
    q.tile=tile;
    q.rasterWidth=tile.width*tile.samplesPerAxis;
    q.rasterHeight=tile.height*tile.samplesPerAxis;
    q.scaleBias={float(double(grid.width)/tile.width),float(double(grid.height)/tile.height),
        float((double(grid.width)-2.*tile.x-tile.width)/tile.width),
        float((double(tile.height)-grid.height+2.*tile.y)/tile.height)};
    out=q;return true;
}
inline float4 tileRasterClip(const ScreenTileRasterView& view,float4 clip) noexcept {
    return {float(double(view.scaleBias.x)*clip.x+double(view.scaleBias.z)*clip.w),
            float(double(view.scaleBias.y)*clip.y+double(view.scaleBias.w)*clip.w),
            clip.z,clip.w};
}

constexpr uint32_t maxScreenDemandVisits=262144;
constexpr uint32_t maxScreenDemandRegions=65536;
struct ScreenDemandStats {
    uint32_t projected=0,outside=0,invalid=0,uniqueTiles=0,visitedTiles=0;
    uint32_t skippedRegions=0;
    bool truncated=false,regionBudgetLimited=false;
};

// Frame-local sparse collector. Duplicate rectangles merge directly by
// tile identity, without appending one demand per primitive/tile overlap.
// Bound projected regions, unique entries and attempted tile visits; on exhaustion
// skip a whole new region when its visit count cannot fit. Never claim
// this partial plan represents all visible surfaces.
class ScreenDemandCollector {
public:
    bool begin(uint32_t width,uint32_t height,uint32_t demandCap=maxScreenTileDemands,
               uint32_t visitCap=maxScreenDemandVisits) {
        if(!validScreenTileExtent(width,height)||demandCap>maxScreenTileDemands||
           visitCap>maxScreenDemandVisits)return false;
        clear();
        width_=width;height_=height;demandCap_=demandCap;visitCap_=visitCap;
        return true;
    }
    void clear() noexcept {
        demands_.clear();stats_={};width_=height_=demandCap_=visitCap_=0;
    }
    bool active()const noexcept{return width_!=0;}
    const ScreenDemandStats& stats()const noexcept{return stats_;}
    bool add(const mat4& clipFromLocal,float3 lo,float3 hi,bool zeroToOne,
             uint32_t priority,uint32_t rate) {
        if(!active()||(rate!=2&&rate!=4))return false;
        if(stats_.projected+stats_.outside+stats_.invalid>=maxScreenDemandRegions){
            stats_.regionBudgetLimited=stats_.truncated=true;return true;
        }
        ScreenDemandRect r;
        const auto projection=projectScreenDemand(clipFromLocal,lo,hi,width_,height_,zeroToOne,r);
        if(projection==ScreenDemandProjection::Invalid){++stats_.invalid;stats_.truncated=true;return false;}
        if(projection==ScreenDemandProjection::Outside){++stats_.outside;return true;}
        ++stats_.projected;
        const uint32_t x0=r.left/screenTileSide,x1=(r.right-1)/screenTileSide;
        const uint32_t y0=r.top/screenTileSide,y1=(r.bottom-1)/screenTileSide;
        const uint32_t visits=(x1-x0+1)*(y1-y0+1);
        if(visits>visitCap_-stats_.visitedTiles){
            ++stats_.skippedRegions;stats_.truncated=true;return true;
        }
        stats_.visitedTiles+=visits;
        const uint32_t cols=screenTileColumns(width_);
        bool skipped=false;
        for(uint32_t y=y0;y<=y1;++y)for(uint32_t x=x0;x<=x1;++x){
            const uint32_t id=y*cols+x;
            const auto it=demands_.find(id);
            if(it!=demands_.end()){
                it->second.priority=std::max(it->second.priority,priority);
                it->second.samplesPerAxis=std::max(it->second.samplesPerAxis,rate);
            }else if(demands_.size()<demandCap_){
                demands_.emplace(id,ScreenTileDemand{id,priority,rate});
            }else skipped=true;
        }
        if(skipped){++stats_.skippedRegions;stats_.truncated=true;}
        stats_.uniqueTiles=uint32_t(demands_.size());
        return true;
    }
    bool plan(uint64_t sampleBudget,uint32_t maxJobs,ScreenTilePlan& out,
              ScreenTileOrder order=ScreenTileOrder::Scanline,
              std::span<const ScreenTilePreference> history={},
              ScreenTileQualityPolicy quality=ScreenTileQualityPolicy::QualityFirst)const {
        if(!active())return false;
        std::vector<ScreenTileDemand> demands;
        demands.reserve(demands_.size());
        for(const auto& [id,d]:demands_){(void)id;demands.push_back(d);}
        ScreenTilePlan p;
        if(!planScreenTiles(width_,height_,demands,sampleBudget,maxJobs,p,order,history,quality))return false;
        p.budgetLimited|=stats_.truncated;
        out=std::move(p);return true;
    }
private:
    uint32_t width_=0,height_=0,demandCap_=0,visitCap_=0;
    ScreenDemandStats stats_{};
    std::unordered_map<uint32_t,ScreenTileDemand> demands_;
};

} // namespace nemi::render::macro
