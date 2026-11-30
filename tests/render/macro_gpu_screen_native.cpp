// Opt-in actual GPU parity. No mock device, no production CPU readback.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/MacroGpuScreen.h"
#if defined(AIVERSE_MACRO_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <thread>
#include <utility>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::macro;

namespace {

bool equalRow(const float* a,const float* b) {
    for(unsigned i=0;i<4;++i)
        if(!std::isfinite(a[i])||!std::isfinite(b[i])||
           std::abs(a[i]-b[i])>2e-5f*std::max(1.f,std::abs(b[i])))return false;
    return true;
}
bool equalPoint(const GpuScreenPoint& a,const GpuScreenPoint& b) {
    return a.normalDetail[3]==b.normalDetail[3]&&
           equalRow(a.positionDepth,b.positionDepth)&&equalRow(a.normalDetail,b.normalDetail)&&
           equalRow(a.halfAxisX,b.halfAxisX)&&equalRow(a.halfAxisY,b.halfAxisY)&&
           equalRow(a.uvBaseDepth,b.uvBaseDepth);
}
void runBatch(gfx::Device& dev,GpuScreenEvaluator& evaluator,
              ScreenConfig config,uint32_t count,const char* label) {
    config.clipDepthZeroToOne=dev.info().clipDepthZeroToOne;
    ScreenGrid grid;
    assert(makeScreenGrid(config,grid)&&grid.sampleCount>=count);
    const auto first=grid.sampleCount-count;
    const auto matrix=mat4::identity();
    GpuScreenParams params;
    assert(makeGpuScreenParams(grid,matrix,first,count,params));
    std::vector<GpuScreenSurface> input(count);
    std::vector<GpuScreenPoint> expected(count);
    for(uint32_t i=0;i<count;++i){
        VisibleSurfaceSample s;
        s.position={.02f*float(i),0,.25f};
        s.depth01=config.clipDepthZeroToOne?.25:.625;
        s.dPositionDx={.001f,0,0};
        s.dPositionDy={0,.002f,0};
        s.uv={.01f*float(i),.3f};
        s.bitangent={0,i%2?-1.f:1.f,0};
        assert(packGpuScreenSurface(s,{0,.6f,.8f},.005f*float(i%3),
                 static_cast<DetailLevel>(1+i%3),input[i]));
    }
    // Hidden site, malformed tangent frame, out-of-frustum centre.
    if(count>=4){
        input[0]={};
        input[1].tangentSign[0]=.5f;
        input[2].positionDepth[0]=2.f;
    }
    for(uint32_t i=0;i<count;++i)
        assert(evaluateGpuScreenPoint(params,i,input[i],expected[i]));
    gfx::BufferDesc desc;
    desc.type=gfx::BufferType::Storage;desc.size=input.size()*sizeof(input[0]);
    desc.data=input.data();desc.label="MACRO parity surfaces";
    const auto surfaces=dev.createBuffer(desc);assert(surfaces.valid());
    desc.size=expected.size()*sizeof(expected[0]);desc.data=nullptr;desc.label="MACRO parity points";
    const auto points=dev.createBuffer(desc);assert(points.valid());

    GpuScreenBudget budget{count,1};
    GpuScreenSubmission submitted;
    bool ready=false;
    std::vector<uint8_t> result;
    dev.beginFrame(16,16);
    if(!evaluator.dispatch(dev,grid,matrix,first,count,surfaces,points,budget,submitted)){
        std::fprintf(stderr,"[macro-gpu] dispatch rejected: %s\n",dev.lastError().c_str());
        assert(false);
    }
    assert(submitted.valid()&&submitted.firstSample==first&&submitted.count==count);
    assert(budget.remainingSamples==0&&budget.remainingDispatches==0);
    assert(dev.readBufferAsync(points,desc.size,[&](std::vector<uint8_t> bytes){
        result=std::move(bytes);ready=true;
    }));
    dev.endFrame();
    for(unsigned frame=0;frame<120&&!ready;++frame){
        dev.beginFrame(16,16);dev.endFrame();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    assert(ready&&result.size()==desc.size&&dev.gpuHealthy());
    for(uint32_t i=0;i<count;++i){
        GpuScreenPoint actual{};
        std::memcpy(&actual,result.data()+size_t(i)*sizeof(actual),sizeof(actual));
        if(!equalPoint(actual,expected[i])){
            std::fprintf(stderr,"[macro-gpu] %s mismatch at %u\n",label,i);
            assert(false);
        }
    }
    assert(dev.waitForResourceIdle());
    dev.destroyBuffer(surfaces);dev.destroyBuffer(points);
    std::printf("[macro-gpu] PASS %s: %u records from %llu logical sites\n",
        label,count,static_cast<unsigned long long>(grid.sampleCount));
}

void runResolveBatch(gfx::Device& dev,GpuScreenEvaluator& evaluator,uint32_t rate,
                     uint32_t tileId=UINT32_MAX){
    const bool tiled=tileId!=UINT32_MAX;
    ScreenConfig config;config.width=tiled?65:13;config.height=tiled?67:7;config.samplesPerAxis=rate;
    ScreenGrid grid;assert(makeScreenGrid(config,grid));
    ScreenTile tile;
    if(tiled)assert(makeScreenTile(grid.width,grid.height,tileId,rate,tile));
    const uint32_t pixels=tiled?uint32_t(tile.pixelCount()):67;
    const uint32_t n=rate*rate;
    const uint64_t first=tiled?uint64_t(tile.y)*grid.width+tile.x:uint64_t(grid.width)*grid.height-pixels;
    std::vector<ScreenResolveSample> input(size_t(pixels)*n);
    std::vector<ScreenResolvedPixel> expected(pixels);
    for(uint32_t p=0;p<pixels;++p)for(uint32_t i=0;i<n;++i){
        auto& s=input[size_t(p)*n+i];
        uint64_t id=0;assert(tiled?screenTileSampleId(grid,tile,p,i,id):screenPixelSampleId(grid,first+p,i,id));
        s.sites[0]=s.sites[1]=uint32_t(id);
        s.sites[2]=resolveSiteStamped|resolveSiteBaseEligible;
        s.depths[0]=.6f;s.depths[1]=.4f;s.depths[2]=s.depths[3]=1.f;
        s.baseColor[0]=2.f;s.baseColor[3]=1.f;s.candidateColor[1]=4.f;s.candidateColor[3]=1.f;
        s.owners[0]=s.owners[2]=42;s.owners[1]=s.owners[3]=9;
        if((p+i)%5==0)s.owners[3]=10; // stale
        if((p+i)%7==0)s.depths[1]=.8f; // occluded
        if((p+i)%11==0){s.owners[0]=s.owners[1]=0;s.depths[0]=1.f;s.baseColor[0]=0.f;s.sites[2]=resolveSiteStamped;}
        if((p+i)%13==0)s.sites[1]^=1u; // wrong candidate ray
        if((p+i)%17==0)s.sites[2]&=~resolveSiteBaseEligible;
        if(p==pixels-2&&i==0)s.sites[0]^=1u; // wrong base ray
        if(p==pixels-1&&i==n-1)s.depths[2]=0.f; // incomplete pixel
    }
    for(uint32_t p=0;p<pixels;++p){
        const std::span<const ScreenResolveSample> group(input.data()+size_t(p)*n,n);
        const bool ok=tiled?resolveScreenTilePixelAt(grid,tile,p,group,expected[p]):
                            resolveScreenPixelAt(grid,first+p,group,expected[p]);
        assert(ok==(p<pixels-2));
    }
    gfx::BufferDesc desc;desc.type=gfx::BufferType::Storage;
    desc.size=input.size()*sizeof(input[0]);desc.data=input.data();desc.label="MACRO resolve parity samples";
    const auto src=dev.createBuffer(desc);assert(src.valid());
    desc.size=expected.size()*sizeof(expected[0]);desc.data=nullptr;desc.label="MACRO resolve parity pixels";
    const auto dst=dev.createBuffer(desc);assert(dst.valid());
    GpuScreenBudget budget{uint64_t(pixels)*n,1};GpuScreenResolveSubmission submitted;
    bool ready=false;std::vector<uint8_t> result;
    dev.beginFrame(16,16);
    assert(tiled?evaluator.dispatchResolveTile(dev,grid,tile,src,dst,budget,submitted):
                 evaluator.dispatchResolve(dev,grid,first,pixels,src,dst,budget,submitted));
    assert(submitted.valid()&&submitted.firstPixel==first&&submitted.samplesPerPixel==n&&
           submitted.rowPixels==(tiled?tile.width:0));
    assert(!budget.remainingSamples&&!budget.remainingDispatches);
    assert(dev.readBufferAsync(dst,desc.size,[&](std::vector<uint8_t> bytes){result=std::move(bytes);ready=true;}));
    dev.endFrame();
    for(unsigned frame=0;frame<120&&!ready;++frame){
        dev.beginFrame(16,16);dev.endFrame();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    assert(ready&&result.size()==desc.size&&dev.gpuHealthy());
    for(uint32_t p=0;p<pixels;++p){
        ScreenResolvedPixel actual;
        std::memcpy(&actual,result.data()+size_t(p)*sizeof(actual),sizeof(actual));
        assert(equalRow(actual.color,expected[p].color)&&equalRow(actual.depthRange,expected[p].depthRange));
        for(unsigned i=0;i<4;++i)assert(actual.masks[i]==expected[p].masks[i]);
    }
    assert(dev.waitForResourceIdle());dev.destroyBuffer(src);dev.destroyBuffer(dst);
    std::printf("[macro-gpu] PASS resolve %ux%u: %u pixel groups\n",rate,rate,pixels);
}

} // namespace

int main(){
    std::unique_ptr<gfx::Device> dev;
#if defined(AIVERSE_MACRO_TEST_METAL)
    dev=gfx::createMetalDevice(nullptr);
    if(!dev||dev->info().backend!=gfx::Backend::Metal||!dev->supportsCompute()){
        std::fprintf(stderr,"[macro-gpu] real Metal compute unavailable\n");return 2;
    }
#elif defined(AIVERSE_MACRO_TEST_VULKAN)
    std::string error;
    dev=gfx::createVulkanDevice({},&error);
    if(!dev||dev->info().backend!=gfx::Backend::Vulkan||!dev->supportsCompute()){
        std::fprintf(stderr,"[macro-gpu] Vulkan compute unavailable: %s\n",error.c_str());return 77;
    }
#else
#error "Choose the native MACRO GPU backend"
#endif
    std::printf("[macro-gpu] device: %s\n",dev->info().name.c_str());
    RenderDeviceLifetime life(*dev);
    GpuScreenEvaluator evaluator;
    if(!evaluator.init(*dev,life.lease())){
        std::fprintf(stderr,"[macro-gpu] native shader compilation failed: %s\n",dev->lastError().c_str());
        return 1;
    }
    ScreenConfig c;c.width=3840;c.height=2160;
    runBatch(*dev,evaluator,c,16,"4K macro3 tail");
    c.width=5;c.height=3;c.detail=DetailLevel::Macro1;
    runBatch(*dev,evaluator,c,6,"odd viewport clipped footprints");
    c.width=c.height=maxScreenDimension;c.detail=DetailLevel::Macro3;
    c.samplesPerAxis=4;c.sampleBudget=maxScreenSamples;
    runBatch(*dev,evaluator,c,16,"uint32 maximum sample ID");
    assert(evaluator.initResolve(*dev,life.lease()));
    for(uint32_t rate:{1u,2u,4u})runResolveBatch(*dev,evaluator,rate);
    for(uint32_t rate:{2u,4u}){
        runResolveBatch(*dev,evaluator,rate,4); // 32x32 interior, row stride != width
        runResolveBatch(*dev,evaluator,rate,8); // clipped 1x3 edge
    }
    assert(evaluator.shutdown(*dev));life.retire();
    std::puts("[macro-gpu] real device screen point evaluation parity PASS");
    return 0;
}
