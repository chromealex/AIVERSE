#pragma once
// Renderer-owned bounded scratch pool for the optional local MACRO path.
// A slot is leased for an entire submission, even when encoding fails.
// No CPU waits during rendering; no guessed frame delay or same-fence reuse.
#include "MacroTileReplay.h"
#include <array>
#include <cassert>

namespace aiverse::render::macro {

constexpr uint32_t maxTileScratchSlots=8;
struct TileScratchAcquireStats {
    uint32_t exactReuses=0,retargets=0,allocationFailures=0;
    uint32_t reusedTextures=0,reusedBuffers=0,createdTextures=0,createdBuffers=0;
    uint32_t releasedTextures=0,releasedBuffers=0;
};
// Reserve capacity for multiple in-flight GPU submissions. The normal
// limit is two; an explicitly admitted burst may reach three only if
// completed/free slots allow the reserve. Neither proves completion or fairness.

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
    uint32_t availableStableJobs(const gfx::Device& dev,
            uint32_t submissionLimit=stableTileScratchJobsPerSubmission)const noexcept{
        const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
        if(!fence||completed>=fence||!dev.gpuHealthy())return 0;
        uint32_t occupied=0,available=0;
        for(const auto& slot:slots_){
            if(slot.fence==fence)++occupied;
            else if(!slot.fence||slot.fence<=completed)++available;
        }
        return limitAdaptiveScratchJobs(available,occupied,submissionLimit);
    }
    // Only the current render thread may acquire. Output remains borrowed
    // and stable through the fence; a later acquisition cannot alias it.
    const TileReplayResources* acquire(gfx::Device& dev,const ScreenGrid& grid,
                                       const ScreenTile& tile,TileScratchAcquireStats* stats=nullptr){
        if(!ready_||!lease_.validFor(dev)||!dev.gpuHealthy()||
           !validScreenTile(grid,tile)||(tile.samplesPerAxis!=2&&tile.samplesPerAxis!=4))return nullptr;
        const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
        if(!fence||completed>=fence)return nullptr;
        Slot* free=nullptr;
        uint32_t bestScore=0;
        const uint32_t w=tile.width,h=tile.height,sw=w*tile.samplesPerAxis,sh=h*tile.samplesPerAxis;
        for(auto& slot:slots_){
            if(slot.fence&&(slot.fence>completed||slot.fence==fence))continue;
            const bool exact=slot.width==w&&slot.height==h&&slot.rate==tile.samplesPerAxis;
            if(slot.valid&&exact){
                slot.fence=fence;
                if(stats){++stats->exactReuses;stats->reusedTextures+=7;stats->reusedBuffers+=3;}
                return &slot.resources;
            }
            // Recover an exact partial allocation before evicting another
            // shape; otherwise keep existing variants while unused slots
            // remain. When full, prefer the completed slot with the most
            // compatible attachment groups, then oldest actual fence.
            const uint32_t score=exact?16u:!slot.fence?15u:
                (slot.width==w&&slot.height==h?2u:0u)+
                (slot.width*slot.rate==sw&&slot.height*slot.rate==sh?5u:0u);
            if(!free||score>bestScore||(score==bestScore&&slot.fence<free->fence)){
                free=&slot;bestScore=score;
            }
        }
        if(!free)return nullptr;
        // Actual completion covers old handles. Mark the slot BEFORE
        // touching any resource, including an unsuccessful partial retry.
        if(stats&&free->fence)++stats->retargets;
        free->fence=fence;free->valid=false;
        free->width=w;free->height=h;free->rate=tile.samplesPerAxis;
        auto& r=free->resources;
        const auto texture=[&](gfx::TextureHandle& handle,uint32_t width,uint32_t height,gfx::PixelFormat f){
            if(handle.valid()){
                gfx::TextureInfo q{};
                if(dev.textureInfo(handle,q)&&q.width==int(width)&&q.height==int(height)&&q.format==f){
                    if(stats)++stats->reusedTextures;
                    return true;
                }
                if(!dev.gpuHealthy())return false;
                dev.destroyTexture(handle);handle={};
                if(stats)++stats->releasedTextures;
            }
            if(!dev.gpuHealthy())return false;
            gfx::TextureDesc d;
            d.width=int(width);d.height=int(height);d.format=f;d.renderTarget=true;d.filter=gfx::Filter::Nearest;
            d.label="MACRO local tile scratch";
            handle=dev.createTexture(d);
            if(stats&&handle.valid())++stats->createdTextures;
            return handle.valid();
        };
        const auto buffer=[&](gfx::BufferHandle& handle,size_t bytes,const char* label){
            if(handle.valid()){
                gfx::BufferInfo q{};
                if(dev.bufferInfo(handle,q)&&q.logicalBytes>=bytes){
                    if(stats)++stats->reusedBuffers;
                    return true;
                }
            }
            if(!dev.gpuHealthy())return false;
            gfx::BufferDesc b;b.type=gfx::BufferType::Storage;b.label=label;b.size=bytes;
            const auto grown=dev.createBuffer(b);
            if(!grown.valid())return false; // keep the completed smaller allocation for retry
            if(stats)++stats->createdBuffers;
            if(handle.valid()){
                dev.destroyBuffer(handle);
                if(stats)++stats->releasedBuffers;
            }
            handle=grown;return true;
        };
        bool ok=true;
        ok=texture(r.nativeMetadata,w,h,gfx::PixelFormat::RGBA32F)&&ok;
        ok=texture(r.nativeDepth,w,h,gfx::PixelFormat::Depth)&&ok;
        // Exact-size FP32 MRT remains required; only storage buffers
        // can keep a bounded high-water capacity. Dispatch uses current
        // tile dimensions/counts and still checks native RHI metadata.
        ok=texture(r.baseColor,sw,sh,gfx::PixelFormat::RGBA32F)&&ok;
        ok=texture(r.baseMetadata,sw,sh,gfx::PixelFormat::RGBA32F)&&ok;
        ok=texture(r.candidateColor,sw,sh,gfx::PixelFormat::RGBA32F)&&ok;
        ok=texture(r.candidateMetadata,sw,sh,gfx::PixelFormat::RGBA32F)&&ok;
        ok=texture(r.sampleDepth,sw,sh,gfx::PixelFormat::Depth)&&ok;
        const size_t sampleBytes=size_t(tile.sampleCount())*sizeof(ScreenResolveSample);
        const size_t pixelBytes=size_t(tile.pixelCount())*sizeof(ScreenResolvedPixel);
        ok=buffer(r.samples,sampleBytes,"MACRO local tile records")&&ok;
        ok=buffer(r.pixels,pixelBytes,"MACRO local tile records")&&ok;
        ok=buffer(r.featheredPixels,pixelBytes,"MACRO local feather records")&&ok;
        r.sceneRowZeroTop=r.metadataRowZeroTop=r.sampleRowZeroTop=dev.info().backend==gfx::Backend::Metal;
        free->valid=ok&&dev.gpuHealthy();
        if(stats&&!free->valid)++stats->allocationFailures;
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
