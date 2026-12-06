// Real, offscreen production RHI acceptance of persistent sun VSM depth
// tiles. No alternate allocator, fake GPU or native backend-specific raster.
#include "engine/render/SunShadowDepthAtlas.h"
#if defined(AIVERSE_SUN_VSM_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include "tests/AlwaysCheck.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

using namespace aiverse::gfx;
using namespace aiverse::render;
namespace {
constexpr char vs[] = R"(
layout(location=0) in vec3 a_pos;
void main() { gl_Position=vec4(a_pos.xy,2.0*a_pos.z-1.0,1.0); }
)";
constexpr char fs[] = "void main() {}\n";
constexpr char msl[] = R"(
#include <metal_stdlib>
using namespace metal;
struct In { float3 p [[attribute(0)]]; };
vertex float4 vs_main(In v [[stage_in]]) { return float4(v.p,1.0); }
)";
constexpr int W=256,H=128;

struct Fixture {
    explicit Fixture(Device& d):gpu(d){}
    Device& gpu;
    SunShadowDepthAtlas atlas;
    ShaderHandle shader;
    PipelineHandle pipeline;
    std::array<BufferHandle,3> vertices{};
    BufferHandle indices;
    bool depthCaptured=false, captureFailed=false;
    std::vector<uint8_t> first,second;
    Rect pageA{},pageB{};
    size_t initialDraws=0, changedDraws=0;
    bool redraw=false;

    bool init() {
        if(!atlas.initialize(gpu,2))return false;
        ShaderDesc s;s.glslVertex=vs;s.glslFragment=fs;s.msl=msl;
        s.uniformSlots=0;s.label="sun VSM native test casters";s.requireLinkedProgram=true;
        shader=gpu.createShader(s);
        if(!shader.valid())return false;
        PipelineDesc p;p.shader=shader;p.attrs[0]={0,VertexFormat::Float3,0};
        p.attrCount=1;p.stride=3*sizeof(float);p.depthOnly=true;p.colorWrite=false;
        p.cull=CullMode::None;p.label="sun VSM native test depth";
        pipeline=gpu.createPipeline(p);
        if(!pipeline.valid())return false;
        for(int i=0;i<3;++i){
            const float z=.25f*float(i+1);
            const float v[]={-1,-1,z,3,-1,z,-1,3,z};
            vertices[size_t(i)]=gpu.createBuffer({BufferType::Vertex,Usage::Immutable,sizeof(v),v});
            if(!vertices[size_t(i)].valid())return false;
        }
        const uint16_t ids[]={0,1,2};
        indices=gpu.createBuffer({BufferType::Index,Usage::Immutable,sizeof(ids),ids});
        return indices.valid();
    }

    bool draw(Device& d,const SunVsmRasterPage& p,SunVsmPage a,SunVsmPage b) {
        if(p.page!=a&&p.page!=b)return false;
        const bool isA=p.page==a;
        int choice=isA?0:1;
        if(!redraw){
            if(isA)pageA=p.rect;else pageB=p.rect;
            ++initialDraws;
        }else{
            // Render deeper than the old depth, on only half of the dirty
            // tile. The clear must overwrite old shallow depth on both halves.
            if(!isA)return false;
            if(p.rect.x!=pageA.x||p.rect.y!=pageA.y)return false;
            choice=2;
            auto half=p.rect;half.w/=2;d.setScissor(half);
            ++changedDraws;
        }
        if(!d.setPipelineChecked(pipeline))return false;
        d.setVertexBuffer(vertices[size_t(choice)]);
        d.setIndexBuffer(indices);
        return d.drawIndexedChecked(3,0,0,1,true);
    }
    void capture(std::vector<uint8_t>& output) {
        depthCaptured=false;
        auto* destination=&output;
        if(!gpu.readDepthTextureAsync(atlas.depthForReadback(),
            [this,destination](int w,int h,std::vector<uint8_t> data){
                if(w!=W||h!=H||data.size()!=size_t(W)*H*sizeof(float)){
                    captureFailed=true;return;
                }
                *destination=std::move(data);depthCaptured=true;
            })) captureFailed=true;
    }
    float at(const std::vector<uint8_t>& bytes,int x,int y) const {
        float value=0;
        std::memcpy(&value,bytes.data()+(size_t(y)*W+size_t(x))*sizeof(float),sizeof(float));
        return value;
    }
    void verify() const {
        AIVERSE_TEST_CHECK(first.size()==size_t(W)*H*sizeof(float));
        AIVERSE_TEST_CHECK(second.size()==first.size());
        AIVERSE_TEST_CHECK(initialDraws==2&&changedDraws==1&&pageA.w==128&&pageB.w==128);
        AIVERSE_TEST_CHECK(pageA.x!=pageB.x);
        for(int y=0;y<128;++y)for(int x=0;x<128;++x){
            AIVERSE_TEST_CHECK(std::abs(at(first,pageA.x+x,y)-.25f)<1e-6f);
            AIVERSE_TEST_CHECK(std::abs(at(first,pageB.x+x,y)-.5f)<1e-6f);
            const size_t offset=(size_t(y)*W+size_t(pageB.x+x))*sizeof(float);
            AIVERSE_TEST_CHECK(std::memcmp(first.data()+offset,second.data()+offset,sizeof(float))==0);
            const float expected=x<64?.75f:1.0f;
            AIVERSE_TEST_CHECK(std::abs(at(second,pageA.x+x,y)-expected)<1e-6f);
        }
    }

    bool run() {
        const auto frame=SunVsmFrame::at(0,0,1);
        const auto a=frame.pageAt(.1,.1,0),b=frame.pageAt(1,.1,0);
        const std::array<SunVsmRequest,2> req{{{a,100},{b,90}}};
        const auto bounds=sunVsmRasterBounds(a);
        const auto span=bounds.maxX-bounds.minX;
        const SunVsmBounds interior{bounds.minX+.1*span,bounds.minY+.1*span,
            bounds.minX+.2*span,bounds.minY+.2*span};
        const std::array<SunVsmCasterChange,1> dirty{{{interior,interior}}};
        enum class Phase { Fill, FirstRead, Dirty, Refill, SecondRead, Done };
        Phase phase=Phase::Fill;
        for(int iteration=0;iteration<120&&phase!=Phase::Done;++iteration){
            AIVERSE_TEST_CHECK(gpu.beginOffscreenFrame());
            struct EndFrame {Device& d;~EndFrame(){d.endFrame();}} end{gpu};
            AIVERSE_TEST_CHECK(!captureFailed);
            if(phase==Phase::FirstRead&&depthCaptured)phase=Phase::Dirty;
            if(phase==Phase::SecondRead&&depthCaptured){phase=Phase::Done;continue;}
            if(phase==Phase::Dirty)redraw=true;
            const auto changes=phase==Phase::Dirty?std::span<const SunVsmCasterChange>(dirty)
                                                  :std::span<const SunVsmCasterChange>{};
            const auto binding=atlas.update(frame,req,2,changes,false,
                [&](Device& d,const SunVsmRasterPage& p){return draw(d,p,a,b);});
            const auto& st=atlas.stats();
            AIVERSE_TEST_CHECK(st.pagesFailed==0&&st.poolCapacity==2);
            AIVERSE_TEST_CHECK(st.pendingPages+st.residentPages<=2);
            if(phase==Phase::Dirty){
                AIVERSE_TEST_CHECK(st.pagesRendered==1&&st.pendingPages==1&&st.residentPages==1);
                phase=Phase::Refill;
                continue;
            }
            if(phase==Phase::FirstRead||phase==Phase::SecondRead)
                AIVERSE_TEST_CHECK(st.pagesRendered==0);
            if(binding.valid()&&st.residentPages==2){
                AIVERSE_TEST_CHECK(st.pagesRendered==0&&st.tableReady);
                if(phase==Phase::Fill){capture(first);phase=Phase::FirstRead;}
                else if(phase==Phase::Refill){capture(second);phase=Phase::SecondRead;}
            }
        }
        AIVERSE_TEST_CHECK(phase==Phase::Done&&!captureFailed);
        verify();
        std::printf("PASS sun VSM native depth atlas: %s; 2 initial pages, 1 dirty page, untouched neighbour bit-identical, half-page clear at depth 1\n",
                    gpu.info().name.c_str());
        return true;
    }

    bool release() {
        // Do not free pending callback resources before the established
        // actual idle barrier. The fixture itself stays alive through release.
        if(!gpu.waitForResourceIdle())return false;
        atlas.releaseAfterIdle();
        for(auto v:vertices)if(v.valid())gpu.destroyBuffer(v);
        if(indices.valid())gpu.destroyBuffer(indices);
        if(pipeline.valid())gpu.destroyPipeline(pipeline);
        if(shader.valid())gpu.destroyShader(shader);
        return gpu.gpuHealthy();
    }
};
}
int main() {
    std::unique_ptr<Device> device;
#if defined(AIVERSE_SUN_VSM_TEST_METAL)
    device=createMetalDevice(nullptr);
#elif defined(AIVERSE_SUN_VSM_TEST_VULKAN)
    std::string error;device=createVulkanDevice({},&error);
    if(!device){std::printf("SKIP Vulkan: %s\n",error.c_str());return 77;}
#else
#error "sun VSM native acceptance requires an explicit backend"
#endif
    if(!device){std::puts("FAIL: requested native device unavailable");return 1;}
    if(!device->supportsPersistentDepthAtlas()){
        std::puts("FAIL: requested backend does not admit persistent depth atlases");return 1;
    }
    Fixture fixture(*device);
    bool passed=false;
    try {
        AIVERSE_TEST_CHECK(fixture.init());
        passed=fixture.run();
    }catch(const std::exception& e){std::fprintf(stderr,"%s: %s\n",e.what(),device->lastError().c_str());}
    const bool released=fixture.release();
    // Destroy the device before the fixture leaves scope, including on an
    // idle failure: any queued diagnostic callbacks still reference fixture.
    device.reset();
    return passed&&released?0:1;
}
