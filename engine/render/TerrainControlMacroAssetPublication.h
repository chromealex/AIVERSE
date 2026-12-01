// Render-owner-thread extension to the existing terrain asset publication.
// Owns ONLY the optional signed relief arrays; base/normal/height/VT
// ownership stays with the original asset owner. Uses the shared Device
// allocation ledger and completed submission fences, never a private budget.
#pragma once
#include "engine/render/TerrainControlMacroAssetImport.h"
#include "engine/render/TerrainControlMacroGrains.h"
#include <cassert>

namespace aiverse::render {
struct TerrainMacroReliefPoolStats {
    size_t residentBytes=0;
    uint64_t uploads=0,reused=0,deferred=0,failed=0;
};
class TerrainMacroReliefPool final {
    struct Slot {
        gfx::TextureHandle texture{};
        TerrainMacroReliefLease lease;
        size_t bytes=0;
        uint64_t fence=0;
    };
public:
    explicit TerrainMacroReliefPool(uint32_t capacity=3){
        if(!capacity||capacity>32)throw std::invalid_argument("Terrain MACRO relief pool capacity");
        slots_.resize(capacity);
    }
    TerrainMacroReliefPool(const TerrainMacroReliefPool&)=delete;
    TerrainMacroReliefPool& operator=(const TerrainMacroReliefPool&)=delete;
    ~TerrainMacroReliefPool(){assert(!device_&&"Terrain MACRO relief explicit shutdown required");}
    const TerrainMacroReliefPoolStats& stats()const noexcept{return stats_;}

    // Asset publication, not a frame callback. The exact immutable
    // palette identity is the generation key. Validate even a repeated
    // CPU upload before returning an existing resident publication.
    TerrainMacroReliefLease publish(gfx::Device& d,const TerrainMacroReliefUpload& upload,
                                    bool retainRayHeightVisibility=false){
        const auto fence=d.gpuSubmissionFence();
        if(!fence||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||(device_&&device_!=&d)||
           !d.supports(gfx::PixelFormat::RGBA8)||
           !d.supportsTextureDimension(gfx::TextureDimension::Texture2DArray)||
           d.maxFragmentTextureSlots()<kTerrainMacroReliefTextureSlots||
           d.maxUniformBytes()<sizeof(TerrainControlMacroGrainGpuUniforms)||
           (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan)||
           !validTerrainMacroReliefUpload(upload))return defer();
        const auto& l=upload.layout;
        for(const auto& slot:slots_)if(slot.lease&&slot.lease->layout.palette==l.palette){
            const auto& old=slot.lease->layout;
            if(old.width!=l.width||old.height!=l.height||old.layers!=l.layers||old.layer!=l.layer||
               !terrainMacroReliefTextureMatches(old,slot.texture,d.textureResources())||
               (retainRayHeightVisibility&&!slot.lease->rayHeight))return defer();
            ++stats_.reused;return slot.lease;
        }
        const auto completed=d.gpuCompletedFence();
        Slot* selected=nullptr;
        for(auto& slot:slots_){
            if(slot.lease&&slot.lease.use_count()>1)continue;
            if(slot.fence>completed)continue;
            selected=&slot;
            if(!slot.texture.valid())break;
        }
        if(!selected)return defer();
        if(!device_){
            auto budget=d.acquireGpuAllocationBudget();
            if(!budget)return defer();
            budget_=std::move(budget);device_=&d;
        }
        auto& slot=*selected;
        // Only a completed, unleased slot may be destroyed/reused.
        release(d,slot);
        const size_t bytes=size_t(l.width)*l.height*l.layers*4;
        if(!budget_->reserve(bytes))return defer();
        try{slot.texture=d.createTexture(terrainMacroReliefTextureDesc(l));}
        catch(...){budget_->retire(bytes,0);throw;}
        if(!slot.texture.valid()){budget_->retire(bytes,0);return defer();}
        slot.bytes=bytes;stats_.residentBytes+=bytes;
        // A failed/throwing partial upload still owns a live allocation
        // until its fence completes. It never becomes a published lease.
        slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        try{slot.lease=uploadTerrainMacroRelief(d,slot.texture,upload,retainRayHeightVisibility);}
        catch(...){++stats_.failed;throw;}
        if(!slot.lease){++stats_.failed;return {};}
        ++stats_.uploads;return slot.lease;
    }
    bool markUsed(gfx::Device& d,const TerrainMacroReliefLease& lease,uint64_t fence){
        if(!lease||device_!=&d||!d.gpuHealthy()||!fence||fence!=d.gpuSubmissionFence())return false;
        for(auto& slot:slots_)if(slot.lease==lease&&slot.texture==lease->texture){
            slot.fence=std::max(slot.fence,fence);lastFence_=std::max(lastFence_,fence);return true;
        }
        return false;
    }
    bool shutdown(gfx::Device& d,bool allowIdle=false){
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& slot:slots_)if(slot.lease&&slot.lease.use_count()>1)return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& slot:slots_)release(d,slot);
        budget_.reset();device_=nullptr;lastFence_=0;stats_={};return true;
    }
private:
    TerrainMacroReliefLease defer(){++stats_.deferred;return {};}
    void release(gfx::Device& d,Slot& slot){
        if(slot.texture.valid())d.destroyTexture(slot.texture);
        if(slot.bytes){budget_->retire(slot.bytes,0);stats_.residentBytes-=slot.bytes;}
        slot={};
    }
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::vector<Slot> slots_;
    uint64_t lastFence_=0;
    TerrainMacroReliefPoolStats stats_{};
};

enum class TerrainMacroAssetStatus:uint8_t {NoRelief,Ready,ReliefDeferred,SourceMismatch};
struct TerrainMacroAssetPublication {
    terrain::TerrainMaterialPalette terrainPalette;
    std::shared_ptr<const TerrainControlPbrAssets> material;
    std::shared_ptr<const TerrainDisplacementAssets> displacement;
    TerrainDisplacementResidualLease residual;
    std::array<TerrainMacroImportSlotStatus,32> slotStatus{};
    TerrainMacroAssetStatus status=TerrainMacroAssetStatus::NoRelief;
    std::shared_ptr<const TerrainDisplacementAssets> rayBlend;
};
using TerrainMacroAssetLease=std::shared_ptr<const TerrainMacroAssetPublication>;

// Commit once at an asset generation barrier. The original owner still
// supplies the actual material arrays, resource-retention token and fence
// callback. The composed callback additionally marks the exact signed
// array. No cycle: the pool retains only its relief lease, not material.
inline TerrainMacroAssetLease publishTerrainMacroAssets(gfx::Device& d,
        const TerrainMacroImportLease& plan,const std::shared_ptr<TerrainMacroReliefPool>& pool,
        bool retainRayHeightVisibility=false){
    if(!plan||!plan->base||!plan->base->retain||!plan->base->markUsed||
       !d.gpuSubmissionFence()||!d.gpuHealthy()||!d.canUpdateSharedBuffers())return {};
    const auto resources=d.textureResources();
    if(!resolveTerrainControlPalette(plan->terrainPalette,plan->base->resolved,
                                    plan->base->arrays,resources))return {};
    TerrainMacroAssetPublication next;next.terrainPalette=plan->terrainPalette;
    next.material=plan->base;next.slotStatus=plan->status;
    if(!terrainMacroImportMatchesResources(*plan,resources)){
        next.status=TerrainMacroAssetStatus::SourceMismatch;
        return std::make_shared<const TerrainMacroAssetPublication>(std::move(next));
    }
    auto material=std::make_shared<TerrainControlPbrAssets>(*plan->base);
    material->macroPalette=plan->macroPalette;
    material->macroRelief.reset();
    // Material policy is generation-stable: a deferred optional relief
    // allocation must not change the PBR height source on a later retry.
    // Never invent a normalized sampler or residency certificate.
    if(plan->stableHeightBlend&&terrainControlMacroBlendExtent(*material,resources)>0.f)
        material->macroStableDirectHeightMask|=plan->reliefMask;
    if(plan->upload){
        next.status=TerrainMacroAssetStatus::ReliefDeferred;
        if(pool){
            const auto relief=pool->publish(d,*plan->upload,retainRayHeightVisibility);
            if(relief&&terrainMacroReliefPublicationMatches(relief,material->macroPalette,
                                                           material->arrays,d.textureResources())){
                material->macroRelief=relief;
                const auto base=plan->base;
                material->markUsed=[base,pool,relief](gfx::Device& dev,uint64_t fence){
                    return base->markUsed(dev,fence)&&pool->markUsed(dev,relief,fence);
                };
                // The callback retains both owner and lease; the original
                // retain token and VT publication remain unchanged.
                next.status=TerrainMacroAssetStatus::Ready;
            }
        }
        if(!d.gpuHealthy())return {};
    }
    next.material=material;
    if(plan->displacement){
        auto displacement=std::make_shared<TerrainDisplacementAssets>(*plan->displacement);
        displacement->materialAssets=next.material;
        if(validTerrainDisplacementAssets(*displacement,next.terrainPalette)){
            next.displacement=displacement;
            // Do the expensive byte proof exactly here, never per observer.
            next.residual=certifyTerrainDisplacementResidual(next.displacement);
        }
    }
    if(retainRayHeightVisibility){
        if(next.displacement&&(!plan->rayBlend||plan->rayBlend==plan->displacement))next.rayBlend=next.displacement;
        else if(plan->rayBlend){
            auto evidence=std::make_shared<TerrainDisplacementAssets>(*plan->rayBlend);
            evidence->materialAssets=next.material;
            if(validTerrainDisplacementAssets(*evidence,next.terrainPalette,false))next.rayBlend=std::move(evidence);
        }
    }
    return std::make_shared<const TerrainMacroAssetPublication>(std::move(next));
}

inline bool terrainMacroAssetsMatch(const TerrainMacroAssetLease& assets,
        const TerrainControlPbrLease& material){
    return assets&&material&&material->assets==assets->material&&material->atlas&&
        material->atlas->window.source&&material->atlas->window.source->palette()==assets->terrainPalette&&
        (!assets->displacement||assets->displacement->materialAssets==assets->material);
}

// Reuse the exact current material/plan snapshot where possible. No normal
// bake, signed-array upload or per-texel certificate scan here.
inline GeometryClipmapDisplacementLease prepareTerrainMacroAssetDisplacement(
        const GeometryClipmapPlan& plan,uint64_t observerId,const TerrainControlPbrLease& material,
        const TerrainMacroAssetLease& assets,TerrainDisplacementSettings settings,
        const GeometryClipmapDisplacementLease& previous={}){
    if(!terrainMacroAssetsMatch(assets,material)||!assets->displacement)return {};
    if(previous&&geometryClipmapDisplacementCurrent(previous,plan,observerId)&&
       previous->material.lock()==material&&previous->assets==assets->displacement&&
       previous->residual==assets->residual&&previous->terrainTileSpanCm==settings.terrainTileSpanCm&&
       previous->seamFadeCells==settings.seamFadeCells&&previous->strength==settings.strength&&
       settings.maxVertices<=kGeometryClipmapMaxHeightTexels&&
       previous->metres.size()<=settings.maxVertices)return previous;
    return prepareGeometryClipmapDisplacement(plan,observerId,material,
        assets->displacement,settings,assets->residual);
}
} // namespace aiverse::render
