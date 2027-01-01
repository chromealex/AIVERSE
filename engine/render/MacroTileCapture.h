#pragma once
// GPU tile capture interchange. The scene raster owner supplies real,
// depth-tested attachments at the exact cropped tile projection; this
// helper only packs those samples. It cannot infer visibility or replay
// geometry. No new resource owner or persistent per-point allocation.
#include "MacroScreenTiles.h"
#include <algorithm>

namespace nemi::render::macro {

// Host allocates one nonzero frame-local view epoch per actual render view
// (including repeated rendering of the same view in a submission). The GPU
// fence is the backend's real submission fence, never a CPU frame counter.
struct TileCaptureKey {
    uint64_t fence=0,viewEpoch=0;
    uint32_t viewportWidth=0,viewportHeight=0,tileId=0,samplesPerAxis=0;
    bool operator==(const TileCaptureKey&)const=default;
    bool valid()const noexcept{return fence&&viewEpoch;}
};
inline bool matchesTileCapture(const TileCaptureKey& key,const ScreenGrid& grid,
                               const ScreenTile& tile) {
    return key.valid()&&key.viewportWidth==grid.width&&key.viewportHeight==grid.height&&
           key.tileId==tile.id&&key.samplesPerAxis==tile.samplesPerAxis&&validScreenTile(grid,tile);
}

// Raster metadata attachment must be RGBA32F, written without blending,
// filtering or sRGB conversion. Depth01, exact owner low16/high16, state.
// Owner tokens are nonzero 32-bit view-local surface IDs; zero is clear.
// Base state: 0 missing, 1 complete/non-MACRO (including background),
// 2 complete/MACRO eligible. Candidate state: 0 missing, 1 complete.
// Every non-MACRO occluder must write its own owner and depth. Candidate
// writes only after same-ray evaluation. The host clears both metadata
// attachments before rendering and never stamps another view's captures.
struct TileRasterSample {
    float color[4]{};
    float metadata[4]{};
};
inline bool decodeTileOwner(const float (&metadata)[4],uint32_t& owner) noexcept {
    const float lo=metadata[1],hi=metadata[2];
    if(!std::isfinite(lo)||!std::isfinite(hi)||lo<0||lo>65535||hi<0||hi>65535||
       std::floor(lo)!=lo||std::floor(hi)!=hi)return false;
    owner=uint32_t(lo)|(uint32_t(hi)<<16);return true;
}

// Pack exactly one sample from the two raster attachments. Invalid base
// data deliberately yields a zero/unready record so resolve must retain the
// native pixel. Invalid candidate data retains the exact base lane.
// False means invalid address/dispatch, preserving out.
inline bool packTileRasterSample(const ScreenGrid& grid,const ScreenTile& tile,
        uint32_t localPixel,uint32_t lane,const TileRasterSample& base,
        const TileRasterSample& candidate,ScreenResolveSample& out) {
    uint64_t id=0;
    if(!screenTileSampleId(grid,tile,localPixel,lane,id))return false;
    ScreenResolveSample next{};
    uint32_t baseOwner=0;
    const float state=base.metadata[3];
    if((state!=1.f&&state!=2.f)||!decodeTileOwner(base.metadata,baseOwner)||
       !validResolveDepth(base.metadata[0])||!validResolveColor(base.color)||
       (!baseOwner&&(state!=1.f||base.metadata[0]!=1.f))){
        out=next;return true;
    }
    std::copy_n(base.color,4,next.baseColor);
    next.depths[0]=base.metadata[0];next.depths[2]=1.f;
    next.owners[0]=baseOwner;next.sites[0]=uint32_t(id);
    next.sites[2]=resolveSiteStamped|(state==2.f?resolveSiteBaseEligible:0u);
    uint32_t candidateOwner=0;
    if(candidate.metadata[3]==1.f&&decodeTileOwner(candidate.metadata,candidateOwner)&&
       candidateOwner&&validResolveDepth(candidate.metadata[0])&&validResolveColor(candidate.color)){
        std::copy_n(candidate.color,4,next.candidateColor);
        next.depths[1]=candidate.metadata[0];next.depths[3]=1.f;
        next.owners[2]=candidateOwner;next.sites[1]=uint32_t(id);
    }
    out=next;return true;
}

} // namespace nemi::render::macro
