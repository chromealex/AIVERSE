// Native SpectraFX HDR world-volume contribution. Render owner only.
// Device outlives renderer and grid. No framebuffer postprocess ownership.
#pragma once
#include "SpectraGpuVolumeGrid.h"
#include "FxLiveAppearance.h"
#include "SpectraVolumeRenderShaders.h"
#include "SpectraFunctionalGpuData.h"
#include "SpectraFunctionalBatch.h"
#include "SpectraFunctionalBatchTiles.h"
#include "SpectraFunctionalSpatialIndex.h"
#include "SpectraFunctionalScreenQuality.h"
#include "SpectraFunctionalScopeQuality.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include "engine/render/Renderer3D.h"
#include <array>

namespace aiverse::spectra::volume {
struct PointLight {
    float3 position{},color{1,1,1};
    float radius=5,intensity=1;
    bool valid()const{
        return bounded(position,1e6f)&&bounded(color,64)&&color.x>=0&&color.y>=0&&color.z>=0&&
            between(radius,.01f,1000)&&between(intensity,0,100);
    }
};
struct RenderSettings {
    uint32_t steps=64,shadowSteps=4;
    float maxDistance=1000,ambient=.4f,shadowDistance=30,anisotropy=.2f;
    std::vector<PointLight> pointLights;
    float scatterFill=0; // artistic volume-light visibility remap
    uint32_t adaptiveHotWeight=0; // 0 legacy; 1..8 fixed ray bins for functional/hybrid
    functional::ScreenQualityPolicy screenQuality{};
    uint32_t batchMinPrimarySteps=1; // explicit floor for batch timing feedback
    bool batchTileCulling=false; // opt-in primary-ray screen masks
    bool spatialFunctionCulling=false; // opt-in, occupancy-gated spatial candidate mask
    bool forceSpatialFunctionCulling=false; // diagnostic override of occupancy gate
    bool filteredContinuousLod=false; // opt-in filtered LOD 1..3
    bool filteredFirstTransition=false; // experimental: also filter the nonlinear 0..1 transition
    // Optional caller-owned state, unique to this effect/view pair.
    functional::ScreenQualityState* screenQualityState=nullptr;
    functional::TimingQualityPolicy timingQuality{};
    uint64_t timingQualityKey=0; // stable, unique effect/view key; zero disables tracking
    bool valid()const{
        if(!steps||steps>128||shadowSteps>8||pointLights.size()>4||
           !between(maxDistance,.01f,1e5f)||!between(ambient,0,10)||
           !between(shadowDistance,0,1000)||!between(anisotropy,-.9f,.9f)||!between(scatterFill,0,1)||adaptiveHotWeight>8||!batchMinPrimarySteps||batchMinPrimarySteps>128||!screenQuality.valid()||!timingQuality.valid())return false;
        for(const auto& light:pointLights)if(!light.valid())return false;
        return true;
    }
};
struct VolumeRenderUniforms {
    render::mat4 invVP{};
    std::array<uint32_t,4> meta{};
    render::float4 domain{},camera{},smoke{},fire{},controls{},sun{},sunColor{},limits{},detailOffset{};
    std::array<render::float4,4> pointPos{},pointColor{};
};
static_assert(sizeof(VolumeRenderUniforms)==352);
inline bool supportsVolumeRender(const gfx::Device& d){
    return supportsGpuVolume(d)&&d.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
// Volume bounds and cell size are simulation state; only optical properties
// are eligible for a live appearance override.
inline bool composeLiveVolumeMaterial(const Material& base,const fx::LiveFxAppearance& value,
                                      Material& out) noexcept {
    if(!base.valid()||!value.valid()||value.size!=1.f)return false;
    auto next=base;
    next.smokeColor={base.smokeColor.x*value.tint[0],base.smokeColor.y*value.tint[1],base.smokeColor.z*value.tint[2]};
    next.fireColor={base.fireColor.x*value.tint[0],base.fireColor.y*value.tint[1],base.fireColor.z*value.tint[2]};
    next.extinction*=value.tint[3];next.emission*=value.tint[3];next.emberIntensity*=value.tint[3];
    if(!next.valid())return false;
    out=next;return true;
}
class GpuVolumeRenderer final {
public:
    GpuVolumeRenderer()=default;
    GpuVolumeRenderer(const GpuVolumeRenderer&)=delete;
    GpuVolumeRenderer& operator=(const GpuVolumeRenderer&)=delete;
    ~GpuVolumeRenderer(){shutdown();}
    const std::string& error()const{return error_;}
    size_t allocatedBytes()const{return charge_+functionalCharge_;}
    uint64_t functionalUploads()const{return functionalUploads_;}
    uint64_t functionalBusyRejects()const{return functionalBusyRejects_;}
    uint64_t dispatches()const{return dispatches_;}
    const functional::TimingQualityStats* timingQualityStats(uint64_t key)const{return timingClient_.stats(key);}
    void releaseTimingQuality(uint64_t key){if(device_)timingClient_.release(*device_,key);}
    void shutdown(){
        if(device_){
            timingClient_.reset(*device_);
            retireTarget();
            retireFunctionalSlots();
            if(compute_.valid())device_->destroyCompute(compute_);
            if(functionalCompute_.valid())device_->destroyCompute(functionalCompute_);
            if(hybridCompute_.valid())device_->destroyCompute(hybridCompute_);
            if(batchCompute_.valid())device_->destroyCompute(batchCompute_);
        }
        compute_={};functionalCompute_={};hybridCompute_={};batchCompute_={};device_=nullptr;budget_.reset();dispatches_=0;functionalUploads_=0;functionalBusyRejects_=0;
    }
    // Called after opaque scene pass ends, before tone mapping. Return a
    // borrowed HDR texture valid until resize/shutdown; no readback. The
    // caller must consume it on this Device in the same frame, ordered
    // before the next write. A rejected render returns an invalid handle.
    gfx::TextureHandle draw(gfx::Device& d,GpuGasGrid& grid,const render::PostFrame& f,
            gfx::TextureHandle scene,gfx::TextureHandle depth,const Material& material,
            const RenderSettings& settings={},render::float3 emberTint={1,1,1}){
        const auto view=grid.view();
        return drawView(d,view,f,scene,depth,material,settings,false,float(view.tick)*kTick,0,nullptr,nullptr,false,emberTint);
    }
    // Analytic source variant; same HDR target, depth clipping and integration.
    // Fence-gated persistent storage slots; bounded and never wait in draw.
    gfx::TextureHandle drawFunctional(gfx::Device& d,const functional::Definition& definition,
            float seconds,uint32_t detail,const render::PostFrame& f,gfx::TextureHandle scene,
            gfx::TextureHandle depth,const Material& material,const RenderSettings& settings={}){
        return drawAnalytic(d,definition,seconds,detail,f,scene,depth,material,settings,nullptr,{});
    }
    // Both density and emission fields contribute to one transmittance integral.
    // The existing grid is borrowed; this does not change simulation authority.
    gfx::TextureHandle drawHybrid(gfx::Device& d,GpuGasGrid& grid,const functional::Definition& definition,
            float seconds,uint32_t detail,const render::PostFrame& f,gfx::TextureHandle scene,
            gfx::TextureHandle depth,const Material& material,const RenderSettings& settings={},
            const functional::HybridSettings& hybrid={}){
        const auto gas=grid.view();
        if(!gas.valid()||gas.device!=&d||!hybrid.valid())return fail("Invalid hybrid gas field or mixing settings");
        return drawAnalytic(d,definition,seconds,detail,f,scene,depth,material,settings,&gas,hybrid);
    }
    gfx::TextureHandle drawHybridContinuous(gfx::Device& d,GpuGasGrid& grid,const functional::Definition& definition,
            float seconds,float level,const render::PostFrame& f,gfx::TextureHandle scene,
            gfx::TextureHandle depth,const Material& material,const RenderSettings& settings={},
            const functional::HybridSettings& hybrid={}){
        const auto gas=grid.view();
        if(!gas.valid()||gas.device!=&d||!hybrid.valid())return fail("Invalid hybrid gas field or mixing settings");
        return drawAnalytic(d,definition,seconds,level,f,scene,depth,material,settings,&gas,hybrid);
    }
    // One shared optical integral, one HDR target and primary budget per camera.
    // Per-effect times/levels/filters are explicit; shared material and lights.
    gfx::TextureHandle drawFunctionalBatch(gfx::Device& d,const functional::BatchSource* sources,size_t count,
            const render::PostFrame& f,gfx::TextureHandle scene,gfx::TextureHandle depth,
            const Material& material,const RenderSettings& settings={}){
        error_.clear();
        if(!settings.valid()||!material.valid()||!supportsVolumeRender(d)||!d.gpuHealthy()||
           !d.canUpdateSharedBuffers()||!d.gpuSubmissionFence()||(device_&&device_!=&d))
            return fail("Invalid or unsupported functional batch");
        // Batch screen policy is stateless per source; one shared state
        // pointer cannot represent independent source histories.
        if(settings.screenQualityState||settings.spatialFunctionCulling||settings.filteredContinuousLod||
           settings.filteredFirstTransition)
            return fail("Batch requires per-effect filter settings and stateless screen quality");
        gfx::TextureInfo sc{},dp{};
        if(f.width<=0||f.height<=0||f.width>4096||f.height>4096||
           uint64_t(f.width)*uint64_t(f.height)>4194304ull||
           !scene.valid()||!depth.valid()||scene==target_||scene==depth||
           !d.textureInfo(scene,sc)||!d.textureInfo(depth,dp)||
           sc.format!=gfx::PixelFormat::RGBA16F||dp.format!=gfx::PixelFormat::Depth||
           sc.width!=f.width||sc.height!=f.height||dp.width!=f.width||dp.height!=f.height)
            return fail("Functional batch requires matching separate HDR scene and depth textures");
        RenderSettings effective=settings;
        std::array<functional::BatchSource,functional::kBatchEffects> selected{};
        const auto* batchSources=sources;
        if(settings.screenQuality.enabled){
            if(!functional::selectBatchScreenQuality(sources,count,settings.screenQuality,f.viewProj,
                    uint32_t(f.width),uint32_t(f.height),settings.steps,settings.shadowSteps,
                    selected,effective.steps,effective.shadowSteps))
                return fail("Invalid batch screen quality");
            batchSources=selected.data();
        }
        functional::BatchPacket packet;
        if(!functional::compileBatch(batchSources,count,packet))return fail("Functional batch capacity or source rejected");
        if(settings.batchTileCulling&&packet.count){
            // Use the same world VP as the ray kernel. Ill-conditioned
            // inversion disables tile culling, never excludes a source.
            const auto inv=f.viewProj.inverse();
            const auto a=f.viewProj*inv,b=inv*f.viewProj;
            bool safe=true;
            for(int y=0;y<4;++y)for(int x=0;x<4;++x){
                const float expected=x==y?1.f:0.f;
                safe=safe&&std::isfinite(a.at(y,x))&&std::isfinite(b.at(y,x))&&
                    std::abs(a.at(y,x)-expected)<=.0001f&&std::abs(b.at(y,x)-expected)<=.0001f;
            }
            functional::BatchTiles tiles;
            if(safe&&functional::buildBatchTiles(packet,f.viewProj,uint32_t(f.width),uint32_t(f.height),tiles))
                if(!functional::appendBatchTiles(packet,tiles))return fail("Invalid batch tile packet");
        }
        if(!packet.count)return scene;
        const auto size=packet.hi-packet.lo;
        const float span=std::max({size.x,size.y,size.z});
        if(!between(span,.000001f,2e7f))return fail("Invalid functional batch bounds");
        device_=&d;
        if(!budget_)budget_=d.acquireGpuAllocationBudget();
        if(!budget_)return fail("Functional batch ledger unavailable");
        auto* timing=timingClient_.prepare(d,settings.timingQualityKey,settings.timingQuality,uint32_t(f.width),uint32_t(f.height));
        if(timing){
            const auto limits=timing->governor.limits(effective.steps,effective.shadowSteps,3);
            // Shared timing caps sample budgets only; source levels remain selected.
            const unsigned floor=std::max(settings.batchMinPrimarySteps,settings.screenQuality.enabled?settings.screenQuality.minSteps:1u);
            effective.steps=std::min(effective.steps,std::max(limits.steps,floor));
            effective.shadowSteps=limits.shadows;
        }
        auto* slot=acquireFunctionalSlot(true);
        if(!slot)return {};
        slot->fence=d.gpuSubmissionFence();
        const size_t partBytes=packet.rowCount*sizeof(render::float4);
        const size_t maskBytes=std::max(size_t(1),size_t(packet.maskCount))*sizeof(functional::GpuMask);
        if(!d.updateStorageBufferChecked(slot->parts,packet.parts.data(),partBytes)||
           !d.updateStorageBufferChecked(slot->masks,packet.masks.data(),maskBytes))
            return fail("Functional batch storage upload rejected");
        ++functionalUploads_;
        GpuVolumeView view{&d,slot->parts,slot->masks,packet.lo,span/128.f,128,0};
        Material optics=material;optics.smokeDetail=0;optics.emberIntensity=0;
        return drawView(d,view,f,scene,depth,optics,effective,true,0,packet.minFeature,nullptr,timing,true);
    }
private:
    gfx::TextureHandle drawAnalytic(gfx::Device& d,const functional::Definition& definition,
            float seconds,float detail,const render::PostFrame& f,gfx::TextureHandle scene,
            gfx::TextureHandle depth,const Material& material,const RenderSettings& settings,
            const GpuVolumeView* gas,const functional::HybridSettings& hybrid){
        error_.clear();
        functional::GpuProgram program;
        if(!functional::compileGpuProgramContinuous(definition,seconds,detail,program)||!material.valid()||
           !settings.valid()||!supportsVolumeRender(d)||!d.gpuHealthy()||
           !d.canUpdateSharedBuffers()||!d.gpuSubmissionFence()||(device_&&device_!=&d))
            return fail("Invalid or unsupported functional volume");
        gfx::TextureInfo sc{},dp{};
        if(f.width<=0||f.height<=0||f.width>4096||f.height>4096||
           uint64_t(f.width)*uint64_t(f.height)>4194304ull||
           !scene.valid()||!depth.valid()||scene==target_||scene==depth||
           !d.textureInfo(scene,sc)||!d.textureInfo(depth,dp)||
           sc.format!=gfx::PixelFormat::RGBA16F||dp.format!=gfx::PixelFormat::Depth||
           sc.width!=f.width||sc.height!=f.height||dp.width!=f.width||dp.height!=f.height)
            return fail("Functional volume requires matching separate HDR scene and depth textures");
        RenderSettings effective=settings;
        float selectedLevel=float(detail);
        functional::ScreenQualityDecision quality{};
        if(settings.screenQuality.enabled&&(program.count||gas)){
            auto lo=program.lo,hi=program.hi;
            if(gas){
                const auto upper=gas->origin+float3{1,1,1}*(gas->cellSize*float(gas->dimension));
                const float pad=hybrid.flowSeconds>0?hybrid.maxFlowOffset:0;
                const float3 padding{pad,pad,pad};
                lo=program.count?render::min3(lo-padding,gas->origin):gas->origin;
                hi=program.count?render::max3(hi+padding,upper):upper;
            }
            const float pixels=functional::projectedVolumePixels(lo,hi,
                f.hasRelativeViewProj?f.relativeViewProj:f.viewProj,uint32_t(f.width),uint32_t(f.height),
                f.hasRelativeViewProj?f.cameraPos:float3{});
            const auto prior=settings.screenQualityState?*settings.screenQualityState:functional::ScreenQualityState{};
            if(!functional::chooseScreenQuality(settings.screenQuality,pixels,uint32_t(std::ceil(detail)),settings.steps,settings.shadowSteps,prior,quality))
                return fail("Invalid screen-space volume quality");
            selectedLevel=std::min(detail,quality.detailLevel);
            effective.steps=quality.steps;effective.shadowSteps=quality.shadowSteps;
        }
        // Device lifetime is the same as the existing renderer's GPU resources.
        device_=&d;
        auto* timing=timingClient_.prepare(d,settings.timingQualityKey,settings.timingQuality,uint32_t(f.width),uint32_t(f.height));
        if(timing){
            const auto limits=timing->governor.limits(effective.steps,effective.shadowSteps,selectedLevel);
            // The screen policy floor is explicit; never exceed its prior budget.
            effective.steps=settings.screenQuality.enabled?
                std::min(effective.steps,std::max(limits.steps,settings.screenQuality.minSteps)):limits.steps;
            effective.shadowSteps=limits.shadows;
            // Do not extinguish a pure effect solely because every active part
            // requires a higher authored tier. Screen-space fade can still hide it.
            float floorLevel=0;
            if(!gas&&program.count){
                uint32_t minimum=3;
                for(uint32_t i=0;i<program.count;++i)
                    minimum=std::min(minimum,uint32_t(program.parts[i].flags.x)>>16u);
                floorLevel=float(minimum);
            }
            selectedLevel=std::min(selectedLevel,std::max(limits.detail,floorLevel));
        }
        if(selectedLevel!=float(detail)&&!functional::compileGpuProgramContinuous(definition,seconds,selectedLevel,program))
            return fail("Adaptive functional program rejected");
        if(program.count==0&&!gas){
            if(settings.screenQuality.enabled&&settings.screenQualityState&&quality.steps)
                *settings.screenQualityState={true,quality.tier};
            return scene;
        }
        if(gas){
            const auto upper=gas->origin+float3{1,1,1}*(gas->cellSize*float(gas->dimension));
            if(program.count==0){program.lo=gas->origin;program.hi=upper;program.minFeature=gas->cellSize;}
            else{
                const float pad=hybrid.flowSeconds>0?hybrid.maxFlowOffset:0;
                const float3 padding{pad,pad,pad};
                program.lo=render::min3(program.lo-padding,gas->origin);program.hi=render::max3(program.hi+padding,upper);
                program.minFeature=std::min(program.minFeature,gas->cellSize);
            }
        }
        const auto size=program.hi-program.lo;
        const float span=std::max({size.x,size.y,size.z});
        if(!between(span,.000001f,2e7f))return fail("Invalid functional volume bounds");
        device_=&d;
        if(!budget_)budget_=d.acquireGpuAllocationBudget();
        if(!budget_)return fail("Functional volume ledger unavailable");
        // Header followed by contiguous std430/Metal float4 records.
        std::array<render::float4,10+functional::kMaxParts*8+functional::kSpatialRows> packed{};
        functional::SpatialIndex spatial;
        const bool indexed=settings.spatialFunctionCulling&&(settings.forceSpatialFunctionCulling||program.count>=functional::kSpatialMinParts)&&
            functional::buildSpatialIndex(program,spatial)&&
            (settings.forceSpatialFunctionCulling||functional::spatialIndexWorthwhile(spatial,program.count));
        const size_t transportBase=gas?7u:2u;
        const size_t headerCount=transportBase+3u;
        packed[0]={float(program.count),float(program.maskCount),float(program.globalMaskBits|(indexed?131072u:0u)|((settings.filteredContinuousLod&&(program.detailLevel>=1.f||settings.filteredFirstTransition))?65536u:0u)),program.time};
        packed[1]={program.detailLevel,size.x,size.y,size.z};
        if(gas){
            packed[2]={gas->origin.x,gas->origin.y,gas->origin.z,gas->cellSize};
            packed[3]={float(gas->dimension),hybrid.gasDensity,hybrid.gasEmission,hybrid.functionDensity};
            packed[4]={hybrid.functionEmission,hybrid.heatCoupling,material.emissionThreshold,hybrid.heatWidth};
            packed[5]={material.fireColor.x,material.fireColor.y,material.fireColor.z,material.emission};
            packed[6]={hybrid.flowSeconds,hybrid.maxFlowOffset,0,0};
        }
        packed[transportBase]=program.transportOrigin;
        packed[transportBase+1]=program.transportFlow;
        packed[transportBase+2]=program.transportReaction;
        std::memcpy(static_cast<void*>(packed.data()+headerCount),program.parts.data(),program.count*sizeof(functional::GpuPart));
        const size_t spatialBase=headerCount+program.count*8u;
        if(indexed)functional::packSpatialIndex(spatial,packed.data()+spatialBase);
        const size_t partBytes=(spatialBase+(indexed?functional::kSpatialRows:0u))*sizeof(render::float4);
        const size_t maskBytes=std::max(size_t(1),size_t(program.maskCount))*sizeof(functional::GpuMask);
        auto* slot=acquireFunctionalSlot();
        if(!slot)return {};
        // Mark before uploads: even a partially rejected upload may encode work.
        slot->fence=d.gpuSubmissionFence();
        if(!d.updateStorageBufferChecked(slot->parts,packed.data(),partBytes)||
           !d.updateStorageBufferChecked(slot->masks,program.masks.data(),maskBytes))
            return fail("Functional volume storage upload rejected");
        ++functionalUploads_;
        GpuVolumeView view{&d,slot->parts,slot->masks,program.lo,span/128.f,128,0};
        Material optics=material;optics.smokeDetail=0;optics.emberIntensity=0;
        const auto result=drawView(d,view,f,scene,depth,optics,effective,true,seconds,program.minFeature,gas,timing);
        if(result.valid()&&settings.screenQuality.enabled&&settings.screenQualityState)
            *settings.screenQualityState={true,quality.tier};
        return result;
    }
private:
    gfx::TextureHandle drawView(gfx::Device& d,const GpuVolumeView& view,const render::PostFrame& f,
            gfx::TextureHandle scene,gfx::TextureHandle depth,const Material& material,
            const RenderSettings& settings,bool analytic,float seconds,float feature=0,const GpuVolumeView* gas=nullptr,functional::ScopeQualityClient::Entry* timing=nullptr,bool batch=false,
            render::float3 emberTint={1,1,1}){
        error_.clear();
        if(!supportsVolumeRender(d)||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||!d.gpuSubmissionFence()||
           (device_&&device_!=&d)||!material.valid()||!settings.valid()||!between(emberTint.x,0,1)||
           !between(emberTint.y,0,1)||!between(emberTint.z,0,1)||f.width<=0||f.height<=0||
           uint64_t(f.width)*uint64_t(f.height)>4194304ull||f.width>4096||f.height>4096)
            return fail("Unsupported or invalid HDR volume render request");
        gfx::TextureInfo sc{},dp{};
        if(!scene.valid()||!depth.valid()||scene==target_||scene==depth||
           !d.textureInfo(scene,sc)||!d.textureInfo(depth,dp)||
           sc.format!=gfx::PixelFormat::RGBA16F||dp.format!=gfx::PixelFormat::Depth||
           sc.width!=f.width||sc.height!=f.height||dp.width!=f.width||dp.height!=f.height)
            return fail("Volume render requires matching separate HDR scene and depth textures");
        if(!view.valid()||view.device!=&d)return fail("No published GPU volume on this Device");
        VolumeRenderUniforms u;
        u.invVP=f.viewProj.inverse();
        const auto product=f.viewProj*u.invVP;
        for(int y=0;y<4;++y)for(int x=0;x<4;++x){
            const float v=product.at(y,x);
            if(!std::isfinite(v)||std::abs(v-(x==y?1.f:0.f))>.02f)return fail("Invalid volume view projection");
        }
        if(!bounded(f.lighting.sunDir,1e6f)||!bounded(f.lighting.sunColor,64)||
           !between(f.lighting.sunIntensity,0,100))return fail("Invalid scene sun");
        u.meta={uint32_t(f.width),uint32_t(f.height),view.dimension,settings.steps};
        u.domain={view.origin.x,view.origin.y,view.origin.z,view.cellSize};
        u.camera={d.info().renderTargetFlipY?1.f:0.f,d.info().clipDepthZeroToOne?1.f:2.f,settings.maxDistance,settings.scatterFill};
        u.smoke={material.smokeColor.x,material.smokeColor.y,material.smokeColor.z,material.extinction};
        u.fire={material.fireColor.x,material.fireColor.y,material.fireColor.z,material.emission};
        const auto offset=material.smokeDetailVelocity*seconds;
        u.detailOffset={offset.x,offset.y,offset.z,feature};
        u.controls={analytic?float(settings.adaptiveHotWeight):material.emissionThreshold,settings.ambient,settings.shadowDistance,settings.anisotropy};
        const bool sunValid=render::length(f.lighting.sunDir)>1e-6f;
        const auto sun=sunValid?render::normalize(f.lighting.sunDir):float3{};
        u.sun={sun.x,sun.y,sun.z,sunValid?f.lighting.sunIntensity:0.f};
        // Live ember tint shares the only spare lane: 8-bit RGB packed exactly
        // into a float integer (<2^24); camera.w/detailOffset.w are taken.
        const auto q=[](float v){return float(uint32_t(std::lround(std::clamp(v,0.f,1.f)*255.f)));};
        u.sunColor={std::max(0.f,f.lighting.sunColor.x),std::max(0.f,f.lighting.sunColor.y),std::max(0.f,f.lighting.sunColor.z),
                    q(emberTint.x)+q(emberTint.y)*256.f+q(emberTint.z)*65536.f};
        u.limits={float(settings.shadowSteps),float(settings.pointLights.size()),material.smokeDetail,material.emberIntensity};
        for(size_t i=0;i<settings.pointLights.size();++i){
            const auto& l=settings.pointLights[i];
            u.pointPos[i]={l.position.x,l.position.y,l.position.z,l.radius};
            u.pointColor[i]={l.color.x,l.color.y,l.color.z,l.intensity};
        }
        device_=&d;
        if(!budget_)budget_=d.acquireGpuAllocationBudget();
        if(!budget_)return fail("Volume render ledger unavailable");
        auto& pipeline=batch?batchCompute_:(gas?hybridCompute_:(analytic?functionalCompute_:compute_));
        if(!pipeline.valid()){
            if(batch)pipeline=d.createCompute({render_shaders::kBatchMetalSource.c_str(),
                render_shaders::kBatchGLSLSource.c_str(),"SpectraFX batch volume HDR"});
            else if(gas)pipeline=d.createCompute({render_shaders::kHybridMetalSource.c_str(),
                render_shaders::kHybridGLSLSource.c_str(),"SpectraFX hybrid volume HDR"});
            else if(analytic)pipeline=d.createCompute({render_shaders::kFunctionalMetalSource.c_str(),
                render_shaders::kFunctionalGLSLSource.c_str(),"SpectraFX functional volume HDR"});
            else pipeline=d.createCompute({render_shaders::kMetal,render_shaders::kGLSL,"SpectraFX world volume HDR"});
        }
        if(!pipeline.valid()){
            // Never silent: carry the backend compiler/pipeline diagnostic to the host.
            std::string why=d.lastError();
            if(why.size()>800)why.resize(800);
            error_=std::string("Volume render pipeline unavailable (")+(batch?"batch":gas?"hybrid":analytic?"functional":"gas")+
                   " variant)"+(why.empty()?std::string():": "+why);
            return {};
        }
        if(!ensureTarget(f.width,f.height))return fail("Volume render target admission failed");
        const bool timingStarted=timingClient_.begin(d,timing);
        if(!d.beginCompute(pipeline)){
            if(timingStarted)timingClient_.end(d,timing,false);
            return fail("Volume render compute begin failed");
        }
        lastFence_=std::max(lastFence_,d.gpuSubmissionFence());
        if(gas){
            d.setComputeBuffer(0,gas->cells);d.setComputeBuffer(1,gas->solid);
            d.setComputeBuffer(2,view.cells);d.setComputeBuffer(3,view.solid);
        }else{d.setComputeBuffer(0,view.cells);d.setComputeBuffer(1,view.solid);}
        const bool bound=d.bindComputeStorageTexture(0,target_);
        d.setComputeTexture(1,scene);d.setComputeTexture(2,depth);
        d.setComputeUniforms(&u,sizeof(u));
        const bool ok=bound&&d.dispatchChecked(uint32_t(f.width),uint32_t(f.height));
        d.endCompute();
        if(timingStarted)timingClient_.end(d,timing,ok);
        if(!ok)return fail("Volume HDR dispatch rejected");
        ++dispatches_;return target_;
    }
private:
    static constexpr size_t kPartCapacity=(10+functional::kSpatialRows)*sizeof(render::float4)+functional::kMaxParts*sizeof(functional::GpuPart);
    static constexpr size_t kMaskCapacity=functional::kMaxMasks*sizeof(functional::GpuMask);
    static constexpr size_t kSlotBytes=kPartCapacity+kMaskCapacity;
    static constexpr size_t kBatchPartCapacity=functional::kBatchCapacityRows*sizeof(render::float4);
    static constexpr size_t kBatchMaskCapacity=functional::kBatchMasks*sizeof(functional::GpuMask);
    static constexpr size_t kBatchSlotBytes=kBatchPartCapacity+kBatchMaskCapacity;
    struct FunctionalSlot {gfx::BufferHandle parts{},masks{};uint64_t fence=0;};
    FunctionalSlot* acquireFunctionalSlot(bool batch=false){
        auto& slots=batch?batchSlots_:functionalSlots_;
        const size_t partCapacity=batch?kBatchPartCapacity:kPartCapacity,maskCapacity=batch?kBatchMaskCapacity:kMaskCapacity;
        const size_t slotBytes=partCapacity+maskCapacity;
        const auto done=device_->gpuCompletedFence();
        budget_->collect(done);
        // Prefer allocated completed slots. Allocate at most three; never overwrite
        // in-flight data or stall for a slot. Caller can reduce effect workload.
        for(auto& slot:slots)
            if(slot.parts.valid()&&slot.masks.valid()&&(!slot.fence||slot.fence<=done))return &slot;
        for(auto& slot:slots){
            if(slot.parts.valid()||slot.masks.valid())continue;
            if(!budget_->reserve(slotBytes)){error_="Functional volume slot budget exhausted";return nullptr;}
            const auto make=[&](size_t size,const char* label){
                gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Immutable;
                desc.size=size;desc.label=label;return device_->createBuffer(desc);
            };
            slot.parts=make(partCapacity,"SpectraFX functional parts persistent");
            slot.masks=make(maskCapacity,"SpectraFX functional masks persistent");
            if(!slot.parts.valid()||!slot.masks.valid()){
                if(slot.parts.valid())device_->destroyBuffer(slot.parts);
                if(slot.masks.valid())device_->destroyBuffer(slot.masks);
                slot={};budget_->retire(slotBytes,device_->gpuSubmissionFence());
                budget_->collect(done);error_="Functional volume slot allocation failed";return nullptr;
            }
            functionalCharge_+=slotBytes;return &slot;
        }
        ++functionalBusyRejects_;error_="Functional volume slots busy";return nullptr;
    }
    void retireFunctionalSlots(){
        const auto retire=[&](auto& slots,size_t bytes){for(auto& slot:slots){
            if(slot.parts.valid())device_->destroyBuffer(slot.parts);
            if(slot.masks.valid())device_->destroyBuffer(slot.masks);
            if(slot.parts.valid()&&slot.masks.valid()&&budget_)
                budget_->retire(bytes,slot.fence);
            slot={};
        }};
        retire(functionalSlots_,kSlotBytes);retire(batchSlots_,kBatchSlotBytes);
        if(budget_)budget_->collect(device_->gpuCompletedFence());
        functionalCharge_=0;
    }
    gfx::TextureHandle fail(const char* error){error_=error;return {};}
    bool ensureTarget(int w,int h){
        if(target_.valid()&&width_==w&&height_==h)return true;
        budget_->collect(device_->gpuCompletedFence());
        const size_t bytes=size_t(w)*h*8;
        if(!budget_->reserve(bytes))return false;
        gfx::TextureDesc desc;desc.width=w;desc.height=h;desc.format=gfx::PixelFormat::RGBA16F;
        desc.storage=true;desc.filter=gfx::Filter::Nearest;desc.label="SpectraFX volume HDR contribution";
        const auto next=device_->createTexture(desc);
        if(!next.valid()){budget_->retire(bytes,0);return false;}
        retireTarget();
        target_=next;charge_=bytes;width_=w;height_=h;return true;
    }
    void retireTarget(){
        if(target_.valid())device_->destroyTexture(target_);
        if(budget_&&charge_){budget_->retire(charge_,lastFence_);budget_->collect(device_->gpuCompletedFence());}
        target_={};charge_=0;lastFence_=0;width_=height_=0;
    }
    functional::ScopeQualityClient timingClient_{};
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    gfx::ComputeHandle compute_{},functionalCompute_{},hybridCompute_{},batchCompute_{};
    gfx::TextureHandle target_{};
    int width_=0,height_=0;
    size_t charge_=0,functionalCharge_=0;
    std::array<FunctionalSlot,3> functionalSlots_{},batchSlots_{};
    uint64_t functionalUploads_=0,functionalBusyRejects_=0;
    uint64_t lastFence_=0,dispatches_=0;
    std::string error_;
};
}
