// Real native Renderer3D -> PRISMA scene depth -> VT feedback -> rigid
// caster atlas. This is a pipeline/diagnostic acceptance fixture, not a
// VSM lighting sampling or performance claim.
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "engine/render/SunShadowReceiverFeedback.h"
#include "engine/render/SunShadowCasterPages.h"
#if defined(AIVERSE_SUN_VSM_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include "tests/AlwaysCheck.h"
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
namespace {
constexpr int W=128,H=128;
struct Fixture {
    explicit Fixture(gfx::Device& d):gpu(d),lifetime(d){}
    gfx::Device& gpu;
    RenderDeviceLifetime lifetime;
    Renderer3D renderer;
    Prisma prisma;
    std::unique_ptr<Model> model;
    Mesh floor{};
    gfx::PassDesc output;
    bool rendererReady=false,prismaReady=false;
    Camera camera;
    std::vector<Material> masked;
    bool init(){
        const auto lease=lifetime.lease();
        renderer.setGpuDeviceLease(lease);prisma.setGpuDeviceLease(lease);
        rendererReady=renderer.init(gpu);if(!rendererReady)return false;
        prismaReady=prisma.init(gpu);if(!prismaReady)return false;
        renderer.setShadowQuality(ShadowQuality::High);
        renderer.setModelInstancingEnabled(false);
        renderer.setModelMultiDrawEnabled(false);
        renderer.setGpuAuthoredDrawEnabled(false);
        renderer.setModelLodEnabled(false);
        renderer.setModelReflectionsEnabled(false);
        renderer.setTraceEnabled(false);
        renderer.lighting.sunDir={0,1,0};renderer.lighting.fogDensity=0;
        renderer.setShadowBounds({-12,-4,-12},{12,8,12});
        PrismaSettings settings;settings.hdr=HdrMode::On;
        prisma.setQuality(PrismaQuality::High);prisma.setSettings(settings);
        if(!prisma.active())return false;
        MeshBuilder box;box.box({0,.5f,0},{.5f,1,.5f});
        Material mat;mat.doubleSided=true;
        ModelPart part{"box",&box,mat,mat4{}};
        model=modelFromParts("sun-vsm-caster-test",{part});
        if(!model)return false;
        model->batching.autoLod=false;
        if(!uploadModel(gpu,*model))return false;
        masked=model->materials;for(auto& m:masked)m.alpha=AlphaMode::Mask;
        floor=MeshBuilder().box({0,-.08f,0},{5,.1f,5}).upload(gpu);
        if(!floor.vb.valid()||!floor.ib.valid())return false;
        gfx::TextureDesc td;td.width=W;td.height=H;td.renderTarget=true;
        td.format=gfx::PixelFormat::RGBA8;output.colorTarget=gpu.createTexture(td);
        td.format=gfx::PixelFormat::Depth;output.depthTarget=gpu.createTexture(td);
        camera.target={0,0,0};camera.distance=8;camera.pitch=.95f;
        camera.zNear=.1f;camera.zFar=100;
        return output.colorTarget.valid()&&output.depthTarget.valid();
    }
    SunVsmCasterPageStats frame(float x,bool remove=false,bool unsupported=false){
        AIVERSE_TEST_CHECK(gpu.beginOffscreenFrame());
        struct End {gfx::Device& d;~End(){d.endFrame();}} end{gpu};
        renderer.beginScene(camera,W,H);
        AIVERSE_TEST_CHECK(renderer.requestSunVsmCasterPages(1));
        renderer.drawMesh(floor,{}, {.7f,.7f,.7f,1},kDrawNoCastShadow);
        ModelDraw fixed;fixed.model=model.get();fixed.world=mat4::translate({-1,0,0});
        fixed.persistentId=1;fixed.flags=kDrawStatic;
        renderer.drawModel(fixed);
        if(!remove){
            ModelDraw moving;moving.model=model.get();moving.persistentId=2;
            moving.world=mat4::translate({x,0,0});
            if(unsupported)moving.materials=&masked;
            renderer.drawModel(moving);
        }
        renderer.render(output,&prisma);
        const auto* owner=renderer.sunVsmCasterPages();
        AIVERSE_TEST_CHECK(owner!=nullptr);
        const auto stats=owner->stats();
        renderer.resolvePrisma();
        gpu.endPass();
        AIVERSE_TEST_CHECK(renderer.modelError().empty()&&gpu.gpuHealthy());
        return stats;
    }
    void complete(){
        // Only the acceptance fixture explicitly drains submitted work.
        // The production page owner relies on normal asynchronous fences.
        AIVERSE_TEST_CHECK(gpu.waitForResourceIdle());
    }
    SunVsmCasterPageStats settle(float x,bool remove=false){
        for(int i=0;i<50;++i){
            auto s=frame(x,remove);complete();
            AIVERSE_TEST_CHECK(s.roster.complete&&s.refusal==SunVsmCasterRefusal::None);
            AIVERSE_TEST_CHECK(s.depth.pagesFailed==0);
            if(s.sampleBindingReady&&s.depth.residentPages>0&&s.depth.pendingPages==0&&
               s.depth.requests>0&&s.depth.requestMisses==0&&s.depth.pagesRendered==0)
                return s;
        }
        throw std::runtime_error("VSM receiver/caster atlas did not converge");
    }
    void run(){
        const auto stable=settle(1);
        AIVERSE_TEST_CHECK(stable.roster.staticCasters>0&&stable.roster.dynamicCasters>0&&
                           stable.roster.unchanged==stable.roster.casters);
        AIVERSE_TEST_CHECK(stable.depth.depthBytesEstimate==size_t(64)*1024*1024);
        const auto* feedback=renderer.sunVsmReceiverFeedback();
        AIVERSE_TEST_CHECK(feedback&&feedback->stats().receiverRequests>0&&
                           feedback->stats().consumedFence>0);
        const auto moved=frame(2);complete();
        AIVERSE_TEST_CHECK(moved.roster.complete&&!moved.roster.fullInvalidation&&
                           moved.roster.added>0&&moved.roster.removed>0&&
                           moved.roster.dirtyRegions>0&&moved.roster.unchanged>0);
        AIVERSE_TEST_CHECK(moved.depth.pagesRendered>0&&moved.depth.pagesFailed==0);
        const auto afterMove=settle(2);
        AIVERSE_TEST_CHECK(afterMove.depth.depthBytesEstimate==stable.depth.depthBytesEstimate);
        const auto removed=frame(2,true);complete();
        AIVERSE_TEST_CHECK(removed.roster.complete&&removed.roster.removed>0&&
                           removed.roster.added==0&&removed.roster.dynamicCasters==0);
        const auto afterRemoval=settle(2,true);
        AIVERSE_TEST_CHECK(afterRemoval.depth.pagesRendered==0);
        const auto refused=frame(2,false,true);complete();
        AIVERSE_TEST_CHECK(!refused.roster.complete&&!refused.sampleBindingReady&&
                           refused.roster.refusal==SunVsmCasterRefusal::UnsupportedMaterial);
        AIVERSE_TEST_CHECK(refused.depth.residentPages==0);
        const auto recovered=settle(2);
        AIVERSE_TEST_CHECK(recovered.roster.complete&&recovered.sampleBindingReady);
        std::printf("PASS Renderer3D VSM caster pages %s: static=%zu, moved=%zu, removed=%zu, resident=%zu\n",
            gpu.info().name.c_str(),stable.roster.staticCasters,moved.roster.dirtyRegions,
            removed.roster.dirtyRegions,recovered.depth.residentPages);
    }
    void release(){
        if(!gpu.waitForResourceIdle())throw std::runtime_error("native device idle failed");
        if(rendererReady)renderer.shutdown();
        if(prismaReady)prisma.shutdown();
        if(model)releaseModel(gpu,*model);
        if(floor.vb.valid())gpu.destroyBuffer(floor.vb);
        if(floor.ib.valid())gpu.destroyBuffer(floor.ib);
        if(output.colorTarget.valid())gpu.destroyTexture(output.colorTarget);
        if(output.depthTarget.valid())gpu.destroyTexture(output.depthTarget);
        lifetime.retire();
    }
};
}
int main(){
    std::unique_ptr<gfx::Device> device;
#if defined(AIVERSE_SUN_VSM_TEST_METAL)
    device=gfx::createMetalDevice(nullptr);
#elif defined(AIVERSE_SUN_VSM_TEST_VULKAN)
    std::string error;device=gfx::createVulkanDevice({},&error);
    if(!device){std::printf("SKIP Vulkan: %s\n",error.c_str());return 77;}
#else
#error "explicit native VSM test backend required"
#endif
    if(!device||!device->supportsPersistentDepthAtlas())return 1;
    Fixture fixture(*device);bool passed=false;
    try{AIVERSE_TEST_CHECK(fixture.init());fixture.run();passed=true;}
    catch(const std::exception& e){std::fprintf(stderr,"VSM renderer fixture: %s: %s\n",e.what(),device->lastError().c_str());}
    try{fixture.release();}
    catch(const std::exception& e){std::fprintf(stderr,"VSM renderer fixture release: %s\n",e.what());passed=false;}
    return passed?0:1;
}
