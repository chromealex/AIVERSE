#pragma once
// Explicit PHYSIS -> existing TerraWeave RHI/SpatialWorld runtime.
// Derived field/cache only. Never persist snow into Earthworks, and never
// run this owner-thread binding from an authoritative ECS system or a worker.
#include "TerraWeaveSnowHeightField.h"
#include "TerraWeaveTerrainRuntime.h"

namespace aiverse::terraweave {
class SnowTerrainBinding {
public:
    using Exclusive=std::function<bool()>;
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
        const auto dirty=field_&&!force?snowHeightDirty(*field_,*next):
            std::optional<std::vector<RectCm>>{};
        runtime.setHeightOverlay(epoch,[next](int64_t x,int64_t z){return next->offsetCm(x,z);},
                                 dirty,std::move(exclusive),true);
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
    std::shared_ptr<const SnowHeightField> field_;
    uint64_t epoch_=0,lastClimateTick_=0;
};
} // namespace aiverse::terraweave
