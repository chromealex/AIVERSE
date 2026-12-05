// MARKUP Stage 4A: headless native verification of the Stage 3B
// renderer-owned opaque metadata replay (Renderer3D + PRISMA, Metal or
// Vulkan). Known rigid scene with exact pixel-aligned rectangles; checks
// ID/depth/colour parity against the actual HDR scene, main-pass restore,
// stale capture, cached-packet identity refresh, fallbacks and target
// retirement. No substituted shaders, targets or uploaded patterns.
#include "engine/render/RenderDeviceLifetime.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "engine/markup/MarkupOpaqueCapture.h"
#if defined(AIVERSE_MARKUP_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <optional>
#include <thread>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

#if defined(NDEBUG)
// The producer is Debug-only by design (compiled out of Release).
int aiverseMain(int,char**){
    std::puts("[markup-native] SKIP: MARKUP opaque replay is compiled out with NDEBUG");
    return 77;
}
#else
namespace {
constexpr int side=96;
constexpr size_t pixels=size_t(side)*side;
constexpr std::uint64_t world=1;
constexpr std::uint64_t entityA=(std::uint64_t(2)<<32)|17u; // generation 2, index 17
constexpr std::uint64_t entityA3=(std::uint64_t(3)<<32)|17u; // same slot, recycled
constexpr std::uint64_t entityB=(std::uint64_t(1)<<32)|17u; // same index, other generation

void require(bool ok,const char* why){
    if(ok)return;
    std::fprintf(stderr,"[markup-native] FAIL %s\n",why);
    std::fflush(nullptr);
    std::abort();
}

// Acceptance checks record and continue so one native run reports every
// failing property; the process still fails at the end.
unsigned failures=0;
void expect(bool ok,const char* why){
    if(ok)return;
    ++failures;
    std::fprintf(stderr,"[markup-native] FAIL %s\n",why);
    std::fflush(nullptr);
}

struct Capture {
    gfx::TextureReadbackResult hdr,display;
    std::vector<uint8_t> depth;
    bool hdrReady=false,depthReady=false,displayReady=false;
    bool ready()const{return hdrReady&&depthReady&&displayReady;}
};

// Observe the actual native HDR scene and depth before the ordinary resolve.
class ObservedPrisma final:public Prisma {
public:
    Capture* capture=nullptr;
    gfx::PassDesc scenePass(const gfx::PassDesc& out,int w,int h)override{
        const auto pass=Prisma::scenePass(out,w,h);
        sceneColor_=pass.colorTarget;sceneDepth_=pass.depthTarget;
        require(linearScene()&&sceneColor_.valid()&&sceneDepth_.valid(),"native HDR scene");
        require(w==side&&h==side,"native scene extent");
        return pass;
    }
    void resolve(gfx::Device& dev,const gfx::PassDesc& out,const PostFrame& frame)override{
        auto* c=capture;
        require(c!=nullptr,"capture owner");
        require(dev.readTextureAsync(sceneColor_,{},[c](gfx::TextureReadbackResult r){
            c->hdr=std::move(r);c->hdrReady=true;
        }),"native HDR read request");
        require(dev.readDepthTextureAsync(sceneDepth_,[c](int w,int h,std::vector<uint8_t> bytes){
            require(w==side&&h==side,"native depth extent");
            c->depth=std::move(bytes);c->depthReady=true;
        }),"native depth read request");
        Prisma::resolve(dev,out,frame);
    }
private:
    gfx::TextureHandle sceneColor_{},sceneDepth_{};
};

// One opaque rigid PBR quad per model, baked in world space, edges on
// exact pixel boundaries of the 96x96 orthographic view ([-1,1]^2).
std::unique_ptr<Model> makeQuad(const char* name,float left,float right,float bottom,float top,
                                float z,float3 colour){
    auto model=std::make_unique<Model>();
    model->path=name;model->batching.autoLod=false;
    model->materials.resize(1);
    auto& m=model->materials[0];
    m.name=name;m.shading=ShadingModel::Pbr;m.baseColor={colour.x,colour.y,colour.z,1};
    m.roughness=.9f;m.metallic=0;m.doubleSided=true;m.castShadow=false;m.receiveShadow=false;
    MeshDef mesh;mesh.name=name;
    const std::array<float3,4> positions{{{left,bottom,z},{right,bottom,z},{left,top,z},{right,top,z}}};
    const std::array<float2,4> uvs{{{0,0},{1,0},{0,1},{1,1}}};
    for(size_t i=0;i<4;++i){
        ModelVertex v{};v.pos=positions[i];v.nrm={0,0,1};v.uv=uvs[i];v.tangent={1,0,0,1};
        model->vertices.push_back(v);
    }
    model->indices={0,1,2,1,3,2};
    Primitive p;p.material=0;p.firstVertex=0;p.vertexCount=4;p.firstIndex=0;p.indexCount=6;
    p.boundsMin={left,bottom,z};p.boundsMax={right,top,z};
    mesh.primitives.push_back(std::move(p));
    mesh.boundsMin={left,bottom,z};mesh.boundsMax={right,top,z};
    model->meshes.push_back(std::move(mesh));
    Node node;node.name=name;node.mesh=0;model->nodes.push_back(std::move(node));
    model->finalize();
    return model;
}

float halfToFloat(uint16_t h){
    const uint32_t sign=(h>>15)&1u,exp=(h>>10)&31u,mant=h&1023u;
    float v;
    if(exp==0)v=std::ldexp(float(mant),-24);
    else if(exp==31)v=mant?std::numeric_limits<float>::quiet_NaN():std::numeric_limits<float>::infinity();
    else v=std::ldexp(float(mant|1024u),int(exp)-25);
    return sign?-v:v;
}
float3 hdrPixel(const Capture& c,size_t p){
    uint16_t h[4];std::memcpy(h,c.hdr.pixels.data()+p*8,8);
    return {halfToFloat(h[0]),halfToFloat(h[1]),halfToFloat(h[2])};
}
enum class Hue{Red,Green,Other};
Hue hue(float3 c){
    if(c.x>.02f&&c.x>3.f*c.y&&c.x>3.f*c.z)return Hue::Red;
    if(c.y>.02f&&c.y>3.f*c.x&&c.y>3.f*c.z)return Hue::Green;
    return Hue::Other;
}

struct Scene {
    std::unique_ptr<Model> a,b,c;
};
struct Request {
    std::uint64_t epoch=0;int width=side,height=side;
};
struct Options {
    Request request;
    std::optional<std::uint64_t> idA=entityA,idB=entityB;
    bool customBlocker=false;
};
struct Frame {
    Capture capture;
    std::uint64_t serial=0;
    markup::OpaqueMetadataReadback::Ptr ownership;
};

void drain(gfx::Device& dev,Renderer3D& renderer,const std::function<bool()>& done){
    for(unsigned i=0;i<240&&!done();++i){
        dev.beginFrame(side,side);dev.endFrame();
        renderer.collectRetiredTargets();
        if(!done())std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

void renderFrame(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,const Scene& scene,
                 const gfx::PassDesc& output,const Options& o,Frame& f,const char* label){
    dev.beginFrame(side,side);
    require(dev.gpuHealthy()&&dev.gpuSubmissionFence()!=0,"active native submission");
    f.serial=dev.frameSerial();
    require(f.serial!=0,"native frame serial");
    prisma.setViewId(9);
    Camera camera;camera.target={0,0,0};camera.distance=3.f;camera.yaw=0;camera.pitch=0;
    camera.ortho=true;camera.orthoHalfHeightOverride=1.f;
    renderer.setPresentationTime(0.f); // stationary: no time-driven presentation
    renderer.beginScene(camera,side,side);
    renderer.clearModelError();
    // Same order the standalone client uses: after beginScene, before render.
    if(o.request.epoch)renderer.requestMarkupOpaqueCapture(o.request.epoch,world,o.request.width,o.request.height);
    const auto draw=[&](const Model& m,std::optional<std::uint64_t> id){
        ModelDraw d;d.model=&m;d.world=mat4::identity();d.markupEntity=id;renderer.drawModel(d);
    };
    draw(*scene.a,o.idA);draw(*scene.b,o.idB);draw(*scene.c,std::nullopt);
    if(o.customBlocker)renderer.drawCustomOpaque([](gfx::Device&){});
    prisma.capture=&f.capture;
    renderer.render(output,&prisma);
    f.ownership=renderer.takeMarkupOpaqueCapture();
    if(!renderer.modelError().empty())
        std::fprintf(stderr,"[markup-native] model error: %s\n",renderer.modelError().c_str());
    require(renderer.modelError().empty(),"production model pipeline");
    renderer.resolvePrisma();
    dev.endPass();
    require(dev.readTextureAsync(output.colorTarget,{},[&f](gfx::TextureReadbackResult r){
        f.capture.display=std::move(r);f.capture.displayReady=true;
    }),"display read request");
    dev.endFrame();
    drain(dev,renderer,[&]{return f.capture.ready()&&(!f.ownership||f.ownership->ready());});
    require(f.capture.ready()&&dev.gpuHealthy(),"GPU completion/readback");
    require(!f.ownership||f.ownership->ready(),"MARKUP metadata readback completion");
    require(f.capture.hdr.success()&&f.capture.hdr.width==side&&f.capture.hdr.height==side&&
            f.capture.hdr.format==gfx::PixelFormat::RGBA16F&&f.capture.hdr.pixels.size()==pixels*8,
            "exact RGBA16F native scene readback");
    require(f.capture.depth.size()==pixels*sizeof(float),"exact native depth readback");
    require(f.capture.display.success()&&f.capture.display.pixels.size()==pixels*4,"display readback");
    prisma.capture=nullptr;
    std::printf("[markup-native] frame %s serial=%llu replay=%s blockers=%u\n",label,
        static_cast<unsigned long long>(f.serial),f.ownership?"scheduled":"none",
        renderer.macroOpaqueReplayBlockers());
}

size_t differingPixels(const std::vector<uint8_t>& a,const std::vector<uint8_t>& b,size_t stride){
    if(a.size()!=b.size())return SIZE_MAX;
    size_t n=0;
    for(size_t i=0;i<a.size();i+=stride)n+=std::memcmp(a.data()+i,b.data()+i,stride)!=0;
    return n;
}
void requireSameScene(const Frame& a,const Frame& b,const char* why){
    // Main opaque pass resumes with LOAD: the native HDR scene and depth
    // must be byte-identical to a frame without the MARKUP request. The
    // PRISMA display output is not compared: the first native run showed
    // it varies between two stationary frames WITHOUT any request
    // (frame-indexed post-processing), so it is reported only.
    const auto hdr=differingPixels(a.capture.hdr.pixels,b.capture.hdr.pixels,8);
    const auto depth=differingPixels(a.capture.depth,b.capture.depth,4);
    const auto display=differingPixels(a.capture.display.pixels,b.capture.display.pixels,4);
    std::printf("[markup-native] differing pixels hdr=%zu depth=%zu displayInformational=%zu (%s)\n",
                hdr,depth,display,why);
    expect(!hdr&&!depth,why);
}

markup::FrameKey key(const Frame& f,std::uint64_t epoch){
    return {epoch,f.serial,std::uint32_t(side),std::uint32_t(side)};
}

void verifyOwnership(const Frame& f,const markup::PixelOwnership& map,std::uint64_t expectedA){
    expect(map.coverage==markup::PixelCoverage::OpaqueOnly,"declared opaque-only coverage");
    expect(map.owners.size()==2,"exactly the two certified owners");
    require(map.depth.size()==pixels&&map.rgba.size()==pixels*4,"full-resolution map");
    std::uint32_t tokenA=0,tokenB=0;
    for(std::uint32_t i=0;i<map.owners.size();++i){
        require(map.owners[i].world==world,"host world scope");
        if(map.owners[i].entity==expectedA)tokenA=i+1;
        if(map.owners[i].entity==entityB)tokenB=i+1;
    }
    require(tokenA&&tokenB&&tokenA!=tokenB,"generation-distinct owner tokens");
    // One rigid single-primitive model per owner: one replayed draw each.
    expect(map.draws.size()==2&&map.draws[0]==1&&map.draws[1]==1,"replayed opaque draws per owner");
    size_t countA=0,countB=0,unresolved=0,nonEcs=0,colourMismatch=0,depthMismatch=0,
           hiddenA=0,unresolvedCovered=0;
    float depthA=-1,depthB=-1;
    for(int y=0;y<side;++y)for(int x=0;x<side;++x){
        const size_t p=size_t(y)*side+x;
        const auto token=markup::pixelToken(map.rgba.data()+p*4);
        const auto h=hue(hdrPixel(f.capture,p));
        float native=0;std::memcpy(&native,f.capture.depth.data()+p*sizeof(float),sizeof native);
        // Analytic layout: B spans rows 36..59 in either vertical
        // orientation (symmetric about the centre); A's rows are checked
        // through colour parity against the actual HDR image.
        const bool inB=x>=36&&x<84&&y>=36&&y<60;
        if(token==UINT32_MAX){
            ++unresolved;
            if(h!=Hue::Other)++unresolvedCovered;
            expect(std::isnan(map.depth[p]),"unresolved pixel carries no depth");
            continue;
        }
        if(token==0){++nonEcs;continue;}
        expect(token==tokenA||token==tokenB,"no token outside the owner table");
        // Depth parity: the decoded depth is the actual main opaque depth.
        if(std::memcmp(&map.depth[p],&native,sizeof native)!=0)++depthMismatch;
        if(token==tokenA){
            ++countA;
            if(h!=Hue::Red)++colourMismatch;
            expect(x>=12&&x<60,"owner A outside its columns");
            if(depthA<0)depthA=native;else expect(native==depthA,"planar A depth");
            // Overlap: B is in front everywhere it covers A.
            if(inB&&x<60)++hiddenA;
        }else{
            ++countB;
            if(h!=Hue::Green)++colourMismatch;
            expect(inB,"owner B outside its rectangle");
            if(depthB<0)depthB=native;else expect(native==depthB,"planar B depth");
        }
    }
    std::printf("[markup-native] ownership A=%zu B=%zu unresolved=%zu nonECS=%zu colourMismatch=%zu "
                "depthMismatch=%zu unresolvedCovered=%zu depthA=%.9g depthB=%.9g\n",
                countA,countB,unresolved,nonEcs,colourMismatch,depthMismatch,unresolvedCovered,
                double(depthA),double(depthB));
    // Pixel-aligned rectangles: A 48x48 minus 24x24 overlap; B 48x24.
    expect(countA==1728,"owner A exact visible pixel count");
    expect(countB==1152,"owner B exact visible pixel count");
    expect(hiddenA==0,"no hidden owner behind the nearer surface");
    expect(colourMismatch==0,"ID map matches the actual HDR colour at every owned pixel");
    expect(depthMismatch==0,"decoded depth equals actual main opaque depth");
    expect(nonEcs==0,"no fabricated non-ECS pixels");
    expect(depthA!=depthB,"distinct surface depths");
    // Unresolved covered pixels: only the identity-free model C (12x12),
    // whose colour is blue (Hue::Other); red/green must all be owned.
    expect(unresolvedCovered==0,"every visible certified red/green pixel resolved");
    expect(unresolved==pixels-1728-1152,"background and identity-free model remain unresolved");

    // End-to-end consumer: rectangle mark inside B reports only B.
    markup::Stroke box;box.tool=markup::Tool::Rectangle;
    box.points={{.45f,.42f},{.80f,.58f}};
    std::uint64_t budget=64000000;
    const auto report=markup::inspectPixelRegion(map,map.frame,box,budget);
    require(report&&!report->invalidToken&&!report->budgetExceeded,"region query");
    expect(report->hits.size()==1&&report->hits[0].owner.entity==entityB&&
            report->hits[0].pixels==report->pixels&&report->unresolved==0,"region owned by B only");
    if(!report->hits.empty())std::printf("[markup-native] region pixels=%llu top entity=%llu ownerPixels=%llu depth01=[%.9g,%.9g] unresolved=%llu\n",
        static_cast<unsigned long long>(report->pixels),static_cast<unsigned long long>(report->hits[0].owner.entity),
        static_cast<unsigned long long>(report->hits[0].pixels),double(report->hits[0].minDepth),
        double(report->hits[0].maxDepth),static_cast<unsigned long long>(report->unresolved));
}

} // namespace

int aiverseMain(int,char**){
    std::puts("CTEST_FULL_OUTPUT");
    require(!std::getenv("AIVERSE_MACRO_LOCAL_TILES")||
            std::strcmp(std::getenv("AIVERSE_MACRO_LOCAL_TILES"),"1")!=0,
            "disable global MACRO local tile opt-in for this fixture");
#if defined(AIVERSE_MARKUP_TEST_VULKAN)
    std::string error;auto device=gfx::createVulkanDevice({},&error);
    if(!device){std::fprintf(stderr,"[markup-native] Vulkan unavailable: %s\n",error.c_str());return 77;}
    require(device->info().backend==gfx::Backend::Vulkan,"native Vulkan device");
#else
    auto device=gfx::createMetalDevice(nullptr);
    require(device&&device->info().backend==gfx::Backend::Metal,"real Metal device");
#endif
    auto& dev=*device;
    std::printf("[markup-native] device: %s\n",dev.info().name.c_str());
    require(dev.supportsRenderTargetPasses(),"native render target passes");
    RenderDeviceLifetime lifetime(dev);
    Renderer3D renderer;ObservedPrisma prisma;
    const auto lease=lifetime.lease();
    renderer.setGpuDeviceLease(lease);prisma.setGpuDeviceLease(lease);
    require(renderer.init(dev)&&prisma.init(dev),"production renderer/PRISMA initialization");
    renderer.setShadowQuality(ShadowQuality::Off);renderer.setMaterialQuality(MaterialQuality::High);
    renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);
    renderer.setGpuAuthoredDrawEnabled(false);renderer.setModelLodEnabled(false);
    renderer.setModelReflectionsEnabled(false);renderer.setTraceEnabled(false);
    renderer.setSceneSelectionOutline(false);
    renderer.lighting.fogDensity=0;renderer.lighting.tonemap=true;
    renderer.lighting.sunDir=normalize(float3{.35f,.45f,.85f});
    PrismaSettings settings;settings.hdr=HdrMode::On;
    prisma.setQuality(PrismaQuality::High);prisma.setSettings(settings);
    require(prisma.active(),"HDR PRISMA active");

    Scene scene;
    scene.a=makeQuad("markup owner A",-.75f,.25f,-.5f,.5f,0.f,{.8f,.03f,.03f});
    scene.b=makeQuad("markup owner B",-.25f,.75f,-.25f,.25f,.1f,{.03f,.8f,.03f});
    scene.c=makeQuad("markup identity-free C",-.875f,-.625f,.625f,.875f,.05f,{.03f,.03f,.8f});
    require(uploadModel(dev,*scene.a)&&uploadModel(dev,*scene.b)&&uploadModel(dev,*scene.c),"real Model upload");
    gfx::TextureDesc target;target.width=side;target.height=side;target.renderTarget=true;
    target.format=gfx::PixelFormat::RGBA8;target.label="MARKUP native acceptance output";
    gfx::PassDesc output;output.colorTarget=dev.createTexture(target);
    target.format=gfx::PixelFormat::Depth;output.depthTarget=dev.createTexture(target);
    require(output.colorTarget.valid()&&output.depthTarget.valid(),"native output targets");

    // First frames compile pipelines and settle frame-history owners
    // (exposure, probes); compare only settled stationary frames.
    for(int i=0;i<6;++i){
        Frame warm;renderFrame(dev,renderer,prisma,scene,output,{},warm,"warm-up");
    }
    Frame reference,reference2;
    renderFrame(dev,renderer,prisma,scene,output,{},reference,"reference");
    renderFrame(dev,renderer,prisma,scene,output,{},reference2,"reference-2");
    require(!reference.ownership,"no replay without a request");
    requireSameScene(reference,reference2,"stationary reference deterministic");
    const auto baseline=renderer.residentMemoryStats();

    // 1. Stale capture: a different serial and a second take never publish.
    Frame stale;
    Options o;o.request.epoch=41;
    renderFrame(dev,renderer,prisma,scene,output,o,stale,"stale");
    expect(stale.ownership!=nullptr,"eligible rigid scene schedules the native replay");
    requireSameScene(reference,stale,"main pass restored after replay (stale frame)");
    if(stale.ownership){
        auto staleKey=key(stale,41);staleKey.serial+=1;
        expect(!stale.ownership->take(staleKey),"stale serial rejected");
        expect(!stale.ownership->take(key(stale,41)),"consumed result never republished");
        std::puts("[markup-native] checked stale capture");
    }

    // 2. Full ID/depth/colour parity on the matching frame.
    Frame exact;o.request.epoch=42;
    renderFrame(dev,renderer,prisma,scene,output,o,exact,"exact");
    if(exact.ownership){
        // A different epoch (restarted session) must not publish the result.
        auto wrongEpoch=key(exact,42);wrongEpoch.epoch=43;
        expect(!exact.ownership->take(wrongEpoch),"different epoch rejected");
    }
    Frame exact2;o.request.epoch=42;
    renderFrame(dev,renderer,prisma,scene,output,o,exact2,"exact-2");
    expect(exact2.ownership!=nullptr,"replay scheduled again");
    requireSameScene(reference,exact2,"main pass restored after replay");
    if(exact2.ownership){
        auto map=exact2.ownership->take(key(exact2,42));
        expect(map.has_value(),"matching frame publishes ownership");
        if(map)verifyOwnership(exact2,*map,entityA);
        std::puts("[markup-native] checked ID/depth/colour parity and main pass restore");
    }

    // 3. Cached static packet replay refreshes explicit ECS identity.
    Frame recycled;o.idA=entityA3;o.request.epoch=44;
    renderFrame(dev,renderer,prisma,scene,output,o,recycled,"recycled-generation");
    expect(recycled.ownership!=nullptr,"replay scheduled after identity change");
    if(recycled.ownership){
        auto recycledMap=recycled.ownership->take(key(recycled,44));
        expect(recycledMap.has_value(),"recycled frame publishes ownership");
        if(recycledMap){
            verifyOwnership(recycled,*recycledMap,entityA3);
            for(const auto& owner:recycledMap->owners)expect(owner.entity!=entityA,"no stale generation");
        }
        std::puts("[markup-native] checked cached packet identity refresh");
    }

    // 4. Fallbacks: no fabricated evidence, gameplay image unchanged.
    Frame size;Options mismatch;mismatch.request={45,side+1,side};
    renderFrame(dev,renderer,prisma,scene,output,mismatch,size,"size-mismatch");
    expect(!size.ownership,"dimension mismatch declines");
    requireSameScene(reference,size,"size mismatch leaves scene unchanged");
    Frame blocked;Options blocker;blocker.request.epoch=46;blocker.customBlocker=true;
    renderFrame(dev,renderer,prisma,scene,output,blocker,blocked,"custom-opaque");
    expect(!blocked.ownership,"uncertified custom opaque source declines whole replay");
    expect(renderer.macroOpaqueReplayBlockers()!=0,"custom opaque recorded as blocker");
    requireSameScene(reference,blocked,"blocked fallback leaves scene unchanged");
    Frame anonymous;Options none;none.request.epoch=47;none.idA.reset();none.idB.reset();
    renderFrame(dev,renderer,prisma,scene,output,none,anonymous,"no-identity");
    expect(!anonymous.ownership,"no certified owner declines");
    requireSameScene(reference,anonymous,"identity-free fallback leaves scene unchanged");
    Frame after;
    renderFrame(dev,renderer,prisma,scene,output,{},after,"after");
    expect(!after.ownership,"one-shot request does not linger");
    requireSameScene(reference,after,"no lingering state after MARKUP frames");
    std::puts("[markup-native] checked fallbacks");

    // 5. Resource lifetime: replay targets retire through the fenced owner.
    stale.ownership.reset();exact.ownership.reset();exact2.ownership.reset();recycled.ownership.reset();
    drain(dev,renderer,[&]{return renderer.pendingTargetRetirements()==0;});
    const auto mem=renderer.residentMemoryStats();
    std::printf("[markup-native] lifetime pendingTargets=%zu orphans=%llu enqueueFailures=%llu "
                "liveTextures=%zu/%zu knownTextureBytes=%llu/%llu\n",
                renderer.pendingTargetRetirements(),
                static_cast<unsigned long long>(renderer.targetRetirementOrphanPairs()),
                static_cast<unsigned long long>(renderer.targetRetirementEnqueueFailures()),
                mem.liveTextures,baseline.liveTextures,
                static_cast<unsigned long long>(mem.liveTextureKnownBytes),
                static_cast<unsigned long long>(baseline.liveTextureKnownBytes));
    expect(renderer.pendingTargetRetirements()==0,"replay targets retired after GPU completion");
    expect(renderer.targetRetirementOrphanPairs()==0&&renderer.targetRetirementEnqueueFailures()==0,
            "no orphaned or failed retirements");
    expect(mem.liveTextures==baseline.liveTextures&&
            mem.liveTextureKnownBytes==baseline.liveTextureKnownBytes,"no retained MARKUP targets");
    std::puts("[markup-native] checked resource lifetime");

    require(dev.waitForResourceIdle(),"real idle before teardown");
    renderer.shutdown();prisma.shutdown();
    releaseModel(dev,*scene.a);releaseModel(dev,*scene.b);releaseModel(dev,*scene.c);
    dev.destroyTexture(output.colorTarget);dev.destroyTexture(output.depthTarget);
    lifetime.retire();
    require(!lease.alive(),"GPU device generation retired after teardown");
    require(failures==0,"acceptance checks (see FAIL lines above)");
    std::printf("[markup-native] MARKUP native opaque replay %s PASS\n",
        dev.info().backend==gfx::Backend::Vulkan?"Vulkan":"Metal");
    return 0;
}
#endif
