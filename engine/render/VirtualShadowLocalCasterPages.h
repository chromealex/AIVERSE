// Local-light consumer of the same original caster records used by the
// directional reference path. No second scene submission, LOD alias or
// shadow geometry upload. Local cache history is independent of sun space.
#pragma once
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalRaster.h"

namespace aiverse::render {
inline constexpr int kLocalVsmReferencePhysicalPages=256;
inline size_t virtualShadowDirectionalQuota(size_t total,bool directional,bool local,uint64_t fence){
    if(!directional)return 0;
    if(!local)return total;
    // Alternate the odd job (including a one-job budget).
    return total/2+((total%2)&&(fence%2==0)?1:0);
}
struct LocalVsmCasterPageStats{
    size_t casters=0,changedCasters=0,dirtyRegions=0,excludedRegions=0,pageBudget=0;
    bool complete=false,fullInvalidation=false,sampleBindingReady=false;
    VirtualShadowDepthStats depth{};
    LocalShadowRasterStats raster{};
};
class LocalVsmCasterPages {
public:
    using Binding=LocalShadowRasterBank::Binding;
    using Draw=SunVsmCasterPages::Draw;
    explicit LocalVsmCasterPages(int physicalPages=kLocalVsmReferencePhysicalPages):physicalPages_(physicalPages){}
    void begin(){binding_={};stats_={};}
    void suspend(){begin();previous_.clear();epoch_=0;}
    const LocalVsmCasterPageStats& stats()const{return stats_;}
    Binding bindingForFrame(uint64_t fence)const{
        return binding_.valid()&&binding_.frameFence==fence?binding_:Binding{};
    }
    const LocalShadowProjectionSet& projections()const{return projections_;}
    bool update(gfx::Device& d,const LocalShadowProjectionSet& set,
        std::span<const SunVsmCasterDraw> draws,std::span<const SunVsmWorldBounds> excludedWorld,
        const SunVsmWorldBounds& envelope,uint64_t epoch,
        std::span<const LocalShadowRequest> requests,size_t jobs,bool complete,const Draw& draw){
        begin();stats_.pageBudget=jobs;
        const auto fence=d.gpuSubmissionFence();
        if(!fence||fence<=lastFence_){suspend();return false;}
        lastFence_=fence;
        if(!complete||!epoch||!set.valid()||!envelope.valid()||!draw||
           draws.size()>kSunVsmMaxCasters){suspend();return false;}
        try{
            std::vector<SunVsmCasterDraw> current(draws.begin(),draws.end());
            std::vector<LocalShadowRasterCaster> casters;
            casters.reserve(current.size());
            for(size_t i=0;i<current.size();++i){
                auto& r=current[i];
                if(!r.valid()||!sunVsmContainsBounds(envelope,r.bounds())){suspend();return false;}
                const auto b=r.bounds();
                casters.push_back({uint64_t(i+1),{b.lo,b.hi}});
                r.strataLeaves={}; // history does not retain sidecar ownership
            }
            std::vector<LocalShadowBounds> excluded;
            for(const auto& b:excludedWorld){
                if(!sunVsmContainsBounds(envelope,b)){suspend();return false;}
                for(size_t i=0;i<set.frame.maps.size();++i){
                    if(!set.frame.maps[i].valid())continue;
                    LocalShadowBounds projected;
                    const auto c=set.projections[i].projectBounds({b.lo,b.hi},projected);
                    if(c==LocalShadowCoverage::Invalid){suspend();return false;}
                    if(c==LocalShadowCoverage::Intersects){
                        if(excluded.size()>=kVirtualShadowMaxExcludedBounds){suspend();return false;}
                        excluded.push_back(projected);
                    }
                }
            }
            std::sort(current.begin(),current.end());
            bool full=epoch_!=epoch;
            std::vector<LocalShadowRasterBank::Change> changes;
            auto dirty=[&](const SunVsmCasterDraw& r){
                ++stats_.changedCasters;
                if(full)return;
                const auto b=r.bounds();
                for(size_t i=0;i<set.frame.maps.size();++i){
                    if(!set.frame.maps[i].valid())continue;
                    LocalShadowBounds projected;
                    const auto c=set.projections[i].projectBounds({b.lo,b.hi},projected);
                    if(c==LocalShadowCoverage::Invalid||changes.size()>=kSunVsmMaxCasterChanges){
                        full=true;changes.clear();return;
                    }
                    if(c==LocalShadowCoverage::Intersects)changes.push_back({projected,projected});
                }
            };
            if(!full){
                size_t i=0,j=0;
                while(i<previous_.size()||j<current.size()){
                    if(j==current.size()||(i<previous_.size()&&previous_[i]<current[j]))dirty(previous_[i++]);
                    else if(i==previous_.size()||current[j]<previous_[i])dirty(current[j++]);
                    else{++i;++j;}
                }
            }
            stats_.casters=current.size();stats_.dirtyRegions=changes.size();
            stats_.excludedRegions=excluded.size();stats_.fullInvalidation=full;stats_.complete=true;
            if(!attempted_&&jobs&&!requests.empty()){
                attempted_=true;ready_=bank_.initialize(d,physicalPages_);
            }
            if(!ready_){previous_.clear();epoch_=0;return false;}
            binding_=bank_.update(d,set,requests,jobs,casters,changes,excluded,true,full,
                [&](gfx::Device&,uint64_t token,const mat4& matrix){
                    return token&&token<=draws.size()&&draw(draws[size_t(token-1)],matrix);
                });
            stats_.depth=bank_.depthStats();stats_.raster=bank_.rasterStats();
            if(stats_.depth.frameFence==fence&&stats_.depth.tableReady){
                previous_.swap(current);epoch_=epoch;projections_=set;
            }else{previous_.clear();epoch_=0;}
            stats_.sampleBindingReady=binding_.valid();return binding_.valid();
        }catch(...){suspend();return false;}
    }
    void releaseAfterIdle(){bank_.releaseAfterIdle();suspend();attempted_=ready_=false;projections_={};lastFence_=0;}
private:
    const int physicalPages_;
    LocalShadowRasterBank bank_;
    Binding binding_{};
    LocalShadowProjectionSet projections_{};
    std::vector<SunVsmCasterDraw> previous_;
    uint64_t epoch_=0,lastFence_=0;
    LocalVsmCasterPageStats stats_{};
    bool attempted_=false,ready_=false;
};
} // namespace aiverse::render
