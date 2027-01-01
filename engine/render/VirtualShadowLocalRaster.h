// Opt-in local shadow bank raster owner. The host supplies a complete,
// immutable caster roster and a checked depth encoder; no camera/game
// dependency, no second allocator and no hidden scene traversal.
#pragma once
#include "VirtualShadowLocalProjection.h"
#include <functional>
#include <span>
#include <vector>

namespace nemi::render {
struct LocalShadowProjectionSet {
    LocalShadowFrame frame{};
    std::array<LocalShadowProjection,kLocalShadowLayers> projections{};
    bool valid()const;
    const LocalShadowProjection* find(LocalShadowPage page)const{
        return frame.contains(page)?&projections[size_t(page.layer)]:nullptr;
    }
};
// Where a box lies in a map of the set.
struct LocalShadowCoveredBox { double minX=0,minY=0,maxX=0,maxY=0; int32_t box=0,layer=-1; };
// All maps that each of the boxes may touch. False: a box or a map is not valid.
bool localShadowProjectBoxes(const LocalShadowProjectionSet& set,std::span<const LocalShadowWorldBounds> boxes,
    std::vector<LocalShadowCoveredBox>& out);
// The numbers of the boxes that touch a page. Returns how many were looked at.
size_t localShadowTouching(std::span<const LocalShadowCoveredBox> covered,LocalShadowPage page,std::vector<int>& boxes);
struct LocalShadowRasterCaster {
    uint64_t token=0; // host-owned draw identity, current update only
    LocalShadowWorldBounds bounds{};
};
struct LocalShadowRasterStats {
    size_t projectedCasters=0,testedCasters=0,encodedCasters=0;
};
class LocalShadowRasterBank {
public:
    using Binding=VirtualShadowDepthBinding<LocalShadowFrame>;
    using Change=VirtualShadowCasterChange<LocalShadowBounds>;
    using Draw=std::function<bool(gfx::Device&,uint64_t,const mat4&)>;
    // Optional consumer that draws a whole page itself. `covered`: where the casters lie in all maps, box: their place in the list.
    // It may select exact subranges, never omit an uncertified caster. Counts what it tested and encoded.
    using PageDraw=std::function<bool(gfx::Device&,const mat4&,LocalShadowPage,std::span<const LocalShadowCoveredBox> covered,LocalShadowRasterStats&)>;
    bool initialize(gfx::Device& d,int physicalPages){
        if(device_)return false;
        // Keep ownership even when initialization is partial; explicit
        // releaseAfterIdle is required before reuse.
        device_=&d;return atlas_.initialize(d,physicalPages);
    }
    const VirtualShadowDepthStats& depthStats()const{return atlas_.stats();}
    const LocalShadowRasterStats& rasterStats()const{return stats_;}

    // Complete changes/exclusions are explicitly host-certified. An invalid
    // update poisons history, so a later valid update cannot reuse old depth.
    Binding update(gfx::Device& d,const LocalShadowProjectionSet& set,
            std::span<const LocalShadowRequest> requests,size_t budget,
            std::span<const LocalShadowRasterCaster> casters,
            std::span<const Change> changes,std::span<const LocalShadowBounds> excluded,
            bool complete,bool invalidateAll,const Draw& draw,const PageDraw& pageDraw={}){
        stats_={};
        const bool reset=!historyValid_||invalidateAll;
        historyValid_=false;
        if(device_!=&d||!d.gpuHealthy()||!complete||!draw||!set.valid()||casters.size()>65536||
           changes.size()>256||excluded.size()>kVirtualShadowMaxExcludedBounds)return {};
        // An unchanged identity is a promise of an unchanged projection.
        // Refuse rather than publish an old page with a different matrix.
        if(previous_.frame.valid()){
            for(size_t i=0;i<set.frame.maps.size();++i){
                const auto& id=set.frame.maps[i];
                if(!id.valid())continue;
                for(size_t j=0;j<previous_.frame.maps.size();++j)
                    if(id==previous_.frame.maps[j]&&
                       !localShadowSameProjection(set.projections[i],previous_.projections[j]))
                        return {};
            }
        }
        try{
            boxes_.clear();
            for(const auto& caster:casters){
                if(!caster.token||!caster.bounds.valid())return {};
                boxes_.push_back(caster.bounds);
            }
            if(!localShadowProjectBoxes(set,boxes_,covered_))return {};
            stats_.projectedCasters=covered_.size();
        }catch(...){return {};}
        const auto binding=atlas_.update(set.frame,requests,budget,changes,reset,
            [&](gfx::Device& gpu,const LocalShadowDepthAtlas::RasterPage& page){
                const auto* projection=set.find(page.page);
                mat4 matrix;
                if(!projection||!projection->pageMatrix(page.page,gpu.info().clipDepthZeroToOne,matrix))
                    return false;
                if(pageDraw)return pageDraw(gpu,matrix,page.page,covered_,stats_);
                stats_.testedCasters+=localShadowTouching(covered_,page.page,touching_);
                for(const int i:touching_){
                    if(!draw(gpu,casters[size_t(i)].token,matrix))return false;
                    ++stats_.encodedCasters;
                }
                return true;
            },excluded);
        // Only a sampleable frame certifies this history. During warm-up
        // pending pages must survive: an accepted update without a ready
        // binding is still valid when its page-table transfer completed.
        if(atlas_.stats().frameFence==d.gpuSubmissionFence()&&atlas_.stats().tableReady){
            previous_=set;historyValid_=true;
        }
        return binding;
    }
    void releaseAfterIdle(){atlas_.releaseAfterIdle();device_=nullptr;previous_={};historyValid_=false;stats_={};}
private:
    gfx::Device* device_=nullptr;
    LocalShadowDepthAtlas atlas_;
    LocalShadowProjectionSet previous_{};
    bool historyValid_=false;
    LocalShadowRasterStats stats_{};
    std::vector<LocalShadowWorldBounds> boxes_;
    std::vector<LocalShadowCoveredBox> covered_;
    std::vector<int> touching_;
};
} // namespace nemi::render
