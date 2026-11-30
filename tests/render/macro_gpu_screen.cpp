#ifdef NDEBUG
#undef NDEBUG
#endif
// CPU oracle and recording RHI. This test never executes the GPU shaders.
#include "engine/render/MacroGpuScreen.h"
#include <cassert>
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

class RecordingDevice final:public gfx::Device {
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
        assert(d.vulkanLayout==gfx::VulkanComputeLayout::BufferPushConstants);
        assert(meta.backend==gfx::Backend::Metal?(d.msl&&!d.glsl):(!d.msl&&d.glsl));
        ++created;return {next++};
    }
    void destroyCompute(gfx::ComputeHandle h)override{assert(h.valid()&&!open);++destroyed;}
    bool beginCompute(gfx::ComputeHandle h)override{
        assert(h.valid()&&!open);++begun;if(!allowBegin)return false;
        open=true;return true;
    }
    void setComputeBuffer(int slot,gfx::BufferHandle h)override{
        assert(open&&slot>=0&&slot<2&&buffers.count(h.id));bindings[slot]=h;
    }
    void setComputeUniforms(const void* bytes,size_t size)override{
        assert(open&&(size==sizeof(params)||size==sizeof(resolveParams)));
        resolving=size==sizeof(resolveParams);
        if(resolving)std::memcpy(&resolveParams,bytes,size);else std::memcpy(&params,bytes,size);
    }
    bool dispatchChecked(uint32_t x,uint32_t y=1)override{
        assert(open&&x==(resolving?resolveParams.pixelCount:params.count)&&y==1&&bindings[0].valid()&&bindings[1].valid());
        ++dispatches;return allowDispatch;
    }
    void endCompute()override{assert(open);open=false;++ended;}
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
    void draw(uint32_t,uint32_t=0)override{assert(false);}
    void drawIndexed(uint32_t,uint32_t=0,int32_t=0,uint32_t=1)override{assert(false);}
};

void recording(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;
    assert(evaluator.init(dev,life.lease())&&evaluator.init(dev,life.lease()));
    assert(dev.created==1);
    ScreenConfig config;config.width=3840;config.height=2160;
    ScreenGrid grid;assert(makeScreenGrid(config,grid));
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=4*sizeof(GpuScreenSurface);const auto src=dev.createBuffer(desc);
    desc.size=4*sizeof(GpuScreenPoint);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{8,3};
    GpuScreenSubmission submitted;
    const auto first=grid.sampleCount-4;
    assert(evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,dst,budget,submitted));
    assert(submitted.valid()&&submitted.firstSample==first&&submitted.fence==17&&submitted.points==dst);
    assert(budget.remainingSamples==4&&budget.remainingDispatches==2);
    assert(dev.params.firstSample==first&&dev.params.count==4&&dev.ended==1);
    assert(!evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,src,budget,submitted));
    assert(!evaluator.dispatch(dev,grid,mat4::identity(),first,5,src,dst,budget,submitted));
    dev.fence=0;
    assert(!evaluator.dispatch(dev,grid,mat4::identity(),first,4,src,dst,budget,submitted));
    dev.fence=18;dev.allowBegin=false;
    assert(!evaluator.dispatch(dev,grid,mat4::identity(),first,1,src,dst,budget,submitted));
    assert(budget.remainingSamples==3&&budget.remainingDispatches==1&&dev.ended==1);
    dev.allowBegin=true;dev.allowDispatch=false;
    assert(!evaluator.dispatch(dev,grid,mat4::identity(),first,3,src,dst,budget,submitted));
    assert(budget.remainingSamples==0&&budget.remainingDispatches==0&&dev.ended==2);
    assert(submitted.fence==17); // no failed publication
    dev.allowIdle=false;assert(!evaluator.shutdown(dev)&&dev.destroyed==0);
    dev.allowIdle=true;assert(evaluator.shutdown(dev)&&dev.destroyed==1);
    assert(dev.buffers.size()==2); // borrowed buffers were not destroyed
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
void recordingResolve(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;
    assert(evaluator.initResolve(dev,life.lease())&&evaluator.initResolve(dev,life.lease()));
    assert(evaluator.init(dev,life.lease())&&dev.created==2);
    RenderDeviceLifetime wrongEpoch(dev);
    assert(!evaluator.initResolve(dev,wrongEpoch.lease())&&!evaluator.init(dev,wrongEpoch.lease()));
    ScreenConfig config;config.width=5;config.height=3;
    ScreenGrid grid;assert(makeScreenGrid(config,grid));
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=8*sizeof(ScreenResolveSample);const auto src=dev.createBuffer(desc);
    desc.size=2*sizeof(ScreenResolvedPixel);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{16,3};GpuScreenResolveSubmission submitted;
    assert(evaluator.dispatchResolve(dev,grid,13,2,src,dst,budget,submitted));
    assert(submitted.valid()&&submitted.firstPixel==13&&submitted.pixelCount==2&&submitted.samplesPerPixel==4);
    assert(submitted.pixels==dst&&submitted.fence==17&&budget.remainingSamples==8&&budget.remainingDispatches==2);
    assert(dev.resolving&&dev.resolveParams.firstPixel==13&&dev.resolveParams.pixelCount==2&&dev.ended==1);
    assert(!evaluator.dispatchResolve(dev,grid,14,2,src,dst,budget,submitted));
    assert(!evaluator.dispatchResolve(dev,grid,0,2,src,src,budget,submitted));
    assert(!evaluator.dispatchResolve(dev,grid,0,3,src,dst,budget,submitted));
    GpuScreenBudget insufficient{3,1};
    assert(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,insufficient,submitted));
    dev.fence=0;assert(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    assert(budget.remainingSamples==8&&budget.remainingDispatches==2);
    dev.fence=18;dev.allowBegin=false;
    assert(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    assert(budget.remainingSamples==4&&budget.remainingDispatches==1&&dev.ended==1);
    dev.allowBegin=true;dev.allowDispatch=false;
    assert(!evaluator.dispatchResolve(dev,grid,0,1,src,dst,budget,submitted));
    assert(!budget.remainingSamples&&!budget.remainingDispatches&&dev.ended==2&&submitted.fence==17);
    dev.allowIdle=false;assert(!evaluator.shutdown(dev)&&dev.destroyed==0);
    dev.allowIdle=true;assert(evaluator.shutdown(dev)&&dev.destroyed==2);
    assert(dev.buffers.size()==2);
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
void recordingTileResolve(gfx::Backend backend){
    RecordingDevice dev;dev.meta.backend=backend;
    RenderDeviceLifetime life(dev);
    GpuScreenEvaluator evaluator;assert(evaluator.initResolve(dev,life.lease()));
    ScreenGrid grid;assert(makeTileScreenGrid(65,67,4,true,grid));
    ScreenTile tile;assert(makeScreenTile(65,67,8,4,tile));
    GpuScreenResolveParams params;
    assert(makeGpuScreenTileResolveParams(grid,tile,params));
    assert(params.firstPixel==4224&&params.pixelCount==3&&params.samplesPerPixel==16&&
           params.rowPixels==1&&params.viewportWidth==65&&params.viewportHeight==67);
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=48*sizeof(ScreenResolveSample);const auto src=dev.createBuffer(desc);
    desc.size=3*sizeof(ScreenResolvedPixel);const auto dst=dev.createBuffer(desc);
    GpuScreenBudget budget{48,1};GpuScreenResolveSubmission submitted;
    auto wrong=tile;wrong.width=2;
    assert(!evaluator.dispatchResolveTile(dev,grid,wrong,src,dst,budget,submitted));
    wrong=tile;wrong.samplesPerAxis=2;
    assert(!evaluator.dispatchResolveTile(dev,grid,wrong,src,dst,budget,submitted));
    assert(!evaluator.dispatchResolveTile(dev,grid,tile,src,src,budget,submitted));
    GpuScreenBudget shortBudget{47,1};
    assert(!evaluator.dispatchResolveTile(dev,grid,tile,src,dst,shortBudget,submitted));
    assert(!submitted.valid()&&budget.remainingSamples==48&&budget.remainingDispatches==1);
    assert(evaluator.dispatchResolveTile(dev,grid,tile,src,dst,budget,submitted));
    assert(submitted.valid()&&submitted.firstPixel==4224&&submitted.pixelCount==3&&
           submitted.rowPixels==1&&submitted.viewportWidth==65&&submitted.samplesPerPixel==16);
    assert(dev.resolveParams.rowPixels==1&&dev.resolveParams.viewportHeight==67);
    assert(!budget.remainingSamples&&!budget.remainingDispatches);
    assert(!evaluator.dispatchResolveTile(dev,grid,tile,src,dst,budget,submitted));
    assert(evaluator.shutdown(dev)&&dev.destroyed==1&&dev.buffers.size()==2);
    dev.destroyBuffer(src);dev.destroyBuffer(dst);
}
} // namespace

int main(){
    ScreenConfig config;config.width=5;config.height=3;config.detail=DetailLevel::Macro1;
    ScreenGrid grid;assert(makeScreenGrid(config,grid)&&grid.sampleCount==6);
    GpuScreenParams params;assert(makeGpuScreenParams(grid,mat4::identity(),4,2,params));
    VisibleSurfaceSample surface;
    surface.position={0,0,.25f};surface.depth01=.25;
    surface.dPositionDx={.01f,0,0};surface.dPositionDy={0,.02f,0};
    surface.uv={.2f,.3f};
    GpuScreenSurface in;
    assert(packGpuScreenSurface(surface,{0,.6f,.8f},.125f,DetailLevel::Macro3,in));
    GpuScreenPoint point;
    assert(evaluateGpuScreenPoint(params,1,in,point));
    assert(near(point.positionDepth[2],.375f)&&near(point.positionDepth[3],.375f));
    assert(near(point.normalDetail[1],.6f)&&near(point.normalDetail[2],.8f)&&point.normalDetail[3]==1);
    assert(near(point.halfAxisX[0],.005f)&&near(point.halfAxisY[1],.01f));
    assert(near(point.uvBaseDepth[0],.2f)&&near(point.uvBaseDepth[2],.25f));
    assert(!evaluateGpuScreenPoint(params,2,in,point)&&point.normalDetail[3]==1);
    assert(evaluateGpuScreenPoint(params,0,GpuScreenSurface{},point)&&point.normalDetail[3]==0);
    auto invalid=in;invalid.normalHeight[3]=11;
    assert(evaluateGpuScreenPoint(params,0,invalid,point)&&point.normalDetail[3]==0);
    invalid=in;invalid.positionDepth[0]=2;
    assert(evaluateGpuScreenPoint(params,0,invalid,point)&&point.normalDetail[3]==0);
    assert(!packGpuScreenSurface(surface,{0,0,-1},0,DetailLevel::Macro3,in));

    config={};config.width=config.height=maxScreenDimension;
    config.samplesPerAxis=4;config.sampleBudget=maxScreenSamples;
    assert(makeScreenGrid(config,grid)&&grid.sampleCount==4294967296ULL);
    assert(makeGpuScreenParams(grid,mat4::identity(),grid.sampleCount-1,1,params));
    assert(params.firstSample==std::numeric_limits<uint32_t>::max());
    assert(!makeGpuScreenParams(grid,mat4::identity(),grid.sampleCount-1,2,params));
    assert(!makeGpuScreenParams(grid,mat4::identity(),0,maxGpuScreenBatchSamples+1,params));

    GpuScreenResolveParams resolve;
    const uint64_t pixelCount=uint64_t(grid.width)*grid.height;
    assert(makeGpuScreenResolveParams(grid,pixelCount-1,1,resolve)&&resolve.samplesPerPixel==16);
    assert(!makeGpuScreenResolveParams(grid,pixelCount-1,2,resolve)&&resolve.pixelCount==1);
    assert(makeGpuScreenResolveParams(grid,0,maxGpuScreenBatchSamples/16,resolve));
    assert(!makeGpuScreenResolveParams(grid,0,maxGpuScreenBatchSamples/16+1,resolve));
    config={};config.width=5;config.height=3;config.detail=DetailLevel::Macro1;
    assert(makeScreenGrid(config,grid)&&!makeGpuScreenResolveParams(grid,0,1,resolve));
    recording(gfx::Backend::Metal);recording(gfx::Backend::Vulkan);
    recordingResolve(gfx::Backend::Metal);recordingResolve(gfx::Backend::Vulkan);
    recordingTileResolve(gfx::Backend::Metal);recordingTileResolve(gfx::Backend::Vulkan);
    return 0;
}
