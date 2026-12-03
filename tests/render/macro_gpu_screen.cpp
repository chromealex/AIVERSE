// CPU oracle and recording RHI. This test never executes the GPU shaders.
#include "engine/render/MacroTileScratchPool.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <cstring>
#include <limits>
#include <map>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

namespace {
bool near(float a,float b){return std::abs(a-b)<1e-6f;}

class RecordingDevice:public gfx::Device {
public:
    gfx::DeviceInfo meta{gfx::Backend::Metal,true,false,"MACRO recording"};
    std::string error;
    std::map<uint32_t,size_t> buffers;
    uint32_t next=1,created=0,destroyed=0,begun=0,ended=0,dispatches=0;
    uint64_t fence=17;
    bool allowBegin=true,allowDispatch=true,allowIdle=true,open=false;
    GpuScreenParams params{};
    GpuScreenResolveParams resolveParams{};
    bool resolving=false;
    gfx::BufferHandle bindings[2]{};
    const gfx::DeviceInfo& info() const override{return meta;}
    const std::string& lastError() const override{return error;}
    bool supportsCompute()const override{return true;}
    uint64_t gpuSubmissionFence()const override{return fence;}
    bool waitForResourceIdle()override{return allowIdle;}
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d)override{
        const gfx::BufferHandle h{next++};buffers[h.id]=d.size;return h;
    }
    void updateBuffer(gfx::BufferHandle,const void*,size_t,size_t=0)override{}
    void destroyBuffer(gfx::BufferHandle h)override{buffers.erase(h.id);}
    bool bufferInfo(gfx::BufferHandle h,gfx::BufferInfo& out)const override{
        const auto i=buffers.find(h.id);if(i==buffers.end())return false;
        out.logicalBytes=i->second;return true;
    }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d)override{
        AIVERSE_TEST_CHECK(d.vulkanLayout==gfx::VulkanComputeLayout::BufferPushConstants);
        AIVERSE_TEST_CHECK(meta.backend==gfx::Backend::Metal?(d.msl&&!d.glsl):(!d.msl&&d.glsl));
        ++created;return {next++};
    }
    void destroyCompute(gfx::ComputeHandle h)override{AIVERSE_TEST_CHECK(h.valid()&&!open);++destroyed;}
    bool beginCompute(gfx::ComputeHandle h)override{
        AIVERSE_TEST_CHECK(h.valid()&&!open);++begun;if(!allowBegin)return false;
        open=true;return true;
    }
    void setComputeBuffer(int slot,gfx::BufferHandle h)override{
        AIVERSE_TEST_CHECK(open&&slot>=0&&slot<2&&buffers.count(h.id));bindings[slot]=h;
    }
    void setComputeUniforms(const void* bytes,size_t size)override{
        AIVERSE_TEST_CHECK(open&&(size==sizeof(params)||size==sizeof(resolveParams)));
        resolving=size==sizeof(resolveParams);
        if(resolving)std::memcpy(&resolveParams,bytes,size);else std::memcpy(&params,bytes,size);
    }
    bool dispatchChecked(uint32_t x,uint32_t y=1)override{
        AIVERSE_TEST_CHECK(open&&x==(resolving?resolveParams.pixelCount:params.count)&&y==1&&bindings[0].valid()&&bindings[1].valid());
        ++dispatches;return allowDispatch;
    }
    void endCompute()override{AIVERSE_TEST_CHECK(open);open=false;++ended;}
    gfx::TextureHandle createTexture(const gfx::TextureDesc&)override{return {};}
    void updateTexture(gfx::TextureHandle,int,int,int,int,const void*,int)override{}
    void destroyTexture(gfx::TextureHandle)override{}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&)override{return {};}
    void destroyShader(gfx::ShaderHandle)override{}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&)override{return {};}
    void destroyPipeline(gfx::PipelineHandle)override{}
    void beginFrame(int,int)override{}
    void endFrame()override{}
    void beginPass(const gfx::PassDesc&)override{}
    void endPass()override{}
    void setViewport(const gfx::Rect&)override{}
    void setScissor(const gfx::Rect&)override{}
    void setPipeline(gfx::PipelineHandle)override{}
    void setVertexBuffer(gfx::BufferHandle,size_t=0)override{}
    void setIndexBuffer(gfx::BufferHandle,size_t=0)override{}
    void setTexture(int,gfx::TextureHandle)override{}
    void setUniforms(int,const void*,size_t)override{}
    void draw(uint32_t,uint32_t=0)override{AIVERSE_TEST_CHECK(false);}
    void drawIndexed(uint32_t,uint32_t=0,int32_t=0,uint32_t=1)override{AIVERSE_TEST_CHECK(false);}
};

void recording(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;
    AIVERSE_TEST_CHECK(evaluator.init(dev,life.lease())&&evaluator.init(dev,life.lease()));
    AIVERSE_TEST_CHECK(dev.created==1);
    ScreenConfig config;config.width=3840;config.height=2160;
    ScreenGrid grid;AIVERSE_TEST_CHECK(makeScreenGrid(config,grid));
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=4*sizeof(GpuScreenSurface);const auto src=dev.createBuffer(desc);
    desc.size=4*sizeof(GpuScreenPoint);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{8,3};
    GpuScreenSubmission submitted;
    const auto first=grid.sampleCount-4;
    AIVERSE_TEST_CHECK(evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(submitted.valid()&&submitted.firstSample==first&&submitted.fence==17&&submitted.points==dst);
    AIVERSE_TEST_CHECK(budget.remainingSamples==4&&budget.remainingDispatches==2);
    AIVERSE_TEST_CHECK(dev.params.firstSample==first&&dev.params.count==4&&dev.ended==1);
    AIVERSE_TEST_CHECK(!evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,src,budget,submitted));
    AIVERSE_TEST_CHECK(!evaluator.dispatch(dev,grid,mat4::identity(),first,5,src,dst,budget,submitted));
    dev.fence=0;
    AIVERSE_TEST_CHECK(!evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,dst,budget,submitted));
    dev.fence=18;dev.allowBegin=false;
    AIVERSE_TEST_CHECK(!evaluator.dispatch(dev,grid,mat4::identity(),first,1,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(budget.remainingSamples==3&&budget.remainingDispatches==1&&dev.ended==1);
    dev.allowBegin=true;dev.allowDispatch=false;
    AIVERSE_TEST_CHECK(!evaluator.dispatch(dev,grid,mat4::identity(),first,3,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(budget.remainingSamples==0&&budget.remainingDispatches==0&&dev.ended==2);
    AIVERSE_TEST_CHECK(submitted.fence==17); // no failed publication
    dev.allowIdle=false;AIVERSE_TEST_CHECK(!evaluator.shutdown(dev)&&dev.destroyed==0);
    dev.allowIdle=true;AIVERSE_TEST_CHECK(evaluator.shutdown(dev)&&dev.destroyed==1);
    AIVERSE_TEST_CHECK(dev.buffers.size()==2); // borrowed buffers were not destroyed
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
void recordingResolve(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;
    AIVERSE_TEST_CHECK(evaluator.initResolve(dev,life.lease())&&evaluator.initResolve(dev,life.lease()));
    AIVERSE_TEST_CHECK(evaluator.init(dev,life.lease())&&dev.created==2);
    RenderDeviceLifetime wrongEpoch(dev);
    AIVERSE_TEST_CHECK(!evaluator.initResolve(dev,wrongEpoch.lease())&&!evaluator.init(dev,wrongEpoch.lease()));
    ScreenConfig config;config.width=5;config.height=3;
    ScreenGrid grid;AIVERSE_TEST_CHECK(makeScreenGrid(config,grid));
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=8*sizeof(ScreenResolveSample);const auto src=dev.createBuffer(desc);
    desc.size=2*sizeof(ScreenResolvedPixel);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{16,3};GpuScreenResolveSubmission submitted;
    AIVERSE_TEST_CHECK(evaluator.dispatchResolve(dev,grid,13,2,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(submitted.valid()&&submitted.firstPixel==13&&submitted.pixelCount==2&&submitted.samplesPerPixel==4);
    AIVERSE_TEST_CHECK(submitted.pixels==dst&&submitted.fence==17&&budget.remainingSamples==8&&budget.remainingDispatches==2);
    AIVERSE_TEST_CHECK(dev.resolving&&dev.resolveParams.firstPixel==13&&dev.resolveParams.pixelCount==2&&dev.ended==1);
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,14,2,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,2,src,src,budget,submitted));
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,3,src,dst,budget,submitted));
    GpuScreenBudget insufficient{3,1};
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,insufficient,submitted));
    dev.fence=0;AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(budget.remainingSamples==8&&budget.remainingDispatches==2);
    dev.fence=18;dev.allowBegin=false;
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(budget.remainingSamples==4&&budget.remainingDispatches==1&&dev.ended==1);
    dev.allowBegin=true;dev.allowDispatch=false;
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(!budget.remainingSamples&&!budget.remainingDispatches&&dev.ended==2&&submitted.fence==17);
    dev.allowIdle=false;AIVERSE_TEST_CHECK(!evaluator.shutdown(dev)&&dev.destroyed==0);
    dev.allowIdle=true;AIVERSE_TEST_CHECK(evaluator.shutdown(dev)&&dev.destroyed==2);
    AIVERSE_TEST_CHECK(dev.buffers.size()==2);
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
void recordingTileResolve(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;AIVERSE_TEST_CHECK(evaluator.initResolve(dev,life.lease()));
    ScreenGrid grid;AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,4,true,grid));
    ScreenTile tile;AIVERSE_TEST_CHECK(makeScreenTile(65,67,8,4,tile));
    GpuScreenResolveParams params;
    AIVERSE_TEST_CHECK(makeGpuScreenTileResolveParams(grid,tile,params));
    AIVERSE_TEST_CHECK(params.firstPixel==4224&&params.pixelCount==3&&params.samplesPerPixel==16&&
           params.rowPixels==1&&params.viewportWidth==65&&params.viewportHeight==67);
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=48*sizeof(ScreenResolveSample);const auto src=dev.createBuffer(desc);
    desc.size=3*sizeof(ScreenResolvedPixel);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{48,1};GpuScreenResolveSubmission submitted;
    auto wrong=tile;wrong.width=2;
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolveTile(dev,grid,wrong,src,dst,budget,submitted));
    wrong=tile;wrong.samplesPerAxis=2;
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolveTile(dev,grid,wrong,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolveTile(dev,grid,tile,src,src,budget,submitted));
    GpuScreenBudget shortBudget{47,1};
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolveTile(dev,grid,tile,src,dst,shortBudget,submitted));
    AIVERSE_TEST_CHECK(!submitted.valid()&&budget.remainingSamples==48&&budget.remainingDispatches==1);
    AIVERSE_TEST_CHECK(evaluator.dispatchResolveTile(dev,grid,tile,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(submitted.valid()&&submitted.firstPixel==4224&&submitted.pixelCount==3&&
           submitted.rowPixels==1&&submitted.viewportWidth==65&&submitted.samplesPerPixel==16);
    AIVERSE_TEST_CHECK(dev.resolveParams.rowPixels==1&&dev.resolveParams.viewportHeight==67);
    AIVERSE_TEST_CHECK(!budget.remainingSamples&&!budget.remainingDispatches);
    AIVERSE_TEST_CHECK(!evaluator.dispatchResolveTile(dev,grid,tile,src,dst,budget,submitted));
    AIVERSE_TEST_CHECK(evaluator.shutdown(dev)&&dev.destroyed==1&&dev.buffers.size()==2);
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
// Records the actual encoder boundaries, descriptors and compute order.
// It does not execute raster or compute shaders.
class ReplayDevice final:public RecordingDevice {
public:
    enum Kind { Capture, Resolve, Feather, Composite };
    std::map<uint32_t,gfx::TextureInfo> textures;
    std::map<uint32_t,Kind> kinds;
    std::vector<gfx::RenderTargetPassDesc> passes;
    std::vector<Kind> operations;
    gfx::Rect viewport{};
    GpuTileCaptureParams tileParams{};
    gfx::TextureHandle compositeDepth{},featherScene{};
    gfx::BufferHandle featherInput{},featherOutput{},compositeInput{};
    bool failFeather=false;
    Kind kind=Capture;
    bool rasterOpen=false;
    uint32_t closedPasses=0;
    uint64_t completedFence=0;
    bool allowTextures=true;
    uint64_t gpuCompletedFence()const override{return completedFence;}
    bool supportsStorageTexture(gfx::PixelFormat f,gfx::TextureDimension d)const override{
        return f==gfx::PixelFormat::RGBA16F&&d==gfx::TextureDimension::Texture2D;
    }
    bool supportsRenderTargetPasses()const override{return true;}
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d)override{
        if(!allowTextures)return {};
        const gfx::TextureHandle h{next++};textures[h.id]={d.width,d.height,d.format};return h;
    }
    bool textureInfo(gfx::TextureHandle h,gfx::TextureInfo& out)const override{
        const auto i=textures.find(h.id);if(i==textures.end())return false;
        out=i->second;return true;
    }
    void destroyTexture(gfx::TextureHandle h)override{textures.erase(h.id);}
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d)override{
        const std::string label=d.label;
        const Kind k=label.find("composition")!=std::string::npos?Composite:
            label.find("capture")!=std::string::npos?Capture:
            label.find("feather")!=std::string::npos?Feather:Resolve;
        AIVERSE_TEST_CHECK(d.vulkanLayout==(k==Resolve?gfx::VulkanComputeLayout::BufferPushConstants:
            gfx::VulkanComputeLayout::TextureResources));
        const gfx::ComputeHandle h{next++};kinds[h.id]=k;++created;return h;
    }
    bool beginCompute(gfx::ComputeHandle h)override{
        AIVERSE_TEST_CHECK(!rasterOpen);kind=kinds.at(h.id);return RecordingDevice::beginCompute(h);
    }
    void setComputeTexture(int slot,gfx::TextureHandle h)override{
        AIVERSE_TEST_CHECK(open&&slot>=0&&slot<8&&textures.count(h.id));
        if(kind==Feather){
            AIVERSE_TEST_CHECK(slot==(meta.backend==gfx::Backend::Metal?4:0));
            AIVERSE_TEST_CHECK(textures.at(h.id).format==gfx::PixelFormat::RGBA16F);featherScene=h;
        }
        if(kind==Composite&&slot==(meta.backend==gfx::Backend::Metal?5:1)){
            AIVERSE_TEST_CHECK(textures.at(h.id).format==gfx::PixelFormat::Depth);compositeDepth=h;
        }
    }
    bool bindComputeStorageTexture(int slot,gfx::TextureHandle h)override{
        AIVERSE_TEST_CHECK(open&&kind==Composite&&slot==0&&textures.count(h.id));return true;
    }
    void setComputeUniforms(const void* data,size_t n)override{
        if(kind==Resolve){RecordingDevice::setComputeUniforms(data,n);return;}
        AIVERSE_TEST_CHECK(open&&n==sizeof(tileParams));std::memcpy(&tileParams,data,n);
    }
    bool dispatchChecked(uint32_t x,uint32_t y=1)override{
        AIVERSE_TEST_CHECK(open&&!rasterOpen&&y==1);
        operations.push_back(kind);
        if(kind==Resolve)return RecordingDevice::dispatchChecked(x,y);
        const uint32_t pixels=tileParams.tile[0]*tileParams.tile[1];
        AIVERSE_TEST_CHECK(x==(kind==Capture?pixels*tileParams.tile[2]*tileParams.tile[2]:pixels));
        if(kind==Feather){
            AIVERSE_TEST_CHECK((tileParams.tile[3]>>8u)==defaultTileFeatherPixels);
            featherInput=bindings[0];featherOutput=bindings[1];
            AIVERSE_TEST_CHECK(featherInput!=featherOutput);
        }
        if(kind==Composite)compositeInput=bindings[1];
        ++dispatches;return allowDispatch&&!(kind==Feather&&failFeather);
    }
    bool beginRenderTargets(const gfx::RenderTargetPassDesc& p)override{
        AIVERSE_TEST_CHECK(!open&&!rasterOpen&&gfx::validateRenderTargetPassDesc(p));
        rasterOpen=true;passes.push_back(p);return true;
    }
    void endPass()override{AIVERSE_TEST_CHECK(rasterOpen&&!open);rasterOpen=false;++closedPasses;}
    void setViewport(const gfx::Rect& r)override{AIVERSE_TEST_CHECK(rasterOpen);viewport=r;}
};

void recordingReplay(gfx::Backend backend){
    ReplayDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;
    AIVERSE_TEST_CHECK(evaluator.initTileCapture(dev,life.lease())&&evaluator.initResolve(dev,life.lease())&&
           evaluator.initTileComposition(dev,life.lease()));
    ScreenGrid grid;ScreenTile tile;
    AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,4,true,grid)&&makeScreenTile(65,67,8,4,tile));
    const auto texture=[&](uint32_t w,uint32_t h,gfx::PixelFormat format){
        gfx::TextureDesc d;d.width=int(w);d.height=int(h);d.format=format;d.renderTarget=true;
        return dev.createTexture(d);
    };
    const auto scene=texture(65,67,gfx::PixelFormat::RGBA16F);
    const auto depth=texture(65,67,gfx::PixelFormat::Depth);
    TileReplayResources r;
    r.nativeMetadata=texture(1,3,gfx::PixelFormat::RGBA32F);
    r.nativeDepth=texture(1,3,gfx::PixelFormat::Depth);
    r.baseColor=texture(4,12,gfx::PixelFormat::RGBA16F);
    r.candidateColor=texture(4,12,gfx::PixelFormat::RGBA16F);
    r.baseMetadata=texture(4,12,gfx::PixelFormat::RGBA32F);
    r.candidateMetadata=texture(4,12,gfx::PixelFormat::RGBA32F);
    r.sampleDepth=texture(4,12,gfx::PixelFormat::Depth);
    gfx::BufferDesc d;d.type=gfx::BufferType::Storage;d.size=48*sizeof(ScreenResolveSample);
    r.samples=dev.createBuffer(d);d.size=3*sizeof(ScreenResolvedPixel);r.pixels=dev.createBuffer(d);
    r.sceneRowZeroTop=false;r.metadataRowZeroTop=true;r.sampleRowZeroTop=false;
    const TileCaptureKey key{dev.fence,42,65,67,8,4};
    const float clear[4]={.25f,.5f,.75f,1.f};
    constexpr uint64_t cost=99;
    TileReplayBudget raster{cost,3};GpuScreenBudget compute{cost,3};
    uint32_t callbacks=0;
    const auto draw=[&](gfx::Device&,const TileReplayContext& ctx){
        AIVERSE_TEST_CHECK(ctx.key==key&&dev.rasterOpen&&ctx.raster.tile.id==8);
        const bool centre=ctx.phase==TileReplayPhase::NativeCentre;
        AIVERSE_TEST_CHECK(ctx.raster.tile.samplesPerAxis==(centre?1u:4u));
        AIVERSE_TEST_CHECK(dev.viewport.w==(centre?1:4)&&dev.viewport.h==(centre?3:12));
        ++callbacks;return true;
    };
    auto wrong=r;wrong.baseMetadata=wrong.candidateMetadata;
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,wrong,clear,raster,compute,draw));
    auto stale=key;stale.fence++;
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,stale,scene,depth,r,clear,raster,compute,draw));
    TileReplayBudget shortRaster{cost-1,3};
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,shortRaster,compute,draw));
    AIVERSE_TEST_CHECK(!callbacks&&dev.passes.empty()&&dev.operations.empty()&&raster.remainingRasterSites==cost);
    const auto failBase=[&](gfx::Device&,const TileReplayContext& ctx){return ctx.phase==TileReplayPhase::NativeCentre;};
    TileReplayBudget failRaster{cost,3};
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,failRaster,compute,failBase));
    AIVERSE_TEST_CHECK(failRaster.remainingPasses==1&&failRaster.remainingRasterSites==48&&
           dev.passes.size()==2&&dev.closedPasses==2&&!dev.rasterOpen&&dev.operations.empty());
    AIVERSE_TEST_CHECK(compute.remainingSamples==cost&&compute.remainingDispatches==3);
    dev.passes.clear();dev.closedPasses=0;
    AIVERSE_TEST_CHECK(replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,raster,compute,draw));
    AIVERSE_TEST_CHECK(callbacks==3&&dev.passes.size()==3&&dev.closedPasses==3&&!dev.rasterOpen&&!dev.open);
    AIVERSE_TEST_CHECK(!raster.remainingRasterSites&&!raster.remainingPasses&&!compute.remainingSamples&&!compute.remainingDispatches);
    AIVERSE_TEST_CHECK((dev.operations==std::vector<ReplayDevice::Kind>{ReplayDevice::Capture,ReplayDevice::Resolve,ReplayDevice::Composite}));
    AIVERSE_TEST_CHECK(dev.passes[0].colors[0].texture==r.nativeMetadata&&dev.passes[0].colors[0].clearColor[3]==1);
    AIVERSE_TEST_CHECK(dev.passes[1].colors[0].texture==r.baseColor&&dev.passes[1].colors[1].clearColor[0]==1);
    AIVERSE_TEST_CHECK(dev.passes[2].colors[0].texture==r.candidateColor&&dev.passes[2].colors[1].clearColor[3]==0);
    AIVERSE_TEST_CHECK(dev.tileParams.tile[3]==6); // bottom-up scene, top-down local metadata
    AIVERSE_TEST_CHECK(dev.compositeDepth==depth); // actual scene depth, never local nativeDepth
    float4 metadata{};
    AIVERSE_TEST_CHECK(tileReplayMetadata(0xfedcba98u,.25f,TileReplayPhase::Base,true,metadata)&&
           metadata.x==.25f&&metadata.y==47768.f&&metadata.z==65244.f&&metadata.w==2.f);
    AIVERSE_TEST_CHECK(!tileReplayMetadata(0,.25f,TileReplayPhase::Base,true,metadata));
    // Optional path must preflight the fourth dispatch and a distinct
    // local output. Failure in the feather encoder must not write HDR.
    AIVERSE_TEST_CHECK(evaluator.initTileFeather(dev,life.lease()));
    r.featheredPixels=dev.createBuffer(d);
    TileReplayBudget fr{cost,3};GpuScreenBudget fc{cost+3,4};
    auto alias=r;alias.featheredPixels=alias.pixels;
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,alias,clear,fr,fc,draw,4));
    GpuScreenBudget shortFeather{cost+2,4};
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,fr,shortFeather,draw,4));
    AIVERSE_TEST_CHECK(fr.remainingPasses==3&&fc.remainingDispatches==4);
    dev.operations.clear();dev.failFeather=true;
    TileReplayBudget failedRaster{cost,3};GpuScreenBudget failedCompute{cost+3,4};
    AIVERSE_TEST_CHECK(!replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,failedRaster,failedCompute,draw,4));
    AIVERSE_TEST_CHECK((dev.operations==std::vector<ReplayDevice::Kind>{ReplayDevice::Capture,ReplayDevice::Resolve,ReplayDevice::Feather}));
    AIVERSE_TEST_CHECK(failedCompute.remainingSamples==3&&failedCompute.remainingDispatches==1&&!dev.open);
    dev.operations.clear();dev.failFeather=false;
    AIVERSE_TEST_CHECK(replayMacroTile(dev,evaluator,grid,tile,key,scene,depth,r,clear,fr,fc,draw,4));
    AIVERSE_TEST_CHECK((dev.operations==std::vector<ReplayDevice::Kind>{ReplayDevice::Capture,ReplayDevice::Resolve,ReplayDevice::Feather,ReplayDevice::Composite}));
    AIVERSE_TEST_CHECK(dev.featherScene==scene&&dev.featherInput==r.pixels&&dev.featherOutput==r.featheredPixels&&dev.compositeInput==r.featheredPixels);
    AIVERSE_TEST_CHECK(!fc.remainingSamples&&!fc.remainingDispatches&&!fr.remainingPasses&&!dev.open);
    AIVERSE_TEST_CHECK(evaluator.shutdown(dev)&&dev.destroyed==4&&dev.textures.size()==9&&dev.buffers.size()==3);
}
void recordingScratchPool(gfx::Backend backend){
    ReplayDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    TileScratchPool pool;
    AIVERSE_TEST_CHECK(pool.init(dev,life.lease())&&pool.init(dev,life.lease())&&dev.created==4);
    ScreenGrid grid;ScreenTile tile;
    AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,4,true,grid)&&makeScreenTile(65,67,8,4,tile));
    std::array<gfx::TextureHandle,maxTileScratchSlots> handles{};
    AIVERSE_TEST_CHECK(pool.availableStableJobs(dev)==stableTileScratchJobsPerSubmission);
    uint32_t acquired=0;
    for(auto& h:handles){
        const auto* r=pool.acquire(dev,grid,tile);AIVERSE_TEST_CHECK(r&&r->nativeMetadata.valid());
        h=r->nativeMetadata;++acquired;
        AIVERSE_TEST_CHECK(pool.availableStableJobs(dev)==(acquired<stableTileScratchJobsPerSubmission?stableTileScratchJobsPerSubmission-acquired:0));
        gfx::TextureInfo q;AIVERSE_TEST_CHECK(dev.textureInfo(r->baseColor,q)&&q.width==4&&q.height==12&&q.format==gfx::PixelFormat::RGBA32F);
        AIVERSE_TEST_CHECK(r->sceneRowZeroTop==(backend==gfx::Backend::Metal));
    }
    for(size_t i=0;i<handles.size();++i)for(size_t j=0;j<i;++j)AIVERSE_TEST_CHECK(handles[i]!=handles[j]);
    AIVERSE_TEST_CHECK(!pool.acquire(dev,grid,tile)&&dev.textures.size()==7u*handles.size()&&dev.buffers.size()==3u*handles.size());
    ++dev.fence;AIVERSE_TEST_CHECK(!pool.acquire(dev,grid,tile)); // CPU frame advance is not completion
    AIVERSE_TEST_CHECK(!pool.availableStableJobs(dev));
    dev.completedFence=dev.fence-1;
    AIVERSE_TEST_CHECK(pool.availableStableJobs(dev)==stableTileScratchJobsPerSubmission);
    const auto* reused=pool.acquire(dev,grid,tile);AIVERSE_TEST_CHECK(reused&&reused->nativeMetadata==handles[0]);
    const auto* other=pool.acquire(dev,grid,tile);AIVERSE_TEST_CHECK(other&&other->nativeMetadata==handles[1]);
    AIVERSE_TEST_CHECK(!pool.availableStableJobs(dev)); // cap shared by all views in this fence
    // A changed tile shape requires a completed slot; even partial
    // allocations remain quarantined under the current submission.
    ScreenTile interior;AIVERSE_TEST_CHECK(makeScreenTile(65,67,4,4,interior));
    dev.allowTextures=false;AIVERSE_TEST_CHECK(!pool.acquire(dev,grid,interior));
    dev.allowTextures=true;
    const auto* fresh=pool.acquire(dev,grid,interior);AIVERSE_TEST_CHECK(fresh&&fresh->nativeMetadata!=handles[2]);
    size_t textureCount=0,bufferCount=0;
    pool.enumerate([&](auto){++textureCount;},[&](auto){++bufferCount;});
    AIVERSE_TEST_CHECK(textureCount==dev.textures.size()&&bufferCount==dev.buffers.size());
    dev.allowIdle=false;AIVERSE_TEST_CHECK(!pool.shutdown(dev)&&!dev.textures.empty()&&!dev.buffers.empty());
    dev.allowIdle=true;AIVERSE_TEST_CHECK(pool.shutdown(dev)&&dev.textures.empty()&&dev.buffers.empty()&&dev.destroyed==4);
}

void recordingScratchReuse(gfx::Backend backend){
    ReplayDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    TileScratchPool pool;
    AIVERSE_TEST_CHECK(pool.init(dev,life.lease()));
    ScreenGrid hiGrid,loGrid;ScreenTile hi,lo;
    AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,4,true,hiGrid)&&makeScreenTile(65,67,4,4,hi));
    AIVERSE_TEST_CHECK(makeTileScreenGrid(65,67,2,true,loGrid)&&makeScreenTile(65,67,4,2,lo));
    std::array<TileReplayResources,maxTileScratchSlots> before{};
    for(auto& r:before){const auto* p=pool.acquire(dev,hiGrid,hi);AIVERSE_TEST_CHECK(p);r=*p;}
    ++dev.fence;dev.completedFence=dev.fence-1;
    TileScratchAcquireStats stats;
    const auto* smaller=pool.acquire(dev,loGrid,lo,&stats);AIVERSE_TEST_CHECK(smaller);
    AIVERSE_TEST_CHECK(smaller->nativeMetadata==before[0].nativeMetadata&&smaller->nativeDepth==before[0].nativeDepth);
    AIVERSE_TEST_CHECK(smaller->samples==before[0].samples&&smaller->pixels==before[0].pixels&&
           smaller->featheredPixels==before[0].featheredPixels&&smaller->baseColor!=before[0].baseColor);
    AIVERSE_TEST_CHECK(stats.retargets==1&&stats.reusedTextures==2&&stats.createdTextures==5&&
           stats.releasedTextures==5&&stats.reusedBuffers==3&&!stats.createdBuffers&&!stats.allocationFailures);
    gfx::BufferInfo info{};AIVERSE_TEST_CHECK(dev.bufferInfo(smaller->samples,info)&&
        info.logicalBytes==hi.sampleCount()*sizeof(ScreenResolveSample));
    const auto* other=pool.acquire(dev,loGrid,lo);AIVERSE_TEST_CHECK(other&&other->samples!=smaller->samples);
    ScreenTile edge;AIVERSE_TEST_CHECK(makeScreenTile(65,67,8,2,edge));
    dev.allowTextures=false;TileScratchAcquireStats failed;
    AIVERSE_TEST_CHECK(!pool.acquire(dev,loGrid,edge,&failed)&&failed.allocationFailures==1&&failed.reusedBuffers==3);
    dev.allowTextures=true;
    const auto* distinct=pool.acquire(dev,loGrid,edge);AIVERSE_TEST_CHECK(distinct);
    const auto distinctSamples=distinct->samples;
    ++dev.fence;dev.completedFence=dev.fence-1;
    TileScratchAcquireStats exact;
    const auto* cached=pool.acquire(dev,loGrid,edge,&exact);
    AIVERSE_TEST_CHECK(cached&&cached->samples==distinctSamples&&exact.exactReuses==1&&exact.reusedTextures==7&&exact.reusedBuffers==3);
    TileScratchAcquireStats retry;
    const auto* repaired=pool.acquire(dev,loGrid,edge,&retry);
    AIVERSE_TEST_CHECK(repaired&&repaired->samples!=distinctSamples&&retry.retargets==1&&retry.createdTextures==7&&retry.reusedBuffers==3);
    AIVERSE_TEST_CHECK(pool.shutdown(dev)&&dev.textures.empty()&&dev.buffers.empty());
}

class SelectedReplayDevice final:public RecordingDevice {
public:
    bool single=true,multi=true,allowGpuDraw=true;
    gfx::BufferHandle vb{},ib{};
    struct Call {int kind;uint64_t a,b,c;int64_t d;};
    std::vector<Call> calls;
    bool checkedAllowed=true;
    bool supportsGpuAuthoredIndirectDraw()const override{return single;}
    bool supportsMultiDrawIndirect()const override{return multi;}
    void setVertexBuffer(gfx::BufferHandle h,size_t=0)override{vb=h;}
    void setIndexBuffer(gfx::BufferHandle h,size_t=0)override{ib=h;}
    void drawIndexed(uint32_t n,uint32_t first=0,int32_t base=0,uint32_t instances=1)override{
        AIVERSE_TEST_CHECK(vb.valid()&&ib.valid());calls.push_back({0,n,first,instances,base});
    }
    void drawIndexedCanonical(uint32_t n,uint32_t first,int32_t base,uint32_t instances)override{
        AIVERSE_TEST_CHECK(vb.valid()&&ib.valid());calls.push_back({1,n,first,instances,base});
    }
    bool drawIndexedChecked(uint32_t n,uint32_t first,int32_t base,uint32_t instances,bool canonical)override{
        if(!checkedAllowed)return false;
        if(canonical)drawIndexedCanonical(n,first,base,instances);else drawIndexed(n,first,base,instances);
        return true;
    }
    bool drawIndexedGpuIndirect(gfx::BufferHandle b,size_t offset)override{
        calls.push_back({2,b.id,offset,1,0});return allowGpuDraw;
    }
    bool drawIndexedIndirect(gfx::BufferHandle b,size_t offset,uint32_t n,uint32_t stride)override{
        calls.push_back({3,b.id,offset,n,stride});return allowGpuDraw;
    }
};
void recordingSelectedCommands(gfx::Backend backend){
    SelectedReplayDevice dev;dev.meta.backend=backend;
    gfx::BufferDesc d;d.type=gfx::BufferType::Indirect;d.size=400;
    const auto args=dev.createBuffer(d);
    SelectedOpaqueCommands ledger;
    AIVERSE_TEST_CHECK(!ledger.active()&&!ledger.seal());
    AIVERSE_TEST_CHECK(!ledger.begin(0)&&!ledger.begin(maxSelectedOpaqueCommands+1));
    AIVERSE_TEST_CHECK(selectedOpaqueOwner(false,0)==1&&selectedOpaqueOwner(true,0)==0x80000001u);
    AIVERSE_TEST_CHECK(selectedOpaqueOwner(false,0x7fffffffu)==0);
    SelectedOpaqueCommand a;
    a.sourceSlot=2;a.owner=selectedOpaqueOwner(false,2);
    a.pipeline={10};a.vertex={11};a.index={12};
    a.cpu={6,2,12,-3,7};a.instanceOrdinal=1;a.macroMode=4;
    auto b=a;b.cpu.firstIndex=42; // another CPU STRATA run: same source owner
    auto m=a;m.kind=SelectedOpaqueKind::CpuMdi;m.sourceSlot=3;m.owner=selectedOpaqueOwner(false,3);
    auto g=a;g.kind=SelectedOpaqueKind::GpuIndirect;g.gpuArguments=args;g.gpuOffset=20;g.gpuDrawCount=1;g.gpuStride=20;
    auto s=g;s.kind=SelectedOpaqueKind::StrataIndirect;s.gpuOffset=40;s.gpuDrawCount=4;
    AIVERSE_TEST_CHECK(ledger.begin(5)&&ledger.append(a)&&ledger.append(b)&&ledger.append(m)&&ledger.append(g)&&ledger.append(s));
    AIVERSE_TEST_CHECK(ledger.seal()&&ledger.complete()&&!ledger.active()&&ledger.commands()[0].owner==ledger.commands()[1].owner);
    AIVERSE_TEST_CHECK(!ledger.append(a)&&!ledger.seal());
    uint64_t cost=0;AIVERSE_TEST_CHECK(selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==8);
    unsigned bound=0;
    const auto bind=[&](gfx::Device&,const SelectedOpaqueCommand& cmd){
        AIVERSE_TEST_CHECK(&cmd==&ledger.commands()[bound]);++bound;return true;
    };
    SelectedOpaqueReplayBudget shortBudget{7};
    AIVERSE_TEST_CHECK(!replaySelectedOpaqueCommands(dev,ledger.commands(),shortBudget,bind)&&!bound&&dev.calls.empty()&&shortBudget.remainingDraws==7);
    SelectedOpaqueReplayBudget budget{8};
    AIVERSE_TEST_CHECK(replaySelectedOpaqueCommands(dev,ledger.commands(),budget,bind)&&!budget.remainingDraws&&bound==5&&dev.calls.size()==5);
    AIVERSE_TEST_CHECK(dev.calls[0].kind==0&&dev.calls[0].a==6&&dev.calls[0].b==12&&dev.calls[0].c==1&&dev.calls[0].d==-3);
    AIVERSE_TEST_CHECK(dev.calls[1].b==42&&dev.calls[2].kind==1&&dev.calls[2].c==1);
    AIVERSE_TEST_CHECK(dev.calls[3].kind==2&&dev.calls[3].b==20&&dev.calls[4].kind==3&&dev.calls[4].b==40&&dev.calls[4].c==4);
    dev.calls.clear();dev.checkedAllowed=false;SelectedOpaqueReplayBudget checkedFailure{8,true};
    AIVERSE_TEST_CHECK(!replaySelectedOpaqueCommands(dev,ledger.commands(),checkedFailure,[](auto&,auto&){return true;}));
    AIVERSE_TEST_CHECK(checkedFailure.remainingDraws==7&&dev.calls.empty());
    dev.checkedAllowed=true;SelectedOpaqueReplayBudget checkedSuccess{8,true};
    AIVERSE_TEST_CHECK(replaySelectedOpaqueCommands(dev,ledger.commands(),checkedSuccess,[](auto&,auto&){return true;}));
    AIVERSE_TEST_CHECK(!checkedSuccess.remainingDraws&&dev.calls.size()==5);
    AIVERSE_TEST_CHECK(ledger.begin(1)&&ledger.append(a)&&!ledger.append(b)&&!ledger.seal());
    AIVERSE_TEST_CHECK(ledger.blockers()&uint32_t(SelectedOpaqueBlocker::Truncated));
    AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(a));ledger.block(SelectedOpaqueBlocker::CustomOpaque);AIVERSE_TEST_CHECK(!ledger.seal());
    AIVERSE_TEST_CHECK(ledger.begin());auto invalid=a;invalid.owner=0;AIVERSE_TEST_CHECK(!ledger.append(invalid)&&!ledger.seal());
    auto icb=a;icb.kind=SelectedOpaqueKind::GpuIcb;icb.icbToken=9;icb.macroMode=0;
    AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(icb)&&ledger.seal());
    cost=17;AIVERSE_TEST_CHECK(!selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==17);
    // ICB token alone is insufficient. Only the exact original generated
    // slot may be replayed, after both possible CPU-authored LOD ranges
    // pass the source command guard.
    gfx::BufferDesc vbDesc;vbDesc.type=gfx::BufferType::Vertex;vbDesc.size=6000;
    gfx::BufferDesc ibDesc;ibDesc.type=gfx::BufferType::Index;ibDesc.size=1200;
    icb.vertex=dev.createBuffer(vbDesc);icb.index=dev.createBuffer(ibDesc);
    const std::array<gfx::DrawIndexedIndirectCommand,2> lods{{{30,1,6,0,0},{12,1,36,3,0}}};
    auto badLods=lods;badLods[1].instanceCount=2;
    AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,icb,args,3,badLods,60)&&!icb.icbSourceReplay);
    badLods=lods;badLods[1].firstIndex=300;
    AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,icb,args,3,badLods,60));
    AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,icb,args,20,lods,60));
    if(backend==gfx::Backend::Metal){
        for(uint8_t mode=1;mode<=4;++mode){
            auto fused=icb;fused.macroMode=mode;
            const std::span<const gfx::DrawIndexedIndirectCommand> fixed(lods.data(),1);
            AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,fused,args,3,fixed,60));
            AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,fused,args,3,lods,60,true));
            AIVERSE_TEST_CHECK(attachIcbSourceReplay(dev,fused,args,3,fixed,60,true));
            AIVERSE_TEST_CHECK(validSelectedOpaqueCommand(fused)&&fused.macroMode==mode&&fused.icbSourceReplay);
            AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(fused)&&ledger.seal());
            AIVERSE_TEST_CHECK(selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==1);
        }
        AIVERSE_TEST_CHECK(attachIcbSourceReplay(dev,icb,args,3,lods,60));
        AIVERSE_TEST_CHECK(icb.icbSourceReplay&&icb.gpuOffset==60&&icb.gpuDrawCount==1&&icb.icbToken==9);
        AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(icb)&&ledger.seal());
        AIVERSE_TEST_CHECK(selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==1);
        dev.calls.clear();SelectedOpaqueReplayBudget icbBudget{1,true};
        AIVERSE_TEST_CHECK(replaySelectedOpaqueCommands(dev,ledger.commands(),icbBudget,[](auto&,auto&){return true;}));
        AIVERSE_TEST_CHECK(!icbBudget.remainingDraws&&dev.calls.size()==1&&dev.calls[0].kind==2&&dev.calls[0].b==60);
    }else AIVERSE_TEST_CHECK(!attachIcbSourceReplay(dev,icb,args,3,lods,60));
    dev.destroyBuffer(icb.vertex);dev.destroyBuffer(icb.index);
    s.gpuOffset=380;AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(s)&&ledger.seal());
    AIVERSE_TEST_CHECK(!selectedOpaqueReplayCost(dev,ledger.commands(),cost));
    s.gpuOffset=320;AIVERSE_TEST_CHECK(ledger.begin()&&ledger.append(s)&&ledger.seal());
    AIVERSE_TEST_CHECK(selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==4);
    dev.multi=false;AIVERSE_TEST_CHECK(!selectedOpaqueReplayCost(dev,ledger.commands(),cost));dev.multi=true;
    dev.calls.clear();SelectedOpaqueReplayBudget failed{8};
    AIVERSE_TEST_CHECK(!replaySelectedOpaqueCommands(dev,ledger.commands(),failed,[](auto&,auto&){return false;}));
    AIVERSE_TEST_CHECK(failed.remainingDraws==4&&dev.calls.empty());
    dev.allowGpuDraw=false;
    AIVERSE_TEST_CHECK(!replaySelectedOpaqueCommands(dev,ledger.commands(),failed,[](auto&,auto&){return true;}));
    AIVERSE_TEST_CHECK(!failed.remainingDraws&&dev.calls.size()==1);
    dev.allowGpuDraw=true;dev.calls.clear();
    auto custom=a;
    custom.kind=SelectedOpaqueKind::CustomOpaque;custom.sourceSlot=2;
    custom.owner=selectedCustomOpaqueOwner(2);custom.cpu={12,1,24,0,0};
    custom.instanceOrdinal=0;custom.macroMode=0;custom.customOrdinal=0;
    auto custom2=custom;custom2.customOrdinal=1;custom2.cpu.firstIndex=60;
    AIVERSE_TEST_CHECK(selectedCustomOpaqueOwner(0)==0x40000001u&&
           selectedCustomOpaqueOwner(0x3fffffffu)==0&&selectedOpaqueOwner(false,0x3fffffffu)==0);
    AIVERSE_TEST_CHECK(custom.owner!=a.owner&&custom.owner!=selectedOpaqueOwner(true,2));
    AIVERSE_TEST_CHECK(ledger.begin(3)&&ledger.append(custom)&&ledger.append(custom2)&&ledger.append(a)&&ledger.seal());
    AIVERSE_TEST_CHECK(ledger.commands()[0].owner==ledger.commands()[1].owner&&
           selectedOpaqueReplayCost(dev,ledger.commands(),cost)&&cost==3);
    SelectedOpaqueReplayBudget customBudget{3};
    AIVERSE_TEST_CHECK(replaySelectedOpaqueCommands(dev,ledger.commands(),customBudget,[](auto&,auto&){return true;}));
    AIVERSE_TEST_CHECK(customBudget.remainingDraws==0&&dev.calls.size()==3&&
           dev.calls[0].b==24&&dev.calls[1].b==60&&dev.calls[2].b==12);
    auto wrong=custom;wrong.owner=a.owner;
    AIVERSE_TEST_CHECK(ledger.begin()&&!ledger.append(wrong)&&!ledger.seal());
    wrong=custom;wrong.customOrdinal=maxSelectedOpaqueCommands;
    AIVERSE_TEST_CHECK(ledger.begin()&&!ledger.append(wrong)&&!ledger.seal());
    wrong=custom;wrong.macroMode=2;
    AIVERSE_TEST_CHECK(ledger.begin()&&!ledger.append(wrong)&&!ledger.seal());
    wrong=custom;wrong.cpu.instanceCount=2;
    AIVERSE_TEST_CHECK(ledger.begin()&&!ledger.append(wrong)&&!ledger.seal());
    dev.destroyBuffer(args);
}
} // namespace

int main(){
    ScreenConfig config;config.width=5;config.height=3;config.detail=DetailLevel::Macro1;
    ScreenGrid grid;AIVERSE_TEST_CHECK(makeScreenGrid(config,grid)&&grid.sampleCount==6);
    GpuScreenParams params;AIVERSE_TEST_CHECK(makeGpuScreenParams(grid,mat4::identity(),4,2,params));
    VisibleSurfaceSample surface;
    surface.position={0,0,.25f};surface.depth01=.25;
    surface.dPositionDx={.01f,0,0};surface.dPositionDy={0,.02f,0};
    surface.uv={.2f,.3f};
    GpuScreenSurface in;
    AIVERSE_TEST_CHECK(packGpuScreenSurface(surface,{0,.6f,.8f},.125f,DetailLevel::Macro3,in));
    GpuScreenPoint point;
    AIVERSE_TEST_CHECK(evaluateGpuScreenPoint(params,1,in,point));
    AIVERSE_TEST_CHECK(near(point.positionDepth[2],.375f)&&near(point.positionDepth[3],.375f));
    AIVERSE_TEST_CHECK(near(point.normalDetail[1],.6f)&&near(point.normalDetail[2],.8f)&&point.normalDetail[3]==1);
    AIVERSE_TEST_CHECK(near(point.halfAxisX[0],.005f)&&near(point.halfAxisY[1],.01f));
    AIVERSE_TEST_CHECK(near(point.uvBaseDepth[0],.2f)&&near(point.uvBaseDepth[2],.25f));
    AIVERSE_TEST_CHECK(!evaluateGpuScreenPoint(params,2,in,point)&&point.normalDetail[3]==1);
    AIVERSE_TEST_CHECK(evaluateGpuScreenPoint(params,0,GpuScreenSurface{},point)&&point.normalDetail[3]==0);
    auto invalid=in;invalid.normalHeight[3]=11;
    AIVERSE_TEST_CHECK(evaluateGpuScreenPoint(params,0,invalid,point)&&point.normalDetail[3]==0);
    invalid=in;invalid.positionDepth[0]=2;
    AIVERSE_TEST_CHECK(evaluateGpuScreenPoint(params,0,invalid,point)&&point.normalDetail[3]==0);
    AIVERSE_TEST_CHECK(!packGpuScreenSurface(surface,{0,0,-1},0,DetailLevel::Macro3,in));

    config={};config.width=config.height=maxScreenDimension;
    config.samplesPerAxis=4;config.sampleBudget=maxScreenSamples;
    AIVERSE_TEST_CHECK(makeScreenGrid(config,grid)&&grid.sampleCount==4294967296ULL);
    AIVERSE_TEST_CHECK(makeGpuScreenParams(grid,mat4::identity(),grid.sampleCount-1,1,params));
    AIVERSE_TEST_CHECK(params.firstSample==std::numeric_limits<uint32_t>::max());
    AIVERSE_TEST_CHECK(!makeGpuScreenParams(grid,mat4::identity(),grid.sampleCount-1,2,params));
    AIVERSE_TEST_CHECK(!makeGpuScreenParams(grid,mat4::identity(),0,maxGpuScreenBatchSamples+1,params));

    GpuScreenResolveParams resolve;
    const uint64_t pixelCount=uint64_t(grid.width)*grid.height;
    AIVERSE_TEST_CHECK(makeGpuScreenResolveParams(grid,pixelCount-1,1,resolve)&&resolve.samplesPerPixel==16);
    AIVERSE_TEST_CHECK(!makeGpuScreenResolveParams(grid,pixelCount-1,2,resolve)&&resolve.pixelCount==1);
    AIVERSE_TEST_CHECK(makeGpuScreenResolveParams(grid,0,maxGpuScreenBatchSamples/16,resolve));
    AIVERSE_TEST_CHECK(!makeGpuScreenResolveParams(grid,0,maxGpuScreenBatchSamples/16+1,resolve));
    config={};config.width=5;config.height=3;config.detail=DetailLevel::Macro1;
    AIVERSE_TEST_CHECK(makeScreenGrid(config,grid)&&!makeGpuScreenResolveParams(grid,0,1,resolve));
    recording(gfx::Backend::Metal);recording(gfx::Backend::Vulkan);
    recordingResolve(gfx::Backend::Metal);recordingResolve(gfx::Backend::Vulkan);
    recordingTileResolve(gfx::Backend::Metal);recordingTileResolve(gfx::Backend::Vulkan);
    recordingReplay(gfx::Backend::Metal);recordingReplay(gfx::Backend::Vulkan);
    recordingScratchPool(gfx::Backend::Metal);recordingScratchPool(gfx::Backend::Vulkan);
    recordingScratchReuse(gfx::Backend::Metal);recordingScratchReuse(gfx::Backend::Vulkan);
    recordingSelectedCommands(gfx::Backend::Metal);recordingSelectedCommands(gfx::Backend::Vulkan);
    return 0;
}
