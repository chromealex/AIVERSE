// Local-light consumer of the same original caster records used by the
// directional reference path. No second scene submission, LOD alias or
// shadow geometry upload. Local cache history is independent of sun space.
#pragma once
#include "SunShadowCasterPages.h"
#include "VirtualShadowLocalRaster.h"
#include <map>

namespace nemi::render {
inline constexpr int kLocalVsmReferencePhysicalPages=256;
// The odd job (including a one-job budget) goes to each in turn.
size_t virtualShadowDirectionalQuota(size_t total,bool directional,bool local,uint64_t fence);
// Per-view budgets. A refusal retains the original full-resolution
// primitive; no upload or residency mutation in a depth encoder.
inline constexpr size_t kLocalVsmMaxProjectedStrataLeaves=65536;
inline constexpr size_t kLocalVsmMaxStrataLeafTests=262144;
struct LocalVsmStrataProjection {
    VirtualShadowMapIdentity map{};
    // Where a leaf lies in the map, if its coverage is Intersects.
    struct Leaf { struct { double minX=0,minY=0,maxX=0,maxY=0; } bounds; int32_t how=0;
        LocalShadowCoverage coverage()const{return LocalShadowCoverage(how);} };
    std::vector<Leaf> leaves;
};
bool localVsmProjectStrataLeaves(std::span<const SunVsmStrataLeaf> leaves,const mat4& world,
        const LocalShadowProjection& projection,LocalVsmStrataProjection& out);
// The whole selection or the original primitive: no more leaves than remainingTests, which it takes.
bool localVsmSelectStrataPageRanges(std::span<const SunVsmStrataLeaf> leaves,const LocalVsmStrataProjection& projected,
        LocalShadowPage page,size_t& remainingTests,std::vector<SunVsmStrataPageRange>& out);
// What throws shadows into the maps of lamps, and what changed since the last frame.
class LocalVsmCasterRoster {
public:
    using Change=LocalShadowRasterBank::Change;
    // Fills `changes` and `excluded`. False: something is not valid or not in the envelope, and the history is gone.
    // `full`: everything is drawn again, because `known` is false or too much changed.
    bool update(const LocalShadowProjectionSet& set,std::span<const SunVsmCasterDraw> draws,std::span<const SunVsmWorldBounds> excludedWorld,
        const SunVsmWorldBounds& envelope,bool known,bool& full,size_t& changed,std::vector<Change>& changes,std::vector<LocalShadowBounds>& excluded);
    void accept(){accepted_=true;}
    void forget(){previous_.clear();accepted_=false;}
    // As SunVsmCasterRoster::cast, numbers of the draws.
    size_t cast(std::span<const LocalShadowCoveredBox> covered,LocalShadowPage page,int limit,std::vector<SunVsmPageCast>& out)const;
private:
    SunVsmCasterRecords records_,previous_;
    bool accepted_=false;
};
struct LocalVsmCasterPageStats{
    size_t casters=0,changedCasters=0,dirtyRegions=0,excludedRegions=0,pageBudget=0;
    bool complete=false,fullInvalidation=false,sampleBindingReady=false;
    VirtualShadowDepthStats depth{};
    LocalShadowRasterStats raster{};
    SunVsmInstanceBatchStats animationBatches{};
    uint64_t encodedTriangles=0,strataTrianglesAvoided=0;
    size_t strataProjectedLeaves=0,strataLeafTests=0,strataPageSelections=0,strataRangeDraws=0;
    size_t strataBudgetFallbacks=0,strataStreamedFallbacks=0;
};
class LocalVsmCasterPages {
public:
    using Binding=LocalShadowRasterBank::Binding;
    using Draw=SunVsmCasterPages::Draw;
    using InstanceDraw=SunVsmCasterPages::InstanceDraw;
    explicit LocalVsmCasterPages(int physicalPages=kLocalVsmReferencePhysicalPages):physicalPages_(physicalPages){}
    void begin(){binding_={};stats_={};}
    void suspend(){begin();roster_.forget();epoch_=0;}
    const LocalVsmCasterPageStats& stats()const{return stats_;}
    Binding bindingForFrame(uint64_t fence)const{
        return binding_.valid()&&binding_.frameFence==fence?binding_:Binding{};
    }
    const LocalShadowProjectionSet& projections()const{return projections_;}
    bool update(gfx::Device& d,const LocalShadowProjectionSet& set,
        std::span<const SunVsmCasterDraw> draws,std::span<const SunVsmWorldBounds> excludedWorld,
        const SunVsmWorldBounds& envelope,uint64_t epoch,
        std::span<const LocalShadowRequest> requests,size_t jobs,bool complete,const Draw& draw,
        const InstanceDraw& instanceDraw={},size_t instanceLimit=0){
        begin();stats_.pageBudget=jobs;
        const auto fence=d.gpuSubmissionFence();
        if(!fence||fence<=lastFence_){suspend();return false;}
        lastFence_=fence;
        if(!complete||!epoch||!set.valid()||!envelope.valid()||!draw||
           draws.size()>kSunVsmMaxCasters){suspend();return false;}
        try{
            bool full=false;
            std::vector<LocalShadowRasterBank::Change> changes;
            std::vector<LocalShadowBounds> excluded;
            if(!roster_.update(set,draws,excludedWorld,envelope,epoch_==epoch,full,stats_.changedCasters,changes,excluded)){suspend();return false;}
            std::vector<LocalShadowRasterCaster> casters;
            casters.reserve(draws.size());
            for(size_t i=0;i<draws.size();++i){
                const auto b=draws[i].bounds();
                casters.push_back({uint64_t(i+1),{b.lo,b.hi}});
            }
            stats_.casters=draws.size();stats_.dirtyRegions=changes.size();
            stats_.excludedRegions=excluded.size();stats_.fullInvalidation=full;stats_.complete=true;
            if(!attempted_&&jobs&&!requests.empty()){
                attempted_=true;ready_=bank_.initialize(d,physicalPages_);
            }
            if(!ready_){roster_.forget();epoch_=0;return false;}
            // Lazy per-caster/per-light-face projection; previous history
            // deliberately has no live leaf binding. No persistent cache of
            // streamed offsets or partial page results.
            std::map<std::pair<size_t,int>,LocalVsmStrataProjection> projected;
            size_t remainingProjection=kLocalVsmMaxProjectedStrataLeaves;
            size_t remainingTests=kLocalVsmMaxStrataLeafTests;
            std::vector<SunVsmStrataPageRange> selected,resolved;
            SunVsmPageAnimationBatch batch(draw,instanceDraw,instanceLimit,stats_.animationBatches);
            std::vector<SunVsmPageCast> casts;
            std::vector<const SunVsmCasterDraw*> together;
            const auto whole=[&](size_t k,const mat4& matrix){
                together.clear();
                for(int m=0;m<casts[k].many;++m)together.push_back(&draws[size_t(casts[k+size_t(m)].at)]);
                if(!batch.draw(together,matrix))return false;
                stats_.encodedTriangles+=draws[size_t(casts[k].at)].indexCount/3;return true;
            };
            const auto single=[&](gfx::Device&,uint64_t token,const mat4& matrix){return token&&token<=draws.size()&&draw(draws[size_t(token-1)],matrix);};
            const auto one=[&](gfx::Device& gpu,size_t k,const mat4& matrix,LocalShadowPage page){
                    const size_t slot=size_t(casts[k].at);const auto& original=draws[slot];
                    const auto& leaf=original.strataLeaves;
                    if(original.alphaEpoch||original.vertexStreamRevision||original.animation||!leaf.valid())
                        return whole(k,matrix);
                    const auto key=std::make_pair(slot,page.layer);
                    auto found=projected.find(key);
                    if(found==projected.end()){
                        if(leaf.leaves->size()>remainingProjection){
                            ++stats_.strataBudgetFallbacks;return whole(k,matrix);
                        }
                        remainingProjection-=leaf.leaves->size();
                        stats_.strataProjectedLeaves+=leaf.leaves->size();
                        LocalVsmStrataProjection projection;
                        const auto* face=set.find(page);
                        if(face)localVsmProjectStrataLeaves(*leaf.leaves,original.matrix(),*face,projection);
                        found=projected.emplace(key,std::move(projection)).first;
                    }
                    const auto before=remainingTests;
                    if(!localVsmSelectStrataPageRanges(*leaf.leaves,found->second,page,remainingTests,selected)){
                        stats_.strataLeafTests+=before-remainingTests;
                        if(leaf.leaves->size()>before)++stats_.strataBudgetFallbacks;
                        return whole(k,matrix);
                    }
                    stats_.strataLeafTests+=before-remainingTests;
                    if(!sunVsmResolveStrataRanges(leaf,selected,resolved)){
                        if(leaf.residentRanges)++stats_.strataStreamedFallbacks;
                        return whole(k,matrix);
                    }
                    uint64_t indices=0;gfx::BufferInfo ib{};
                    bool valid=gpu.bufferInfo(leaf.index,ib);
                    for(const auto& range:resolved){
                        const uint64_t end=uint64_t(range.firstIndex)+range.indexCount;
                        if(end>UINT32_MAX||end*sizeof(uint32_t)>ib.logicalBytes)valid=false;
                        indices+=range.indexCount;
                    }
                    if(!valid||indices>=original.indexCount)return whole(k,matrix);
                    // Validate every range before issuing the first draw.
                    // Failed partial encoding invalidates the entire page.
                    for(const auto& range:resolved){
                        auto part=original;part.index=leaf.index;part.firstIndex=range.firstIndex;
                        part.indexCount=range.indexCount;part.strataLeaves={};
                        if(!draw(part,matrix))return false;
                    }
                    ++stats_.strataPageSelections;stats_.strataRangeDraws+=resolved.size();
                    stats_.strataTrianglesAvoided+=(original.indexCount-indices)/3;
                    stats_.encodedTriangles+=indices/3;return true;
            };
            binding_=bank_.update(d,set,requests,jobs,casters,changes,excluded,true,full,single,
                [&](gfx::Device& gpu,const mat4& matrix,LocalShadowPage page,std::span<const LocalShadowCoveredBox> covered,LocalShadowRasterStats& raster){
                    raster.testedCasters+=roster_.cast(covered,page,batch.limit(),casts);
                    for(size_t k=0;k<casts.size();++k){
                        if(!one(gpu,k,matrix,page))return false;
                        ++raster.encodedCasters;
                    }
                    return true;
                });
            stats_.depth=bank_.depthStats();stats_.raster=bank_.rasterStats();
            if(stats_.depth.frameFence==fence&&stats_.depth.tableReady){
                roster_.accept();epoch_=epoch;projections_=set;
            }else{roster_.forget();epoch_=0;}
            stats_.sampleBindingReady=binding_.valid();return binding_.valid();
        }catch(...){suspend();return false;}
    }
    void releaseAfterIdle(){bank_.releaseAfterIdle();suspend();attempted_=ready_=false;projections_={};lastFence_=0;}
private:
    const int physicalPages_;
    LocalShadowRasterBank bank_;
    Binding binding_{};
    LocalShadowProjectionSet projections_{};
    LocalVsmCasterRoster roster_;
    uint64_t epoch_=0,lastFence_=0;
    LocalVsmCasterPageStats stats_{};
    bool attempted_=false,ready_=false;
};
} // namespace nemi::render
