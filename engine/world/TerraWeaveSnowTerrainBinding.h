#pragma once
// Explicit PHYSIS -> existing TerraWeave RHI/SpatialWorld runtime.
// Derived field/cache only. Never persist snow into Earthworks, and never
// run this owner-thread binding from an authoritative ECS system or a worker.
#include "TerraWeaveSnowHeightField.h"
#include "TerraWeaveTerrainRuntime.h"

namespace aiverse::terraweave {
// Use the complete committed sparse contact field, not visible tiles,
// cameras, or collision residency. Include the same conservative support
// halo as SnowTrackLattice interpolation and dirty notification.
inline std::shared_ptr<const SnowRefinementPlan> freezeSnowRefinementPlan(
        const SnowHeightField& field,uint32_t base,int32_t tileMetres,
        SnowRefinementConfig config){
    auto plan=std::make_shared<SnowRefinementPlan>();
    if(!field.valid()||!initSnowRefinementPlan(base,tileMetres,config,*plan))return {};
    const auto n=field.tracks.subdivisions;
    if(field.tracks.depressions.empty())return plan;
    if(n<2||n>1024||field.cellMetres<=0||
       field.tracks.depressions.size()>physis::snowContactMaxTracks)return {};
    const int64_t step=int64_t(field.cellMetres)*100;
    const int64_t limit=snowRefinementWorldLimitCm*int64_t(n)/step+4;
    const auto bound=[&](int64_t p,int64_t delta){
        return SnowRefinementPlan::floor((2*p+delta)*step,2*int64_t(n));
    };
    for(const auto& [key,depth]:field.tracks.depressions){
        if(!depth)continue;
        if(key.first< -limit||key.first>limit||key.second< -limit||key.second>limit)continue;
        if(!markSnowRefinementRect(*plan,bound(key.first,-1)-1,bound(key.second,-1)-1,
                                        bound(key.first,3)+2,bound(key.second,3)+2))return {};
    }
    return plan->valid()?plan:nullptr;
}
class SnowTerrainBinding {
public:
    using Exclusive=std::function<bool()>;
    SnowTerrainBinding()=default;
    explicit SnowTerrainBinding(SnowRefinementConfig config):refinement_(config){}
    // The configuration is immutable for this owner lifetime. Reserve
    // disjoint collider ID blocks before enabling physical refinement.
    const SnowRefinementConfig& refinementConfig()const noexcept{return refinement_;}
    // Call after completed PHYSIS tick and before publishVisible. Keep
    // exclusive reader proof valid across all partial uploads and downstream
    // publication. The callback must have a lifetime at least as long as
    // the coordinator (stored for future streaming tile updates).
    bool reconcile(const World& committed,TerrainMutationCoordinator& runtime,
                   Exclusive exclusive,bool force=false) {
        if(!exclusive||!exclusive())return false;
        if(owner_&&owner_!=&runtime)return false;
        if(owner_&&(runtime.surfaceEpoch()!=epoch_||!runtime.heightOverlayActive()))return false;
        if(!owner_&&runtime.heightOverlayActive())return false;
        const auto next=freezeSnowHeightField(committed);
        if(!next)return false;
        if(field_&&!force&&field_->sameGeometry(*next)){
            field_=next;lastClimateTick_=next->climateTick;
            return true;
        }
        if(runtime.surfaceEpoch()==std::numeric_limits<uint64_t>::max())return false;
        const auto epoch=runtime.surfaceEpoch()+1;
        std::shared_ptr<const SnowRefinementPlan> refinement;
        if(refinement_.factor!=1){
            refinement=freezeSnowRefinementPlan(*next,runtime.terrainResolution(),
                                                runtime.terrainCellSizeMetres(),refinement_);
            if(!refinement)return false;
        }
        const auto dirty=field_&&!force?snowHeightDirty(*field_,*next):
            std::optional<std::vector<RectCm>>{};
        runtime.setHeightOverlay(epoch,[next](int64_t x,int64_t z){return next->offsetCm(x,z);},
                                 dirty,std::move(exclusive),true,std::move(refinement));
        owner_=&runtime;field_=next;epoch_=epoch;lastClimateTick_=next->climateTick;
        return true;
    }
    bool ready(const TerrainMutationCoordinator& runtime)const noexcept{
        return owner_==&runtime&&epoch_==runtime.surfaceEpoch()&&
               runtime.heightOverlayActive()&&runtime.pendingTiles()==0&&runtime.surfaceGroupReady();
    }
    uint64_t climateTick()const noexcept{return lastClimateTick_;}
    uint64_t epoch()const noexcept{return epoch_;}
    std::shared_ptr<const SnowHeightField> field()const noexcept{return field_;}
private:
    const TerrainMutationCoordinator* owner_=nullptr;
    SnowRefinementConfig refinement_{};
    std::shared_ptr<const SnowHeightField> field_;
    uint64_t epoch_=0,lastClimateTick_=0;
};
} // namespace aiverse::terraweave
