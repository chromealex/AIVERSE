#pragma once
// Conservative projected demand from existing selected/encoded geometry.
// This is NOT a frontmost visibility buffer or permission to replace depth.
#include "MacroScreenTiles.h"
// Calculated in engine/fledge/screen_needs.fdg.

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
ScreenDemandProjection projectScreenDemand(const mat4& clipFromLocal,
        float3 lo,float3 hi,uint32_t width,uint32_t height,bool zeroToOne,
        ScreenDemandRect& out) noexcept;

// Crop the CURRENT full-view clip coordinates after the existing vertex
// shader computes them. This preserves z/w, projection jitter, the camera
// ray, selected source LOD and all world-space shading inputs. A future
// renderer-owned tile pass must replay all occluders, not only MACRO draws.
struct ScreenTileRasterView {
    ScreenTile tile{};
    uint32_t rasterWidth=0,rasterHeight=0;
    float4 scaleBias{}; // xy = clip scales, zw = biases multiplied by clip.w
};
bool makeScreenTileRasterView(const ScreenGrid& grid,const ScreenTile& tile,
                              ScreenTileRasterView& out);
float4 tileRasterClip(const ScreenTileRasterView& view,float4 clip) noexcept;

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
               uint32_t visitCap=maxScreenDemandVisits);
    void clear() noexcept {
        demands_.clear();stats_={};width_=height_=demandCap_=visitCap_=0;
    }
    bool active()const noexcept{return width_!=0;}
    const ScreenDemandStats& stats()const noexcept{return stats_;}
    bool add(const mat4& clipFromLocal,float3 lo,float3 hi,bool zeroToOne,
             uint32_t priority,uint32_t rate);
    bool plan(uint64_t sampleBudget,uint32_t maxJobs,ScreenTilePlan& out,
              ScreenTileOrder order=ScreenTileOrder::Scanline,
              std::span<const ScreenTilePreference> history={},
              ScreenTileQualityPolicy quality=ScreenTileQualityPolicy::QualityFirst)const;
private:
    uint32_t width_=0,height_=0,demandCap_=0,visitCap_=0;
    ScreenDemandStats stats_{};
    std::vector<ScreenTileDemand> demands_; // room for all, stats_.uniqueTiles are there
    std::vector<int32_t> at_; // for each square of the screen its place in demands_, from 1
};

} // namespace nemi::render::macro
