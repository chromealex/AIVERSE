// Bounded owner-thread GPU atlas cache. Presentation only: the control
// map remains authoritative and does not depend on camera or GPU resources.
#pragma once
#include "engine/render/TerrainControlMapRhi.h"
#include <cassert>

namespace aiverse::render {
struct TerrainControlAtlasView {
    TerrainControlWindow window{};
    uint64_t observerId=0;
};
using TerrainControlAtlasLease=std::shared_ptr<const TerrainControlAtlasView>;
struct TerrainControlAtlasStats {
    uint64_t bytes=0,uploadedBytes=0,uploadRegions=0,deferred=0;
    uint32_t resident=0;
};

class TerrainControlAtlasPool final {
    struct Slot {
        gfx::TextureHandle texture{};
        std::optional<TerrainControlWindow> window;
        TerrainControlAtlasLease lease;
        uint64_t observerId=0,fence=0;
        size_t bytes=0;
    };
public:
    explicit TerrainControlAtlasPool(uint32_t side=256,uint32_t capacity=6):side_(side) {
        (void)terrainControlTextureDesc(side_);
        if(!capacity||capacity>32)throw std::invalid_argument("TerrainControl atlas pool capacity");
        slots_.resize(capacity);
    }
    TerrainControlAtlasPool(const TerrainControlAtlasPool&)=delete;
    TerrainControlAtlasPool& operator=(const TerrainControlAtlasPool&)=delete;
    ~TerrainControlAtlasPool(){assert(!device_&&"TerrainControl explicit shutdown required");}
    const TerrainControlAtlasStats& stats()const noexcept{return stats_;}
    uint32_t side()const noexcept{return side_;}

    // One world/control-map source per pool. Epoch change on restore is
    // observed through its publication stamp. Owner must outlive all leases.
    TerrainControlAtlasLease prepare(gfx::Device& d,const TerrainControlMap& source,
            uint64_t observerId,int64_t cameraXcm,int64_t cameraZcm,
            size_t maxTexels=kTerrainControlMaxAtlasTexels) {
        const auto fence=d.gpuSubmissionFence();
        if(!observerId||!fence||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
           !d.supports(gfx::PixelFormat::RGBA8)||(device_&&device_!=&d)||
           (source_&&source_!=&source))return defer();
        const auto next=planTerrainControlWindow(source,cameraXcm,cameraZcm,side_);
        if(!device_) {
            auto budget=d.acquireGpuAllocationBudget();
            if(!budget)return defer();
            budget_=std::move(budget);device_=&d;source_=&source;
        }
        for(const auto& slot:slots_)if(slot.lease&&slot.observerId==observerId&&
            slot.window&&*slot.window==next)return slot.lease;
        Slot* chosen=nullptr;int best=-1;
        const auto completed=d.gpuCompletedFence();
        for(auto& slot:slots_) {
            if(slot.lease&&slot.lease.use_count()>1)continue;
            if(slot.fence&&slot.fence>completed)continue;
            const int score=slot.window&&slot.observerId==observerId?3:
                            slot.texture.valid()?2:1;
            if(score>best){best=score;chosen=&slot;}
        }
        if(!chosen)return defer();
        auto& slot=*chosen;
        auto batch=prepareTerrainControlBatch(source,next,slot.window,maxTexels);
        if(!batch)return defer();
        auto lease=std::make_shared<const TerrainControlAtlasView>(TerrainControlAtlasView{next,observerId});
        if(!slot.texture.valid()) {
            const size_t bytes=size_t(side_)*side_*4;
            if(!budget_->reserve(bytes))return defer();
            try{slot.texture=d.createTexture(terrainControlTextureDesc(side_));}
            catch(...){budget_->retire(bytes,0);throw;}
            if(!slot.texture.valid()){budget_->retire(bytes,0);return defer();}
            slot.bytes=bytes;stats_.bytes+=bytes;++stats_.resident;
        }
        slot.lease.reset();
        slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        bool ok=false;
        try{ok=publishTerrainControlTexture(d,slot.texture,source,*batch,slot.window,true);}
        catch(...){slot.window.reset();throw;}
        if(!ok||!d.gpuHealthy()){slot.window.reset();return defer();}
        slot.observerId=observerId;slot.lease=std::move(lease);
        stats_.uploadedBytes+=batch->bytes.size();stats_.uploadRegions+=batch->regions.size();
        return slot.lease;
    }

    bool owns(const TerrainControlAtlasLease& lease)const noexcept {
        if(!lease)return false;
        return std::any_of(slots_.begin(),slots_.end(),[&](const auto& slot){
            return slot.lease==lease&&slot.window&&*slot.window==lease->window&&slot.texture.valid();
        });
    }
    // A draw/capture must retain the lease and obtain its handle through
    // this method every GPU frame that reads it. No raw untracked handles.
    gfx::TextureHandle textureForDraw(gfx::Device& d,const TerrainControlAtlasLease& lease) {
        const auto fence=d.gpuSubmissionFence();
        if(device_!=&d||!fence||!d.gpuHealthy()||!owns(lease))return {};
        for(auto& slot:slots_)if(slot.lease==lease) {
            slot.fence=std::max(slot.fence,fence);lastFence_=std::max(lastFence_,fence);
            return slot.texture;
        }
        return {};
    }
    bool shutdown(gfx::Device& d,bool allowIdle=false) {
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& slot:slots_)if(slot.lease&&slot.lease.use_count()>1)return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& slot:slots_) {
            if(slot.texture.valid())d.destroyTexture(slot.texture);
            if(slot.bytes)budget_->retire(slot.bytes,0);
            slot={};
        }
        budget_.reset();source_=nullptr;device_=nullptr;lastFence_=0;stats_={};
        return true;
    }
private:
    TerrainControlAtlasLease defer(){++stats_.deferred;return {};}
    uint32_t side_;
    gfx::Device* device_=nullptr;
    const TerrainControlMap* source_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::vector<Slot> slots_;
    uint64_t lastFence_=0;
    TerrainControlAtlasStats stats_{};
};
} // namespace aiverse::render
