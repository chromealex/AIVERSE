// Stage 18B1: real selected-geometry PBR replay through Renderer3D and
// PRISMA on Metal. Unlike the native compute fixture, these attachments
// are written by the production model shaders, never uploaded patterns.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/RenderDeviceLifetime.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "engine/render/CameraPng.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <thread>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
namespace {
constexpr int side=96;
constexpr int tileSide=32;
constexpr size_t pixels=size_t(side)*side;

void require(bool ok,const char* why){
    if(ok)return;
    std::fprintf(stderr,"[macro-scene] FAIL %s\n",why);
    std::fflush(nullptr);
    std::abort();
}

struct Capture {
    gfx::TextureReadbackResult hdr,display;
    std::vector<uint8_t> depth;
    bool hdrReady=false,depthReady=false,displayReady=false;
    Renderer3D::MacroLocalTileStats stats{};
    uint32_t blockers=0;
    uint64_t rendererBytes=0,postBytes=0;
    bool ready()const{return hdrReady&&depthReady&&displayReady;}
};

// Observe the actual native scene after its encoder ends and BEFORE
// the ordinary PRISMA resolve. No substituted shaders or scene targets.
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

void addQuad(Model& model,MeshDef& mesh,float left,float right,float bottom,float top,
             float z,int material){
    const uint32_t first=uint32_t(model.vertices.size());
    const std::array<float3,4> positions{{{left,bottom,z},{right,bottom,z},
                                          {left,top,z},{right,top,z}}};
    const std::array<float2,4> uvs{{{0,0},{1,0},{0,1},{1,1}}};
    for(size_t i=0;i<positions.size();++i){
        ModelVertex v{};v.pos=positions[i];v.nrm={0,0,1};v.uv=uvs[i];
        v.tangent={1,0,0,1};model.vertices.push_back(v);
    }
    Primitive p;
    p.material=material;p.firstVertex=first;p.vertexCount=4;
    p.firstIndex=uint32_t(model.indices.size());p.indexCount=6;
    p.boundsMin={left,bottom,z};p.boundsMax={right,top,z};
    model.indices.insert(model.indices.end(),{first,first+1,first+2,first+1,first+3,first+2});
    mesh.primitives.push_back(std::move(p));
}

std::unique_ptr<Model> makeScene(){
    auto model=std::make_unique<Model>();
    model->path="macro-renderer-metric-chart";
    model->batching.autoLod=false;
    Image normal;normal.name="macro-flat-normal";normal.width=normal.height=4;
    for(int i=0;i<16;++i)normal.rgba.insert(normal.rgba.end(),{128,128,255,255});
    model->images.push_back(std::move(normal));
    model->materials.resize(2);
    auto& p=model->materials[0];
    p.name="metric granular PBR";p.shading=ShadingModel::Pbr;
    p.baseColor={.55f,.29f,.10f,1};p.roughness=.85f;
    p.normalTex=0;p.castShadow=false;p.receiveShadow=false;p.doubleSided=true;
    p.macro.mode=macro::MaterialMode::Granular;p.macro.maxDetail=3;
    p.macro.tileMetresU=p.macro.tileMetresV=.04f;
    p.macro.maxDisplacementMetres=.00035f;
    p.macro.grain.seed=0x5a17u;p.macro.grain.cellMetres=.001f;
    p.macro.grain.minDiameter=.00065f;p.macro.grain.maxDiameter=.00095f;
    p.macro.grain.maxHeight=.00035f;p.macro.grain.minAspect=.85f;
    p.macro.appearance.strength=.8f;p.macro.appearance.chroma=.45f;
    p.macro.appearance.firstScaleMetres=.002f;p.macro.appearance.minScaleMetres=.0000001f;
    require(macro::validMaterialProfile(p.macro),"metric granular profile");
    auto& blocker=model->materials[1];
    blocker.name="ordinary opaque blocker";blocker.shading=ShadingModel::Unlit;
    blocker.baseColor={.01f,.025f,.8f,1};blocker.doubleSided=true;
    blocker.castShadow=false;blocker.receiveShadow=false;
    MeshDef mesh;mesh.name="metric chart with independent opaque blocker";
    addQuad(*model,mesh,-.02f,.02f,-.02f,.02f,0,0);
    // In the near 96x96 view, this crosses the selected centre tile.
    // It is 2mm in front, beyond the authored 0.35mm relief envelope.
    addQuad(*model,mesh,-.0015f,-.0005f,-.004f,.004f,.002f,1);
    mesh.boundsMin={-.02f,-.02f,0};mesh.boundsMax={.02f,.02f,.002f};
    model->meshes.push_back(std::move(mesh));
    Node node;node.name="metric scene";node.mesh=0;
    model->nodes.push_back(std::move(node));model->finalize();
    return model;
}

struct Case {
    const char* name;
    bool material,blocked;
    uint32_t rate;
    float halfHeight,targetX;
};
constexpr std::array<Case,8> cases{{
    {"material_off",false,false,0,.006f,0},
    {"native_analytic",true,false,0,.006f,0},
    {"local_2x",true,false,2,.006f,0},
    {"local_4x",true,false,4,.006f,0},
    {"local_4x_repeat",true,false,4,.006f,0},
    {"custom_opaque_fallback",true,true,4,.006f,0},
    {"zoom_native",true,false,0,.0006f,.003f},
    {"zoom_local",true,false,4,.0006f,.003f}
}};

void captureCase(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
                 const Model& model,const std::vector<Material>& off,
                 const gfx::PassDesc& output,const Case& spec,Capture& result){
    // One tested view per submission. Empty completion-poll frames keep
    // this fixture independent of the multiview scheduler's roster.
    dev.beginFrame(side,side);
    require(dev.gpuHealthy()&&dev.gpuSubmissionFence()!=0,"active native submission");
    prisma.setViewId(7);
    Camera camera;camera.target={spec.targetX,0,0};
    camera.distance=1.f;camera.yaw=0;camera.pitch=0;camera.ortho=true;
    camera.orthoHalfHeightOverride=spec.halfHeight;
    renderer.beginScene(camera,side,side);
    renderer.clearModelError();
    ModelDraw draw;draw.model=&model;draw.world=mat4::identity();
    if(!spec.material)draw.materials=&off;
    renderer.drawModel(draw);
    if(spec.rate){
        require(renderer.enableMacroLocalTiles(uint64_t(tileSide)*tileSide*spec.rate*spec.rate,1),
                "automatic local replay opt-in");
        if(spec.blocked)renderer.drawCustomOpaque([](gfx::Device&){});
    }
    prisma.capture=&result;
    renderer.render(output,&prisma);
    result.stats=renderer.macroLocalTileStats();
    result.blockers=renderer.macroOpaqueReplayBlockers();
    if(!renderer.modelError().empty())
        std::fprintf(stderr,"[macro-scene] model error: %s\n",renderer.modelError().c_str());
    std::printf("[macro-scene] %s demand=%u blockers=%u planned=%u encoded=%u samples=%llu "
                "pixels=%llu failed=%u scratchUnavailable=%u unsupported=%u draws=%llu\n",
                spec.name,renderer.macroTileDemandStats().uniqueTiles,result.blockers,
                result.stats.planned,result.stats.encoded,
                static_cast<unsigned long long>(result.stats.encodedSamples),
                static_cast<unsigned long long>(result.stats.encodedPixels),
                result.stats.failed,result.stats.scratchUnavailable,unsigned(result.stats.unsupportedScene),
                static_cast<unsigned long long>(result.stats.drawAttempts));
    require(renderer.modelError().empty(),"production model shader/pipeline");
    if(spec.rate&&!spec.blocked){
        require(result.blockers==0&&!result.stats.unsupportedScene,"complete exact opaque replay inventory");
        require(result.stats.planned==1&&result.stats.encoded==1&&
                result.stats.encodedSamples==uint64_t(tileSide)*tileSide*spec.rate*spec.rate&&
                result.stats.encodedPixels==uint64_t(tileSide)*tileSide&&
                !result.stats.failed&&!result.stats.scratchUnavailable&&result.stats.drawAttempts>=6,
                "real local tile replay encoded at requested rate");
    }else{
        require(result.stats.encoded==0,"no local replay in reference/fallback case");
        if(spec.blocked)require(result.blockers!=0,"unsupported opaque source blocks replay");
    }
    renderer.resolvePrisma();
    dev.endPass();
    require(dev.readTextureAsync(output.colorTarget,{},[&result](gfx::TextureReadbackResult r){
        result.display=std::move(r);result.displayReady=true;
    }),"display read request");
    const auto mem=renderer.residentMemoryStats();
    result.rendererBytes=mem.liveTextureKnownBytes+mem.liveBufferKnownBytes;
    result.postBytes=prisma.memoryStats().liveKnownBytes;
    dev.endFrame();
    // Callbacks are owner-thread only; keep every borrowed target and
    // capture object alive until all three completed results are present.
    for(unsigned frame=0;frame<180;++frame){
        dev.beginFrame(side,side);dev.endFrame();
        if(result.ready())break;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    require(result.ready()&&dev.gpuHealthy(),"GPU completion/readback");
    require(result.hdr.success()&&result.hdr.width==side&&result.hdr.height==side&&
            result.hdr.format==gfx::PixelFormat::RGBA16F&&result.hdr.pixels.size()==pixels*8,
            "exact RGBA16F native scene readback");
    require(result.display.success()&&result.display.width==side&&result.display.height==side&&
            result.display.format==gfx::PixelFormat::RGBA8&&result.display.pixels.size()==pixels*4,
            "exact RGBA8 output readback");
    require(result.depth.size()==pixels*sizeof(float),"exact native depth readback");
    for(size_t p=0;p<pixels;++p){
        float depth=0;std::memcpy(&depth,result.depth.data()+p*sizeof(depth),sizeof(depth));
        require(std::isfinite(depth)&&depth>=0&&depth<1,"nonempty full metric surface depth");
    }
    // Known owner allocation sizes, not physical VRAM or timing.
    std::printf("[macro-scene] %s rendererKnownBytes=%llu prismaKnownBytes=%llu\n",spec.name,
        static_cast<unsigned long long>(result.rendererBytes),
        static_cast<unsigned long long>(result.postBytes));
    prisma.capture=nullptr;
}

bool sameHdrPixel(const Capture& a,const Capture& b,size_t p){
    return std::memcmp(a.hdr.pixels.data()+p*8,b.hdr.pixels.data()+p*8,8)==0;
}
bool blueBlocker(const Capture& image,size_t p){
    const auto* rgba=image.display.pixels.data()+p*4;
    return int(rgba[2])>int(rgba[0])+45&&int(rgba[2])>int(rgba[1])+45;
}
void compareTile(const Capture& native,const Capture& local,bool nearView,const char* label){
    require(native.depth==local.depth,"local replay must preserve native depth byte-for-byte");
    size_t changed=0,blocked=0,outside=0;
    for(int y=0;y<side;++y)for(int x=0;x<side;++x){
        const size_t p=size_t(y)*side+x;
        const bool inside=x>=32&&x<64&&y>=32&&y<64;
        const bool changedPixel=!sameHdrPixel(native,local,p);
        if(!inside){require(!changedPixel,"outside scheduled centre tile must remain unchanged");++outside;}
        else changed+=changedPixel;
        // A guaranteed interior region of the ordinary blocker, away
        // from its silhouette and the tile feather. Test real visible
        // colour, not merely a geometric prediction of the blocker.
        if(nearView&&x>=38&&x<=41&&y>=40&&y<=55){
            require(blueBlocker(native,p),"ordinary foreground is visible");
            require(!changedPixel,"ordinary foreground HDR preserved");
            ++blocked;
        }
    }
    require(changed>0,"local replay actually refines HDR pixels (not encode-only success)");
    if(nearView)require(blocked==64,"foreground comparison exercised");
    std::printf("[macro-scene] PASS %s changed=%zu outsidePreserved=%zu blockerPreserved=%zu\n",
                label,changed,outside,blocked);
}

} // namespace

int aiverseMain(int argc,char** argv){
    std::puts("CTEST_FULL_OUTPUT");
    require(argc==2,"capture output directory argument");
    // Prevent an inherited global opt-in from changing the reference.
    require(!std::getenv("AIVERSE_MACRO_LOCAL_TILES")||
            std::strcmp(std::getenv("AIVERSE_MACRO_LOCAL_TILES"),"1")!=0,
            "disable global MACRO local tile opt-in for this fixture");
    auto device=gfx::createMetalDevice(nullptr);
    require(device&&device->info().backend==gfx::Backend::Metal,"real Metal device");
    auto& dev=*device;
    std::printf("[macro-scene] device: %s\n",dev.info().name.c_str());
    require(dev.supportsCompute()&&dev.supportsRenderTargetPasses()&&
            dev.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D),
            "native compute, MRT and HDR storage");
    // Match the real client and Studio host ownership contract. The
    // automatic MACRO scratch pool refuses an unleased device generation,
    // even though ordinary Renderer3D drawing can use the legacy path.
    RenderDeviceLifetime lifetime(dev);
    Renderer3D renderer;ObservedPrisma prisma;
    const auto lease=lifetime.lease();
    require(lease.validFor(dev),"live owner-thread GPU device generation");
    renderer.setGpuDeviceLease(lease);
    prisma.setGpuDeviceLease(lease);
    require(renderer.init(dev)&&prisma.init(dev),"production renderer/PRISMA initialization");
    std::printf("[macro-scene] device lease generation=%llu\n",
                static_cast<unsigned long long>(lease.generation()));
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
    auto model=makeScene();
    require(uploadModel(dev,*model),"real Model upload");
    require(model->images[0].tex.valid(),"resident normal map");
    auto off=model->materials;off[0].macro={};
    gfx::TextureDesc target;target.width=side;target.height=side;target.renderTarget=true;
    target.format=gfx::PixelFormat::RGBA8;target.label="MACRO scene acceptance output";
    gfx::PassDesc output;output.colorTarget=dev.createTexture(target);
    target.format=gfx::PixelFormat::Depth;output.depthTarget=dev.createTexture(target);
    require(output.colorTarget.valid()&&output.depthTarget.valid(),"native output targets");
    std::array<Capture,cases.size()> captures;
    const std::filesystem::path folder(argv[1]);
    std::filesystem::create_directories(folder);
    for(size_t i=0;i<cases.size();++i){
        captureCase(dev,renderer,prisma,*model,off,output,cases[i],captures[i]);
        require(cameraWritePngRgba8((folder/(std::string(cases[i].name)+".png")).string(),
                side,side,captures[i].display.pixels),"write actual output PNG");
    }
    size_t materialChanges=0;
    for(size_t p=0;p<pixels;++p)materialChanges+=!sameHdrPixel(captures[0],captures[1],p);
    require(materialChanges>100,"granular PBR material changes the ordinary native render");
    compareTile(captures[1],captures[2],true,"local 2x2");
    compareTile(captures[1],captures[3],true,"local 4x4");
    compareTile(captures[6],captures[7],false,"10x closer local 4x4");
    require(captures[3].hdr.pixels==captures[4].hdr.pixels&&captures[3].depth==captures[4].depth,
            "stationary repeated local render deterministic");
    require(captures[1].hdr.pixels==captures[5].hdr.pixels&&captures[1].depth==captures[5].depth,
            "unsupported opaque fallback equals native scene");
    std::puts("[macro-scene] PASS repeat and blocked fallback");
    require(dev.waitForResourceIdle(),"real idle before fixture teardown");
    renderer.shutdown();prisma.shutdown();releaseModel(dev,*model);
    dev.destroyTexture(output.colorTarget);dev.destroyTexture(output.depthTarget);
    // Retire only after all resource owners have shut down and the
    // device is still alive. Do not weaken the automatic replay guard.
    lifetime.retire();
    require(!lease.alive(),"GPU device generation retired after teardown");
    std::puts("[macro-scene] production Renderer3D Metal scene PASS");
    return 0;
}
