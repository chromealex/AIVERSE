#pragma once
// Renderer-owned bounded scratch pool for the optional local MACRO path.
// A slot is leased for an entire submission, even when encoding fails.
// No CPU waits during rendering; no guessed frame delay or same-fence reuse.
#include "MacroTileReplay.h"
#include <array>
#include <cassert>

namespace aiverse::render::macro {

constexpr uint32_t maxTileScratchSlots=8;
// Reserve capacity for multiple in-flight GPU submissions. Current Metal
// and Vulkan backends have 3 and 2 frame slots respectively. This is a
// conservative work policy, not proof of completion or guaranteed fairness.
constexpr uint32_t stableTileScratchJobsPerSubmission=2;

class TileScratchPool {
public:
    TileScratchPool()=default;
    TileScratchPool(const TileScratchPool&)=delete;
    TileScratchPool& operator=(const TileScratchPool&)=delete;
    ~TileScratchPool(){assert(!attempted_);}
    bool init(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
        if(!lease.validFor(dev)||!dev.gpuHealthy()||!dev.supportsRenderTargetPasses())return false;
        if(attempted_)return ready_&&lease_.validFor(dev)&&lease_.generation()==lease.generation();
        const auto backend=dev.info().backend;
        if(backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan)return false;
        lease_=std::move(lease);attempted_=true;
        ready_=evaluator_.initTileCapture(dev,lease_)&&evaluator_.initResolve(dev,lease_)&&
               evaluator_.initTileComposition(dev,lease_)&&evaluator_.initTileFeather(dev,lease_);
        return ready_;
    }
    GpuScreenEvaluator& evaluator()noexcept{return evaluator_;}
    // Work cap for the automatic temporal path, shared across every view
    // rendered by this renderer in the current submission. Allocation
    // failures count too. Availability never authorizes reuse by itself;
    // acquire() still checks the actual completion fence.
    uint32_t availableStableJobs(const gfx::Device& dev)const noexcept{
        const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
        if(!fence||completed>=fence||!dev.gpuHealthy())return 0;
        uint32_t occupied=0,available=0;
        for(const auto& slot:slots_){
            if(slot.fence==fence)++occupied;
            else if(!slot.fence||slot.fence<=completed)++available;
        }
        return occupied>=stableTileScratchJobsPerSubmission?0u:
            std::min(available,stableTileScratchJobsPerSubmission-occupied);
    }
    // Only the current render thread may acquire. Output remains borrowed
    // and stable through the fence; a later acquisition cannot alias it.
    const TileReplayResources* acquire(gfx::Device& dev,const ScreenGrid& grid,
                                       const ScreenTile& tile){
        if(!ready_||!lease_.validFor(dev)||!dev.gpuHealthy()||
           !validScreenTile(grid,tile)||(tile.samplesPerAxis!=2&&tile.samplesPerAxis!=4))return nullptr;
        const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
        if(!fence||completed>=fence)return nullptr;
        Slot* free=nullptr;
        for(auto& slot:slots_){
            if(slot.fence&&(slot.fence>completed||slot.fence==fence))continue;
            if(slot.valid&&slot.width==tile.width&&slot.height==tile.height&&slot.rate==tile.samplesPerAxis){
                slot.fence=fence;return &slot.resources;
            }
            if(!free||(!slot.fence&&free->fence)||slot.fence<free->fence)free=&slot;
        }
        if(!free)return nullptr;
        // Real completion above covers old handles, including partial
        // allocation failures. Mark the new submission before allocating.
        release(dev,*free);free->fence=fence;
        free->width=tile.width;free->height=tile.height;free->rate=tile.samplesPerAxis;
        auto& r=free->resources;
        const auto texture=[&](uint32_t w,uint32_t h,gfx::PixelFormat f){
            gfx::TextureDesc d;
            d.width=int(w);d.height=int(h);d.format=f;d.renderTarget=true;d.filter=gfx::Filter::Nearest;
            d.label="MACRO local tile scratch";
            return dev.createTexture(d);
        };
        const uint32_t w=tile.width,h=tile.height,sw=w*tile.samplesPerAxis,sh=h*tile.samplesPerAxis;
        r.nativeMetadata=texture(w,h,gfx::PixelFormat::RGBA32F);
        r.nativeDepth=texture(w,h,gfx::PixelFormat::Depth);
        // Same-format FP32 MRT on both Metal and Vulkan. Full-view
        // scene target remains FP16. No full-size metadata image.
        r.baseColor=texture(sw,sh,gfx::PixelFormat::RGBA32F);
        r.baseMetadata=texture(sw,sh,gfx::PixelFormat::RGBA32F);
        r.candidateColor=texture(sw,sh,gfx::PixelFormat::RGBA32F);
        r.candidateMetadata=texture(sw,sh,gfx::PixelFormat::RGBA32F);
        r.sampleDepth=texture(sw,sh,gfx::PixelFormat::Depth);
        gfx::BufferDesc b;b.type=gfx::BufferType::Storage;b.label="MACRO local tile records";
        b.size=size_t(tile.sampleCount())*sizeof(ScreenResolveSample);r.samples=dev.createBuffer(b);
        b.size=size_t(tile.pixelCount())*sizeof(ScreenResolvedPixel);r.pixels=dev.createBuffer(b);
        b.label="MACRO local feather records";r.featheredPixels=dev.createBuffer(b);
        r.sceneRowZeroTop=r.metadataRowZeroTop=r.sampleRowZeroTop=dev.info().backend==gfx::Backend::Metal;
        free->valid=r.nativeMetadata.valid()&&r.nativeDepth.valid()&&r.baseColor.valid()&&r.baseMetadata.valid()&&
            r.candidateColor.valid()&&r.candidateMetadata.valid()&&r.sampleDepth.valid()&&r.samples.valid()&&r.pixels.valid()&&r.featheredPixels.valid();
        return free->valid?&r:nullptr;
    }
    template<class Texture,class Buffer>
    void enumerate(Texture&& texture,Buffer&& buffer)const{
        for(const auto& s:slots_){
            const auto& r=s.resources;
            for(auto t:{r.nativeMetadata,r.nativeDepth,r.baseColor,r.baseMetadata,r.candidateColor,r.candidateMetadata,r.sampleDepth})
                if(t.valid())texture(t);
            for(auto b:{r.samples,r.pixels,r.featheredPixels})if(b.valid())buffer(b);
        }
    }
    // At explicit renderer shutdown only. Failure retains all resources.
    bool shutdown(gfx::Device& dev){
        if(!attempted_)return true;
        if(!lease_.validFor(dev)||!dev.waitForResourceIdle()||!evaluator_.shutdown(dev))return false;
        for(auto& slot:slots_)release(dev,slot);
        ready_=attempted_=false;lease_={};return true;
    }
private:
    struct Slot {
        TileReplayResources resources{};
        uint64_t fence=0;
        uint32_t width=0,height=0,rate=0;
        bool valid=false;
    };
    static void release(gfx::Device& dev,Slot& s){
        auto& r=s.resources;
        for(auto t:{r.nativeMetadata,r.nativeDepth,r.baseColor,r.baseMetadata,r.candidateColor,r.candidateMetadata,r.sampleDepth})
            if(t.valid())dev.destroyTexture(t);
        for(auto b:{r.samples,r.pixels,r.featheredPixels})if(b.valid())dev.destroyBuffer(b);
        s={};
    }
    RenderDeviceLifetime::Lease lease_;
    GpuScreenEvaluator evaluator_;
    std::array<Slot,maxTileScratchSlots> slots_{};
    bool attempted_=false,ready_=false;
};

} // namespace aiverse::render::macro
