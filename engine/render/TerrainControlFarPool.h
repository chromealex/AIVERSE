// GPU owner for complete categorical page-window snapshots. Reuse the
// existing Device budget and the same fence/lease protocol as near controls.
#pragma once
#include "engine/render/TerrainControlFarPages.h"
#include <cassert>

namespace aiverse::render {
struct alignas(16) TerrainControlFarUniforms {
    std::array<std::array<int32_t,4>,kTerrainControlFarMaxLevels> windows{};
    std::array<int32_t,4> range{}; // level count, min valid source cell, max, reserved
};
static_assert(sizeof(TerrainControlFarUniforms)==400);
struct TerrainControlFarView {
    TerrainControlFarWindow window{};
    TerrainControlFarUniforms uniforms{};
    uint64_t observerId=0;
};
using TerrainControlFarLease=std::shared_ptr<const TerrainControlFarView>;
struct TerrainControlFarStats {
    uint64_t bytes=0,uploadedBytes=0,uploadedPages=0,examinedOverrides=0,deferred=0;
    uint32_t resident=0;
};

inline TerrainControlFarUniforms terrainControlFarUniforms(const TerrainControlFarWindow& window,
        const TerrainControlMap& source) {
    if(!validTerrainControlFarWindow(window,source))throw std::invalid_argument("TerrainControl far uniforms");
    TerrainControlFarUniforms u;
    for(uint32_t i=0;i<window.levels;++i)
        u.windows[i]={window.level[i].pageOrigin.x,window.level[i].pageOrigin.z,
                      int32_t(terrainControlFarStride(i)),int32_t(i*kTerrainControlFarSide)};
    const auto lo=terrain::terrainControlFloorDiv(-terrain::kTerrainControlWorldLimitCm,source.spacingCm());
    const auto hi=terrain::terrainControlFloorDiv(terrain::kTerrainControlWorldLimitCm-1,source.spacingCm());
    u.range={int32_t(window.levels),int32_t(lo),int32_t(hi),0};
    return u;
}

class TerrainControlFarPool final {
    struct Slot {
        gfx::TextureHandle texture{};
        std::optional<TerrainControlFarWindow> window;
        TerrainControlFarLease lease;
        uint64_t observerId=0,fence=0;
        size_t bytes=0;
    };
public:
    explicit TerrainControlFarPool(uint32_t levels=16,uint32_t capacity=6):levels_(levels){
        (void)terrainControlFarTextureDesc(levels_);
        if(!capacity||capacity>32)throw std::invalid_argument("TerrainControl far capacity");
        slots_.resize(capacity);
    }
    TerrainControlFarPool(const TerrainControlFarPool&)=delete;
    TerrainControlFarPool& operator=(const TerrainControlFarPool&)=delete;
    ~TerrainControlFarPool(){assert(!device_&&"TerrainControl far explicit shutdown required");}
    uint32_t levels()const noexcept{return levels_;}
    const TerrainControlFarStats& stats()const noexcept{return stats_;}

    TerrainControlFarLease prepare(gfx::Device& d,const TerrainControlMap& source,
            uint64_t observerId,int64_t cameraXcm,int64_t cameraZcm,TerrainControlFarBudget budget={}) {
        const auto fence=d.gpuSubmissionFence();
        if(!observerId||!fence||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
           !d.supports(gfx::PixelFormat::RGBA8)||(device_&&device_!=&d)||
           (source_&&source_!=&source))return defer();
        const auto next=planTerrainControlFarWindow(source,cameraXcm,cameraZcm,levels_);
        for(const auto& slot:slots_)if(slot.lease&&slot.observerId==observerId&&
            slot.window&&*slot.window==next)return slot.lease;
        Slot* chosen=nullptr;size_t best=std::numeric_limits<size_t>::max();
        const auto completed=d.gpuCompletedFence();
        for(auto& slot:slots_){
            if(slot.lease&&slot.lease.use_count()>1)continue;
            if(slot.fence&&slot.fence>completed)continue;
            // Minimize actual dirty-page work, even across observers.
            const size_t count=terrainControlFarChangedPages(source,next,slot.window).size();
            if(!chosen||count<best||(count==best&&slot.observerId==observerId)){
                chosen=&slot;best=count;
            }
        }
        if(!chosen||best>budget.maxPages)return defer();
        auto& slot=*chosen;
        auto batch=prepareTerrainControlFarBatch(source,next,slot.window,budget);
        if(!batch)return defer();
        auto lease=std::make_shared<const TerrainControlFarView>(
            TerrainControlFarView{next,terrainControlFarUniforms(next,source),observerId});
        if(!device_){
            auto ledger=d.acquireGpuAllocationBudget();if(!ledger)return defer();
            budget_=std::move(ledger);device_=&d;source_=&source;
        }
        if(!slot.texture.valid()){
            const size_t bytes=size_t(kTerrainControlFarSide)*kTerrainControlFarSide*levels_*4;
            if(!budget_->reserve(bytes))return defer();
            try{slot.texture=d.createTexture(terrainControlFarTextureDesc(levels_));}
            catch(...){budget_->retire(bytes,0);throw;}
            if(!slot.texture.valid()){budget_->retire(bytes,0);return defer();}
            slot.bytes=bytes;stats_.bytes+=bytes;++stats_.resident;
        }
        slot.lease.reset();
        slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        bool ok=false;
        try{ok=publishTerrainControlFarTexture(d,slot.texture,source,*batch,slot.window,true);}
        catch(...){slot.window.reset();throw;}
        if(!ok||!d.gpuHealthy()){slot.window.reset();return defer();}
        slot.lease=std::move(lease);slot.observerId=observerId;
        stats_.uploadedBytes+=batch->bytes.size();stats_.uploadedPages+=batch->pages.size();
        stats_.examinedOverrides+=batch->examinedOverrides;
        return slot.lease;
    }
    bool owns(const TerrainControlFarLease& lease)const noexcept {
        return lease&&std::any_of(slots_.begin(),slots_.end(),[&](const auto& s){
            return s.lease==lease&&s.window&&*s.window==lease->window&&s.texture.valid();
        });
    }
    gfx::TextureHandle textureForDraw(gfx::Device& d,const TerrainControlFarLease& lease) {
        const auto fence=d.gpuSubmissionFence();
        if(device_!=&d||!fence||!d.gpuHealthy()||!owns(lease))return {};
        for(auto& s:slots_)if(s.lease==lease){
            s.fence=std::max(s.fence,fence);lastFence_=std::max(lastFence_,fence);
            return s.texture;
        }
        return {};
    }
    bool shutdown(gfx::Device& d,bool allowIdle=false){
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& s:slots_)if(s.lease&&s.lease.use_count()>1)return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& s:slots_){
            if(s.texture.valid())d.destroyTexture(s.texture);
            if(s.bytes)budget_->retire(s.bytes,0);
            s={};
        }
        budget_.reset();device_=nullptr;source_=nullptr;lastFence_=0;stats_={};
        return true;
    }
private:
    TerrainControlFarLease defer(){++stats_.deferred;return {};}
    uint32_t levels_;
    gfx::Device* device_=nullptr;
    const TerrainControlMap* source_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::vector<Slot> slots_;
    uint64_t lastFence_=0;
    TerrainControlFarStats stats_{};
};
} // namespace aiverse::render
