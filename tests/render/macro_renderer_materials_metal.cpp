// Stage 18B2b1: native material-cap, resident normal bake and portable
// STRATA frontier acceptance. The old 18B1/18B2a tests remain independent.
// Only production Model, Renderer3D, PRISMA and STRATA resource owners.
#include "engine/render/RenderDeviceLifetime.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "engine/render/CameraPng.h"
#include "engine/render/MacroProjectedDetail.h"
#include "engine/render/MacroResidentNormalBake.h"
#include "engine/render/MacroReliefGpu.h"
#include "engine/render/Subsurface.h"
#include "engine/render/MacroSurfaceGraph.h"
#include "engine/render/MacroSurfaceRayPlanarReplay.h"
#include "engine/render/MacroSurfaceRayTriangleReplay.h"
#include "engine/render/MacroSurfaceRayTriangleLargeBudget.h"
#include "engine/render/MacroSurfaceRayPlanarResolve.h"
#include "engine/render/MacroSurfaceRayVirtualPage.h"
#include "engine/render/MacroSurfaceRayStrataProof.h"
#include "engine/render/StrataPortableRender.h"
#include "MacroRendererTestScene.h"
#include "MacroMaterialGallery.h"
#if defined(AIVERSE_MACRO_TEST_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/StrataVulkanIndirectContract.h"
#endif
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <fstream>
#include <iomanip>
#include <limits>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
namespace {
constexpr int normalSide=32;
constexpr float chartMetres=.04f;
constexpr uint64_t oneTileBudget=uint64_t(macro::screenTileSide)*macro::screenTileSide*16;

void require(bool ok,const char* why){
    if(ok)return;
    std::fprintf(stderr,"[macro-materials] FAIL %s\n",why);
    std::fflush(nullptr);std::abort();
}
struct Capture {
    int w=0,h=0;
    gfx::TextureReadbackResult hdr,display,receivers,receiverHistory,receiverColor;
    std::vector<uint8_t> depth;
    std::vector<macro::TemporalReceiverSource> receiverSources;
    bool receiversRequested=false,receiversReady=false,receiverReplayEncoded=false,receiverMrtEncoded=false;
    bool receiverHistoryStored=false,receiverHistoryUsed=false,receiverHistoryReady=false,receiverColorReady=false;
    bool macroFocusEncoded=false,macroFocusAutoDepth=false;
    bool macroFocusMeterEncoded=false,macroFocusHistoryUsed=false,macroFocusReadReady=false;
    gfx::TextureReadbackResult macroFocusRead;
    uint8_t macroFocusTier=0,macroFocusBokehMode=0,macroFocusBokehTapLimit=0,macroFocusBokehBudget=0;
    bool macroFocusBokehCompact=false;
    uint8_t macroFocusBokehCeiling=0;
    bool macroFocusBokehTimingAdaptive=false,macroFocusBokehTimingUsed=false,macroFocusBokehTimingLimited=false;
    double macroFocusBokehGpuMs=0;
    float macroFocusRadius=0,macroFocusSpotPixels=0;
    uint32_t receiverMatchedSources=0,graphHistoryMappedSources=0,graphPointHistoryMappedSources=0;
    uint32_t graphJitterHistoryMappedSources=0;
    uint32_t graphReintersectionMappedSources=0,graphReintersectionSites=0;
    uint32_t graphReintersectionCap=0,graphReintersectionStride=0,graphReintersectionPhaseCode=0;
    bool graphReintersectionAdaptive=false,graphReintersectionTimingUsed=false,graphReintersectionMulti=false;
    uint32_t graphReintersectionTriangleFaces=0,graphReintersectionTriangleTestLimit=0;
    uint32_t graphReintersectionVirtualNodeLimit=0,graphReintersectionVirtualPageBytes=0;
    bool graphReintersectionVirtualPageReused=false;
    std::array<uint32_t,2> graphReintersectionOwners{},graphReintersectionProjectedPixels{};
    uint64_t instancedDraws=0,drawnInstances=0,multiDrawSubmissions=0,indirectCommands=0,macroSlabDraws=0;
    uint64_t strataGpuSubmitted=0,strataGpuRejected=0,strataGpuFallbackDraws=0;
    uint32_t gpuIcbSubmissions=0,gpuIcbCommands=0,gpuIcbExecuteFailed=0;
    bool hdrReady=false,depthReady=false,displayReady=false;
    Renderer3D::MacroLocalTileStats stats{};
    macro::SurfaceRayRasterStats surfaceRayStats{};
    std::array<uint64_t,4> detailDraws{};
    bool temporalResolved=false,macroHistoryEligible=false,macroHistoryRejected=false,macroRigidMotionUsed=false;
    bool ready()const{return hdrReady&&depthReady&&displayReady&&(!receiversRequested||receiversReady)&&
        (!receiverHistoryStored||(receiverHistoryReady&&receiverColorReady))&&(!macroFocusMeterEncoded||macroFocusReadReady);}
    size_t pixels()const{return size_t(w)*h;}
    float depthAt(size_t p)const{
        float d=0;std::memcpy(&d,depth.data()+p*sizeof(d),sizeof(d));return d;
    }
};
class ObservedPrisma final:public Prisma {
public:
    Capture* capture=nullptr;
    gfx::PassDesc scenePass(const gfx::PassDesc& out,int w,int h)override{
        const auto pass=Prisma::scenePass(out,w,h);
        require(capture&&w==capture->w&&h==capture->h&&linearScene()&&
                pass.colorTarget.valid()&&pass.depthTarget.valid(),"real native HDR scene extent");
        color_=pass.colorTarget;depth_=pass.depthTarget;return pass;
    }
    void resolve(gfx::Device& dev,const gfx::PassDesc& out,const PostFrame& frame)override{
        auto* c=capture;require(c!=nullptr,"capture owner");
        require(dev.readTextureAsync(color_,{},[c](gfx::TextureReadbackResult r){
            c->hdr=std::move(r);c->hdrReady=true;
        }),"HDR readback request");
        require(dev.readDepthTextureAsync(depth_,[c](int w,int h,std::vector<uint8_t> bytes){
            require(w==c->w&&h==c->h,"depth readback extent");
            c->depth=std::move(bytes);c->depthReady=true;
        }),"depth readback request");
        if(frame.macroReceivers.encoded){
            c->receiversRequested=true;
            c->receiverSources.assign(frame.macroReceivers.sources.begin(),frame.macroReceivers.sources.end());
            require(dev.readTextureAsync(frame.macroReceivers.targets.metadata,{},[c](gfx::TextureReadbackResult r){
                c->receivers=std::move(r);c->receiversReady=true;
            }),"native receiver metadata readback request");
        }
        Prisma::resolve(dev,out,frame);
    }
private:
    gfx::TextureHandle color_{},depth_{};
};

Camera cameraAt(float x,float y,float halfHeight){
    Camera c;c.target={x,y,0};c.distance=1.f;c.pitch=0;c.yaw=0;c.ortho=true;
    c.orthoHalfHeightOverride=halfHeight;return c;
}

// The ordinary orthographic view spans 1.2 km of depth. Preserve the chart's
// footprint while resolving micron-scale separation above another M2/M3 hit.
Camera micronDepthCamera(Camera c,float halfHeight){
    c.ortho=false;c.distance=.02f;c.fovY=2.f*std::atan(halfHeight/c.distance);
    c.zNear=.01f;c.zFar=.04f;
    return c;
}

Capture captureView(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const Model& model,const std::vector<Material>* materials,const Camera& camera,
        int w,int h,uint64_t view,bool local,uint32_t expectedRate,const char* name,
        const std::filesystem::path& folder,bool automaticDetail=false,bool fullCoverage=true,
        const mat4& world=mat4::identity(),bool temporalJitter=false,bool secondOpaque=false,
        const mat4* secondWorld=nullptr,const std::vector<Material>* secondMaterials=nullptr,
        std::span<const ModelDraw> extraDraws={},int primitiveMaterialFilter=-1,
        const std::function<void(ModelDraw&)>& preparePrimary={},
        bool surfaceRay=false,uint64_t rayBudget=macro::defaultSurfaceRayRasterSites,
        bool expectRayBudgetSkip=false,bool adaptiveRay=false){
    Capture c;c.w=w;c.h=h;
    gfx::TextureDesc td;td.width=w;td.height=h;td.renderTarget=true;td.format=gfx::PixelFormat::RGBA8;
    gfx::PassDesc output;output.colorTarget=dev.createTexture(td);
    td.format=gfx::PixelFormat::Depth;output.depthTarget=dev.createTexture(td);
    require(output.colorTarget.valid()&&output.depthTarget.valid(),"actual per-case output attachments");
    dev.beginFrame(w,h);
    require(dev.gpuHealthy()&&dev.gpuSubmissionFence(),"live submission");
    prisma.setViewId(view);
    renderer.setPresentationTime(0.f);
    renderer.beginScene(temporalJitter?prisma.jitteredCamera(camera,w,h):camera,w,h);renderer.clearModelError();
    renderer.setMacroAutoDetail(automaticDetail);
    renderer.setMacroSurfaceRay(surfaceRay,rayBudget);
    renderer.setMacroSurfaceRayAdaptive(adaptiveRay);
    ModelDraw draw;draw.model=&model;draw.materials=materials;draw.world=world;
    draw.primitiveMaterialFilter=primitiveMaterialFilter;
    if(temporalJitter)draw.persistentId=913;
    if(preparePrimary)preparePrimary(draw);
    renderer.drawModel(draw);
    if(secondOpaque){
        draw.persistentId=914;draw.world=secondWorld?*secondWorld:mat4::translate({0,0,-.002f});
        if(secondMaterials)draw.materials=secondMaterials;
        renderer.drawModel(draw);
    }
    for(const auto& extra:extraDraws)renderer.drawModel(extra);
    if(local)require(renderer.enableMacroLocalTiles(oneTileBudget,1),"local replay opt-in");
    prisma.capture=&c;
    renderer.render(output,&prisma);
    c.stats=renderer.macroLocalTileStats();c.detailDraws=renderer.macroDetailDraws();
    c.macroSlabDraws=renderer.macroSlabDraws();
    c.surfaceRayStats=renderer.macroSurfaceRayStats();
    c.instancedDraws=renderer.modelStats().instancedDraws;
    c.drawnInstances=renderer.modelStats().drawnInstances;
    c.multiDrawSubmissions=renderer.modelStats().multiDrawSubmissions;
    c.indirectCommands=renderer.modelStats().indirectCommands;
    c.strataGpuSubmitted=renderer.modelStats().strataGpuSubmitted;
    c.strataGpuRejected=renderer.modelStats().strataGpuRejected;
    c.strataGpuFallbackDraws=renderer.modelStats().strataGpuFallbackDraws;
    const auto gpuStats=renderer.gpuModelDrawStats();
    c.gpuIcbSubmissions=gpuStats.gpuEncodedSubmissions;c.gpuIcbCommands=gpuStats.gpuEncodedCommands;
    c.gpuIcbExecuteFailed=gpuStats.gpuIcbExecuteFailed;
    const auto& s=c.stats;
    const auto blockers=renderer.macroOpaqueReplayBlockers();
    const auto demand=renderer.macroTileDemandStats().uniqueTiles;
    std::printf("[macro-materials] %s view=%llu extent=%dx%d demand=%u blockers=%u "
        "planned=%u encoded=%u samples=%llu pixels=%llu draws=%llu failed=%u scratch=%u unsupported=%u\n",
        name,static_cast<unsigned long long>(view),w,h,demand,blockers,s.planned,s.encoded,
        static_cast<unsigned long long>(s.encodedSamples),static_cast<unsigned long long>(s.encodedPixels),
        static_cast<unsigned long long>(s.drawAttempts),s.failed,s.scratchUnavailable,unsigned(s.unsupportedScene));
    if(!renderer.modelError().empty())
        std::fprintf(stderr,"[macro-materials] model error: %s\n",renderer.modelError().c_str());
    require(renderer.modelError().empty(),"actual PBR pipeline");
    require(!blockers&&!s.failed&&!s.scratchUnavailable&&!s.unsupportedScene,"complete supported scene");
    if(expectRayBudgetSkip){
        require(local&&demand&&s.planned==1&&!s.encoded&&s.surfaceRayBudgetSkipped==1&&
            c.surfaceRayStats.replayBudgetRejected==1&&!s.drawAttempts,
            "whole graph tile declined before scratch/pass on insufficient remaining ray budget");
    }else if(expectedRate){
        require(local&&demand&&s.planned==1&&s.encoded==1&&
            s.encodedPixels==1024&&s.encodedSamples==uint64_t(1024)*expectedRate*expectedRate&&
            s.drawAttempts>=3,"expected real local sample rate");
    }else{
        require(!s.encoded&&!s.planned,"no unintended depth replay");
        if(local)require(demand==0,"colour-only/stale relief does not demand depth tiles");
    }
    renderer.resolvePrisma();
    c.temporalResolved=prisma.stats().temporalResolved;
    c.macroHistoryEligible=prisma.stats().macroTemporalHistoryEligible;
    c.macroHistoryRejected=prisma.stats().macroTemporalHistoryRejected;
    c.macroRigidMotionUsed=prisma.stats().macroRigidMotionUsed;
    c.receiverReplayEncoded=prisma.stats().macroReceiverReplayEncoded;
    c.receiverMrtEncoded=prisma.stats().macroReceiverMrtEncoded;
    c.receiverHistoryStored=prisma.stats().macroReceiverHistoryStored;
    c.receiverHistoryUsed=prisma.stats().macroReceiverHistoryUsed;
    c.receiverMatchedSources=prisma.stats().macroReceiverMatchedSources;
    c.graphHistoryMappedSources=prisma.stats().macroSurfaceRayHistoryMappedSources;
    c.graphPointHistoryMappedSources=prisma.stats().macroSurfaceRayPointHistoryMappedSources;
    c.graphJitterHistoryMappedSources=prisma.stats().macroSurfaceRayJitterHistoryMappedSources;
    c.graphReintersectionMappedSources=prisma.stats().macroSurfaceRayReintersectionMappedSources;
    c.graphReintersectionSites=prisma.stats().macroSurfaceRayReintersectionSites;
    c.graphReintersectionCap=prisma.stats().macroSurfaceRayReintersectionCap;
    c.graphReintersectionStride=prisma.stats().macroSurfaceRayReintersectionStride;
    c.graphReintersectionPhaseCode=prisma.stats().macroSurfaceRayReintersectionPhaseCode;
    c.graphReintersectionAdaptive=prisma.stats().macroSurfaceRayReintersectionAdaptive;
    c.graphReintersectionTimingUsed=prisma.stats().macroSurfaceRayReintersectionTimingUsed;
    c.graphReintersectionMulti=prisma.stats().macroSurfaceRayReintersectionMulti;
    c.graphReintersectionTriangleFaces=prisma.stats().macroSurfaceRayReintersectionTriangleFaces;
    c.graphReintersectionTriangleTestLimit=prisma.stats().macroSurfaceRayReintersectionTriangleTestLimit;
    c.graphReintersectionVirtualNodeLimit=prisma.stats().macroSurfaceRayReintersectionVirtualNodeLimit;
    c.graphReintersectionVirtualPageBytes=prisma.stats().macroSurfaceRayReintersectionVirtualPageBytes;
    c.graphReintersectionVirtualPageReused=prisma.stats().macroSurfaceRayReintersectionVirtualPageReused;
    c.graphReintersectionOwners=prisma.stats().macroSurfaceRayReintersectionOwners;
    c.graphReintersectionProjectedPixels=prisma.stats().macroSurfaceRayReintersectionProjectedPixels;
    c.macroFocusEncoded=prisma.stats().macroFocusEncoded;
    c.macroFocusAutoDepth=prisma.stats().macroFocusAutoDepth;
    c.macroFocusMeterEncoded=prisma.stats().macroFocusMeterEncoded;
    c.macroFocusHistoryUsed=prisma.stats().macroFocusHistoryUsed;
    c.macroFocusTier=prisma.stats().macroFocusTier;
    c.macroFocusRadius=prisma.stats().macroFocusReferenceRadiusPixels;
    c.macroFocusSpotPixels=prisma.stats().macroFocusSpotPixels;
    c.macroFocusBokehMode=prisma.stats().macroFocusBokehMode;
    c.macroFocusBokehTapLimit=prisma.stats().macroFocusBokehTapLimit;
    c.macroFocusBokehBudget=prisma.stats().macroFocusBokehBudget;
    c.macroFocusBokehCompact=prisma.stats().macroFocusBokehCompact;
    c.macroFocusBokehCeiling=prisma.stats().macroFocusBokehCeiling;
    c.macroFocusBokehTimingAdaptive=prisma.stats().macroFocusBokehTimingAdaptive;
    c.macroFocusBokehTimingUsed=prisma.stats().macroFocusBokehTimingUsed;
    c.macroFocusBokehTimingLimited=prisma.stats().macroFocusBokehTimingLimited;
    c.macroFocusBokehGpuMs=prisma.stats().macroFocusBokehGpuMs;
    dev.endPass();
    if(c.macroFocusMeterEncoded){
        require(dev.readTextureAsync(prisma.macroFocusHistoryForDiagnostics(view),{},[&c](gfx::TextureReadbackResult r){
            c.macroFocusRead=std::move(r);c.macroFocusReadReady=true;
        }),"actual 1x1 GPU autofocus readback");
    }
    if(c.receiverHistoryStored){
        require(dev.readTextureAsync(prisma.macroReceiverHistoryForDiagnostics(view),{},[&c](gfx::TextureReadbackResult r){
            c.receiverHistory=std::move(r);c.receiverHistoryReady=true;
        }),"verified prior receiver storage readback");
        require(dev.readTextureAsync(prisma.macroReceiverColorForDiagnostics(view),{},[&c](gfx::TextureReadbackResult r){
            c.receiverColor=std::move(r);c.receiverColorReady=true;
        }),"canonical receiver-aware HDR history readback");
    }
    require(dev.readTextureAsync(output.colorTarget,{},[&c](gfx::TextureReadbackResult r){
        c.display=std::move(r);c.displayReady=true;
    }),"display readback request");
    dev.endFrame();
    for(unsigned frame=0;frame<180;++frame){
        dev.beginFrame(w,h);dev.endFrame();
        if(c.ready())break;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    require(c.ready()&&dev.gpuHealthy(),"real readback completed");
    require(c.hdr.success()&&c.hdr.width==w&&c.hdr.height==h&&
        c.hdr.format==gfx::PixelFormat::RGBA16F&&c.hdr.pixels.size()==c.pixels()*8,"HDR bytes");
    require(c.display.success()&&c.display.width==w&&c.display.height==h&&
        c.display.format==gfx::PixelFormat::RGBA8&&c.display.pixels.size()==c.pixels()*4,"display bytes");
    require(c.depth.size()==c.pixels()*sizeof(float),"depth bytes");
    size_t covered=0;
    for(size_t p=0;p<c.pixels();++p){
        const float d=c.depthAt(p);
        require(std::isfinite(d)&&d>=0&&d<=1,"valid native depth");
        covered+=d<1;
    }
    require(covered>0&&(!fullCoverage||covered==c.pixels()),"expected covered chart depth");
    require(cameraWritePngRgba8((folder/(std::string(name)+".png")).string(),w,h,c.display.pixels),
            "save real capture PNG");
    prisma.capture=nullptr;
    // The test may wait between captures, never inside a production draw.
    require(dev.waitForResourceIdle(),"capture resources completed before destroy");
    dev.destroyTexture(output.colorTarget);dev.destroyTexture(output.depthTarget);
    return c;
}

size_t changedHdr(const Capture& a,const Capture& b){
    require(a.w==b.w&&a.h==b.h,"matching capture extents");
    size_t changed=0;
    for(size_t p=0;p<a.pixels();++p)
        changed+=std::memcmp(a.hdr.pixels.data()+p*8,b.hdr.pixels.data()+p*8,8)!=0;
    return changed;
}
void equalCapture(const Capture& a,const Capture& b,const char* why){
    require(a.w==b.w&&a.h==b.h&&a.hdr.pixels==b.hdr.pixels&&a.depth==b.depth,why);
}
size_t nearerDepth(const Capture& base,const Capture& relief,const char* name){
    require(base.w==relief.w&&base.h==relief.h,"matching depth extents");
    size_t nearer=0;
    for(size_t p=0;p<base.pixels();++p){
        // The current positive-ray relief must not remove base coverage
        // or push depth farther away. Allow one native float32 ULP for
        // fixed-function vs programmable depth evaluation.
        const float a=base.depthAt(p),b=relief.depthAt(p);
        require(b<=std::nextafter(a,1.f),"relief cannot move depth behind source");
        nearer+=b<std::nextafter(a,0.f);
    }
    std::printf("[macro-materials] depth %s nearer=%zu/%zu\n",name,nearer,base.pixels());
    require(nearer>32,"visible positive relief, not a colour-only fallback");
    return nearer;
}
// Compare identical poses, not consecutive screen pixels on a moving camera.
// A programmable depth miss can differ from fixed-function depth by a small
// native float32 ULP; the HDR variants may round FP16 differently. Compare
// every component and every pixel, including clear/background coverage.
float decodeHalf(const uint8_t* bytes){
    uint16_t bits=0;std::memcpy(&bits,bytes,sizeof(bits));
    const unsigned exponent=(bits>>10)&31u,mantissa=bits&1023u;
    if(exponent==31u)return std::numeric_limits<float>::quiet_NaN();
    const float magnitude=exponent?std::ldexp(float(1024u+mantissa),int(exponent)-25):
        std::ldexp(float(mantissa),-24);
    return bits&0x8000u?-magnitude:magnitude;
}
struct MicroShadowStats {
    size_t darkened=0,changed=0;
    float maxDecrease=0.f,maxIncrease=0.f;
};
// The direct-light switch must not modify coverage, depth or any
// material inputs. Check every HDR channel and preserve alpha exactly.
MicroShadowStats compareMicroShadows(const Capture& lit,const Capture& shadow){
    require(lit.w==shadow.w&&lit.h==shadow.h&&lit.depth==shadow.depth,
        "micro-shadow leaves native depth and coverage byte-identical");
    MicroShadowStats stats;
    for(size_t p=0;p<lit.pixels();++p){
        bool dark=false,changed=false;
        for(unsigned c=0;c<3;++c){
            const size_t offset=p*8+c*2;
            const float a=decodeHalf(lit.hdr.pixels.data()+offset),b=decodeHalf(shadow.hdr.pixels.data()+offset);
            require(std::isfinite(a)&&std::isfinite(b),"finite HDR micro-shadow values");
            stats.maxDecrease=std::max(stats.maxDecrease,a-b);
            stats.maxIncrease=std::max(stats.maxIncrease,b-a);
            // Account for small variant arithmetic/FP16 rounding only.
            require(b-a<=.002f+.002f*std::max(std::abs(a),std::abs(b)),
                "micro-shadow must not brighten direct light");
            dark|=a-b>.001f;
            changed|=a!=b;
        }
        require(std::memcmp(lit.hdr.pixels.data()+p*8+6,shadow.hdr.pixels.data()+p*8+6,2)==0,
            "micro-shadow preserves alpha");
        stats.darkened+=dark;stats.changed+=changed;
    }
    return stats;
}
struct ZoomError {
    float hdrMax=0;
    uint32_t depthUlps=0,displayMax=0;
    size_t covered=0;
};
ZoomError compareZoomReference(const Capture& reference,const Capture& actual){
    require(reference.w==actual.w&&reference.h==actual.h,"zoom reference extent");
    ZoomError result;
    for(size_t p=0;p<actual.pixels();++p){
        const float a=reference.depthAt(p),b=actual.depthAt(p);
        require((a<1)==(b<1),"auto zoom preserves native surface coverage");
        result.covered+=a<1;
        uint32_t x=0,y=0;
        std::memcpy(&x,&a,sizeof(x));std::memcpy(&y,&b,sizeof(y));
        const uint32_t ulps=x>y?x-y:y-x;
        result.depthUlps=std::max(result.depthUlps,ulps);
        for(unsigned c=0;c<4;++c){
            const auto offset=p*8+c*2;
            const float h0=decodeHalf(reference.hdr.pixels.data()+offset);
            const float h1=decodeHalf(actual.hdr.pixels.data()+offset);
            require(std::isfinite(h0)&&std::isfinite(h1),"finite native HDR zoom samples");
            const float error=std::abs(h0-h1);
            result.hdrMax=std::max(result.hdrMax,error);
            // Fixture gate, not a perceptual/JND claim: permit small native
            // variant roundoff but never average away a large local pop.
            if(error>.003f+.01f*std::max(std::abs(h0),std::abs(h1))){
                std::fprintf(stderr,"[macro-materials] zoom HDR mismatch pixel=%zu channel=%u ref=%g auto=%g\n",
                    p,c,double(h0),double(h1));
                require(false,"automatic zoom HDR within per-component tolerance");
            }
            const auto d=p*4+c;
            result.displayMax=std::max(result.displayMax,uint32_t(std::abs(
                int(reference.display.pixels[d])-int(actual.display.pixels[d]))));
        }
    }
    require(result.covered>0&&result.depthUlps<=2,"automatic zoom native depth within two ULPs");
    return result;
}

unsigned selectedZoomTier(const Capture& c){
    unsigned tier=4;
    for(unsigned i=0;i<4;++i)if(c.detailDraws[i]){
        require(c.detailDraws[i]==1&&tier==4,"one encoded metric chart in zoom sweep");
        tier=i;
    }
    require(tier<4,"actual logical tier recorded");
    return tier;
}

void zoomSweep(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const Model& model,const std::vector<Material>& material,const Camera& closeCamera,
        const std::filesystem::path& root){
    constexpr int side=96;
    constexpr unsigned steps=25;
    const auto& p=material[0].macro;
    // Fixed viewport and unchanged material. 80x approach and exact reverse
    // path, plus pairs bracketing each CPU projected-detail threshold.
    std::vector<float> zooms;
    for(unsigned i=0;i<steps;++i)
        zooms.push_back(.24f*std::pow(.003f/.24f,float(i)/float(steps-1)));
    const std::array<float,3> boundaries{
        float(1.05*side*p.appearance.firstScaleMetres/4.),
        float(1.05*side*std::min(p.tileMetresU,p.tileMetresV)/(2.*normalSide)),
        float(1.05*side*p.grain.maxDiameter/4.)};
    for(float boundary:boundaries){
        zooms.push_back(boundary*1.01f);
        zooms.push_back(boundary*.99f);
    }
    std::sort(zooms.begin(),zooms.end(),[](float a,float b){return a>b;});
    require(zooms.size()==31&&zooms.front()>.23f&&zooms.back()<.0031f,"bounded zoom sample count");
    const auto folder=root/"zoom-sweep";
    std::filesystem::create_directories(folder);
    std::ofstream report(folder/"metrics.csv",std::ios::trunc);
    require(bool(report),"write zoom diagnostic report");
    report<<"pose,half_height_m,tier,covered_pixels,hdr_max_abs,depth_max_ulps,display_max_byte_delta\n";
    report<<std::setprecision(9);
    std::vector<Capture> approach;
    approach.reserve(zooms.size());
    std::array<unsigned,4> counts{};
    unsigned previous=0,transitions=0;
    float worstHdr=0;uint32_t worstDepth=0,worstDisplay=0;
    const auto capture=[&](size_t i,const char* suffix,bool automatic){
        Camera camera=closeCamera;camera.orthoHalfHeightOverride=zooms[i];
        char name[64];std::snprintf(name,sizeof(name),"zoom_%02zu_%s",i,suffix);
        // Diagnostics may wait between captures; no live GPU timing claim.
        return captureView(dev,renderer,prisma,model,&material,camera,side,side,71,
            false,0,name,folder,automatic,false);
    };
    for(size_t i=0;i<zooms.size();++i){
        auto reference=capture(i,"full",false);
        require(selectedZoomTier(reference)==3,"full authored composite reference");
        auto actual=capture(i,"auto",true);
        const auto tier=selectedZoomTier(actual);
        require(tier>=previous&&tier<=previous+1,"approach has ordered one-level transitions");
        transitions+=tier!=previous;previous=tier;++counts[tier];
        const auto error=compareZoomReference(reference,actual);
        worstHdr=std::max(worstHdr,error.hdrMax);
        worstDepth=std::max(worstDepth,error.depthUlps);
        worstDisplay=std::max(worstDisplay,error.displayMax);
        report<<i<<','<<zooms[i]<<','<<tier<<','<<error.covered<<','<<error.hdrMax<<','
              <<error.depthUlps<<','<<error.displayMax<<'\n';
        approach.push_back(std::move(actual));
    }
    require(transitions==3&&selectedZoomTier(approach.front())==0&&
        selectedZoomTier(approach.back())==3&&
        std::all_of(counts.begin(),counts.end(),[](unsigned n){return n>0;}),
        "zoom sweep visits all four logical tiers");
    for(size_t i=zooms.size();i>0;--i){
        const auto returned=capture(i-1,"retreat",true);
        require(selectedZoomTier(returned)==selectedZoomTier(approach[i-1]),"return pose selects same logical tier");
        equalCapture(approach[i-1],returned,"exact HDR/depth return pose parity");
    }
    report.flush();require(bool(report),"complete zoom diagnostic report");
    std::printf("[macro-materials] zoom sweep poses=%zu tiers=%u,%u,%u,%u transitions=%u hdrMax=%g depthUlps=%u displayMax=%u\n",
        zooms.size(),counts[0],counts[1],counts[2],counts[3],transitions,double(worstHdr),worstDepth,worstDisplay);
    std::puts("[macro-materials] PASS automatic zoom sweep 31 matched poses and exact retreat");
}

void compareLocal(const Capture& native,const Capture& local,const char* name,bool requireChange){
    require(native.w==local.w&&native.h==local.h&&native.depth==local.depth,
            "local composition preserves native depth");
    // All chart demands cover the viewport. One centre-first job selects
    // the same canonical tile as the production deterministic planner.
    const uint32_t cols=macro::screenTileColumns(uint32_t(native.w));
    const uint32_t rows=macro::screenTileColumns(uint32_t(native.h));
    uint32_t id=0;uint64_t best=UINT64_MAX;
    for(uint32_t i=0;i<cols*rows;++i){
        const auto distance=macro::screenTileCentreDistance(native.w,native.h,i);
        if(distance<best){best=distance;id=i;}
    }
    macro::ScreenTile tile;
    require(macro::makeScreenTile(native.w,native.h,id,2,tile),"canonical selected tile");
    size_t changed=0,outside=0;
    for(uint32_t y=0;y<uint32_t(native.h);++y)for(uint32_t x=0;x<uint32_t(native.w);++x){
        const size_t p=size_t(y)*native.w+x;
        const bool inside=x>=tile.x&&x<tile.x+tile.width&&y>=tile.y&&y<tile.y+tile.height;
        const bool diff=std::memcmp(native.hdr.pixels.data()+p*8,local.hdr.pixels.data()+p*8,8)!=0;
        if(inside)changed+=diff;
        else{require(!diff,"outside selected tile unchanged");++outside;}
    }
    if(requireChange)require(changed>0,"local shader changed actual HDR pixels");
    std::printf("[macro-materials] PASS %s changed=%zu outsidePreserved=%zu\n",name,changed,outside);
}

std::unique_ptr<Model> makeReliefScene(){
    auto model=std::make_unique<Model>();model->path="macro-resident-normal-chart";
    model->batching.autoLod=false;
    // Periodic normal slopes of a smooth sinusoidal height chart, encoded
    // to the actual normal source. No pre-authored height image in this path.
    Image normal;normal.name="periodic-normal.png";normal.width=normal.height=normalSide;
    normal.rgba.reserve(normalSide*normalSide*4);
    constexpr double pi=3.14159265358979323846;
    const auto encode=[](double x){return uint8_t(std::lround(std::clamp(x*.5+.5,0.,1.)*255.));};
    for(int y=0;y<normalSide;++y)for(int x=0;x<normalSide;++x){
        const double u=(x+.5)/normalSide-.5,v=(y+.5)/normalSide-.5;
        const double nx=.12*std::sin(2*pi*u),ny=.06*std::sin(2*pi*v);
        const double len=std::sqrt(nx*nx+ny*ny+1.);
        normal.rgba.insert(normal.rgba.end(),{encode(nx/len),encode(ny/len),encode(1./len),255});
    }
    normal.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(normal.rgba));
    model->images.push_back(std::move(normal));
    Material material;material.name="resident derived relief PBR";
    material.baseColor={.55f,.29f,.10f,1};material.normalTex=0;
    material.roughness=.85f;material.doubleSided=true;material.castShadow=false;material.receiveShadow=false;
    auto& p=material.macro;p.mode=macro::MaterialMode::Normal;p.maxDetail=2;
    p.tileMetresU=p.tileMetresV=chartMetres;p.maxDisplacementMetres=.00035f;
    p.grain.seed=0x5a17u;p.grain.cellMetres=.001f;p.grain.minDiameter=.00065f;
    p.grain.maxDiameter=.00095f;p.grain.maxHeight=.00035f;p.grain.minAspect=.85f;
    p.appearance.strength=.8f;p.appearance.chroma=.45f;p.appearance.firstScaleMetres=.002f;
    require(macro::validMaterialProfile(p),"valid metric material");
    model->materials.push_back(material);
    MeshDef mesh;mesh.name="periodic metric quad";
    macro_fixture::addQuad(*model,mesh,-.02f,.02f,-.02f,.02f,0,0);
    mesh.boundsMin={-.02f,-.02f,0};mesh.boundsMax={.02f,.02f,0};
    model->meshes.push_back(std::move(mesh));Node n;n.mesh=0;model->nodes.push_back(n);
    model->finalize();return model;
}

strata::ModelAsset exactFrontiers(const Model& source);

void requireStrataStorage(const Model& source,const strata::PortableSource& portable,bool pooled){
    require(bool(source.geometryPoolPage)==pooled,"expected source allocation mode");
    require(portable.stats().pooledIndices==pooled&&portable.stats().dedicatedIndices!=pooled,
            "expected STRATA index-sidecar allocation mode");
    require(portable.indexBuffer().valid()&&
        ((portable.indexBuffer()==source.ib)==pooled),"reuse source pool or allocate only dedicated indices");
}

// Matched real HDR/D32 evidence. The 8x8 baked chart filters out the
// authored micrograins; direct physical-footprint evaluation must resolve
// them at a close metric view. No native test result is implied by source.
void surfaceRayCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const std::filesystem::path& folder,bool pooled){
    // Chart certificates are captured at upload, before CPU geometry can
    // be released. Scope the experimental flag to this native fixture.
    struct ScopedPlanarProof {
        bool had=false;std::string old;
        ScopedPlanarProof(){
            const char* v=std::getenv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION");
            had=v!=nullptr;if(v)old=v;
#ifdef _WIN32
            _putenv_s("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION","1");
#else
            setenv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION","1",1);
#endif
        }
        ~ScopedPlanarProof(){
#ifdef _WIN32
            _putenv_s("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION",had?old.c_str():"");
#else
            if(had)setenv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION",old.c_str(),1);
            else unsetenv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION");
#endif
        }
    } planarFlag;
    struct ScopedStrataProof {
        bool had=false;std::string old;
        ScopedStrataProof(){
            const char* v=std::getenv("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY");had=v!=nullptr;if(v)old=v;
#ifdef _WIN32
            _putenv_s("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY","1");
#else
            setenv("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY","1",1);
#endif
        }
        ~ScopedStrataProof(){
#ifdef _WIN32
            _putenv_s("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY",had?old.c_str():"");
#else
            if(had)setenv("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY",old.c_str(),1);
            else unsetenv("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY");
#endif
        }
    } strataProofFlag;
    auto model=makeReliefScene();
    if(!pooled)model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    model->images.clear();auto& material=model->materials[0];
    material.normalTex=-1;material.doubleSided=false;
    const auto graph=Json::parse(R"({"version":1,"size":8,"nodes":[
      {"id":"g","op":"macroGrains","inputs":[],"properties":{"tileMetresU":0.04,"tileMetresV":0.04,"featureMetresU":0.002,"featureMetresV":0.002,"jitter":0}},
      {"id":"h","op":"macroHeight","inputs":["g"],"properties":{"amplitudeMetres":0.0007,"reliefBoundMetres":0.001}},
      {"id":"n","op":"normal","inputs":["h"],"properties":{"normalMetric":"physical","tileMetresU":0.04,"tileMetresV":0.04,"reliefBoundMetres":0.001}}
    ],"outputs":{"height":"h","normal":"n"}})");
    Json profile;std::string error;macro::MaterialProfile p;
    require(macro::surfaceGraphProfile(texture_graph::compile(graph),profile,&error)&&
        macro::parseMaterialProfile(profile,0,p,&error)&&
        macro::prepareMacroSurfaceGraph(*model,material,graph,p,&error),"prepare real metric direct graph");
    const auto asset=exactFrontiers(*model);
    require(uploadModel(dev,*model,true)&&macro::residentSurfaceRayBinding(dev,*model,model->materials[0]),
        "native baked fallback chart and immutable graph generation");
    require(model->macroSurfaceRayPlanarCatalog&&model->macroSurfaceRayPlanarCatalog->charts.size()==1,
        "actual uploaded affine chart certificate");
    auto off=model->materials;off[0].macro={};off[0].macroSurfaceRay.reset();
    const auto camera=cameraAt(.001f,.001f,.0015f);
    const auto run=[&](const std::vector<Material>* mats,bool direct,const char* name,
                       bool local=false,uint64_t budget=macro::defaultSurfaceRayRasterSites){
        return captureView(dev,renderer,prisma,*model,mats,camera,96,96,720,local,local?2u:0u,
            name,folder,false,true,mat4::identity(),false,false,nullptr,nullptr,{},-1,{},direct,budget);
    };
    const auto base=run(&off,false,"surface_ray_base");
    const auto baked=run(nullptr,false,"surface_ray_baked");
    const auto direct=run(nullptr,true,"surface_ray_direct");
    require(direct.surfaceRayStats.directDraws==1&&!direct.surfaceRayStats.pipelineFallbacks&&
        !direct.surfaceRayStats.drawFailures,"checked native graph PSO selected, not baked");
    nearerDepth(base,direct,"surface graph direct depth");
    size_t nearer=0;
    for(size_t i=0;i<direct.pixels();++i)
        nearer+=direct.depthAt(i)<std::nextafter(baked.depthAt(i),0.f);
    require(nearer>32&&changedHdr(baked,direct)>32,"unbaked microgeometry in actual HDR and D32");
    const auto local=run(nullptr,true,"surface_ray_local",true);
    require(local.surfaceRayStats.directDraws==1&&local.surfaceRayStats.replayBinds>=2,
        "same specialization native-centre and candidate replay");
    compareLocal(direct,local,"surface graph local",false);
    const auto limited=run(nullptr,true,"surface_ray_budget_fallback",false,1);
    require(!limited.surfaceRayStats.directDraws&&limited.surfaceRayStats.budgetRejected,
        "budget refuses actual native graph before raster");
    equalCapture(baked,limited,"budget fallback equals baked HDR/depth");
    // Same physical chart and matched camera poses across the analytic
    // presentation transition. The .75 feature-pixel pose is intentionally
    // inside conservative CPU admission but at the exact baked endpoint.
    // A lower pose is outside CPU admission. Never compare unrelated
    // pixel addresses across different zoomed cameras.
    {
        const auto binding=macro::residentSurfaceRayBinding(dev,*model,model->materials[0]);
        require(bool(binding)&&binding->program.maxMorphFeature()>0,"transition chart scale");
        const float feature=binding->program.maxMorphFeature();
        constexpr uint64_t view=728;
        for(float ratio:{.25f,.75f,1.5f,2.5f,4.f}){
            const auto cam=cameraAt(.001f,.001f,96.f*feature/(2.f*ratio));
            const auto capture=[&](const std::vector<Material>* mats,bool enabled,const char* name){
                return captureView(dev,renderer,prisma,*model,mats,cam,96,96,view,false,0,name,folder,
                    false,false,mat4::identity(),false,false,nullptr,nullptr,{},0,{},enabled);
            };
            const std::string prefix="surface_ray_transition_"+std::to_string(int(ratio*100.f));
            const auto base=capture(&off,false,(prefix+"_base").c_str());
            const auto baked=capture(nullptr,false,(prefix+"_baked").c_str());
            const auto actual=capture(nullptr,true,(prefix+"_graph").c_str());
            require(actual.surfaceRayStats.directDraws==(ratio>=.75f?1u:0u)&&
                !actual.surfaceRayStats.pipelineFallbacks&&!actual.surfaceRayStats.drawFailures,
                "physical footprint admission reaches correct native route");
            for(size_t p=0;p<actual.pixels();++p){
                const auto d=actual.depthAt(p),b=base.depthAt(p);
                require((d<1.f)==(b<1.f)&&d<=std::nextafter(b,1.f),
                    "transition keeps source coverage and positive ray depth");
            }
            if(ratio<1.f)(void)compareZoomReference(baked,actual);
        }
        prisma.retireView(view);
        std::puts("[macro-materials] PASS surface graph footprint transition matched native endpoints");
    }
    // Stage 20J: canonical temporal integration, current-only graph
    // metadata and actual shared-budget rejection. Never accept graph
    // history just because the physical mode stays 3.
    {
        const auto savedSettings=prisma.settings();
        auto settings=savedSettings;
        settings.effects.push_back(defaultPrismaEffect(PrismaType::TemporalResolve));
        prisma.setSettings(settings);
        const auto setEnv=[](const char* key,const char* value){
#if defined(_WIN32)
            _putenv_s(key,value?value:"");
#else
            if(value)setenv(key,value,1);else unsetenv(key);
#endif
        };
        struct SavedEnv{const char* key;std::string value;bool present;};
        std::vector<SavedEnv> saved;
        for(const auto* key:{"AIVERSE_PRISMA_TEMPORAL","AIVERSE_PRISMA_JITTER",
                "AIVERSE_MACRO_SURFACE_RAY_TEMPORAL","AIVERSE_MACRO_SURFACE_RAY_HISTORY","AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY",
                "AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE","AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_MULTI","AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY","AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE","AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE","AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE","AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL","AIVERSE_MACRO_TEMPORAL_RECEIVERS","AIVERSE_MACRO_TEMPORAL_MRT"}){
            const auto* v=std::getenv(key);saved.push_back({key,v?v:"",v!=nullptr});
        }
        setEnv("AIVERSE_PRISMA_TEMPORAL","1");setEnv("AIVERSE_PRISMA_JITTER","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TEMPORAL","1");setEnv("AIVERSE_MACRO_SURFACE_RAY_HISTORY","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","0");setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_MULTI","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL","0");
        setEnv("AIVERSE_MACRO_TEMPORAL_RECEIVERS","1");setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
        constexpr uint64_t rayView=725,mixedView=726,coldView=727;
        const auto single=[&](uint64_t view,const char* name,const Camera& cam,bool enabled,
                uint64_t sites=macro::defaultSurfaceRayRasterSites,const mat4& world=mat4::identity()){
            return captureView(dev,renderer,prisma,*model,nullptr,cam,96,96,view,false,0,name,folder,false,true,
                world,true,false,nullptr,nullptr,{},0,{},enabled,sites);
        };
        const auto seed=single(rayView,"surface_ray_temporal_seed",camera,true);
        require(seed.temporalResolved&&seed.surfaceRayStats.directDraws==1&&
            seed.surfaceRayStats.temporalReceiverBinds==1&&seed.receiverReplayEncoded&&
            !seed.receiverMrtEncoded&&seed.receiverSources.size()==1&&
            seed.receiverSources[0].graphCurrentOnly&&!seed.receiverSources[0].historyEligible&&
            !seed.receiverHistoryUsed,"actual direct graph temporal metadata, current-only");
        auto movedCam=camera;movedCam.target.x+=.00002f;
        const auto moved=single(rayView,"surface_ray_temporal_pan",movedCam,true);
        require(moved.temporalResolved&&moved.surfaceRayStats.directDraws==1&&
            moved.receiverReplayEncoded&&!moved.receiverHistoryUsed&&!moved.macroRigidMotionUsed,
            "graph pan remains current-only");
        const auto cold=single(coldView,"surface_ray_temporal_cold",movedCam,true);
        (void)compareZoomReference(moved,cold);
        prisma.retireView(coldView);
        const auto limitedReceiver=single(rayView,"surface_ray_temporal_receiver_budget",movedCam,true,96ull*96*2);
        require(limitedReceiver.surfaceRayStats.directDraws==1&&
            limitedReceiver.surfaceRayStats.temporalReceiverBudgetRejected==1&&
            !limitedReceiver.surfaceRayStats.temporalReceiverBinds&&!limitedReceiver.receiverReplayEncoded&&
            !limitedReceiver.macroHistoryEligible,"graph receiver budget rejects entire pass, not the native graph");
        equalCapture(moved,limitedReceiver,"receiver budget preserves native HDR/D32");
        const auto fallback=single(rayView,"surface_ray_temporal_baked_transition",movedCam,false);
        require(fallback.temporalResolved&&!fallback.surfaceRayStats.directDraws&&
            !fallback.macroHistoryEligible&&!fallback.macroRigidMotionUsed&&!fallback.receiverHistoryUsed,
            "baked transition cannot reuse graph history");
        const auto bakedAgain=single(rayView,"surface_ray_temporal_baked_repeat",movedCam,false);
        require(bakedAgain.temporalResolved&&bakedAgain.macroHistoryEligible,"ordinary stable baked history recovers");

        // Two separate rigid receivers on either side of the same view.
        // The graph pixels are current-only while the neighbouring baked
        // chart keeps its stable owner mapping. No native MRT substitution.
        auto ordinary=model->materials;ordinary[0].macroSurfaceRay.reset();
        const auto right=mat4::translate({.04f,0,0});
        auto mixedCam=cameraAt(.02f,0,.0015f);
        const auto mixed=[&](const char* name,bool enabled){
            return captureView(dev,renderer,prisma,*model,nullptr,mixedCam,96,96,mixedView,false,0,name,
                folder,false,false,mat4::identity(),true,true,&right,&ordinary,{},0,{},enabled);
        };
        const auto mixedSeed=mixed("surface_ray_temporal_mixed_seed",true);
        require(mixedSeed.receiverReplayEncoded&&!mixedSeed.receiverMrtEncoded&&
            mixedSeed.receiverSources.size()==2&&mixedSeed.surfaceRayStats.directDraws==1&&
            !mixedSeed.receiverHistoryUsed,"graph and ordinary exact receiver inventory");
        mixedCam.target.x+=.00002f;
        const auto mixedPan=mixed("surface_ray_temporal_mixed_pan",true);
        require(mixedPan.receiverReplayEncoded&&mixedPan.receiverHistoryUsed&&
            mixedPan.receiverMatchedSources==1,"only the ordinary receiver has a previous mapping");
        for(const auto& s:mixedPan.receiverSources)
            require(s.historyEligible!=s.graphCurrentOnly,"no graph history permission");
        // Return the previous fixture histories before admitting fresh
        // graph views; the production owner has a strict four-view quota.
        prisma.retireView(rayView);prisma.retireView(mixedView);
        // Stage 20L is a separate opt-in. The same canonical view/pose
        // and native ray grid can accumulate only full graph-hit texels.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_HISTORY","1");
        constexpr uint64_t graphView=734,graphCold=735,graphOther=736;
        const auto historySeed=single(graphView,"surface_ray_history_seed",camera,true);
        require(historySeed.receiverReplayEncoded&&historySeed.receiverHistoryStored&&
            !historySeed.graphHistoryMappedSources&&historySeed.receiverSources.size()==1&&
            historySeed.receiverSources[0].graphHistory.generation,"cold graph ray-grid certificate");
        require(historySeed.receiverHistory.success()&&historySeed.receiverHistory.pixels.size()==8*historySeed.pixels(),
            "actual packed graph receiver history extent");
        const auto graphPixel=[&](const Capture& c,size_t p,float route=3.f){
            if(!c.receivers.success()||c.receivers.format!=gfx::PixelFormat::RGBA32F||
               c.receivers.pixels.size()!=16*c.pixels()||p>=c.pixels())return false;
            float4 raw{};std::memcpy(&raw,c.receivers.pixels.data()+16*p,16);
            return raw.w==route&&macro::decodeTemporalReceiver(raw,c.depthAt(p),c.receiverSources);
        };
        size_t graphHits=0,storedHits=0;
        for(size_t p=0;p<historySeed.pixels();++p){
            if(graphPixel(historySeed,p))++graphHits;
            const auto* bytes=historySeed.receiverHistory.pixels.data()+8*p;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            float4 raw{};if(macro::unpackTemporalReceiverHistory(encoded,raw)&&raw.w==3.f)++storedHits;
        }
        require(graphHits>32&&storedHits>32,"actual native D32-validated full graph-hit tags in compact history");
        // Small light variation gives a nontrivial previous HDR value
        // without changing the graph, geometry or physical receiver rays.
        const float oldSun=renderer.lighting.sunIntensity;
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto historyWarm=single(graphView,"surface_ray_history_warm",camera,true);
        const auto historyCold=single(graphCold,"surface_ray_history_cold",camera,true);
        require(historyWarm.graphHistoryMappedSources==1&&historyWarm.receiverHistoryUsed&&
            historyWarm.receiverMatchedSources==1&&!historyWarm.macroRigidMotionUsed&&
            !historyCold.graphHistoryMappedSources,"only stable labelled graph history is mapped");
        equalCapture(historyWarm,historyCold,"same current native HDR/D32 independent of graph history");
        require(historyWarm.receiverHistoryStored&&historyCold.receiverHistoryStored&&
            historyWarm.receiverColor.success()&&historyCold.receiverColor.success()&&
            historyWarm.receiverColor.pixels.size()==8*historyWarm.pixels()&&
            historyCold.receiverColor.pixels.size()==8*historyCold.pixels(),"actual canonical graph HDR history extent");
        size_t blended=0;
        for(size_t p=0;p<historyWarm.pixels();++p){
            const bool different=std::memcmp(historyWarm.receiverColor.pixels.data()+8*p,
                historyCold.receiverColor.pixels.data()+8*p,8)!=0;
            if(different){
                require(graphPixel(historyWarm,p),"graph fallback/miss must remain cold current colour");
                ++blended;
            }
        }
        require(blended>0,"actual graph-hit temporal colour accumulation");
        prisma.retireView(graphCold);
        const auto independent=single(graphOther,"surface_ray_history_independent",camera,true);
        require(!independent.graphHistoryMappedSources,"no graph history across cameras");
        auto gridPan=camera;gridPan.target.x+=2.f*camera.orthoHalfHeightOverride/96.f;
        const auto shifted=single(graphView,"surface_ray_history_integer_pan",gridPan,true);
        require(shifted.graphHistoryMappedSources==1&&shifted.receiverHistoryUsed,
            "same physical ray grid at integer orthographic pan");
        gridPan.target.x+=camera.orthoHalfHeightOverride/96.f;
        const auto subpixel=single(graphView,"surface_ray_history_subpixel",gridPan,true);
        require(!subpixel.graphHistoryMappedSources&&!subpixel.receiverHistoryUsed,
            "subpixel camera shift requires a previous intersection certificate");
        const auto reseeded=single(graphView,"surface_ray_history_reseed",gridPan,true);
        require(reseeded.graphHistoryMappedSources==1,"stable grid can accumulate again");
        prisma.resetMotionHistory(graphView);
        const auto cut=single(graphView,"surface_ray_history_cut",gridPan,true);
        require(!cut.graphHistoryMappedSources&&!cut.receiverHistoryUsed,"camera cut invalidates graph history");
        renderer.lighting.sunIntensity=oldSun;
        prisma.retireView(graphView);prisma.retireView(graphOther);
        std::printf("[macro-materials] PASS direct graph native history fullHits=%zu stored=%zu blended=%zu\n",
            graphHits,storedHits,blended);
        // Stage 20M: same material-local orthographic rays with an
        // independently translated rigid receiver; compare matched native
        // HDR/D32 and actual graph history against a cold view.
        constexpr uint64_t movingView=737,movingCold=738;
        const auto motionSeed=single(movingView,"surface_ray_history_motion_seed",camera,true);
        require(motionSeed.receiverHistoryStored&&!motionSeed.graphHistoryMappedSources&&
            motionSeed.receiverSources.size()==1,"cold moving graph source");
        const float metrePerPixel=2.f*camera.orthoHalfHeightOverride/96.f;
        const auto movedWorld=mat4::translate({metrePerPixel,0,0});
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto motionWarm=single(movingView,"surface_ray_history_motion_warm",camera,true,
            macro::defaultSurfaceRayRasterSites,movedWorld);
        const auto motionCold=single(movingCold,"surface_ray_history_motion_cold",camera,true,
            macro::defaultSurfaceRayRasterSites,movedWorld);
        require(motionWarm.receiverHistoryUsed&&motionWarm.graphHistoryMappedSources==1&&
            motionWarm.receiverSources.size()==1&&!motionCold.graphHistoryMappedSources,
            "translated receiver has exactly one certified graph row");
        equalCapture(motionWarm,motionCold,"translated receiver current native HDR/D32 unchanged by history");
        float2 motionShift{};
        require(macro::surfaceRayHistoryPixelShift(motionSeed.receiverSources[0].graphHistory,
            motionWarm.receiverSources[0].graphHistory,motionSeed.receiverSources[0].world,
            motionWarm.receiverSources[0].world,motionShift)&&std::abs(motionShift.x)==1.f&&motionShift.y==0.f,
            "actual material-local native ray shift is one texel");
        require(motionWarm.receiverColor.success()&&motionCold.receiverColor.success()&&
            motionWarm.receiverColor.pixels.size()==8*motionWarm.pixels()&&
            motionCold.receiverColor.pixels.size()==8*motionCold.pixels(),"translated receiver HDR history extent");
        size_t movingBlended=0;
        for(size_t p=0;p<motionWarm.pixels();++p){
            if(std::memcmp(motionWarm.receiverColor.pixels.data()+8*p,
                motionCold.receiverColor.pixels.data()+8*p,8)==0)continue;
            const int priorX=int(p%96)+int(motionShift.x);
            require(priorX>=0&&priorX<96&&graphPixel(motionWarm,p),
                "moving graph history cannot cross viewport or fallback route");
            const size_t priorP=(p/96)*96+size_t(priorX);
            require(graphPixel(motionSeed,priorP)&&macro::temporalReceiverDepthMatch(
                motionSeed.depthAt(priorP),motionWarm.depthAt(p)),
                "moving graph history samples the corresponding prior full-hit native depth");
            ++movingBlended;
        }
        require(movingBlended>0,"actual translated graph colour accumulation");
        prisma.retireView(movingCold);
        const auto halfWorld=mat4::translate({metrePerPixel*1.5f,0,0});
        const auto motionSubpixel=single(movingView,"surface_ray_history_motion_subpixel",camera,true,
            macro::defaultSurfaceRayRasterSites,halfWorld);
        require(!motionSubpixel.graphHistoryMappedSources&&!motionSubpixel.receiverHistoryUsed,
            "subpixel receiver translation remains current-only");
        renderer.lighting.sunIntensity=oldSun;prisma.retireView(movingView);
        std::printf("[macro-materials] PASS direct graph translated history blended=%zu\n",movingBlended);
        // Stage 20N2: the ordinary ortho projection spans 1200 m.
        // On this sub-millimetre chart it must reject approximate history,
        // even though the CPU can still encode a candidate source row.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","1");
        constexpr uint64_t pointView=739,pointCold=740;
        const auto pointCase=[&](const Camera& first,const Camera& next,const char* prefix,bool expectBlend){
            const auto name=[&](const char* suffix){return std::string(prefix)+suffix;};
            renderer.lighting.sunIntensity=oldSun;
            const auto seed=single(pointView,name("_seed").c_str(),first,true);
            require(seed.receiverHistoryStored&&seed.receiverSources.size()==1&&
                seed.surfaceRayStats.directDraws==1,"seed actual native graph hits for point history");
            renderer.lighting.sunIntensity=oldSun*.98f;
            const auto warm=single(pointView,name("_warm").c_str(),next,true);
            const auto fresh=single(pointCold,name("_cold").c_str(),next,true);
            require(warm.graphPointHistoryMappedSources==1&&warm.graphHistoryMappedSources==1&&
                warm.receiverHistoryUsed&&!fresh.graphPointHistoryMappedSources&&warm.receiverSources.size()==1&&
                warm.surfaceRayStats.directDraws==1,"independent camera movement encodes point route");
            equalCapture(warm,fresh,"point history preserves current HDR/D32");
            require(warm.receiverColor.success()&&fresh.receiverColor.success()&&
                warm.receiverColor.pixels.size()==8*warm.pixels()&&
                fresh.receiverColor.pixels.size()==8*fresh.pixels(),"point HDR history extent");
            const auto& before=seed.receiverSources[0];const auto& after=warm.receiverSources[0];
            mat4 pointMap,pointInverse,currentInverse;float pointTolerance=0;
            require(macro::surfaceRayHistoryPointProjection(before.graphHistory,after.graphHistory,
                before.world,after.world,pointMap,pointInverse,pointTolerance)&&
                macro::surfaceRayPointInverse(after.graphHistory.projection,currentInverse),"actual native point matrices");
            size_t fullHits=0,eligible=0,blended=0,changedDepth=0;
            for(size_t p=0;p<warm.pixels();++p){
                const bool changed=std::memcmp(warm.receiverColor.pixels.data()+8*p,
                    fresh.receiverColor.pixels.data()+8*p,8)!=0;
                bool accepted=false,priorDepthChanged=false;
                if(graphPixel(warm,p)){
                    ++fullHits;
                    // GPU readback orientation is backend-dependent. These
                    // small x/z camera translations keep the same prior row;
                    // use the actual native coordinate convention.
                    const float y=(float(p/96)+.5f)/96.f;
                    const bool flipY=dev.info().renderTargetFlipY;
                    const float2 uv{(float(p%96)+.5f)/96.f,flipY?1.f-y:y};
                    macro::SurfaceRayPointCandidate candidate;
                    if(macro::surfaceRayHistoryPointCandidate(currentInverse,pointMap,uv,warm.depthAt(p),
                            after.graphHistory.zeroToOne,96,96,candidate)){
                        const uint32_t priorY=flipY?95u-candidate.y:candidate.y;
                        const size_t priorP=size_t(priorY)*96+candidate.x;
                        accepted=graphPixel(seed,priorP)&&
                            macro::temporalReceiverDepthMatch(seed.depthAt(priorP),candidate.expectedDepth)&&
                            macro::surfaceRayHistoryPointMatch(currentInverse,pointInverse,uv,candidate.uv,
                                warm.depthAt(p),seed.depthAt(priorP),after.graphHistory.zeroToOne,pointTolerance);
                        priorDepthChanged=!macro::temporalReceiverDepthMatch(seed.depthAt(priorP),warm.depthAt(p));
                    }
                }
                eligible+=accepted;
                if(changed){
                    require(accepted,"point history may only use an actual nearby full hit and projected prior D32");
                    ++blended;changedDepth+=priorDepthChanged;
                }
            }
            require(fullHits>32,"native full graph hits, not a fallback-only fixture");
            // Stage 20O1: reference consumer uses the actual selected
            // chart, actual current and prior native texels, stored owner
            // tags and both independent graph roots. No colour mapping
            // or renderer history permission is implied by these counts.
            if(expectBlend){
                require(macro::sameSurfaceRayPlanarSource(before,after),
                    "renderer published matching uploaded chart/program proofs");
                require(seed.receiverHistory.success()&&seed.receiverHistory.pixels.size()==8*seed.pixels(),
                    "prior packed native owner/depth readback");
                const bool flipY=dev.info().renderTargetFlipY;
                size_t attempted=0,matched=0;
                for(size_t p=0;p<warm.pixels()&&attempted<macro::maxSurfaceRayPairBatch;++p){
                    if(p%7u!=0u||!graphPixel(warm,p))continue;
                    macro::SurfaceRayPlanarRasterSample a;
                    a.x=uint32_t(p%96);a.y=uint32_t(flipY?95u-p/96:p/96);
                    a.nativeDepth=warm.depthAt(p);
                    std::memcpy(&a.metadata,warm.receivers.pixels.data()+16*p,16);
                    macro::SurfaceRayPointCandidate candidate;
                    if(!macro::surfaceRayPlanarPreviousCandidate(after,before,a,candidate))continue;
                    const size_t oldP=size_t(flipY?95u-candidate.y:candidate.y)*96+candidate.x;
                    macro::SurfaceRayPlanarRasterSample b;
                    b.x=candidate.x;b.y=candidate.y;b.nativeDepth=seed.depthAt(oldP);
                    const auto* bytes=seed.receiverHistory.pixels.data()+8*oldP;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    if(!macro::unpackTemporalReceiverHistory(encoded,b.metadata))continue;
                    ++attempted;
                    macro::SurfaceRayPairResult proof;
                    if(macro::verifySurfaceRayPlanarReintersection(after,before,a,b,proof)){
                        require(proof.status()==macro::SurfaceRayPairStatus::Match&&
                            proof.match.y+proof.match.z<=proof.match.w,
                            "both native roots inside physical tolerance");
                        auto occluded=b;occluded.metadata.w=2.f;
                        require(!macro::verifySurfaceRayPlanarReintersection(after,before,a,occluded,proof),
                            "prior fallback or occluder cannot authorize paired replay");
                        ++matched;
                    }
                }
                require(attempted>0&&matched>0,"actual moving native graph chart and prior D32 reintersection");
                std::printf("[macro-materials] PASS planar graph reintersection reference attempted=%zu matched=%zu\n",
                    attempted,matched);
            }
            if(expectBlend)require(eligible>0&&blended>0&&changedDepth>0,
                "perspective point history actually accumulates despite changed native D32");
            else require(eligible==0&&blended==0,"wide orthographic D32/cancellation reserve vetoes accumulation");
            prisma.retireView(pointCold);prisma.retireView(pointView);
            std::printf("[macro-materials] %s fullHits=%zu eligible=%zu blended=%zu changedDepth=%zu\n",
                prefix,fullHits,eligible,blended,changedDepth);
            return blended;
        };
        auto pointCam=camera;pointCam.target.x+=metrePerPixel/128.f;
        pointCase(camera,pointCam,"surface_ray_history_point_wide_ortho",false);
        // Same physical chart/footprint with a genuine perspective camera,
        // a calibrated near/far range, and independent x/z camera motion.
        auto perspectiveCam=camera;perspectiveCam.ortho=false;
        perspectiveCam.distance=.01f;perspectiveCam.fovY=2.f*std::atan(.0015f/.01f);
        perspectiveCam.zNear=.004f;perspectiveCam.zFar=.04f;
        auto perspectiveMoved=perspectiveCam;
        perspectiveMoved.target.x+=metrePerPixel/512.f;
        perspectiveMoved.target.z+=.0000002f;
        const size_t pointBlended=pointCase(perspectiveCam,perspectiveMoved,
            "surface_ray_history_point_perspective",true);
        // Stage 20O2: production graph-specialized PRISMA resolve.
        // Compare matched native scene captures, then inspect every pixel
        // whose resolved HDR history differs from the cold reference.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        constexpr uint64_t pairedView=743,pairedCold=744;
        renderer.lighting.sunIntensity=oldSun;
        const auto pairedSeed=single(pairedView,"surface_ray_paired_seed",perspectiveCam,true);
        require(pairedSeed.receiverHistoryStored&&pairedSeed.receiverSources.size()==1&&
            !pairedSeed.graphReintersectionMappedSources,"cold paired seed");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto pairedWarm=single(pairedView,"surface_ray_paired_warm",perspectiveMoved,true);
        const auto pairedFresh=single(pairedCold,"surface_ray_paired_cold",perspectiveMoved,true);
        require(pairedWarm.receiverHistoryUsed&&pairedWarm.graphReintersectionMappedSources==1&&
            pairedWarm.graphPointHistoryMappedSources==1&&pairedWarm.receiverSources.size()==1&&
            !pairedFresh.graphReintersectionMappedSources,"production paired specialization encoded");
        equalCapture(pairedWarm,pairedFresh,"paired resolve preserves current native HDR/D32");
        const auto pairStride=macro::surfaceRayPlanarResolveStride(96,96);
        require(pairStride&&pairedWarm.graphReintersectionSites==(96u*96u+pairStride-1u)/pairStride&&
            pairedWarm.graphReintersectionSites<=macro::maxSurfaceRayPlanarResolveSites,
            "bounded production paired site inventory");
        require(pairedSeed.receiverHistory.success()&&pairedSeed.receiverHistory.pixels.size()==8*pairedSeed.pixels()&&
            pairedWarm.receiverColor.success()&&pairedFresh.receiverColor.success()&&
            pairedWarm.receiverColor.pixels.size()==8*pairedWarm.pixels()&&
            pairedFresh.receiverColor.pixels.size()==8*pairedFresh.pixels(),"actual paired history readback");
        size_t pairedChanged=0;
        const bool pairFlipY=dev.info().renderTargetFlipY;
        const auto& pairBefore=pairedSeed.receiverSources[0];const auto& pairAfter=pairedWarm.receiverSources[0];
        require(macro::sameSurfaceRayPlanarSource(pairBefore,pairAfter),"paired selected chart provenance");
        for(size_t p=0;p<pairedWarm.pixels();++p){
            if(std::memcmp(pairedWarm.receiverColor.pixels.data()+8*p,
                pairedFresh.receiverColor.pixels.data()+8*p,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(p%96);a.y=uint32_t(pairFlipY?95u-p/96:p/96);
            require(graphPixel(pairedWarm,p)&&macro::surfaceRayPlanarResolveSite(a.x,a.y,96,96,pairStride),
                "only scheduled full graph hits may change history");
            a.nativeDepth=pairedWarm.depthAt(p);
            std::memcpy(&a.metadata,pairedWarm.receivers.pixels.data()+16*p,16);
            macro::SurfaceRayPointCandidate candidate;
            require(macro::surfaceRayPlanarPreviousCandidate(pairAfter,pairBefore,a,candidate),
                "actual previous paired raster texel");
            const size_t oldP=size_t(pairFlipY?95u-candidate.y:candidate.y)*96+candidate.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=candidate.x;b.y=candidate.y;b.nativeDepth=pairedSeed.depthAt(oldP);
            const auto* bytes=pairedSeed.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayPlanarReintersection(pairAfter,pairBefore,a,b,proof),
                "paired GPU colour reuse must agree with independent actual native-root oracle");
            ++pairedChanged;
        }
        require(pairedChanged>0&&pairedChanged<=pairedWarm.graphReintersectionSites,
            "nonzero actual paired graph history accumulation within budget");
        prisma.retireView(pairedCold);
        prisma.resetMotionHistory(pairedView);
        const auto pairedCut=single(pairedView,"surface_ray_paired_cut",perspectiveMoved,true);
        require(!pairedCut.graphReintersectionMappedSources&&!pairedCut.receiverHistoryUsed,
            "paired route rejects a camera cut");
        prisma.retireView(pairedView);
        // Stage 20O4: inject synthetic per-view pressure at real completed
        // fences to validate the production schedule, not GPU performance.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE","1");
        constexpr uint64_t adaptivePairView=747,adaptivePairCold=748;
        const double targetMs=defaultPrismaEffect(PrismaType::TemporalResolve).get("targetGpuMs");
        require(targetMs>0.,"paired adaptive authored view target");
        renderer.lighting.sunIntensity=oldSun;
        auto adaptivePrior=single(adaptivePairView,"surface_ray_adaptive_pair_seed",perspectiveCam,true);
        require(!adaptivePrior.graphReintersectionMappedSources,"cold adaptive pair");
        size_t adaptiveChanged=0;
        for(uint32_t step=0;step<5;++step){
            if(step){
                require(dev.gpuCompletedFence()!=0,"completed native fence for synthetic scoped timing");
                prisma.acceptViewGpuTiming(adaptivePairView,step==4?targetMs*1.1:targetMs*.5);
            }
            const Camera& next=step%2==0?perspectiveMoved:perspectiveCam;
            renderer.lighting.sunIntensity=step%2==0?oldSun*.98f:oldSun;
            const auto label="surface_ray_adaptive_pair_"+std::to_string(step);
            auto actual=single(adaptivePairView,label.c_str(),next,true);
            const uint32_t cap=step==3?4096u:2048u;
            const auto schedule=macro::makeSurfaceRayPlanarSchedule(96,96,cap,step,true);
            require(actual.graphReintersectionMappedSources==1&&actual.graphReintersectionAdaptive&&
                actual.graphReintersectionTimingUsed==(step!=0)&&actual.graphReintersectionCap==cap&&
                actual.graphReintersectionStride==schedule.stride&&actual.graphReintersectionPhaseCode==schedule.phaseCode&&
                actual.graphReintersectionSites==schedule.sites,"encoded adaptive pair cap and rotating site inventory");
            if(step==3){
                const auto coldAdaptive=single(adaptivePairCold,"surface_ray_adaptive_pair_cold",next,true);
                equalCapture(actual,coldAdaptive,"adaptive paired resolve preserves native HDR/D32");
                require(!coldAdaptive.graphReintersectionMappedSources&&actual.receiverSources.size()==1&&
                    adaptivePrior.receiverSources.size()==1&&actual.receiverColor.success()&&coldAdaptive.receiverColor.success()&&
                    actual.receiverColor.pixels.size()==8*actual.pixels()&&coldAdaptive.receiverColor.pixels.size()==8*coldAdaptive.pixels()&&
                    adaptivePrior.receiverHistory.success()&&adaptivePrior.receiverHistory.pixels.size()==8*adaptivePrior.pixels(),
                    "actual expanded pair history readback");
                const auto& before=adaptivePrior.receiverSources[0];const auto& after=actual.receiverSources[0];
                const bool flipY=dev.info().renderTargetFlipY;
                for(size_t p=0;p<actual.pixels();++p){
                    if(std::memcmp(actual.receiverColor.pixels.data()+8*p,coldAdaptive.receiverColor.pixels.data()+8*p,8)==0)continue;
                    macro::SurfaceRayPlanarRasterSample a;
                    a.x=uint32_t(p%96);a.y=uint32_t(flipY?95u-p/96:p/96);
                    require(graphPixel(actual,p)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                        schedule.stride,schedule.phaseCode),"expanded pair only changes scheduled graph hits");
                    a.nativeDepth=actual.depthAt(p);
                    std::memcpy(&a.metadata,actual.receivers.pixels.data()+16*p,16);
                    macro::SurfaceRayPointCandidate candidate;
                    require(macro::surfaceRayPlanarPreviousCandidate(after,before,a,candidate),"expanded actual prior candidate");
                    const size_t oldP=size_t(flipY?95u-candidate.y:candidate.y)*96+candidate.x;
                    macro::SurfaceRayPlanarRasterSample b;
                    b.x=candidate.x;b.y=candidate.y;b.nativeDepth=adaptivePrior.depthAt(oldP);
                    const auto* bytes=adaptivePrior.receiverHistory.pixels.data()+8*oldP;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    macro::SurfaceRayPairResult proof;
                    require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                        macro::verifySurfaceRayPlanarReintersection(after,before,a,b,proof),"expanded paired native root oracle");
                    ++adaptiveChanged;
                }
                require(adaptiveChanged>0&&adaptiveChanged<=schedule.sites,"nonzero bounded expanded history reuse");
                prisma.retireView(adaptivePairCold);
            }
            adaptivePrior=std::move(actual);
        }
        prisma.resetMotionHistory(adaptivePairView);
        const auto adaptiveCut=single(adaptivePairView,"surface_ray_adaptive_pair_cut",perspectiveCam,true);
        require(!adaptiveCut.graphReintersectionMappedSources,"adaptive pair camera cut");
        const auto adaptiveReset=single(adaptivePairView,"surface_ray_adaptive_pair_reset",perspectiveMoved,true);
        require(adaptiveReset.graphReintersectionMappedSources==1&&adaptiveReset.graphReintersectionCap==2048&&
            adaptiveReset.graphReintersectionPhaseCode==1&&!adaptiveReset.graphReintersectionTimingUsed,"cut resets paired budget and phase");
        prisma.retireView(adaptivePairView);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE","0");
        std::printf("[macro-materials] PASS adaptive planar graph history expandedBlended=%zu (synthetic scoped pressure)\n",adaptiveChanged);
        // Stage 20O5: distinct uploaded graphs on adjacent independent
        // rigid models, both sampled by one shared bounded resolve.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_MULTI","1");
        auto secondGraphModel=makeReliefScene();
        secondGraphModel->path="macro-paired-second-graph";
        if(!pooled)secondGraphModel->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        secondGraphModel->images.clear();auto& sm=secondGraphModel->materials[0];
        sm.normalTex=-1;sm.doubleSided=false;sm.baseColor={.25f,.48f,.65f,1.f};
        const auto secondGraph=Json::parse(R"({"version":1,"size":8,"nodes":[
          {"id":"g","op":"macroGrains","inputs":[],"properties":{"tileMetresU":0.04,"tileMetresV":0.04,"featureMetresU":0.002,"featureMetresV":0.002,"jitter":0}},
          {"id":"h","op":"macroHeight","inputs":["g"],"properties":{"amplitudeMetres":0.0006,"reliefBoundMetres":0.001}},
          {"id":"n","op":"normal","inputs":["h"],"properties":{"normalMetric":"physical","tileMetresU":0.04,"tileMetresV":0.04,"reliefBoundMetres":0.001}}
        ],"outputs":{"height":"h","normal":"n"}})");
        Json secondProfile;macro::MaterialProfile sp;
        require(macro::surfaceGraphProfile(texture_graph::compile(secondGraph),secondProfile,&error)&&
            macro::parseMaterialProfile(secondProfile,0,sp,&error)&&
            macro::prepareMacroSurfaceGraph(*secondGraphModel,sm,secondGraph,sp,&error)&&
            uploadModel(dev,*secondGraphModel,true),"second distinct resident planar graph");
        const auto firstBinding=macro::residentSurfaceRayBinding(dev,*model,model->materials[0]);
        const auto secondBinding=macro::residentSurfaceRayBinding(dev,*secondGraphModel,secondGraphModel->materials[0]);
        require(firstBinding&&secondBinding&&firstBinding->program.specializationKey()!=secondBinding->program.specializationKey()&&
            secondGraphModel->macroSurfaceRayPlanarCatalog,"two exact graph keys and uploaded chart provenance");
        ModelDraw secondDraw;secondDraw.model=secondGraphModel.get();secondDraw.persistentId=914;
        secondDraw.world=mat4::translate({.04f,0,0});
        const std::array<ModelDraw,1> extras{{secondDraw}};
        auto multiCamera=perspectiveCam;multiCamera.target.x=.02f;
        // Move enough to change quantized half-float history on both CPU architectures.
        auto multiMoved=multiCamera;multiMoved.target.x+=metrePerPixel/32.f;multiMoved.target.z+=.0000002f;
        constexpr uint64_t multiView=749,multiCold=750;
        const auto multi=[&](uint64_t id,const char* label,const Camera& cam){
            return captureView(dev,renderer,prisma,*model,nullptr,cam,96,96,id,false,0,label,folder,false,false,
                mat4::identity(),true,false,nullptr,nullptr,extras,0,{},true);
        };
        renderer.lighting.sunIntensity=oldSun;
        const auto multiSeed=multi(multiView,"surface_ray_multi_pair_seed",multiCamera);
        require(multiSeed.receiverHistoryStored&&multiSeed.receiverSources.size()==2&&
            multiSeed.surfaceRayStats.directDraws==2&&!multiSeed.graphReintersectionMappedSources,
            "two actual independent graph receivers");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto multiWarm=multi(multiView,"surface_ray_multi_pair_warm",multiMoved);
        const auto multiFresh=multi(multiCold,"surface_ray_multi_pair_cold",multiMoved);
        require(multiWarm.graphReintersectionMappedSources==2&&multiWarm.graphReintersectionMulti&&
            multiWarm.graphPointHistoryMappedSources==2&&multiWarm.receiverSources.size()==2&&
            multiWarm.graphReintersectionOwners[0]!=multiWarm.graphReintersectionOwners[1]&&
            multiWarm.graphReintersectionProjectedPixels[0]>0&&multiWarm.graphReintersectionProjectedPixels[1]>0&&
            !multiFresh.graphReintersectionMappedSources,"dual graph specialization encoded");
        equalCapture(multiWarm,multiFresh,"dual paired resolve preserves native HDR/D32");
        const auto multiSchedule=macro::makeSurfaceRayPlanarSchedule(96,96,macro::maxSurfaceRayPlanarResolveSites);
        require(multiWarm.graphReintersectionSites==multiSchedule.sites&&
            multiWarm.graphReintersectionSites<=macro::maxSurfaceRayPlanarResolveSites&&
            multiWarm.receiverColor.success()&&multiFresh.receiverColor.success()&&
            multiWarm.receiverColor.pixels.size()==8*multiWarm.pixels()&&
            multiFresh.receiverColor.pixels.size()==8*multiFresh.pixels()&&
            multiSeed.receiverHistory.success()&&multiSeed.receiverHistory.pixels.size()==8*multiSeed.pixels(),
            "shared global site cap, not one cap per graph");
        std::array<size_t,2> multiChanged{};
        const bool multiFlip=dev.info().renderTargetFlipY;
        for(size_t pixel=0;pixel<multiWarm.pixels();++pixel){
            if(std::memcmp(multiWarm.receiverColor.pixels.data()+8*pixel,multiFresh.receiverColor.pixels.data()+8*pixel,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(pixel%96);a.y=uint32_t(multiFlip?95u-pixel/96:pixel/96);
            require(graphPixel(multiWarm,pixel)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                multiSchedule.stride,multiSchedule.phaseCode),"dual history changes scheduled full graph hits only");
            a.nativeDepth=multiWarm.depthAt(pixel);
            std::memcpy(&a.metadata,multiWarm.receivers.pixels.data()+16*pixel,16);
            const auto* after=macro::decodeTemporalReceiver(a.metadata,a.nativeDepth,multiWarm.receiverSources);
            require(after!=nullptr,"decode actual selected graph owner");
            const macro::TemporalReceiverSource* before=nullptr;
            for(const auto& old:multiSeed.receiverSources)
                if(macro::sameSurfaceRayPlanarSource(old,*after)){before=&old;break;}
            require(before!=nullptr,"same material chart and graph generation across frames");
            const size_t slot=after->owner==multiWarm.graphReintersectionOwners[0]?0u:1u;
            require(after->owner==multiWarm.graphReintersectionOwners[slot],"changed owner belongs to selected graph pair");
            macro::SurfaceRayPointCandidate candidate;
            require(macro::surfaceRayPlanarPreviousCandidate(*after,*before,a,candidate),"actual prior candidate per graph");
            const size_t oldP=size_t(multiFlip?95u-candidate.y:candidate.y)*96+candidate.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=candidate.x;b.y=candidate.y;b.nativeDepth=multiSeed.depthAt(oldP);
            const auto* bytes=multiSeed.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayPlanarReintersection(*after,*before,a,b,proof),
                "each graph's independent actual native roots and owner");
            ++multiChanged[slot];
        }
        require(multiChanged[0]>0&&multiChanged[1]>0&&
            multiChanged[0]+multiChanged[1]<=multiWarm.graphReintersectionSites,
            "positive accumulation for both graphs within ONE view cap");
        prisma.retireView(multiCold);prisma.retireView(multiView);
        require(dev.waitForResourceIdle(),"dual graph fixture idle");releaseModel(dev,*secondGraphModel);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_MULTI","0");
        std::printf("[macro-materials] PASS dual planar graph history sites=%u blended=%zu,%zu\n",
            multiWarm.graphReintersectionSites,multiChanged[0],multiChanged[1]);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","0");
        // Stage 20P1: real folded indexed chart and native D32 reference
        // queries. No production paired history is authorized for it.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY","1");
        auto folded=makeReliefScene();folded->path="macro-folded-metric-chart";
        if(!pooled)folded->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        macro_fixture::foldMetricQuad(*folded,.06f);folded->finalize();
        folded->images.clear();auto& fm=folded->materials[0];fm.normalTex=-1;fm.doubleSided=false;
        require(macro::prepareMacroSurfaceGraph(*folded,fm,graph,p,&error)&&uploadModel(dev,*folded,true)&&
            folded->macroSurfaceRayPlanarCatalog&&folded->macroSurfaceRayPlanarCatalog->charts.empty()&&
            folded->macroSurfaceRayPlanarCatalog->trianglePatches.size()==1,
            "actual folded chart uploads a complete independent triangle patch");
        auto foldedCamera=perspectiveCam;foldedCamera.target={0,0,0};
        auto foldedMoved=foldedCamera;foldedMoved.target.x+=metrePerPixel/512.f;
        constexpr uint64_t foldedView=751;
        const auto foldedCapture=[&](const char* label,const Camera& cam,uint64_t id){
            return captureView(dev,renderer,prisma,*folded,nullptr,cam,96,96,id,false,0,label,folder,
                false,true,mat4::identity(),true,false,nullptr,nullptr,{},0,{},true);
        };
        renderer.lighting.sunIntensity=oldSun;
        const auto foldedSeed=foldedCapture("surface_ray_folded_seed",foldedCamera,foldedView);
        const auto foldedWarm=foldedCapture("surface_ray_folded_moved",foldedMoved,foldedView);
        require(foldedSeed.receiverHistoryStored&&foldedWarm.receiverSources.size()==1&&foldedSeed.receiverSources.size()==1&&
            foldedSeed.surfaceRayStats.directDraws==1&&foldedWarm.surfaceRayStats.directDraws==1&&
            !foldedWarm.graphReintersectionMappedSources&&!foldedWarm.graphHistoryMappedSources,
            "actual folded native receivers with no production paired history");
        const auto& beforeFold=foldedSeed.receiverSources[0];const auto& afterFold=foldedWarm.receiverSources[0];
        require(macro::sameSurfaceRayTriangleSource(beforeFold,afterFold)&&!afterFold.graphHistory.planarChart&&
            foldedSeed.receiverHistory.success()&&foldedSeed.receiverHistory.pixels.size()==8*foldedSeed.pixels(),
            "renderer publishes exact selected uploaded folded provenance");
        std::array<uint32_t,2> foldedMatched{};uint32_t foldedAttempted=0;
        const bool foldedFlip=dev.info().renderTargetFlipY;
        for(size_t px=0;px<foldedWarm.pixels()&&foldedAttempted<macro::maxSurfaceRayPairBatch;++px){
            if(px%17u!=0u||!graphPixel(foldedWarm,px))continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(px%96);a.y=uint32_t(foldedFlip?95u-px/96:px/96);a.nativeDepth=foldedWarm.depthAt(px);
            std::memcpy(&a.metadata,foldedWarm.receivers.pixels.data()+16*px,16);
            macro::SurfaceRayPointCandidate cp;
            if(!macro::surfaceRayTrianglePreviousCandidate(afterFold,beforeFold,a,cp))continue;
            const size_t oldP=size_t(foldedFlip?95u-cp.y:cp.y)*96+cp.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=cp.x;b.y=cp.y;b.nativeDepth=foldedSeed.depthAt(oldP);
            const auto* bytes=foldedSeed.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            if(!macro::unpackTemporalReceiverHistory(encoded,b.metadata))continue;
            ++foldedAttempted;
            macro::SurfaceRayPairResult proof;uint32_t face=0;
            if(macro::verifySurfaceRayTriangleReintersection(afterFold,beforeFold,a,b,proof,&face)){
                require(face<2,"folded native reference face");++foldedMatched[face];
            }
        }
        require(foldedMatched[0]>0&&foldedMatched[1]>0,"independent actual native root matches on both folded faces");
        // Stage 20P2: the actual production history consumer must now
        // change color only at scheduled, independently certified roots.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","1");
        constexpr uint64_t foldedCold=752;
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto foldedResolved=foldedCapture("surface_ray_folded_paired",foldedCamera,foldedView);
        const auto foldedFresh=foldedCapture("surface_ray_folded_cold",foldedCamera,foldedCold);
        require(foldedResolved.receiverHistoryUsed&&foldedResolved.graphReintersectionMappedSources==1&&
            foldedResolved.graphReintersectionTriangleFaces==2&&foldedResolved.graphPointHistoryMappedSources==1&&
            foldedResolved.receiverSources.size()==1&&!foldedFresh.graphReintersectionMappedSources,
            "actual production triangle specialization encoded");
        equalCapture(foldedResolved,foldedFresh,"triangle resolve preserves current native HDR/D32");
        const auto foldedSchedule=macro::makeSurfaceRayPlanarSchedule(96,96,macro::maxSurfaceRayPlanarResolveSites);
        require(foldedResolved.graphReintersectionSites==foldedSchedule.sites&&
            foldedResolved.receiverColor.success()&&foldedFresh.receiverColor.success()&&
            foldedResolved.receiverColor.pixels.size()==8*foldedResolved.pixels()&&
            foldedFresh.receiverColor.pixels.size()==8*foldedFresh.pixels()&&
            foldedWarm.receiverHistory.success()&&foldedWarm.receiverHistory.pixels.size()==8*foldedWarm.pixels(),
            "triangle native history readback and bounded site inventory");
        const auto& fcNow=foldedResolved.receiverSources[0];const auto& fcOld=foldedWarm.receiverSources[0];
        std::array<uint32_t,2> foldedBlended{};
        for(size_t pixel=0;pixel<foldedResolved.pixels();++pixel){
            if(std::memcmp(foldedResolved.receiverColor.pixels.data()+8*pixel,
                foldedFresh.receiverColor.pixels.data()+8*pixel,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(pixel%96);a.y=uint32_t(foldedFlip?95u-pixel/96:pixel/96);
            require(graphPixel(foldedResolved,pixel)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                foldedSchedule.stride,foldedSchedule.phaseCode),"only scheduled full triangle graph hits may blend");
            a.nativeDepth=foldedResolved.depthAt(pixel);
            std::memcpy(&a.metadata,foldedResolved.receivers.pixels.data()+16*pixel,16);
            macro::SurfaceRayPointCandidate cp;
            require(macro::surfaceRayTrianglePreviousCandidate(fcNow,fcOld,a,cp),"actual triangle prior candidate");
            const size_t oldP=size_t(foldedFlip?95u-cp.y:cp.y)*96+cp.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=cp.x;b.y=cp.y;b.nativeDepth=foldedWarm.depthAt(oldP);
            const auto* bytes=foldedWarm.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;uint32_t face=0;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayTriangleReintersection(fcNow,fcOld,a,b,proof,&face)&&face<2,
                "every blended triangle pixel agrees with both actual native roots and unique face");
            ++foldedBlended[face];
        }
        require(foldedBlended[0]>0&&foldedBlended[1]>0&&
            foldedBlended[0]+foldedBlended[1]<=foldedResolved.graphReintersectionSites,
            "positive bounded production triangle accumulation on both faces");
        prisma.retireView(foldedCold);prisma.resetMotionHistory(foldedView);
        const auto foldedCut=foldedCapture("surface_ray_folded_cut",foldedCamera,foldedView);
        require(!foldedCut.graphReintersectionMappedSources&&!foldedCut.receiverHistoryUsed,
            "triangle paired history rejects camera cut");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","0");
        std::printf("[macro-materials] PASS production triangle graph history sites=%u blended=%u,%u\n",
            foldedResolved.graphReintersectionSites,foldedBlended[0],foldedBlended[1]);
        prisma.retireView(foldedView);require(dev.waitForResourceIdle(),"folded graph reference idle");releaseModel(dev,*folded);
        // Stage 20P3: the complete sixteen-face mesh must be admitted,
        // never a subset of its competitors. Use actual native HDR/D32.
        // Preserve independent exact root authorization. At 4 mm clip distance
        // almost all CPU-valid sites fall outside the fixed grid budget.
        // A 1 mm perspective near plane exposes a positive sample on four faces.
        auto gridCamera=foldedCamera, gridMoved=foldedMoved;
        gridCamera.zNear=gridMoved.zNear=.001f;
        auto bentGrid=makeReliefScene();bentGrid->path="macro-bent-sixteen-face-grid";
        if(!pooled)bentGrid->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        macro_fixture::makeMetricBentGrid(*bentGrid,.04f,.04f,.004f);bentGrid->finalize();
        bentGrid->images.clear();auto& gm=bentGrid->materials[0];gm.normalTex=-1;gm.doubleSided=false;
        require(macro::prepareMacroSurfaceGraph(*bentGrid,gm,graph,p,&error)&&uploadModel(dev,*bentGrid,true)&&
            bentGrid->macroSurfaceRayPlanarCatalog&&bentGrid->macroSurfaceRayPlanarCatalog->trianglePatches.size()==1&&
            bentGrid->macroSurfaceRayPlanarCatalog->trianglePatches[0].faces.size()==16,
            "actual complete uploaded sixteen-face patch");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","1");
        constexpr uint64_t gridView=753,gridCold=754;
        const auto gridCapture=[&](uint64_t id,const char* label,const Camera& cam){
            return captureView(dev,renderer,prisma,*bentGrid,nullptr,cam,96,96,id,false,0,label,folder,
                false,true,mat4::identity(),true,false,nullptr,nullptr,{},0,{},true);
        };
        renderer.lighting.sunIntensity=oldSun;
        const auto gridSeed=gridCapture(gridView,"surface_ray_grid_seed",gridCamera);
        const auto gridDisabled=gridCapture(gridView,"surface_ray_grid_small_only",gridMoved);
        require(gridSeed.receiverHistoryStored&&gridDisabled.receiverHistoryStored&&
            !gridDisabled.graphReintersectionMappedSources&&!gridDisabled.graphPointHistoryMappedSources,
            "legacy two-face route rejects the complete sixteen-face patch");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE","1");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto gridWarm=gridCapture(gridView,"surface_ray_grid_warm",gridCamera);
        const auto gridFresh=gridCapture(gridCold,"surface_ray_grid_cold",gridCamera);
        require(gridWarm.graphReintersectionMappedSources==1&&gridWarm.graphReintersectionTriangleFaces==16&&
            gridWarm.graphPointHistoryMappedSources==1&&gridWarm.receiverHistoryUsed&&gridWarm.receiverSources.size()==1&&
            gridDisabled.receiverSources.size()==1&&!gridFresh.graphReintersectionMappedSources,
            "actual large triangle specialization encoded");
        equalCapture(gridWarm,gridFresh,"large triangle native HDR/D32 preserved");
        const auto gridCap=macro::surfaceRayTriangleLargeSiteCap(macro::maxSurfaceRayPlanarResolveSites,16);
        const auto gridSchedule=macro::makeSurfaceRayPlanarSchedule(96,96,gridCap);
        require(gridWarm.graphReintersectionCap==gridCap&&gridWarm.graphReintersectionSites==gridSchedule.sites&&
            gridWarm.graphReintersectionTriangleTestLimit==18u*16u*gridSchedule.sites&&
            gridWarm.graphReintersectionTriangleTestLimit<=macro::maxSurfaceRayTriangleCompetitorTests&&
            gridWarm.receiverColor.success()&&gridFresh.receiverColor.success()&&
            gridWarm.receiverColor.pixels.size()==8*gridWarm.pixels()&&gridFresh.receiverColor.pixels.size()==8*gridFresh.pixels()&&
            gridDisabled.receiverHistory.success()&&gridDisabled.receiverHistory.pixels.size()==8*gridDisabled.pixels(),
            "large triangle bounded competitor and history inventory");
        const auto& gridNow=gridWarm.receiverSources[0];const auto& gridOld=gridDisabled.receiverSources[0];
        std::array<uint32_t,16> gridBlended{};uint32_t gridChanged=0;
        for(size_t pixel=0;pixel<gridWarm.pixels();++pixel){
            if(std::memcmp(gridWarm.receiverColor.pixels.data()+8*pixel,gridFresh.receiverColor.pixels.data()+8*pixel,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(pixel%96);a.y=uint32_t(foldedFlip?95u-pixel/96:pixel/96);
            require(graphPixel(gridWarm,pixel)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                gridSchedule.stride,gridSchedule.phaseCode),"large patch changes only scheduled graph hits");
            a.nativeDepth=gridWarm.depthAt(pixel);
            std::memcpy(&a.metadata,gridWarm.receivers.pixels.data()+16*pixel,16);
            macro::SurfaceRayPointCandidate cp;
            require(macro::surfaceRayTrianglePreviousCandidate(gridNow,gridOld,a,cp),"large patch actual prior candidate");
            const size_t oldP=size_t(foldedFlip?95u-cp.y:cp.y)*96+cp.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=cp.x;b.y=cp.y;b.nativeDepth=gridDisabled.depthAt(oldP);
            const auto* bytes=gridDisabled.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;uint32_t face=0;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayTriangleReintersection(gridNow,gridOld,a,b,proof,&face)&&face<16,
                "every large patch blended pixel agrees with complete CPU face and root oracle");
            ++gridBlended[face];++gridChanged;
        }
        const auto touched=std::count_if(gridBlended.begin(),gridBlended.end(),[](uint32_t n){return n>0;});
        require(touched>=2&&std::any_of(gridBlended.begin()+2,gridBlended.end(),[](uint32_t n){return n>0;})&&
            gridChanged<=gridSchedule.sites,"positive multi-face history beyond two-face path");
        prisma.retireView(gridCold);prisma.resetMotionHistory(gridView);
        const auto gridCut=gridCapture(gridView,"surface_ray_grid_cut",gridCamera);
        require(!gridCut.graphReintersectionMappedSources&&!gridCut.receiverHistoryUsed,"large patch cut rejection");
        prisma.retireView(gridView);require(dev.waitForResourceIdle(),"large triangle fixture idle");releaseModel(dev,*bentGrid);
        std::printf("[macro-materials] PASS production large triangle graph history faces=16 touched=%zu sites=%u blended=%u competitorLimit=%u\n",
            size_t(touched),gridSchedule.sites,gridChanged,gridWarm.graphReintersectionTriangleTestLimit);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE","0");
        // Stage 20P4c: complete 128-face upload and guarded BVH history.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE","1");
        auto virtualGrid=makeReliefScene();virtualGrid->path="macro-virtual-128-face-grid";
        if(!pooled)virtualGrid->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        macro_fixture::makeMetricBentGrid(*virtualGrid,.04f,.04f,.006f,8,8);virtualGrid->finalize();
        virtualGrid->images.clear();auto& vm=virtualGrid->materials[0];vm.normalTex=-1;vm.doubleSided=false;
        require(macro::prepareMacroSurfaceGraph(*virtualGrid,vm,graph,p,&error)&&uploadModel(dev,*virtualGrid,true)&&
            virtualGrid->macroSurfaceRayPlanarCatalog&&virtualGrid->macroSurfaceRayPlanarCatalog->trianglePatches.size()==1&&
            virtualGrid->macroSurfaceRayPlanarCatalog->trianglePatches[0].faces.size()==128,
            "actual complete uploaded 128-face patch");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","1");
        constexpr uint64_t virtualView=755,virtualCold=756;
        const auto virtualCapture=[&](uint64_t id,const char* label,const Camera& cam){
            return captureView(dev,renderer,prisma,*virtualGrid,nullptr,cam,96,96,id,false,0,label,folder,
                false,true,mat4::identity(),true,false,nullptr,nullptr,{},0,{},true);
        };
        renderer.lighting.sunIntensity=oldSun;
        const auto virtualSeed=virtualCapture(virtualView,"surface_ray_virtual_seed",gridCamera);
        const auto virtualDisabled=virtualCapture(virtualView,"surface_ray_virtual_small_only",gridMoved);
        require(virtualSeed.receiverHistoryStored&&virtualDisabled.receiverHistoryStored&&
            !virtualDisabled.graphReintersectionMappedSources&&!virtualDisabled.graphPointHistoryMappedSources,
            "virtual capture alone does not authorize history");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE","1");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto virtualWarm=virtualCapture(virtualView,"surface_ray_virtual_warm",gridCamera);
        const auto virtualFresh=virtualCapture(virtualCold,"surface_ray_virtual_cold",gridCamera);
        require(virtualWarm.graphReintersectionMappedSources==1&&virtualWarm.graphReintersectionTriangleFaces==128&&
            virtualWarm.graphReintersectionVirtualPageBytes==macro::maxSurfaceRayVirtualPageBytes&&
            !virtualWarm.graphReintersectionVirtualPageReused&&
            virtualWarm.graphPointHistoryMappedSources==1&&virtualWarm.receiverHistoryUsed&&virtualWarm.receiverSources.size()==1&&
            virtualDisabled.receiverSources.size()==1&&!virtualFresh.graphReintersectionMappedSources,
            "actual virtual triangle specialization encoded");
        equalCapture(virtualWarm,virtualFresh,"virtual triangle native HDR/D32 preserved");
        const auto virtualCap=macro::maxSurfaceRayVirtualSites;
        const auto virtualSchedule=macro::makeSurfaceRayPlanarSchedule(96,96,virtualCap);
        require(virtualWarm.graphReintersectionCap==virtualCap&&virtualWarm.graphReintersectionSites==virtualSchedule.sites&&
            virtualWarm.graphReintersectionTriangleTestLimit==18u*16u*virtualSchedule.sites&&
            virtualWarm.graphReintersectionVirtualNodeLimit==18u*64u*virtualSchedule.sites&&
            virtualWarm.graphReintersectionTriangleTestLimit<=macro::maxSurfaceRayTriangleCompetitorTests&&
            virtualWarm.receiverColor.success()&&virtualFresh.receiverColor.success()&&
            virtualWarm.receiverColor.pixels.size()==8*virtualWarm.pixels()&&virtualFresh.receiverColor.pixels.size()==8*virtualFresh.pixels()&&
            virtualDisabled.receiverHistory.success()&&virtualDisabled.receiverHistory.pixels.size()==8*virtualDisabled.pixels(),
            "virtual triangle bounded competitor and history inventory");
        const auto& virtualNow=virtualWarm.receiverSources[0];const auto& virtualOld=virtualDisabled.receiverSources[0];
        std::array<uint32_t,128> virtualBlended{};uint32_t virtualChanged=0;
        for(size_t pixel=0;pixel<virtualWarm.pixels();++pixel){
            if(std::memcmp(virtualWarm.receiverColor.pixels.data()+8*pixel,virtualFresh.receiverColor.pixels.data()+8*pixel,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(pixel%96);a.y=uint32_t(foldedFlip?95u-pixel/96:pixel/96);
            require(graphPixel(virtualWarm,pixel)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                virtualSchedule.stride,virtualSchedule.phaseCode),"virtual patch changes only scheduled graph hits");
            a.nativeDepth=virtualWarm.depthAt(pixel);
            std::memcpy(&a.metadata,virtualWarm.receivers.pixels.data()+16*pixel,16);
            macro::SurfaceRayPointCandidate cp;
            require(macro::surfaceRayTrianglePreviousCandidate(virtualNow,virtualOld,a,cp),"virtual patch actual prior candidate");
            const size_t oldP=size_t(foldedFlip?95u-cp.y:cp.y)*96+cp.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=cp.x;b.y=cp.y;b.nativeDepth=virtualDisabled.depthAt(oldP);
            const auto* bytes=virtualDisabled.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;uint32_t face=0;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayTriangleReintersection(virtualNow,virtualOld,a,b,proof,&face)&&face<128,
                "every virtual patch blended pixel agrees with complete CPU face and root oracle");
            ++virtualBlended[face];++virtualChanged;
        }
        const auto virtualTouched=std::count_if(virtualBlended.begin(),virtualBlended.end(),[](uint32_t n){return n>0;});
        require(virtualTouched>=1&&std::any_of(virtualBlended.begin()+16,virtualBlended.end(),[](uint32_t n){return n>0;})&&
            virtualChanged<=virtualSchedule.sites,"positive virtual history beyond sixteen faces");
        prisma.retireView(virtualCold);
        const auto virtualRepeat=virtualCapture(virtualView,"surface_ray_virtual_reuse",gridMoved);
        require(virtualRepeat.graphReintersectionMappedSources==1&&virtualRepeat.graphReintersectionVirtualPageReused,
            "same exact certificate reuses immutable page");
        prisma.resetMotionHistory(virtualView);
        const auto virtualCut=virtualCapture(virtualView,"surface_ray_virtual_cut",gridCamera);
        require(!virtualCut.graphReintersectionMappedSources&&!virtualCut.receiverHistoryUsed,"virtual patch cut rejection");
        prisma.retireView(virtualView);require(dev.waitForResourceIdle(),"virtual triangle fixture idle");releaseModel(dev,*virtualGrid);
        std::printf("[macro-materials] PASS production virtual triangle graph history faces=128 touched=%zu sites=%u blended=%u competitorLimit=%u\n",
            size_t(virtualTouched),virtualSchedule.sites,virtualChanged,virtualWarm.graphReintersectionTriangleTestLimit);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY","0");
        std::printf("[macro-materials] PASS folded triangle graph reference attempted=%u matched=%u,%u\n",
            foldedAttempted,foldedMatched[0],foldedMatched[1]);
        std::printf("[macro-materials] PASS production planar graph history sites=%u blended=%zu\n",
            pairedWarm.graphReintersectionSites,pairedChanged);
        renderer.lighting.sunIntensity=oldSun;
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","0");
        std::printf("[macro-materials] PASS bounded graph point history blended=%zu\n",pointBlended);
        // Stage 20N3: two real Halton phases with native per-texel colour
        // and D32 metadata, not bilinear de-jittered graph labels.
        auto jitterSettings=settings;
        for(auto& effect:jitterSettings.effects)if(effect.type==PrismaType::TemporalResolve){
            size_t offset=0;
            for(const auto& param:prismaType(effect.type).params){
                if(std::strcmp(param.name,"jitterPixels")==0){
                    require(offset<effect.values.size(),"authored jitter parameter index");
                    effect.values[offset]=.00390625f;break;
                }
                offset+=param.kind==PrismaParamKind::Color?3u:(param.kind==PrismaParamKind::Text?0u:1u);
            }
            require(effect.get("jitterPixels")==.00390625f,"small real jitter amplitude");
        }
        prisma.setSettings(jitterSettings);
        setEnv("AIVERSE_PRISMA_JITTER","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","1");
        constexpr uint64_t jitterView=741,jitterCold=742;
        const auto jitterSeed=single(jitterView,"surface_ray_jitter_seed",perspectiveCam,true);
        require(jitterSeed.receiverHistoryStored&&jitterSeed.receiverSources.size()==1&&
            jitterSeed.receiverSources[0].graphHistory.nativeJitterGrid&&!jitterSeed.graphJitterHistoryMappedSources,
            "first native jitter graph phase");
        // Advance the independent cold view through the identical first
        // Halton phase without a labelled graph history. Its SECOND
        // phase is a matched native-grid reference with no graph mapping.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","0");
        const auto jitterColdSeed=single(jitterCold,"surface_ray_jitter_disabled_seed",perspectiveCam,true);
        require(jitterColdSeed.receiverSources.size()==1&&
            !jitterColdSeed.receiverSources[0].graphHistory.generation,
            "disabled jitter opt-in cannot publish graph hit proof");
        equalCapture(jitterSeed,jitterColdSeed,"native jitter seed independent of history opt-in");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","1");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto jitterWarm=single(jitterView,"surface_ray_jitter_warm",perspectiveCam,true);
        const auto jitterFresh=single(jitterCold,"surface_ray_jitter_cold",perspectiveCam,true);
        require(jitterWarm.receiverHistoryUsed&&jitterWarm.graphJitterHistoryMappedSources==1&&
            jitterWarm.graphPointHistoryMappedSources==1&&jitterWarm.receiverSources.size()==1&&
            jitterFresh.receiverSources.size()==1&&!jitterFresh.graphJitterHistoryMappedSources&&
            !jitterFresh.graphHistoryMappedSources,"only warm native jitter point candidate maps");
        equalCapture(jitterWarm,jitterFresh,"same second native Halton phase and HDR/D32");
        const auto& jb=jitterSeed.receiverSources[0];const auto& ja=jitterWarm.receiverSources[0];
        const auto& jf=jitterFresh.receiverSources[0];
        require(ja.graphHistory.nativeJitterGrid&&jf.graphHistory.nativeJitterGrid&&
            (jb.graphHistory.jitterUv.x!=ja.graphHistory.jitterUv.x||
             jb.graphHistory.jitterUv.y!=ja.graphHistory.jitterUv.y)&&
            macro::sameTemporalTransform(ja.graphHistory.projection,jf.graphHistory.projection),
            "different real native rays, matched second projection across views");
        const auto packedJitterPixel=[&](const Capture& c,size_t pixel){
            require(c.receiverHistory.success()&&c.receiverHistory.pixels.size()==8*c.pixels(),
                "native packed jitter metadata extent");
            const auto* bytes=c.receiverHistory.pixels.data()+8*pixel;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            float4 meta{};
            if(!macro::unpackTemporalReceiverHistory(encoded,meta)||meta.w!=4.f)return false;
            require(graphPixel(c,pixel,4.f)&&std::bit_cast<uint32_t>(meta.x)==std::bit_cast<uint32_t>(c.depthAt(pixel))&&
                macro::decodeTemporalReceiver(meta,c.depthAt(pixel),c.receiverSources),
                "route 4 stores the same native texel and exact D32 bits");
            return true;
        };
        mat4 jitterMap,jitterInverse,jitterCurrentInverse;float jitterTolerance=0;
        require(macro::surfaceRayHistoryPointProjection(jb.graphHistory,ja.graphHistory,jb.world,ja.world,
            jitterMap,jitterInverse,jitterTolerance)&&
            macro::surfaceRayPointInverse(ja.graphHistory.projection,jitterCurrentInverse),
            "actual jittered projection and prior hit reconstruction");
        require(jitterWarm.receiverColor.success()&&jitterFresh.receiverColor.success()&&
            jitterWarm.receiverColor.pixels.size()==8*jitterWarm.pixels()&&
            jitterFresh.receiverColor.pixels.size()==8*jitterFresh.pixels(),"native jitter HDR history extent");
        size_t jitterStored=0,jitterPriorStored=0,jitterBlended=0;
        for(size_t p=0;p<jitterWarm.pixels();++p){
            jitterPriorStored+=packedJitterPixel(jitterSeed,p);
            const bool stored=packedJitterPixel(jitterWarm,p);
            jitterStored+=stored;
            require(stored==packedJitterPixel(jitterFresh,p),"matched current route 4 storage");
            if(std::memcmp(jitterWarm.receiverColor.pixels.data()+8*p,
                jitterFresh.receiverColor.pixels.data()+8*p,8)==0)continue;
            require(stored,"jitter cannot accumulate an unlabelled or fallback sample");
            const bool flipY=dev.info().renderTargetFlipY;
            const float y=(float(p/96)+.5f)/96.f;
            const float2 uv{(float(p%96)+.5f)/96.f,flipY?1.f-y:y};
            macro::SurfaceRayPointCandidate candidate;
            require(macro::surfaceRayHistoryPointCandidate(jitterCurrentInverse,jitterMap,uv,jitterWarm.depthAt(p),
                ja.graphHistory.zeroToOne,96,96,candidate),"actual previous jittered ray texel");
            const size_t priorP=size_t(flipY?95u-candidate.y:candidate.y)*96+candidate.x;
            require(packedJitterPixel(jitterSeed,priorP)&&
                macro::temporalReceiverDepthMatch(jitterSeed.depthAt(priorP),candidate.expectedDepth)&&
                macro::surfaceRayHistoryPointMatch(jitterCurrentInverse,jitterInverse,uv,candidate.uv,
                    jitterWarm.depthAt(p),jitterSeed.depthAt(priorP),ja.graphHistory.zeroToOne,jitterTolerance),
                "jitter history only reuses verified previous native hits");
            ++jitterBlended;
        }
        require(jitterStored>32&&jitterPriorStored>32&&jitterBlended>0,
            "positive native graph jitter accumulation");
        prisma.retireView(jitterCold);
        prisma.resetMotionHistory(jitterView);
        const auto jitterCut=single(jitterView,"surface_ray_jitter_cut",perspectiveCam,true);
        require(!jitterCut.graphJitterHistoryMappedSources&&!jitterCut.receiverHistoryUsed,
            "camera cut invalidates native jitter history");
        prisma.retireView(jitterView);
        // Stage 20O3: production paired program on two actual jittered
        // projections, against an independently phased cold view.
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        constexpr uint64_t pairedJitterView=745,pairedJitterCold=746;
        renderer.lighting.sunIntensity=oldSun;
        const auto pjSeed=single(pairedJitterView,"surface_ray_paired_jitter_seed",perspectiveCam,true);
        require(pjSeed.receiverHistoryStored&&pjSeed.receiverSources.size()==1&&
            pjSeed.receiverSources[0].graphHistory.nativeJitterGrid&&!pjSeed.graphReintersectionMappedSources,
            "paired jitter seed has native proof but no prior pair");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","0");
        const auto pjColdSeed=single(pairedJitterCold,"surface_ray_paired_jitter_disabled_seed",perspectiveCam,true);
        require(pjColdSeed.receiverSources.size()==1&&!pjColdSeed.receiverSources[0].graphHistory.generation,
            "paired cold view first phase has no graph proof");
        equalCapture(pjSeed,pjColdSeed,"paired jitter seed native equality");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","1");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto pjWarm=single(pairedJitterView,"surface_ray_paired_jitter_warm",perspectiveCam,true);
        const auto pjFresh=single(pairedJitterCold,"surface_ray_paired_jitter_cold",perspectiveCam,true);
        require(pjWarm.receiverHistoryUsed&&pjWarm.graphReintersectionMappedSources==1&&
            pjWarm.graphJitterHistoryMappedSources==1&&pjWarm.graphPointHistoryMappedSources==1&&
            pjWarm.receiverSources.size()==1&&pjFresh.receiverSources.size()==1&&
            !pjFresh.graphReintersectionMappedSources&&!pjFresh.graphHistoryMappedSources,
            "production paired jitter program encoded for warm view only");
        equalCapture(pjWarm,pjFresh,"paired jitter second phase native HDR/D32 equality");
        const auto& pjBefore=pjSeed.receiverSources[0];const auto& pjAfter=pjWarm.receiverSources[0];
        const auto& pjReference=pjFresh.receiverSources[0];
        require(macro::sameSurfaceRayPlanarSource(pjBefore,pjAfter)&&
            pjAfter.graphHistory.nativeJitterGrid&&pjReference.graphHistory.nativeJitterGrid&&
            (pjBefore.graphHistory.jitterUv.x!=pjAfter.graphHistory.jitterUv.x||
             pjBefore.graphHistory.jitterUv.y!=pjAfter.graphHistory.jitterUv.y)&&
            macro::sameTemporalTransform(pjAfter.graphHistory.projection,pjReference.graphHistory.projection),
            "different real jitter phases and matched second native projection");
        const uint32_t pjStride=macro::surfaceRayPlanarResolveStride(96,96);
        require(pjStride&&pjWarm.graphReintersectionSites==(96u*96u+pjStride-1u)/pjStride&&
            pjWarm.graphReintersectionSites<=macro::maxSurfaceRayPlanarResolveSites&&
            pjWarm.receiverColor.success()&&pjFresh.receiverColor.success()&&
            pjWarm.receiverColor.pixels.size()==8*pjWarm.pixels()&&
            pjFresh.receiverColor.pixels.size()==8*pjFresh.pixels(),"paired jitter site cap and HDR extent");
        size_t pjChanged=0,pjStored=0,pjPriorStored=0;
        const bool pjFlip=dev.info().renderTargetFlipY;
        for(size_t p=0;p<pjWarm.pixels();++p){
            pjPriorStored+=packedJitterPixel(pjSeed,p);
            const bool stored=packedJitterPixel(pjWarm,p);pjStored+=stored;
            require(stored==packedJitterPixel(pjFresh,p),"matched route 4 packed slots");
            if(std::memcmp(pjWarm.receiverColor.pixels.data()+8*p,pjFresh.receiverColor.pixels.data()+8*p,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(p%96);a.y=uint32_t(pjFlip?95u-p/96:p/96);
            require(stored&&macro::surfaceRayPlanarResolveSite(a.x,a.y,96,96,pjStride),
                "only scheduled native route 4 hits may accumulate");
            a.nativeDepth=pjWarm.depthAt(p);
            std::memcpy(&a.metadata,pjWarm.receivers.pixels.data()+16*p,16);
            macro::SurfaceRayPointCandidate candidate;
            require(macro::surfaceRayPlanarPreviousCandidate(pjAfter,pjBefore,a,candidate),
                "paired jitter candidate from actual native projection");
            const size_t oldP=size_t(pjFlip?95u-candidate.y:candidate.y)*96+candidate.x;
            require(packedJitterPixel(pjSeed,oldP),"paired jitter prior exact native D32 and owner");
            macro::SurfaceRayPlanarRasterSample b;
            b.x=candidate.x;b.y=candidate.y;b.nativeDepth=pjSeed.depthAt(oldP);
            const auto* bytes=pjSeed.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayPlanarReintersection(pjAfter,pjBefore,a,b,proof),
                "paired jitter GPU colour reuse agrees with both independent native graph roots");
            ++pjChanged;
        }
        require(pjStored>32&&pjPriorStored>32&&pjChanged>0&&pjChanged<=pjWarm.graphReintersectionSites,
            "positive bounded actual paired native jitter accumulation");
        prisma.retireView(pairedJitterCold);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","0");
        const auto pjDisabled=single(pairedJitterView,"surface_ray_paired_jitter_disabled",perspectiveCam,true);
        require(!pjDisabled.graphReintersectionMappedSources&&!pjDisabled.graphHistoryMappedSources&&
            pjDisabled.receiverSources.size()==1&&!pjDisabled.receiverSources[0].graphHistory.generation,
            "disabled native jitter route cannot consume or publish graph proof");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","1");
        const auto pjReenabled=single(pairedJitterView,"surface_ray_paired_jitter_reenabled",perspectiveCam,true);
        require(!pjReenabled.graphReintersectionMappedSources&&!pjReenabled.graphHistoryMappedSources,
            "no paired history from a disabled previous phase");
        prisma.resetMotionHistory(pairedJitterView);
        const auto pjCut=single(pairedJitterView,"surface_ray_paired_jitter_cut",perspectiveCam,true);
        require(!pjCut.graphReintersectionMappedSources&&!pjCut.receiverHistoryUsed,
            "camera cut rejects paired jitter history");
        prisma.retireView(pairedJitterView);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","0");
        std::printf("[macro-materials] PASS production planar graph jitter history sites=%u blended=%zu stored=%zu prior=%zu\n",
            pjWarm.graphReintersectionSites,pjChanged,pjStored,pjPriorStored);
        renderer.lighting.sunIntensity=oldSun;
        setEnv("AIVERSE_PRISMA_JITTER","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","0");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY","0");
        std::printf("[macro-materials] PASS native graph jitter history stored=%zu prior=%zu blended=%zu\n",
            jitterStored,jitterPriorStored,jitterBlended);
        // Stage 20P5b: exercise real in-memory STRATA streaming. Two
        // roots initially, then refine only the left root. The stable
        // right root changes alias ordinal and physical IB generation,
        // but must retain its exact logical node proof.
        prisma.setSettings(settings);
        setEnv("AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_HISTORY","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY","1");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE","1");
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
        auto clusterModel=makeReliefScene();clusterModel->path="macro-strata-streaming-paired-clusters";
        if(!pooled)clusterModel->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        macro_fixture::makeMetricBentGrid(*clusterModel,.04f,.04f,.006f,2,1);clusterModel->finalize();
        clusterModel->images.clear();auto& clusterMaterial=clusterModel->materials[0];
        clusterMaterial.normalTex=-1;clusterMaterial.doubleSided=false;
        require(macro::prepareMacroSurfaceGraph(*clusterModel,clusterMaterial,graph,p,&error),
            "prepare metric STRATA temporal chart");
        strata::ModelAsset clusterAsset;
        {
            const auto& primitive=clusterModel->meshes[0].primitives[0];
            require(primitive.indexCount==12&&size_t(primitive.firstIndex)+12<=clusterModel->indices.size(),
                "actual four-triangle STRATA source");
            strata::ModelPrimitiveAsset entry;
            entry.mesh=0;entry.primitive=0;entry.material=0;
            auto& g=entry.geometry;
            const auto start=clusterModel->indices.begin()+primitive.firstIndex;
            g.indices.insert(g.indices.end(),start,start+12);
            g.indices.insert(g.indices.end(),start,start+6);
            g.roots={0,1};g.nodes.resize(4);g.bounds.resize(4);
            g.nodes[0].firstIndex=0;g.nodes[0].indexCount=6;
            g.nodes[0].firstChild=2;g.nodes[0].childCount=2;g.nodes[0].geometricError=.001f;
            g.nodes[1].firstIndex=6;g.nodes[1].indexCount=6;
            g.nodes[2].firstIndex=12;g.nodes[2].indexCount=3;
            g.nodes[3].firstIndex=15;g.nodes[3].indexCount=3;
            for(uint32_t n=0;n<4;++n){
                g.nodes[n].resident=true;g.nodes[n].materialGroup=0;
                g.bounds[n]={{primitive.boundsMin.x,primitive.boundsMin.y,primitive.boundsMin.z},
                    {primitive.boundsMax.x,primitive.boundsMax.y,primitive.boundsMax.z}};
            }
            clusterAsset.primitives.push_back(std::move(entry));
        }
        require(uploadModel(dev,*clusterModel,true),"actual STRATA temporal source upload");
        strata::PortableSource streamedClusters;
        require(streamedClusters.stage(dev,*clusterModel,clusterAsset,&error,72u,false)&&
            streamedClusters.stats().macroClusterCertificates==4,"staged exact roots and leaves in streamed index arena");
        auto clusterCamera=perspectiveCam;clusterCamera.target={0,0,0};
        auto clusterMoved=clusterCamera;clusterMoved.target.x+=metrePerPixel/512.f;
        const strata::PortablePassView clusterPass{clusterCamera.proj(1.f,dev.info().clipDepthZeroToOne)*clusterCamera.view(),
            96,96,dev.info().clipDepthZeroToOne,1000.f};
        Model coarseClusters,fineClusters;
        require(streamedClusters.prepareModel(mat4::identity(),{clusterPass},false,coarseClusters,&error)&&
            coarseClusters.meshes[0].primitives.size()==2,"actual resident two-root frontier");
        const auto clusterPatch=[&](const Model& alias,uint32_t ordinal){
            const auto& prim=alias.meshes[0].primitives[ordinal];
            return macro::selectedSurfaceRayStrataPatch(dev,alias,alias.materials[0],0,ordinal,
                prim.firstIndex,prim.indexCount,alias.vb,alias.ib,prim.firstIndex+alias.gpuFirstIndex,
                int32_t(alias.gpuBaseVertex));
        };
        const auto unchangedNode=clusterPatch(coarseClusters,1);
        require(unchangedNode&&unchangedNode->firstIndex==6,"immutable stable right root");
        constexpr uint64_t clusterView=757,clusterCold=758;
        const auto clusterCapture=[&](const Model& alias,uint64_t id,const char* label,const Camera& cam,uint64_t instance=913){
            return captureView(dev,renderer,prisma,alias,nullptr,cam,96,96,id,false,0,label,folder,false,true,
                mat4::identity(),true,false,nullptr,nullptr,{},0,[&](ModelDraw& d){
                    d.persistentId=0;d.macroReceiverPersistentId=instance;
                },true);
        };
        renderer.lighting.sunIntensity=oldSun;
        const auto clusterSeed=clusterCapture(coarseClusters,clusterView,"surface_ray_strata_paired_seed",clusterCamera);
        require(clusterSeed.receiverReplayEncoded&&clusterSeed.receiverHistoryStored&&
            clusterSeed.surfaceRayStats.portableDraws==2&&clusterSeed.receiverSources.size()==2&&
            !clusterSeed.graphReintersectionMappedSources,"cold exact portable receiver inventory");
        const auto oldIndex=coarseClusters.ib;
        require(streamedClusters.updateResidency({{0,2,1.f},{0,3,1.f}},&error)&&
            !clusterPatch(coarseClusters,1)&&
            streamedClusters.prepareModel(mat4::identity(),{clusterPass},true,fineClusters,&error)&&
            fineClusters.meshes[0].primitives.size()==3&&fineClusters.ib!=oldIndex&&
            clusterPatch(fineClusters,2)==unchangedNode,"streaming revokes old alias, stable node survives repack and sibling refinement");
        renderer.lighting.sunIntensity=oldSun*.98f;
        const auto clusterWarm=clusterCapture(fineClusters,clusterView,"surface_ray_strata_paired_refined",clusterMoved);
        const auto clusterFresh=clusterCapture(fineClusters,clusterCold,"surface_ray_strata_paired_cold",clusterMoved);
        require(clusterWarm.receiverReplayEncoded&&clusterWarm.receiverHistoryUsed&&
            clusterWarm.receiverSources.size()==3&&clusterWarm.surfaceRayStats.portableDraws==3&&
            clusterWarm.graphHistoryMappedSources==1&&clusterWarm.graphPointHistoryMappedSources==1&&
            clusterWarm.graphReintersectionMappedSources==1&&clusterWarm.graphReintersectionTriangleFaces==2&&
            !clusterWarm.macroRigidMotionUsed&&!clusterFresh.graphReintersectionMappedSources,
            "only unchanged logical cluster gets a strict paired history plan");
        equalCapture(clusterWarm,clusterFresh,"portable paired native HDR/D32 parity");
        const auto findStable=[&](const Capture& cap){
            const auto it=std::find_if(cap.receiverSources.begin(),cap.receiverSources.end(),[&](const auto& source){
                return source.graphHistory.strataPairedOnly&&source.graphHistory.trianglePatch==unchangedNode;
            });
            return it==cap.receiverSources.end()?static_cast<const macro::TemporalReceiverSource*>(nullptr):&*it;
        };
        const auto* clusterOld=findStable(clusterSeed);const auto* clusterNow=findStable(clusterWarm);
        require(clusterOld&&clusterNow&&macro::sameSurfaceRayTriangleSource(*clusterOld,*clusterNow)&&
            clusterOld->graphHistory.index!=clusterNow->graphHistory.index&&
            clusterWarm.graphReintersectionOwners[0]==clusterNow->owner,"matched actual immutable node, not alias/index handle");
        const auto clusterSchedule=macro::makeSurfaceRayPlanarSchedule(96,96,macro::maxSurfaceRayPlanarResolveSites);
        require(clusterWarm.graphReintersectionSites==clusterSchedule.sites&&
            clusterWarm.receiverColor.success()&&clusterFresh.receiverColor.success()&&
            clusterWarm.receiverColor.pixels.size()==8*clusterWarm.pixels()&&
            clusterFresh.receiverColor.pixels.size()==8*clusterFresh.pixels()&&
            clusterSeed.receiverHistory.success()&&clusterSeed.receiverHistory.pixels.size()==8*clusterSeed.pixels(),
            "actual portable paired budget and native color/metadata readback");
        uint32_t clusterChanged=0;
        const bool clusterFlip=dev.info().renderTargetFlipY;
        for(size_t pixel=0;pixel<clusterWarm.pixels();++pixel){
            if(std::memcmp(clusterWarm.receiverColor.pixels.data()+8*pixel,
                clusterFresh.receiverColor.pixels.data()+8*pixel,8)==0)continue;
            macro::SurfaceRayPlanarRasterSample a;
            a.x=uint32_t(pixel%96);a.y=uint32_t(clusterFlip?95u-pixel/96:pixel/96);
            require(graphPixel(clusterWarm,pixel)&&macro::surfaceRayPlanarScheduledSite(a.x,a.y,96,96,
                clusterSchedule.stride,clusterSchedule.phaseCode),"portable graph history uses scheduled full hits only");
            a.nativeDepth=clusterWarm.depthAt(pixel);
            std::memcpy(&a.metadata,clusterWarm.receivers.pixels.data()+16*pixel,16);
            require(macro::decodeTemporalReceiver(a.metadata,a.nativeDepth,clusterWarm.receiverSources)==clusterNow,
                "refined neighbour never reuses prior root history");
            macro::SurfaceRayPointCandidate cp;
            require(macro::surfaceRayTrianglePreviousCandidate(*clusterNow,*clusterOld,a,cp),"portable prior actual candidate");
            const size_t oldP=size_t(clusterFlip?95u-cp.y:cp.y)*96+cp.x;
            macro::SurfaceRayPlanarRasterSample b;
            b.x=cp.x;b.y=cp.y;b.nativeDepth=clusterSeed.depthAt(oldP);
            const auto* bytes=clusterSeed.receiverHistory.pixels.data()+8*oldP;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            macro::SurfaceRayPairResult proof;
            require(macro::unpackTemporalReceiverHistory(encoded,b.metadata)&&
                macro::verifySurfaceRayTriangleReintersection(*clusterNow,*clusterOld,a,b,proof),
                "every portable blend verified against independently reconstructed native roots");
            ++clusterChanged;
        }
        require(clusterChanged>0&&clusterChanged<=clusterSchedule.sites,"positive bounded stable-cluster accumulation");
        prisma.retireView(clusterCold);
        const auto clusterOther=clusterCapture(fineClusters,clusterView,"surface_ray_strata_paired_other_instance",clusterMoved,914);
        require(!clusterOther.graphHistoryMappedSources&&!clusterOther.graphReintersectionMappedSources,
            "same cluster on another entity cannot borrow history");
        setEnv("AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL","0");
        const auto clusterDisabled=clusterCapture(fineClusters,clusterView,"surface_ray_strata_paired_disabled",clusterMoved,914);
        require(!clusterDisabled.graphHistoryMappedSources&&!clusterDisabled.graphReintersectionMappedSources,
            "runtime disabled route cannot consume portable graph history");
        prisma.retireView(clusterView);require(dev.waitForResourceIdle(),"portable paired fixture idle");
        streamedClusters.shutdown(dev);releaseModel(dev,*clusterModel);
        renderer.lighting.sunIntensity=oldSun;
        std::printf("[macro-materials] PASS STRATA stable cluster paired history sites=%u blended=%u\n",
            clusterSchedule.sites,clusterChanged);
        // Compare both source directions with the same physical mode 3.
        // The CPU oracle checks identity mapping independently of readback.
        for(const auto& env:saved)setEnv(env.key,env.present?env.value.c_str():nullptr);
        prisma.setSettings(savedSettings);
        std::puts("[macro-materials] PASS current-only direct graph temporal receivers and transition veto");
    }
    // Portable CPU-selected parent and exact leaves use the source's
    // immutable graph/texture proof and actual index ranges, not a new
    // graph, seed, geometry or LOD selection.
    strata::PortableSource portable;
    require(portable.stage(dev,*model,asset,&error),"stage surface graph portable source");
    const bool zeroToOne=dev.info().clipDepthZeroToOne;
    const strata::PortablePassView pass{camera.proj(1.f,zeroToOne)*camera.view(),96,96,zeroToOne,1000.f};
    Model parent,leaves;
    require(portable.prepareModel(mat4::identity(),{pass},false,parent,&error)&&
        portable.prepareModel(mat4::identity(),{pass},true,leaves,&error),"actual graph parent and leaves");
    require(parent.meshes[0].primitives.size()==1&&leaves.meshes[0].primitives.size()==2&&
        macro::residentSurfaceRayBinding(dev,parent,parent.materials[0])&&
        macro::residentSurfaceRayBinding(dev,leaves,leaves.materials[0]),"portable graph provenance");
    const auto selectedProof=[&](const Model& alias,uint32_t primitive){
        const auto& p=alias.meshes[0].primitives[primitive];
        return macro::selectedSurfaceRayStrataPatch(dev,alias,alias.materials[size_t(p.material)],0,primitive,
            p.firstIndex,p.indexCount,alias.vb,alias.ib,p.firstIndex+alias.gpuFirstIndex,int32_t(alias.gpuBaseVertex));
    };
    require(portable.stats().macroClusterCertificates==3&&portable.stats().macroClusterFaces==4,
        "exact uploaded parent and two leaf certificates");
    const auto parentProof=selectedProof(parent,0),leaf0=selectedProof(leaves,0),leaf1=selectedProof(leaves,1);
    require(parentProof&&leaf0&&leaf1&&parentProof->faces.size()==2&&leaf0->faces.size()==1&&leaf1->faces.size()==1&&
        parentProof!=leaf0&&leaf0!=leaf1,"selected physical sidecar ranges map to distinct logical node proofs");
    Model repeatLeaves;
    require(portable.prepareModel(mat4::identity(),{pass},true,repeatLeaves,&error)&&
        selectedProof(repeatLeaves,0)==leaf0,"same exact immutable node proof across alias preparation");
    const auto& selected=leaves.meshes[0].primitives[0];
    require(!macro::selectedSurfaceRayStrataPatch(dev,leaves,leaves.materials[0],0,0,
        selected.firstIndex,selected.indexCount,leaves.vb,leaves.ib,selected.firstIndex+leaves.gpuFirstIndex+1,
        int32_t(leaves.gpuBaseVertex)),"wrong GPU offset vetoes selected proof");
    strata::PortableSource streamed;
    require(streamed.stage(dev,*model,asset,&error,48u,false),"in-memory streamed exact cluster source");
    Model streamedOld,streamedNew;
    require(streamed.prepareModel(mat4::identity(),{pass},false,streamedOld,&error)&&selectedProof(streamedOld,0),
        "resident root selected certificate");
    require(streamed.updateResidency({},&error)&&!selectedProof(streamedOld,0)&&
        streamed.prepareModel(mat4::identity(),{pass},false,streamedNew,&error)&&selectedProof(streamedNew,0),
        "residency update revokes old alias and fresh preparation certifies the live span");
    require(dev.waitForResourceIdle(),"streamed certificate fixture idle");streamed.shutdown(dev);
    require(!selectedProof(streamedNew,0),"shutdown revokes streamed alias certificate");
    std::puts("[macro-materials] PASS exact STRATA selected cluster provenance and residency epoch");
    const auto aliasCapture=[&](const Model& alias,const char* name,bool local){
        return captureView(dev,renderer,prisma,alias,nullptr,camera,96,96,721,local,local?2u:0u,
            name,folder,false,true,mat4::identity(),false,false,nullptr,nullptr,{},-1,{},true);
    };
    const auto parentNative=aliasCapture(parent,"surface_ray_strata_parent",false);
    const auto leafNative=aliasCapture(leaves,"surface_ray_strata_leaves",false);
    require(parentNative.surfaceRayStats.portableDraws==1&&leafNative.surfaceRayStats.portableDraws==2,
        "actual analytic parent and leaf submissions");
    equalCapture(direct,parentNative,"exact graph parent HDR/D32 parity");
    equalCapture(direct,leafNative,"exact graph leaves HDR/D32 parity");
    const auto leafLocal=aliasCapture(leaves,"surface_ray_strata_leaves_local",true);
    require(leafLocal.surfaceRayStats.portableDraws==2&&leafLocal.surfaceRayStats.replayBinds>=4,
        "exact graph leaf replay");
    compareLocal(leafNative,leafLocal,"surface graph portable leaf replay",false);
    prisma.retireView(721);
    require(dev.waitForResourceIdle(),"portable graph idle");
    portable.shutdown(dev);
    require(!macro::residentSurfaceRayBinding(dev,parent,parent.materials[0]),"revoked alias refuses graph");

#if defined(AIVERSE_MACRO_TEST_VULKAN)
    if(pooled&&dev.supportsCompute()&&dev.supportsMultiDrawIndirect()&&dev.canUpdateSharedBuffers()){
        strata::GpuMetadataScene metadataScene;
        require(metadataScene.stage(dev,"surface-ray-strata",*model,asset),"graph native GPU metadata");
        strata::GpuMetadataScene::IndexBinding ib{};
        require(metadataScene.indexBinding("surface-ray-strata",*model,ib),"graph pooled GPU indices");
        const auto metadata=metadataScene.find("surface-ray-strata",*model);
        strata::GpuClusterCulling selector;
        const auto gpuCapture=[&](const char* name,float threshold,bool local,bool guarded=true){
            const auto prepare=[&](ModelDraw& draw){
                strata::GpuPassConfig cfg;cfg.viewProjection=renderer.viewProj();
                cfg.width=renderer.sceneWidth();cfg.height=renderer.sceneHeight();
                cfg.clipDepthZeroToOne=renderer.clipDepthZeroToOne();cfg.errorThresholdPixels=threshold;
                cfg.maxOutputClusters=16;
                strata::VulkanIndirectContract c{};strata::GpuPassConfig safe{};
                require(strata::prepareVulkanIndirectPrimitiveContract(dev,*model,asset,ib,0,cfg,false,c,safe,&error)
                    &&safe.maxRasterIndexCount==12,"bounded GPU graph contract");
                if(!guarded)safe.maxRasterIndexCount=0;
                strata::GpuSelectionSubmission submission{};
                const auto world=draw.world*model->bindWorld[0];
                require(selector.dispatch(dev,metadata,{strata::makeGpuSceneInstance(world,0,1)},safe,
                    dev.frameSerial(),submission)&&strata::validateVulkanIndirectSubmission(dev,*model,c,submission,&error),
                    "actual guarded graph GPU dispatch");
                const auto bound=selector.boundedRasterIndices(dev,submission.indirect,metadata,submission.capacity,0,1,
                    c.originalFirstIndex,c.originalIndexCount,c.pooledBaseVertex);
                require(bound==(guarded?12u:0u)&&!selector.boundedRasterIndices(dev,submission.indirect,metadata,
                    submission.capacity,0,2,c.originalFirstIndex,c.originalIndexCount,c.pooledBaseVertex),
                    "exact dispatch receipt, reject wrong token");
                GpuIndexedSelectionPacket packet{};
                packet.commands=submission.indirect;packet.vertex=c.vertex;packet.index=c.index;
                packet.selectedWorld=world;packet.viewProjection=safe.viewProjection;
                packet.viewWidth=safe.width;packet.viewHeight=safe.height;
                packet.frameSerial=c.expectedFrameSerial;packet.geometryRevision=c.geometryRevision;
                packet.materialRevision=c.materialRevision;packet.commandCapacity=submission.capacity;
                packet.sourceFirstIndex=c.originalFirstIndex-model->gpuFirstIndex;
                packet.sourceIndexCount=c.originalIndexCount;packet.sourceBaseVertex=c.pooledBaseVertex;
                packet.sourceMesh=0;packet.sourcePrimitive=0;packet.expectedMaterial=c.expectedMaterial;
                packet.metadata=metadata;packet.selector=&selector;packet.instanceToken=1;
                packet.errorThresholdPixels=threshold;packet.exclusive=true;
                draw.gpuIndexed=packet;draw.flags|=kDrawStatic;
            };
            return captureView(dev,renderer,prisma,*model,nullptr,camera,96,96,722,local,local?2u:0u,
                name,folder,false,true,mat4::identity(),false,false,nullptr,nullptr,{},-1,prepare,true);
        };
        const auto gpuParent=gpuCapture("surface_ray_gpu_parent",1000.f,false);
        const auto gpuLeaves=gpuCapture("surface_ray_gpu_leaves",.001f,false);
        require(gpuParent.strataGpuSubmitted==1&&gpuLeaves.strataGpuSubmitted==1&&
            gpuParent.surfaceRayStats.strataGpuDraws==1&&gpuLeaves.surfaceRayStats.strataGpuDraws==1,
            "actual analytic GPU-selected parent/leaf commands");
        equalCapture(direct,gpuParent,"guarded graph GPU parent parity");
        equalCapture(direct,gpuLeaves,"guarded graph GPU leaves parity");
        const auto gpuLocal=gpuCapture("surface_ray_gpu_leaves_local",.001f,true);
        require(gpuLocal.surfaceRayStats.strataGpuDraws==1&&gpuLocal.surfaceRayStats.replayBinds>=2,
            "actual selected indirect graph replay");
        compareLocal(gpuLeaves,gpuLocal,"surface graph GPU frontier replay",false);
        const auto unguarded=gpuCapture("surface_ray_gpu_unguarded",.001f,false,false);
        require(unguarded.strataGpuSubmitted==1&&!unguarded.surfaceRayStats.strataGpuDraws,
            "unbounded GPU command retains baked graph");
        equalCapture(baked,unguarded,"unguarded GPU fallback parity");
        prisma.retireView(722);require(dev.waitForResourceIdle(),"guarded graph GPU idle");
        selector.shutdown(dev);metadataScene.shutdown(dev);
        std::puts("[macro-materials] PASS direct surface graph guarded Vulkan GPU frontier");
    }
#endif
    std::puts("[macro-materials] PASS direct surface graph portable STRATA frontier");
    prisma.retireView(720);
    require(dev.waitForResourceIdle(),"surface graph idle");releaseModel(dev,*model);
    std::printf("[macro-materials] PASS direct surface graph HDR/D32 nearer=%zu replayBinds=%u\n",
        nearer,local.surfaceRayStats.replayBinds);
}

// Matched native batch routes. Graph source, chart and physical shader
// footprint are identical; only submission machinery changes.
void surfaceRayBatchCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const std::filesystem::path& folder,bool icb){
    const auto make=[&](unsigned side){
        auto model=makeReliefScene();
        model->path=side==1?"surface-ray-batch-single":"surface-ray-batch-grid";
        model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
        model->images.clear();auto& material=model->materials[0];
        material.normalTex=-1;material.doubleSided=false;
        model->vertices.clear();model->indices.clear();model->meshes[0].primitives.clear();
        constexpr float cell=.006f;const float lo=-cell*side*.5f;
        for(unsigned y=0;y<side;++y)for(unsigned x=0;x<side;++x)
            macro_fixture::addQuad(*model,model->meshes[0],lo+x*cell,lo+(x+1)*cell,
                lo+y*cell,lo+(y+1)*cell,0,0);
        const auto graph=Json::parse(R"({"version":1,"size":8,"nodes":[
          {"id":"g","op":"macroGrains","inputs":[],"properties":{"tileMetresU":0.006,"tileMetresV":0.006,"featureMetresU":0.003,"featureMetresV":0.003,"jitter":0}},
          {"id":"h","op":"macroHeight","inputs":["g"],"properties":{"amplitudeMetres":0.0004,"reliefBoundMetres":0.001}},
          {"id":"n","op":"normal","inputs":["h"],"properties":{"normalMetric":"physical","tileMetresU":0.006,"tileMetresV":0.006,"reliefBoundMetres":0.001}}
        ],"outputs":{"height":"h","normal":"n"}})");
        Json profile;std::string error;macro::MaterialProfile p;
        require(macro::surfaceGraphProfile(texture_graph::compile(graph),profile,&error)&&
            macro::parseMaterialProfile(profile,0,p,&error)&&
            macro::prepareMacroSurfaceGraph(*model,material,graph,p,&error),"prepare shared analytic batch material");
        model->finalize();
        require(uploadModel(dev,*model)&&macro::residentSurfaceRayBinding(dev,*model,model->materials[0]),
            "actual immutable batch chart upload");
        return model;
    };
    const auto savedLimit=renderer.instanceLimit();
    const auto savedAdaptive=renderer.cpuMdiAdaptiveMode();
    renderer.setInstanceLimit(32);renderer.setCpuMdiAdaptiveMode(Renderer3D::CpuMdiPolicyMode::Forbid);
    auto single=make(1);
    const auto left=mat4::translate({-.0035f,0,0}),right=mat4::translate({.0035f,0,0});
    const auto camera=cameraAt(0,0,.008f);
    const auto staticDraw=[](ModelDraw& d){d.flags|=kDrawStatic;};
    auto noGraph=single->materials;noGraph[0].macroSurfaceRay.reset();
    const auto pair=[&](const char* name,bool graph,bool local,uint64_t sites=macro::defaultSurfaceRayRasterSites,
                        const std::vector<Material>* second=nullptr){
        return captureView(dev,renderer,prisma,*single,nullptr,camera,96,96,730,local,local?2u:0u,
            name,folder,false,false,left,false,true,&right,second,{},0,staticDraw,graph,sites);
    };
    renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);renderer.setGpuAuthoredDrawEnabled(false);
    const auto direct=pair("surface_ray_batch_direct",true,false);
    const auto baked=pair("surface_ray_batch_baked",false,false);
    require(direct.surfaceRayStats.directDraws==2&&changedHdr(direct,baked)>32,"two checked graph source draws");
    renderer.setModelInstancingEnabled(true);
    const auto instanced=pair("surface_ray_batch_instanced",true,false);
    require(instanced.surfaceRayStats.instancedDraws==1&&instanced.surfaceRayStats.batchMembers==2&&
        instanced.surfaceRayStats.attempts==2&&instanced.drawnInstances==2,"shared graph instancing counts both members");
    (void)compareZoomReference(direct,instanced);
    const auto instancedLocal=pair("surface_ray_batch_instanced_local",true,true);
    require(instancedLocal.surfaceRayStats.replayBinds>=4,"exact instance member graph replay");
    compareLocal(instanced,instancedLocal,"surface graph instanced local",false);
    // Enough to encode both native members, no sites left for the tile.
    // The full scene stays intact and no scratch replay may be attempted.
    const auto noTile=captureView(dev,renderer,prisma,*single,nullptr,camera,96,96,730,true,2,
        "surface_ray_batch_replay_budget",folder,false,false,left,false,true,&right,nullptr,{},0,staticDraw,true,
        96ull*96*4,true);
    require(noTile.surfaceRayStats.instancedDraws==1&&!noTile.surfaceRayStats.replayBinds,
        "graph native batch remains encoded on a replay budget miss");
    equalCapture(instanced,noTile,"whole-tile budget miss preserves native HDR/D32");
    const auto adaptive=captureView(dev,renderer,prisma,*single,nullptr,camera,96,96,732,false,0,
        "surface_ray_batch_adaptive_cold",folder,false,false,left,false,true,&right,nullptr,{},0,staticDraw,true,
        macro::defaultSurfaceRayRasterSites,false,true);
    require(adaptive.surfaceRayStats.limits.adaptive&&!adaptive.surfaceRayStats.limits.timingFresh&&
        adaptive.surfaceRayStats.limits.sites==macro::defaultSurfaceRayRasterSites&&
        adaptive.surfaceRayStats.instancedDraws==1,"cold view uses authored cap without fabricated timing");
    (void)compareZoomReference(instanced,adaptive);prisma.retireView(732);
    const auto mixed=pair("surface_ray_batch_mixed",true,false,macro::defaultSurfaceRayRasterSites,&noGraph);
    require(!mixed.surfaceRayStats.instancedDraws&&mixed.surfaceRayStats.incompatibleBatches,
        "baked-equivalent but graph-incompatible batch refused");
    (void)compareZoomReference(baked,mixed);
    const auto limited=pair("surface_ray_batch_budget",true,false,96ull*96*2);
    require(!limited.surfaceRayStats.instancedDraws&&limited.surfaceRayStats.budgetRejected,
        "budget for one member cannot admit two");
    (void)compareZoomReference(baked,limited);
    if(icb){
        require(dev.info().backend==gfx::Backend::Metal&&dev.supportsGpuEncodedIcb(),"physical graph GPU ICB capability");
        renderer.setModelMultiDrawEnabled(true);renderer.setGpuAuthoredDrawEnabled(true);
        const auto gpu=pair("surface_ray_batch_icb",true,false);
        require(gpu.gpuIcbSubmissions==1&&gpu.gpuIcbCommands==2&&!gpu.gpuIcbExecuteFailed&&
            gpu.surfaceRayStats.gpuIcbDraws==1&&gpu.surfaceRayStats.batchMembers==2&&
            !gpu.surfaceRayStats.indirectFallbacks,"actual homogeneous graph Metal GPU ICB");
        (void)compareZoomReference(direct,gpu);
        const auto gpuLocal=pair("surface_ray_batch_icb_local",true,true);
        require(gpuLocal.surfaceRayStats.gpuIcbDraws==1&&gpuLocal.surfaceRayStats.replayBinds>=4,
            "original GPU argument graph replay");
        compareLocal(gpu,gpuLocal,"surface graph GPU ICB local",false);
        const auto gpuLimited=pair("surface_ray_batch_icb_budget",true,false,96ull*96*2);
        require(gpuLimited.gpuIcbSubmissions==1&&!gpuLimited.surfaceRayStats.gpuIcbDraws&&
            gpuLimited.surfaceRayStats.budgetRejected,"limited ICB stays on actual baked token");
        (void)compareZoomReference(baked,gpuLimited);
        renderer.setGpuAuthoredDrawEnabled(false);renderer.setModelMultiDrawEnabled(false);
        std::puts("[macro-materials] PASS homogeneous surface graph Metal GPU ICB");
    }else if(dev.supportsMultiDrawIndirect()&&renderer.instanceLimit()>=16){
        auto grid=make(4);
        const auto gridCamera=cameraAt(0,0,.014f);
        const auto run=[&](const char* name,bool local){
            return captureView(dev,renderer,prisma,*grid,nullptr,gridCamera,96,96,731,local,local?2u:0u,
                name,folder,false,false,mat4::identity(),false,false,nullptr,nullptr,{},0,{},true);
        };
        renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);
        const auto raw=run("surface_ray_mdi_direct",false);
        renderer.setModelInstancingEnabled(true);renderer.setModelMultiDrawEnabled(true);
        const auto mdi=run("surface_ray_mdi_native",false);
        require(mdi.multiDrawSubmissions==1&&mdi.indirectCommands==16&&
            mdi.surfaceRayStats.cpuMdiDraws==1&&mdi.surfaceRayStats.batchMembers==16&&
            !mdi.surfaceRayStats.indirectFallbacks,"actual homogeneous 16-command CPU MDI graph PSO");
        (void)compareZoomReference(raw,mdi);
        const auto mdiLocal=run("surface_ray_mdi_local",true);
        require(mdiLocal.surfaceRayStats.cpuMdiDraws==1&&mdiLocal.surfaceRayStats.replayBinds>=32,
            "exact CPU MDI graph member replay");
        compareLocal(mdi,mdiLocal,"surface graph CPU MDI local",false);
        prisma.retireView(731);require(dev.waitForResourceIdle(),"surface graph MDI idle");releaseModel(dev,*grid);
        std::puts("[macro-materials] PASS homogeneous surface graph CPU MDI");
    }
    renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);renderer.setGpuAuthoredDrawEnabled(false);
    renderer.setInstanceLimit(savedLimit);renderer.setCpuMdiAdaptiveMode(savedAdaptive);
    prisma.retireView(730);require(dev.waitForResourceIdle(),"surface graph batches idle");releaseModel(dev,*single);
    std::puts("[macro-materials] PASS homogeneous surface graph instancing and batch fallback");
}

void materialCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        RenderDeviceLifetime::Lease lease,const std::filesystem::path& folder,bool pooled){
    auto model=makeReliefScene();
    if(!pooled)model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    const auto asset=exactFrontiers(*model);
    // Pin exactly the bytes the real upload certifies, just as a resident
    // decode-cache owner does. Do not fabricate a new generation by filename.
    auto source=model->images[0].sharedRgba;
    require(bool(source)&&uploadModel(dev,*model),"real source upload");
    require(model->images[0].sourcePixelGeneration.lock()==source,"actual uploaded source identity");
    auto normal2=model->materials;
    ModelImageRollbackPool rollback;
    std::string error;
    Image preview;
    require(macro::makeResidentNormalReliefImage(model->images[0],normal2[0],
            "periodic-normal.png",preview,&error),"resident CPU relief solve");
    // Choose a deterministic positive interior patch using the actual
    // solver bytes. This ensures the depth oracle exercises positive relief.
    float maximum=-1.f;int bestX=0,bestY=0;
    for(int y=normalSide/4;y<3*normalSide/4;++y)for(int x=normalSide/4;x<3*normalSide/4;++x){
        const size_t i=(size_t(y)*normalSide+x)*4;
        const float h=macro::decodeDerivedRelief(preview.rgba[i],preview.rgba[i+1],
            normal2[0].macro.maxDisplacementMetres);
        if(h>maximum){maximum=h;bestX=x;bestY=y;}
    }
    require(maximum>0.00005f,"positive non-flat reconstructed normal chart");
    const auto before=model->images.size();
    {
        ModelImageUploadTransaction tx(dev,rollback,lease);
        require(macro::stageResidentNormalRelief(dev,tx,*model,normal2[0],"periodic-normal.png",&error),
                "stage actual resident derived height image");
        auto duplicate=normal2[0];duplicate.macroDerivedHeightTex=-1;
        require(macro::stageResidentNormalRelief(dev,tx,*model,duplicate,"periodic-normal.png",&error)&&
                duplicate.macroDerivedHeightTex==normal2[0].macroDerivedHeightTex&&
                model->images.size()==before,"same transaction reuses exact pending generation");
        require(tx.commit()==1&&model->images.size()==before+1,"publish exactly one derived texture");
    }
    require(macro::residentHeightReliefTexture(dev,*model,normal2[0]).valid(),"real resident RG16 chart");
    source.reset();
    {
        ModelImageUploadTransaction tx(dev,rollback,lease);
        auto duplicate=normal2[0];duplicate.macroDerivedHeightTex=-1;
        require(macro::stageResidentNormalRelief(dev,tx,*model,duplicate,"periodic-normal.png",&error)&&
                duplicate.macroDerivedHeightTex==normal2[0].macroDerivedHeightTex&&
                tx.commit()==0,"exact resident chart reused without new allocation");
    }
    auto off=normal2;off[0].macro={};off[0].macroDerivedHeightTex=-1;
    auto macro1=normal2;macro1[0].macro.maxDetail=1;
    auto macro3=normal2;macro3[0].macro.mode=macro::MaterialMode::Granular;macro3[0].macro.maxDetail=3;
    {
        const auto close=cameraAt(0,0,.002f);
        const uint64_t automaticView=9001,disabledView=9002;
        Prisma::MacroFocusSettings disabled;disabled.enabled=false;
        prisma.setViewMacroFocus(disabledView,disabled);
        const auto reference=captureView(dev,renderer,prisma,*model,&macro3,close,96,96,
            disabledView,false,0,"default_lens_disabled",folder);
        const auto automatic=captureView(dev,renderer,prisma,*model,&macro3,close,96,96,
            automaticView,false,0,"default_lens_automatic",folder);
        const char* global=std::getenv("AIVERSE_PRISMA_MACRO_FOCUS");
        const bool lensEnabled=!global||std::strcmp(global,"0")!=0;
        require(!reference.macroFocusEncoded&&automatic.macroFocusEncoded==lensEnabled&&
                automatic.macroFocusAutoDepth==lensEnabled,
                "fresh close-up view automatically encodes a depth-metered MACRO lens");
        require(reference.depth==automatic.depth&&reference.hdr.pixels==automatic.hdr.pixels,
                "default lens preserves native scene colour and depth");
        prisma.retireView(disabledView);prisma.retireView(automaticView);
        std::puts("[macro-materials] PASS automatic MACRO focus and explicit per-view off");std::fflush(stdout);
    }
    require(macro::analyticSurfaceEnabled(macro3[0].macro)&&
            macro::residentHeightReliefTexture(dev,*model,macro3[0]).valid(),"composite grain+height admission");
    auto stale=normal2;stale[0].normalScale=.5f;
    auto noChart=stale;noChart[0].macroDerivedHeightTex=-1;
    require(!macro::residentHeightReliefTexture(dev,*model,stale[0]).valid(),"stale scale rejected");
    const float cx=chartMetres*((bestX+.5f)/normalSide-.5f);
    const float cy=chartMetres*((bestY+.5f)/normalSide-.5f);
    const auto cam=cameraAt(cx,cy,.003f);
    const auto run=[&](const std::vector<Material>& mats,bool local,uint32_t rate,const char* label){
        return captureView(dev,renderer,prisma,*model,&mats,cam,96,96,17,local,rate,label,folder);
    };
    const auto base=run(off,false,0,"tier0_base");
    const auto one=run(macro1,true,0,"tier1_colour");
    require(base.depth==one.depth&&changedHdr(base,one)>100,"Macro1 real colour-only refinement");
    // All patterns exercise the existing opaque U6 material permutation.
    // Same physical chart and PBR inputs; only synthetic colour morphology changes.
    auto fibresU=macro1,fibresV=macro1,brushedU=macro1;
    fibresU[0].macro.appearance.pattern=macro::AppearancePattern::FibresU;
    fibresV[0].macro.appearance.pattern=macro::AppearancePattern::FibresV;
    brushedU[0].macro.appearance.pattern=macro::AppearancePattern::BrushedU;
    const auto fu=run(fibresU,false,0,"microstructure_fibres_u");
    const auto fv=run(fibresV,false,0,"microstructure_fibres_v");
    const auto bu=run(brushedU,false,0,"microstructure_brushed_u");
    require(fu.detailDraws[1]&&fv.detailDraws[1]&&bu.detailDraws[1],"actual directional appearance permutation");
    require(fu.depth==one.depth&&fv.depth==one.depth&&bu.depth==one.depth,
        "colour morphology cannot change native depth");
    require(changedHdr(one,fu)>100&&changedHdr(fu,fv)>100&&changedHdr(fu,bu)>100,
        "actual material directional patterns differ");
    equalCapture(fu,run(fibresU,false,0,"microstructure_fibres_repeat"),"directional appearance stable on repeat");
    std::puts("[macro-materials] PASS directional material microstructure U V brushed and native depth parity");

    // Optical-only MACRO1: no colour variation or geometry. Hold metal,
    // normal, roughness, camera and light fixed; change only optical axis.
    {
        const auto priorLighting=renderer.lighting;
        renderer.lighting.sunDir=normalize(float3{.60f,.05f,.80f});
        renderer.lighting.sunIntensity=1.1f;
        auto optical=macro1;auto& m=optical[0];
        m.baseColor={.72f,.72f,.72f,1.f};m.metallic=1.f;m.roughness=.45f;m.normalScale=0.f;
        auto& a=m.macro.appearance;
        a.strength=0.f;a.pattern=macro::AppearancePattern::BrushedU;a.firstScaleMetres=.0008f;
        a.roughnessVariation=0.f;a.anisotropy=.85f;
        auto opticalV=optical;opticalV[0].macro.appearance.pattern=macro::AppearancePattern::BrushedV;
        auto iso=optical;iso[0].macro.appearance.anisotropy=0.f;
        auto scratches=iso;scratches[0].macro.appearance.roughnessVariation=.85f;
        const auto ref=run(iso,false,0,"microfacet_iso");
        const auto u=run(optical,false,0,"microfacet_brushed_u");
        const auto v=run(opticalV,false,0,"microfacet_brushed_v");
        const auto r=run(scratches,false,0,"microfacet_roughness_only");
        require(u.detailDraws[1]&&v.detailDraws[1]&&r.detailDraws[1],
            "actual optical-only appearance admission without albedo detail");
        require(ref.depth==u.depth&&u.depth==v.depth&&r.depth==ref.depth,"optical field preserves D32");
        require(changedHdr(u,v)>100&&changedHdr(ref,u)>100&&changedHdr(ref,r)>100,
            "anisotropic axis and coherent roughness modify actual HDR");
        equalCapture(u,run(optical,false,0,"microfacet_brushed_repeat"),"deterministic optical repeat");
        renderer.lighting.sunIntensity=0.f;
        const auto noSunU=run(optical,false,0,"microfacet_no_sun_u");
        const auto noSunV=run(opticalV,false,0,"microfacet_no_sun_v");
        equalCapture(noSunU,noSunV,"direct-only anisotropic lobe does not alter ambient or local lights");
        renderer.lighting=priorLighting;
    }
    // Dielectric-only microstructure: IOR and diffuse coupling are isolated
    // from geometry, normal perturbation, albedo and metallic factors.
    {
        const auto priorLighting=renderer.lighting;
        renderer.lighting.sunDir=normalize(float3{.60f,.05f,.80f});
        renderer.lighting.sunIntensity=1.1f;
        auto ice=macro1;auto& m=ice[0];
        m.baseColor={.72f,.72f,.72f,1.f};m.metallic=0.f;m.roughness=.45f;m.normalScale=0.f;
        m.macro.appearance={};m.macro.appearance.firstScaleMetres=.0008f;
        m.macro.appearance.dielectricIor=1.31f;
        auto glass=ice;glass[0].macro.appearance.dielectricIor=1.8f;
        auto coupled=ice;coupled[0].macro.appearance.diffuseCoupling=.9f;
        const auto a=run(ice,false,0,"microoptics_ice");
        const auto b=run(glass,false,0,"microoptics_dielectric_high_ior");
        const auto c=run(coupled,false,0,"microoptics_coupled");
        require(a.detailDraws[1]&&b.detailDraws[1]&&c.detailDraws[1],"actual dielectric-only appearance route");
        require(a.depth==b.depth&&a.depth==c.depth,"dielectric optics preserve native D32");
        require(changedHdr(a,b)>100&&changedHdr(a,c)>100,"actual IOR and diffuse coupling change HDR");
        equalCapture(a,run(ice,false,0,"microoptics_ice_repeat"),"deterministic dielectric repeat");
        renderer.lighting.sunIntensity=0.f;
        const auto noSun=run(ice,false,0,"microoptics_no_sun");
        equalCapture(noSun,run(coupled,false,0,"microoptics_coupled_no_sun"),"coupling does not create ambient or emissive light");
        renderer.lighting.sunIntensity=1.1f;
        auto metalA=ice;metalA[0].metallic=1.f;
        auto metalB=coupled;metalB[0].metallic=1.f;metalB[0].macro.appearance.dielectricIor=1.8f;
        // The fixture uses no metallic texture, so the authored factor is
        // the actual full-metal workflow in both renders.
        metalA[0].mrTex=metalB[0].mrTex=-1;
        equalCapture(run(metalA,false,0,"microoptics_metal_a"),run(metalB,false,0,"microoptics_metal_b"),
            "fully metallic material is unaffected by dielectric optics");
        renderer.lighting=priorLighting;
    }
    // Real HDR background with a sharp red/green boundary. With all
    // lighting disabled, a hue switch cannot be a specular highlight or
    // scalar absorption: it requires sampling a different background pixel.
    {
        const auto savedLighting=renderer.lighting;
        renderer.lighting.sunIntensity=0.f;
        renderer.lighting.skyColor={0,0,0};renderer.lighting.groundColor={0,0,0};
        const auto slabCamera=cameraAt(.0072f,0,.003f);
        auto red=off,green=off;
        red[0].shading=green[0].shading=ShadingModel::Unlit;
        red[0].baseColor={.75f,.08f,.08f,1};green[0].baseColor={.08f,.75f,.08f,1};
        ModelDraw back;back.model=model.get();back.materials=&red;back.world=mat4::translate({0,0,-.025f});
        ModelDraw edge=back;edge.materials=&green;edge.world=mat4::translate({.0272f,0,-.024f});
        const std::array<ModelDraw,2> backgrounds{back,edge};
        const auto background=captureView(dev,renderer,prisma,*model,&red,slabCamera,96,96,17,false,0,
            "slab_background",folder,false,true,back.world,false,false,nullptr,nullptr,std::span<const ModelDraw>(&edge,1));
        auto pane=off;auto& m=pane[0];
        m.alpha=AlphaMode::Blend;m.doubleSided=false;m.transparent=false;m.metallic=0.f;
        m.baseColor={0,0,0,1};m.normalScale=0.f;m.roughness=.15f;
        m.macro=macro::microstructurePreset(macro::MicrostructurePreset::ClearGlassSlab);
        m.macro.tileMetresU=m.macro.tileMetresV=chartMetres;
        m.macro.transmission.thicknessMetres=.004f;m.macro.transmission.ior=1.f;
        const auto capturePane=[&](const std::vector<Material>& mats,const char* label){
            return captureView(dev,renderer,prisma,*model,&mats,slabCamera,96,96,17,false,0,
                label,folder,false,true,mat4::identity(),false,false,nullptr,nullptr,backgrounds);
        };
        const auto clear=capturePane(pane,"slab_index_matched");
        require(clear.macroSlabDraws==1,"actual slab phase-2 draw, not CPU preview");
        auto absorbing=pane;absorbing[0].macro.transmission.absorptionR=80.f;
        const auto absorbed=capturePane(absorbing,"slab_beer_lambert");
        require(absorbed.macroSlabDraws==1&&absorbed.depth==clear.depth,"absorption preserves native depth");
        const auto channel=[](const Capture& c,size_t pixel,unsigned ch){return decodeHalf(c.hdr.pixels.data()+pixel*8+ch*2);};
        for(int y=16;y<80;y+=7)for(int x:{12,83}){
            const size_t pixel=size_t(y)*96+x;
            const float before=channel(clear,pixel,0),after=channel(absorbed,pixel,0);
            require(before>.01f&&std::abs(after-before*std::exp(-.32f))<.004f+.01f*before,"actual Beer-Lambert absorption");
            for(unsigned ch=0;ch<3;++ch)
                require(std::abs(channel(clear,pixel,ch)-channel(background,pixel,ch))<.004f,"index-matched slab preserves sampled opaque color");
            require(std::abs(channel(absorbed,pixel,1)-channel(clear,pixel,1))<.004f,"independent RGB absorption");
        }
        auto flat=pane;flat[0].macro.transmission.ior=1.5f;
        auto tilted=flat;tilted[0].normalScale=3.f;
        const auto undistorted=capturePane(flat,"slab_flat");
        const auto refracted=capturePane(tilted,"slab_refracted");
        require(undistorted.macroSlabDraws==1&&refracted.macroSlabDraws==1&&
            refracted.depth==undistorted.depth&&refracted.depth==clear.depth,"refraction preserves opaque D32");
        size_t switched=0;
        for(int y=12;y<84;++y)for(int x=20;x<76;++x){
            const size_t pixel=size_t(y)*96+x;
            const float a=channel(undistorted,pixel,0)-channel(undistorted,pixel,1);
            const float b=channel(refracted,pixel,0)-channel(refracted,pixel,1);
            switched+=(a>.1f&&b<-.1f)||(a<-.1f&&b>.1f);
        }
        require(switched>16,"slab changes actual background hue boundary");
        equalCapture(refracted,capturePane(tilted,"slab_refracted_repeat"),"deterministic slab repeat");
        auto unsupported=tilted;unsupported[0].doubleSided=true;
        auto ordinary=unsupported;ordinary[0].macro.transmission.strength=0.f;
        const auto fallback=capturePane(unsupported,"slab_unsupported_double_sided");
        require(fallback.macroSlabDraws==0,"unsupported slab stays on ordinary PBR");
        equalCapture(fallback,capturePane(ordinary,"slab_ordinary_fallback"),"unsupported slab fallback parity");
        renderer.lighting=savedLighting;
        std::puts("[macro-materials] PASS dielectric slab HDR refraction absorption depth repeat and fallback");
    }
    // Coating-only route, including exact fallback to mean when the
    // independent patch scale is smaller than the native pixel footprint.
    {
        auto plain=macro1;plain[0].macro.appearance={};plain[0].macro.coating={};
        auto wet=plain;wet[0].macro.coating={macro::CoatingKind::Wet,.8f,.0002f,.001f};
        auto dust=plain;dust[0].macro.coating={macro::CoatingKind::Dust,.8f,.002f,.001f};
        auto snow=plain;snow[0].macro.coating={macro::CoatingKind::Snow,.8f,.005f,.001f};
        auto rust=plain;rust[0].macro.coating={macro::CoatingKind::Rust,.8f,.002f,.001f};
        const auto original=run(plain,false,0,"coating_base");
        const auto a=run(wet,false,0,"coating_wet");
        const auto b=run(dust,false,0,"coating_dust");
        const auto c=run(snow,false,0,"coating_snow");
        const auto d=run(rust,false,0,"coating_rust");
        for(const auto* coating:{&a,&b,&c,&d})
            require(coating->detailDraws[1]&&coating->depth==original.depth&&changedHdr(original,*coating)>100,
                "actual coating-only HDR with unchanged D32");
        require(changedHdr(a,b)>100&&changedHdr(b,c)>100&&changedHdr(b,d)>100,"distinct coating materials");
        equalCapture(c,run(snow,false,0,"coating_snow_repeat"),"deterministic coating repeat");
        auto thin=snow;thin[0].macro.coating.thicknessMetres=.00002f;
        require(changedHdr(c,run(thin,false,0,"coating_thin"))>100,"coating thickness affects optical hiding");
        auto zero=snow;zero[0].macro.coating.coverage=0.f;
        equalCapture(original,run(zero,false,0,"coating_zero"),"zero coverage is exact disabled fallback");
        auto mean=snow;mean[0].macro.coating.scaleMetres=macro::coatingMinScale;
        const auto meanManual=run(mean,false,0,"coating_unresolved_manual");
        const auto meanAuto=captureView(dev,renderer,prisma,*model,&mean,cam,96,96,17,false,0,
            "coating_unresolved_auto",folder,true);
        require(meanAuto.detailDraws[1]&&changedHdr(original,meanAuto)>100,"unresolved coating retains mean optical coverage");
        equalCapture(meanManual,meanAuto,"automatic detail retains nominal coating");
    }
    const auto two=run(normal2,false,0,"tier2_derived_native");
    const auto twoLocal=run(normal2,true,2,"tier2_derived_local");
    nearerDepth(one,two,"Macro2 derived vs Macro1");
    compareLocal(two,twoLocal,"Macro2 derived local",false);
    // Native thin-sheet + analytic height. The thickness source borrows
    // tex4 and is sampled at the displaced chart UV; U2 stays independent
    // from MACRO U6. Do not involve the separately guarded replay path.
    auto thinBase=off,thinRelief=normal2;
    for(auto* mats:{&thinBase,&thinRelief}){
        auto& m=(*mats)[0];
        m.subsurface=subsurfacePreset("grass");
        m.subsurface.thicknessTex=0;m.subsurface.thicknessChannel=0;
        m.subsurface.thickness=.00016f;m.occlusionTex=-1;
    }
    const auto thin0=run(thinBase,false,0,"thin_base");
    const auto thin2=run(thinRelief,false,0,"thin_relief");
    require(selectedZoomTier(thin2)==2&&renderer.macroThinDetailDraws()[2]==1,
            "actual thin-sheet analytic permutation");
    nearerDepth(thin0,thin2,"thin-sheet height vs base");
    require(changedHdr(two,thin2)>32,"thin-sheet shading changes real HDR");
    std::puts("[macro-materials] PASS native thin sheet plus analytical height");
    // Use real perspective depth at two close distances and a grazing
    // view: a selected shader permutation alone is not proof of grain hits.
    auto dense=macro3;auto& dp=dense[0].macro;
    dense[0].macroDerivedHeightTex=-1;
    dp.grain.seed=6968129;dp.grain.layoutVersion=10;dp.grain.cellMetres=.00016f;
    dp.grain.minDiameter=.00024f;dp.grain.maxDiameter=.00032f;
    dp.grain.maxHeight=.00022f;dp.grain.minAspect=.78f;dp.density=1.f;
    require(macro::analyticSurfaceEnabled(dp),"dense native grain profile");
    for(unsigned i=0;i<3;++i){
        Camera close=cam;close.ortho=false;close.fovY=.7f;
        close.distance=i==0?.003f:i==1?.00065f:.008f;
        close.yaw=i==2?std::acos(.08f):0.f;close.zNear=.000025f;close.zFar=.2f;
        const auto stem=std::string("dense_close_")+std::to_string(i);
        auto a=captureView(dev,renderer,prisma,*model,&off,close,96,96,81,false,0,(stem+"_off").c_str(),folder,false,i!=2);
        auto b=captureView(dev,renderer,prisma,*model,&dense,close,96,96,81,false,0,stem.c_str(),folder,false,i!=2);
        require(selectedZoomTier(b)==3,"actual dense native permutation");
        const auto n=nearerDepth(a,b,stem.c_str());
        size_t covered=0;for(size_t px=0;px<a.pixels();++px)covered+=a.depthAt(px)<1.f;
        require(covered>0&&n>covered*(i==2?.55:.90),"dense positive depth coverage survives approach");
    }
    const auto three=run(macro3,false,0,"tier3_composite_native");
    const auto threeLocal=run(macro3,true,4,"tier3_composite_local");
    nearerDepth(two,three,"Macro3 composite vs Macro2");
    compareLocal(three,threeLocal,"Macro3 composite local",true);
    auto microfacetComposite=macro3;
    microfacetComposite[0].macro.appearance.roughnessVariation=.7f;
    const auto microfacetCompositeNative=run(microfacetComposite,false,0,"microfacet_composite_native");
    require(microfacetCompositeNative.depth==three.depth&&changedHdr(three,microfacetCompositeNative)>32,
        "optical roughness on analytical geometry preserves existing depth");
    compareLocal(microfacetCompositeNative,run(microfacetComposite,true,4,"microfacet_composite_local"),"microfacet composite local",true);
    auto dielectricComposite=macro3;dielectricComposite[0].metallic=0.f;
    auto dielectricReference=dielectricComposite;
    dielectricComposite[0].macro.appearance.dielectricIor=1.31f;
    dielectricComposite[0].macro.appearance.diffuseCoupling=.8f;
    const auto dielectricBase=run(dielectricReference,false,0,"microoptics_composite_reference");
    const auto dielectricNative=run(dielectricComposite,false,0,"microoptics_composite_native");
    require(dielectricNative.depth==dielectricBase.depth&&changedHdr(dielectricBase,dielectricNative)>32,
        "dielectric optics on analytical geometry preserve D32");
    compareLocal(dielectricNative,run(dielectricComposite,true,4,"microoptics_composite_local"),"dielectric composite local",true);
    auto coatedComposite=macro3;
    coatedComposite[0].macro.coating={macro::CoatingKind::Snow,.65f,.003f,.001f};
    const auto coatedNative=run(coatedComposite,false,0,"coating_composite_native");
    require(coatedNative.detailDraws[3]&&coatedNative.depth==three.depth&&changedHdr(three,coatedNative)>32,
        "coating does not corrupt packed geometry layout or native depth");
    compareLocal(coatedNative,run(coatedComposite,true,4,"coating_composite_local"),"coating composite local",true);
    equalCapture(one,run(macro1,true,0,"tier1_return"),"tier downgrade restores exact colour and depth");
    equalCapture(three,run(macro3,false,0,"tier3_return"),"tier promotion restores exact native result");
    equalCapture(run(noChart,false,0,"no_chart_reference"),run(stale,true,0,"stale_chart_fallback"),
                "stale derived chart equals explicit colour fallback");
    // Explicit camera history reset and odd-sized new view; compare fresh
    // native/local captures, then return to the original view ID and size.
    prisma.resetMotionHistory(17);prisma.retireView(17);
    const auto zoom=cameraAt(cx+.0002f,cy,.0006f);
    const auto resized=captureView(dev,renderer,prisma,*model,&macro3,zoom,97,95,23,
                                    false,0,"resized_native",folder);
    const auto resizedLocal=captureView(dev,renderer,prisma,*model,&macro3,zoom,97,95,23,
                                    true,4,"resized_local",folder);
    compareLocal(resized,resizedLocal,"odd resize local",true);
    prisma.retireView(23);
    equalCapture(three,run(macro3,false,0,"recreated_view"),"retired view recreation matches reference");
    // One unchanged material: actual projected scale selects Base/1/2/3.
    // Keep the entire periodic chart covered while varying native resolution;
    // the close case also changes camera zoom. A deliberately coarser first
    // colour band creates a separate colour-only interval before relief.
    auto automatic=macro3;automatic[0].macro.appearance.firstScaleMetres=.008f;
    const auto wide=cameraAt(0,0,.018f);
    const auto expectTier=[&](const Capture& capture,unsigned tier,unsigned members){
        for(unsigned i=0;i<4;++i)require(capture.detailDraws[i]==(i==tier?members:0),"actual automatic logical tier draw inventory");
    };
    Capture autoMid;
    for(unsigned tier=0;tier<4;++tier){
        const int size=tier==0?8:tier==1?16:tier==2?48:96;
        const auto camera=tier==3?cam:wide;
        const auto stem=std::string("auto_tier")+std::to_string(tier);
        auto explicitTier=automatic;
        if(tier==0){explicitTier[0].macro={};explicitTier[0].macroDerivedHeightTex=-1;}
        else explicitTier[0].macro.maxDetail=uint8_t(tier);
        const auto native=captureView(dev,renderer,prisma,*model,&automatic,camera,size,size,37,false,0,
            stem.c_str(),folder,true);
        expectTier(native,tier,1);
        equalCapture(native,captureView(dev,renderer,prisma,*model,&explicitTier,camera,size,size,37,false,0,
            (stem+"_explicit").c_str(),folder),"automatic tier equals same explicit native material route");
        if(tier>=2){
            const auto local=captureView(dev,renderer,prisma,*model,&automatic,camera,size,size,37,true,tier==2?2:4,
                (stem+"_local").c_str(),folder,true);
            expectTier(local,tier,1);compareLocal(native,local,"automatic tier local",tier==3);
        }
        if(tier==2)autoMid=native;
        std::printf("[macro-materials] PASS automatic tier %u native extent=%d\n",tier,size);
    }
    const auto retreat=captureView(dev,renderer,prisma,*model,&automatic,wide,16,16,37,false,0,
        "auto_retreat",folder,true);
    expectTier(retreat,1,1);
    auto capped=automatic;capped[0].macro.maxDetail=1;
    expectTier(captureView(dev,renderer,prisma,*model,&capped,cam,96,96,37,true,0,
        "auto_authored_cap",folder,true),1,1);
    zoomSweep(dev,renderer,prisma,*model,automatic,cam,folder);
    auto varied=macro3;varied[0].macro.grain.layoutVersion=2;
    require(macro::residentHeightReliefTexture(dev,*model,varied[0])==macro::residentHeightReliefTexture(dev,*model,macro3[0]),"layout change reuses same resident height");
    const auto variedNative=run(varied,false,0,"layout2_native");
    require(changedHdr(three,variedNative)>32&&three.depth!=variedNative.depth,"varied layout changes actual colour and depth");
    const auto variedLocal=run(varied,true,4,"layout2_local");
    compareLocal(variedNative,variedLocal,"layout2 local",true);
    equalCapture(variedNative,run(varied,false,0,"layout2_repeat"),"varied layout stationary deterministic");
    // Also cover the independent non-anchored route (swept window with
    // no height texture), not merely the composite shader permutation.
    auto standalone=varied;standalone[0].macroDerivedHeightTex=-1;
    auto standaloneLegacy=standalone;standaloneLegacy[0].macro.grain.layoutVersion=1;
    const auto standalone1=run(standaloneLegacy,false,0,"layout1_standalone");
    const auto standalone2=run(standalone,false,0,"layout2_standalone");
    require(changedHdr(standalone1,standalone2)>32&&standalone1.depth!=standalone2.depth,
        "varied standalone changes actual grain hits");
    compareLocal(standalone2,run(standalone,true,4,"layout2_standalone_local"),"layout2 standalone local",true);
    auto faceted=varied;faceted[0].macro.grain.layoutVersion=3;
    require(macro::residentHeightReliefTexture(dev,*model,faceted[0])==macro::residentHeightReliefTexture(dev,*model,varied[0]),
        "faceted layout reuses same resident height");
    const auto facetedNative=run(faceted,false,0,"layout3_native");
    require(changedHdr(variedNative,facetedNative)>32&&variedNative.depth!=facetedNative.depth,
        "faceted layout changes actual colour and depth");
    compareLocal(facetedNative,run(faceted,true,4,"layout3_local"),"layout3 local",true);
    equalCapture(facetedNative,run(faceted,false,0,"layout3_repeat"),"faceted layout stationary deterministic");
    auto facetedStandalone=faceted;facetedStandalone[0].macroDerivedHeightTex=-1;
    const auto standalone3=run(facetedStandalone,false,0,"layout3_standalone");
    require(changedHdr(standalone2,standalone3)>32&&standalone2.depth!=standalone3.depth,
        "faceted standalone changes actual grain hits");
    compareLocal(standalone3,run(facetedStandalone,true,4,"layout3_standalone_local"),"layout3 standalone local",true);
    auto packed=faceted;packed[0].macro.grain.layoutVersion=4;
    require(macro::residentHeightReliefTexture(dev,*model,packed[0])==macro::residentHeightReliefTexture(dev,*model,faceted[0]),
        "packed layout reuses same resident height");
    const auto packedNative=run(packed,false,0,"layout4_native");
    require(changedHdr(facetedNative,packedNative)>32&&facetedNative.depth!=packedNative.depth,
        "packed layout changes actual colour and depth");
    compareLocal(packedNative,run(packed,true,4,"layout4_local"),"layout4 local",true);
    equalCapture(packedNative,run(packed,false,0,"layout4_repeat"),"packed layout stationary deterministic");
    auto packedStandalone=packed;packedStandalone[0].macroDerivedHeightTex=-1;
    const auto standalone4=run(packedStandalone,false,0,"layout4_standalone");
    require(changedHdr(standalone3,standalone4)>32&&standalone3.depth!=standalone4.depth,
        "packed standalone changes actual grain hits");
    compareLocal(standalone4,run(packedStandalone,true,4,"layout4_standalone_local"),"layout4 standalone local",true);
    // Actual elongated fibre solids on the same base chart. Use a closer
    // pose so their transverse width, not just length, is resolved.
    auto fibresU3=macro3;auto& fibreProfile=fibresU3[0].macro;
    fibreProfile.grain.layoutVersion=5;fibreProfile.grain.minAspect=.12f;
    fibreProfile.grain.maxHeight=.00015f;fibreProfile.grain.microShadowStrength=0.f;
    fibreProfile.appearance.pattern=macro::AppearancePattern::Isotropic;
    auto fibresV3=fibresU3;fibresV3[0].macro.grain.layoutVersion=6;
    auto fibresStandaloneU=fibresU3;fibresStandaloneU[0].macroDerivedHeightTex=-1;
    auto fibresStandaloneV=fibresV3;fibresStandaloneV[0].macroDerivedHeightTex=-1;
    require(macro::analyticSurfaceEnabled(fibreProfile)&&
        macro::residentHeightReliefTexture(dev,*model,fibresU3[0])==macro::residentHeightReliefTexture(dev,*model,macro3[0]),
        "fibre geometry reuses the actual resident substrate");
    const auto fibreCamera=micronDepthCamera(cameraAt(cx,cy,.0015f),.0015f);
    const auto runFibre=[&](const std::vector<Material>& mats,bool local,const char* label){
        return captureView(dev,renderer,prisma,*model,&mats,fibreCamera,96,96,17,local,local?4:0,label,folder);
    };
    const auto fibreBase=runFibre(off,false,"fibre_base");
    const auto fibreU=runFibre(fibresStandaloneU,false,"fibre_u_standalone");
    const auto fibreV=runFibre(fibresStandaloneV,false,"fibre_v_standalone");
    require(fibreU.detailDraws[3]&&fibreV.detailDraws[3],"actual standalone analytical fibre draws");
    nearerDepth(fibreBase,fibreU,"fibre U");
    nearerDepth(fibreBase,fibreV,"fibre V");
    require(fibreU.depth!=fibreV.depth&&changedHdr(fibreU,fibreV)>32,"axis changes actual fibre geometry and shading");
    equalCapture(fibreU,runFibre(fibresStandaloneU,false,"fibre_u_repeat"),"fibre standalone repeat");
    compareLocal(fibreU,runFibre(fibresStandaloneU,true,"fibre_u_standalone_local"),"fibre standalone local",true);
    const auto fibreSubstrate=runFibre(normal2,false,"fibre_substrate");
    const auto fibreComposite=runFibre(fibresU3,false,"fibre_u_anchored");
    const auto fibreCompositeV=runFibre(fibresV3,false,"fibre_v_anchored");
    require(fibreComposite.detailDraws[3]&&fibreCompositeV.detailDraws[3],"actual anchored fibre draws");
    nearerDepth(fibreSubstrate,fibreComposite,"anchored fibre U");
    require(fibreComposite.depth!=fibreCompositeV.depth&&changedHdr(fibreComposite,fibreCompositeV)>32,
        "anchored U/V differ with identical substrate");
    compareLocal(fibreComposite,runFibre(fibresU3,true,"fibre_u_anchored_local"),"fibre anchored local",true);
    equalCapture(fibreComposite,runFibre(fibresU3,false,"fibre_u_anchored_repeat"),"fibre anchored repeat");
    // Analytic cavity on the same source chart: target the actual stable
    // material-space cell centre to inspect the bore and its raised rim.
    auto pores=macro3;auto& poreProfile=pores[0].macro;
    poreProfile.grain.layoutVersion=7;poreProfile.grain.minAspect=.85f;
    poreProfile.grain.minDiameter=poreProfile.grain.maxDiameter=.9f*poreProfile.grain.cellMetres;
    poreProfile.grain.maxHeight=.00025f;poreProfile.grain.microShadowStrength=0.f;poreProfile.density=1.f;
    auto poresStandalone=pores;poresStandalone[0].macroDerivedHeightTex=-1;
    const auto poreSeed=macro::appearanceSeed(poreProfile.grain.seed,0);
    const float poreCell=poreProfile.grain.cellMetres;
    const int32_t pu=int32_t(std::floor((cx+chartMetres*.5f)/poreCell));
    const int32_t pv=int32_t(std::floor((cy+chartMetres*.5f)/poreCell));
    const auto poreSite=macro::analyticMaterialGrain(poreProfile.grain,poreSeed,pu,pv).site;
    const auto poreCamera=cameraAt((float(pu)+poreSite.jitter.x)*poreCell-chartMetres*.5f,
        (float(pv)+poreSite.jitter.y)*poreCell-chartMetres*.5f,.0012f);
    const auto runPore=[&](const std::vector<Material>& mats,bool local,const char* label){
        return captureView(dev,renderer,prisma,*model,&mats,poreCamera,96,96,17,local,local?4:0,label,folder);
    };
    const auto poreBase=runPore(off,false,"pore_floor_base");
    const auto poreNative=runPore(poresStandalone,false,"pore_standalone");
    require(poreNative.detailDraws[3]&&changedHdr(poreBase,poreNative)>32,"actual pore analytic draw");
    nearerDepth(poreBase,poreNative,"pore raised rim");
    for(int y=46;y<50;++y)for(int x=46;x<50;++x){
        const size_t pixel=size_t(y)*96+x;
        const float a=poreBase.depthAt(pixel),b=poreNative.depthAt(pixel);
        require(b>=std::nextafter(a,0.f)&&b<=std::nextafter(a,1.f),"central cavity reveals the original floor");
    }
    equalCapture(poreNative,runPore(poresStandalone,false,"pore_repeat"),"pore deterministic repeat");
    compareLocal(poreNative,runPore(poresStandalone,true,"pore_standalone_local"),"pore local replay",true);
    require(macro::residentHeightReliefTexture(dev,*model,pores[0])==macro::residentHeightReliefTexture(dev,*model,macro3[0]),
        "pore layout retains resident substrate");
    const auto poreSubstrate=runPore(normal2,false,"pore_substrate");
    const auto poreComposite=runPore(pores,false,"pore_anchored");
    require(poreComposite.detailDraws[3]&&poreComposite.depth!=poreSubstrate.depth,"actual anchored pore geometry");
    compareLocal(poreComposite,runPore(pores,true,"pore_anchored_local"),"pore anchored replay",true);
    equalCapture(poreComposite,runPore(pores,false,"pore_anchored_repeat"),"pore anchored repeat");

    // Snow preset is an actual existing granular geometry route. Optics
    // remain authored here: pale base colour is a fixture choice, not
    // a hidden effect of the MACRO preset.
    auto snow=macro3;
    snow[0].macro=macro::microstructurePreset(macro::MicrostructurePreset::Snow);
    snow[0].macro.tileMetresU=snow[0].macro.tileMetresV=chartMetres;
    snow[0].macroDerivedHeightTex=-1;snow[0].baseColor={.82f,.86f,.91f,1.f};
    auto snowBaseMaterials=snow;snowBaseMaterials[0].macro={};
    const auto snowBase=runPore(snowBaseMaterials,false,"snow_aggregate_base");
    const auto snowNative=runPore(snow,false,"snow_aggregate_native");
    require(snowNative.detailDraws[3],"actual loose snow aggregate route");
    nearerDepth(snowBase,snowNative,"snow aggregate");
    equalCapture(snowNative,runPore(snow,false,"snow_aggregate_repeat"),"snow aggregate deterministic repeat");

    // Same physical site, metric scale and seed for compact crystal and
    // branched crystal; compare actual depth coverage rather than albedo.
    auto hexCrystals=pores;hexCrystals[0].macro.grain.layoutVersion=8;
    hexCrystals[0].macro.grain.minAspect=1.f;
    auto snowflakeCrystals=hexCrystals;snowflakeCrystals[0].macro.grain.layoutVersion=9;
    auto hexStandalone=hexCrystals;hexStandalone[0].macroDerivedHeightTex=-1;
    auto flakeStandalone=snowflakeCrystals;flakeStandalone[0].macroDerivedHeightTex=-1;
    // A solid on the height ceiling cannot protrude beyond the declared
    // total displacement. Select a covered grain cell on a measured positive
    // shoulder that leaves headroom for the crystal and its control hexagon.
    const auto& crystalProfile=snowflakeCrystals[0].macro;
    const auto crystalSeed=macro::appearanceSeed(crystalProfile.grain.seed,0);
    float bestShoulder=std::numeric_limits<float>::max();
    int shoulderX=0,shoulderY=0;
    for(int y=1;y<normalSide-1;++y)for(int x=1;x<normalSide-1;++x){
        const auto i=(size_t(y)*normalSide+x)*4;
        const float h=macro::decodeDerivedRelief(preview.rgba[i],preview.rgba[i+1],
            crystalProfile.maxDisplacementMetres);
        const float difference=std::abs(h-.3f*crystalProfile.maxDisplacementMetres);
        if(difference<bestShoulder){bestShoulder=difference;shoulderX=x;shoulderY=y;}
    }
    require(bestShoulder<.1f*crystalProfile.maxDisplacementMetres,"crystal substrate has measured headroom");
    const auto& grain=crystalProfile.grain;
    const int32_t su=int32_t((shoulderX+.5f)*chartMetres/(normalSide*grain.cellMetres));
    const int32_t sv=int32_t((shoulderY+.5f)*chartMetres/(normalSide*grain.cellMetres));
    const auto site=macro::analyticMaterialGrain(grain,crystalSeed,su,sv).site;
    const auto crystalCentre=cameraAt((float(su)+site.jitter.x)*grain.cellMetres-chartMetres*.5f,
        (float(sv)+site.jitter.y)*grain.cellMetres-chartMetres*.5f,.00055f);
    const auto crystalCamera=micronDepthCamera(crystalCentre,.00055f);
    const auto runCrystal=[&](const std::vector<Material>& mats,bool local,const char* label){
        return captureView(dev,renderer,prisma,*model,&mats,crystalCamera,96,96,17,local,local?4:0,label,folder);
    };
    const auto crystalBase=runCrystal(off,false,"crystal_base");
    const auto hexNative=runCrystal(hexStandalone,false,"crystal_hex_native");
    const auto flakeNative=runCrystal(flakeStandalone,false,"crystal_snowflake_native");
    require(hexNative.detailDraws[3]&&flakeNative.detailDraws[3],"actual crystal analytic draws");
    const auto hexRaised=nearerDepth(crystalBase,hexNative,"hexagonal crystal");
    const auto flakeRaised=nearerDepth(crystalBase,flakeNative,"branched snowflake");
    require(hexRaised>flakeRaised&&changedHdr(hexNative,flakeNative)>32,"branched shape exposes real gaps");
    size_t gaps=0;
    for(size_t pixel=0;pixel<crystalBase.pixels();++pixel){
        const float baseDepth=crystalBase.depthAt(pixel),h=hexNative.depthAt(pixel),f=flakeNative.depthAt(pixel);
        if(h<std::nextafter(baseDepth,0.f)&&f>=std::nextafter(baseDepth,0.f))++gaps;
    }
    require(gaps>32,"snowflake gaps expose base depth, not just a painted mask");
    equalCapture(hexNative,runCrystal(hexStandalone,false,"crystal_hex_repeat"),"hex crystal repeat");
    equalCapture(flakeNative,runCrystal(flakeStandalone,false,"crystal_snowflake_repeat"),"snowflake repeat");
    compareLocal(flakeNative,runCrystal(flakeStandalone,true,"crystal_snowflake_local"),"snowflake native/local",true);
    const auto crystalSubstrate=runCrystal(normal2,false,"crystal_substrate");
    const auto flakeComposite=runCrystal(snowflakeCrystals,false,"crystal_snowflake_anchored");
    require(flakeComposite.detailDraws[3]&&flakeComposite.depth!=crystalSubstrate.depth,"actual anchored snowflake geometry");
    compareLocal(flakeComposite,runCrystal(snowflakeCrystals,true,"crystal_snowflake_anchored_local"),"snowflake anchored/local",true);
    equalCapture(flakeComposite,runCrystal(snowflakeCrystals,false,"crystal_snowflake_anchored_repeat"),"anchored snowflake repeat");

    // Test a raking directional light independently of shadow maps.
    const auto savedLighting=renderer.lighting;
    renderer.lighting.sunDir=normalize(float3{.96f,0.f,.28f});
    renderer.lighting.sunIntensity=1.1f;
    auto micro=faceted;micro[0].macro.grain.microShadowStrength=.85f;
    auto microStandalone=facetedStandalone;microStandalone[0].macro.grain.microShadowStrength=.85f;
    const auto shadowCamera=micronDepthCamera(crystalCentre,.003f);
    const auto runShadow=[&](const std::vector<Material>& mats,bool local,uint32_t rate,const char* label){
        return captureView(dev,renderer,prisma,*model,&mats,shadowCamera,96,96,17,local,rate,label,folder);
    };
    const auto microReference=runShadow(faceted,false,0,"microshadow_composite_off");
    const auto microNative=runShadow(micro,false,0,"microshadow_composite_on");
    const auto microStats=compareMicroShadows(microReference,microNative);
    require(microStats.darkened>32,"visible composite grain-to-grain micro-shadows");
    const auto microStandaloneReference=runShadow(facetedStandalone,false,0,"microshadow_standalone_off");
    const auto microStandaloneNative=runShadow(microStandalone,false,0,"microshadow_standalone_on");
    const auto standaloneStats=compareMicroShadows(microStandaloneReference,microStandaloneNative);
    require(standaloneStats.darkened>32,"visible standalone grain-to-grain micro-shadows");
    equalCapture(microNative,runShadow(micro,false,0,"microshadow_repeat"),"deterministic micro-shadow repeat");
    compareLocal(microNative,runShadow(micro,true,4,"microshadow_local"),"microshadow local",true);
    compareLocal(microStandaloneNative,runShadow(microStandalone,true,4,"microshadow_standalone_local"),
        "microshadow standalone local",true);
    auto packedShadow=packed;packedShadow[0].macro.grain.microShadowStrength=.85f;
    const auto packedLightReference=runShadow(packed,false,0,"layout4_shadow_off");
    const auto packedLight=runShadow(packedShadow,false,0,"layout4_shadow_on");
    compareMicroShadows(packedLightReference,packedLight);
    compareLocal(packedLight,runShadow(packedShadow,true,4,"layout4_shadow_local"),"packed microshadow local",true);
    // Sample a reversible subpixel camera trajectory with actual native
    // material/shadow work. Keep exact frame identity on the return path;
    // record adjacent HDR differences without pretending they are flicker
    // (the visible surface actually moves).
    {
        constexpr unsigned poses=9;
        std::vector<Capture> frames;frames.reserve(poses);
        const float pixel=2.f*.003f/96.f;
        std::ofstream csv(folder/"grain-motion.csv",std::ios::trunc);
        require(bool(csv),"grain motion report");
        csv<<"pose,offset_pixels,hdr_changed_pixels,depth_nearer_pixels\n";
        const auto capture=[&](unsigned i,const char* suffix,const std::vector<Material>& mats){
            Camera moving=cam;moving.target.x+=pixel*.25f*float(i);
            const auto label=std::string("grain_motion_")+std::to_string(i)+"_"+suffix;
            return captureView(dev,renderer,prisma,*model,&mats,moving,96,96,17,false,0,label.c_str(),folder);
        };
        for(unsigned i=0;i<poses;++i){
            const auto baseFrame=capture(i,"base",off);
            auto actual=capture(i,"forward",packedShadow);
            const auto nearer=nearerDepth(baseFrame,actual,"grain motion");
            for(size_t p=0;p<actual.pixels();++p)for(unsigned ch=0;ch<4;++ch)
                require(std::isfinite(decodeHalf(actual.hdr.pixels.data()+p*8+ch*2)),"finite moving grain HDR");
            const auto changed=i?changedHdr(frames.back(),actual):0u;
            csv<<i<<','<<.25f*float(i)<<','<<changed<<','<<nearer<<'\n';
            frames.push_back(std::move(actual));
        }
        for(unsigned i=poses;i>0;--i)
            equalCapture(frames[i-1],capture(i-1,"return",packedShadow),"grain subpixel return identity");
        require(changedHdr(frames.front(),frames.back())>0,"actual moving grain frames");
        csv.flush();require(bool(csv),"complete grain motion report");
        std::puts("[macro-materials] PASS grain subpixel trajectory 9 poses and exact return");
    }
    // No direct sun means there must be no changed ambient, albedo, or
    // normal/geometry contribution from the micro-shadow switch.
    renderer.lighting.sunIntensity=0.f;
    equalCapture(runShadow(faceted,false,0,"microshadow_no_sun_off"),
        runShadow(micro,false,0,"microshadow_no_sun_on"),"micro-shadow leaves non-sun illumination unchanged");
    renderer.lighting=savedLighting;
    std::printf("[macro-materials] micro-shadow darkened composite=%zu standalone=%zu\n",
        microStats.darkened,standaloneStats.darkened);
    // Canonical PRISMA temporal ownership, with actual HDR resolve and
    // jittered projection. No new MACRO texture owner or synthetic velocity.
    {
        const auto savedSettings=prisma.settings();
        auto settings=savedSettings;
        settings.effects.push_back(defaultPrismaEffect(PrismaType::TemporalResolve));
        prisma.setSettings(settings);
        const auto setEnv=[](const char* key,const char* value){
#if defined(_WIN32)
            _putenv_s(key,value?value:"");
#else
            if(value)setenv(key,value,1);else unsetenv(key);
#endif
        };
        const char* oldT=std::getenv("AIVERSE_PRISMA_TEMPORAL");
        const bool hadT=oldT!=nullptr;const std::string savedT=oldT?oldT:"";
        const char* oldJ=std::getenv("AIVERSE_PRISMA_JITTER");
        const bool hadJ=oldJ!=nullptr;const std::string savedJ=oldJ?oldJ:"";
        setEnv("AIVERSE_PRISMA_TEMPORAL","1");setEnv("AIVERSE_PRISMA_JITTER","1");
        const char* oldR=std::getenv("AIVERSE_MACRO_TEMPORAL_RECEIVERS");
        const bool hadR=oldR!=nullptr;const std::string savedR=oldR?oldR:"";
        const char* oldMrt=std::getenv("AIVERSE_MACRO_TEMPORAL_MRT");
        const bool hadMrt=oldMrt!=nullptr;const std::string savedMrt=oldMrt?oldMrt:"";
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
        setEnv("AIVERSE_MACRO_TEMPORAL_RECEIVERS","0");
        constexpr uint64_t viewA=917,viewB=918,viewMixed=919;
        auto moved=mat4::identity();moved.at(0,3)=.0001f;
        const auto identity=mat4::identity();
        const auto temporal=[&](uint64_t id,const char* label,const std::vector<Material>& mats,
                                const Camera& camera,const mat4& world,bool reuse,bool reject,
                                bool rigid=false,bool secondOpaque=false){
            const auto c=captureView(dev,renderer,prisma,*model,&mats,camera,96,96,id,
                false,0,label,folder,false,true,world,true,secondOpaque);
            require(c.temporalResolved,"canonical native MACRO temporal resolve actually encoded");
            require(c.macroHistoryEligible==reuse&&c.macroHistoryRejected==reject&&
                    c.macroRigidMotionUsed==rigid,"MACRO canonical history / displaced motion admission");
        };
        auto pan=cam;pan.target.x+=.00002f;
        temporal(viewA,"temporal_a_seed",packed,cam,identity,false,false);
        temporal(viewA,"temporal_a_pan",packed,pan,identity,true,false);
        temporal(viewB,"temporal_b_seed",packed,cam,identity,false,false);
        temporal(viewA,"temporal_a_return",packed,cam,identity,true,false);
        temporal(viewA,"temporal_a_moving",packed,cam,moved,true,false,true);
        temporal(viewA,"temporal_a_rest",packed,cam,moved,true,false);
        auto rotated=moved*mat4::rotateY(.015f);
        temporal(viewA,"temporal_a_rotation",packed,cam,rotated,true,false,true);
        temporal(viewA,"temporal_a_rotation_return",packed,cam,moved,true,false,true);
        temporal(viewMixed,"temporal_mixed_seed",packed,cam,identity,false,false,false,true);
        temporal(viewMixed,"temporal_mixed_moving",packed,cam,moved,false,true,false,true);
        temporal(viewMixed,"temporal_mixed_rest",packed,cam,moved,true,false,false,true);
        auto changed=packed;changed[0].macro.grain.seed+=1;
        temporal(viewA,"temporal_a_material",changed,cam,moved,false,true);
        auto downgrade=changed;downgrade[0].macro.maxDetail=1;
        temporal(viewA,"temporal_a_tier",downgrade,cam,moved,false,true);
        temporal(viewA,"temporal_a_off",off,cam,moved,false,true);
        temporal(viewA,"temporal_a_off_repeat",off,cam,moved,false,false);
        temporal(viewB,"temporal_b_independent",packed,cam,identity,true,false);
        prisma.resetMotionHistory(viewB);
        temporal(viewB,"temporal_b_cut",packed,cam,identity,false,false);
        // Opt-in raw receiver production. Two half-screen charts use
        // different depths and identities; the second is an ordinary PBR
        // occluder. Verify FP32 owner words against actual native D32 bytes.
        setEnv("AIVERSE_MACRO_TEMPORAL_RECEIVERS","1");
        constexpr uint64_t receiverView=920;
        const auto left=mat4::translate({-.02f,0,0});
        const auto right=mat4::translate({.019f,0,-.002f});
        const auto receiverCam=cameraAt(0,0,.003f);
        const auto receiverCapture=[&](const char* label,const mat4& first,
                const mat4& other,const std::vector<Material>& firstMaterials,uint64_t id){
            return captureView(dev,renderer,prisma,*model,&firstMaterials,receiverCam,96,96,id,
                false,0,label,folder,false,true,first,true,true,&other,&off);
        };
        const auto verifyReceivers=[&](const Capture& c){
            require(c.receiverReplayEncoded!=c.receiverMrtEncoded&&c.receiversRequested&&c.receiverSources.size()==2&&
                macro::validTemporalReceiverTable(c.receiverSources),"complete current native receiver publication");
            const size_t stride=c.receiverMrtEncoded?8u:16u;
            require(c.receivers.success()&&c.receivers.format==(c.receiverMrtEncoded?
                    gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA32F)&&
                c.receivers.width==c.w&&c.receivers.height==c.h&&c.receivers.pixels.size()==stride*c.pixels(),
                "native raw/compact receiver bytes");
            size_t macroPixels=0,ordinaryPixels=0;
            for(size_t p=0;p<c.pixels();++p){
                float4 value{};
                const auto* bytes=c.receivers.pixels.data()+stride*p;
                if(c.receiverMrtEncoded){
                    const float4 packedMeta{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    require(macro::unpackTemporalReceiverHistory(packedMeta,value),"compact native MRT receiver decode");
                }else std::memcpy(&value,bytes,16);
                const auto* s=macro::decodeTemporalReceiver(value,c.depthAt(p),c.receiverSources);
                require(s!=nullptr,"receiver metadata agrees with actual covered depth");
                if(s->key.entity==913){require(s->mode>=2,"analytical receiver route");++macroPixels;}
                else {require(s->key.entity==914&&s->mode==0,"ordinary opaque receiver route");++ordinaryPixels;}
            }
            require(macroPixels>32&&ordinaryPixels>32,"both actual visible owners");
            std::printf("[macro-materials] receiver pixels macro=%zu ordinary=%zu extent=%dx%d\n",
                macroPixels,ordinaryPixels,c.w,c.h);
        };
        // Use an unjittered paired capture for the actual per-pixel HDR
        // rejection oracle, after the earlier jittered canonical fixtures.
        setEnv("AIVERSE_PRISMA_JITTER","0");
        const auto first=receiverCapture("receivers_first",left,right,packed,receiverView);
        verifyReceivers(first);
        require(first.receiverHistoryStored&&!first.receiverHistoryUsed&&first.receiverMatchedSources==0,
            "cold receiver history seeded");
        const auto movedLeft=mat4::translate({-.01977f,0,0});
        const auto movedRight=mat4::translate({.0188f,0,-.002f});
        const auto second=receiverCapture("receivers_moving",movedLeft,movedRight,packed,receiverView);
        verifyReceivers(second);
        require(second.receiverHistoryStored&&second.receiverHistoryUsed&&second.receiverMatchedSources==2&&
                !second.macroHistoryRejected&&!second.macroRigidMotionUsed,
            "independent mixed-scene receiver motion admitted");
        for(const auto& s:second.receiverSources)
            require(macro::matchPreviousTemporalReceiver(s,first.receiverSources)!=nullptr,
                "stable key and revision across independent rigid movement");
        auto edited=packed;edited[0].macro.grain.seed+=17;
        const auto third=receiverCapture("receivers_edited",movedLeft,movedRight,edited,receiverView);
        verifyReceivers(third);
        require(third.receiverHistoryStored&&third.receiverHistoryUsed&&third.receiverMatchedSources==1,
            "material edit rejects only changed source mapping");
        constexpr uint64_t coldView=921;
        const auto cold=receiverCapture("receivers_cold",movedLeft,movedRight,edited,coldView);
        require(cold.receiverHistoryStored&&!cold.receiverHistoryUsed,"independent cold camera");
        const auto verifyStored=[](const Capture& c){
            require(c.receiverHistory.success()&&c.receiverHistory.format==gfx::PixelFormat::RGBA16F&&
                c.receiverHistory.pixels.size()==8*c.pixels(),"actual lossless compact receiver history");
            require(c.receiverColor.success()&&c.receiverColor.format==gfx::PixelFormat::RGBA16F&&
                c.receiverColor.pixels.size()==8*c.pixels(),"actual canonical HDR history bytes");
        };
        verifyStored(first);verifyStored(second);verifyStored(third);verifyStored(cold);
        size_t rejectedPixels=0,validatedPixels=0;
        for(size_t p=0;p<third.pixels();++p){
            const auto* bytes=third.receiverHistory.pixels.data()+8*p;
            const float4 packedMeta{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            float4 meta{};
            if(!macro::unpackTemporalReceiverHistory(packedMeta,meta)){
                require(packedMeta.x==0.f&&packedMeta.y==0.f&&packedMeta.z==0.f&&packedMeta.w==0.f,
                    "invalid history uses explicit zero tag");
                continue;
            }
            // Not a tolerance comparison: FP32 native depth bits must survive
            // the actual GPU half render target and readback unchanged.
            require(std::bit_cast<uint32_t>(meta.x)==std::bit_cast<uint32_t>(third.depthAt(p)),
                "lossless D32 bits in packed history");
            const auto* owner=macro::decodeTemporalReceiver(meta,third.depthAt(p),third.receiverSources);
            require(owner!=nullptr,"valid compact history owner");
            ++validatedPixels;
            if(owner->key.entity==913){
                require(std::memcmp(third.receiverColor.pixels.data()+8*p,cold.receiverColor.pixels.data()+8*p,8)==0,
                    "changed receiver locally equals cold HDR history");
                ++rejectedPixels;
            }
        }
        require(validatedPixels>64&&rejectedPixels>32,"native verified owner/local rejection pixels");
        prisma.resetMotionHistory(receiverView);
        const auto cut=receiverCapture("receivers_cut",movedLeft,movedRight,edited,receiverView);
        require(cut.receiverHistoryStored&&!cut.receiverHistoryUsed,"receiver cut reseeds");
        prisma.retireView(coldView);
        constexpr uint64_t exclusiveView=922,quotaView=923;
        const auto isolated=[&](const char* label,const mat4& world){
            return captureView(dev,renderer,prisma,*model,&packed,cam,96,96,exclusiveView,
                false,0,label,folder,false,true,world,true,false);
        };
        const auto isolatedSeed=isolated("receivers_exclusive_seed",identity);
        const auto isolatedMove=isolated("receivers_exclusive_move",moved);
        require(isolatedSeed.temporalResolved&&isolatedMove.temporalResolved&&isolatedMove.macroRigidMotionUsed&&
            !isolatedSeed.receiversRequested&&!isolatedMove.receiversRequested&&
            !isolatedMove.receiverReplayEncoded&&!isolatedMove.receiverHistoryStored,
            "exclusive rigid fast path bypasses full-screen receiver replay");
        prisma.retireView(exclusiveView);
        // 256^2 native HDR ping-pong fits 1 MiB; extra 8 B/px receiver
        // history would exceed it. Reject before raw metadata production.
        prisma.setViewQualityPolicy(quotaView,{128,1});
        const auto quota=captureView(dev,renderer,prisma,*model,&packed,receiverCam,256,256,quotaView,
            false,0,"receivers_quota",folder,false,true,left,true,true,&right,&off);
        require(quota.temporalResolved&&!quota.receiversRequested&&!quota.receiverReplayEncoded&&
            !quota.receiverHistoryStored,"receiver quota rejects before opaque replay");
        prisma.retireView(quotaView);
        std::puts("[macro-materials] PASS compact receiver D32 bits, rigid replay bypass and quota preflight");
        // Same real scene, source poses and material states. Native MRT
        // must replace the original opaque direct draws, not replay them.
        constexpr uint64_t mrtView=924;
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
        const auto mrtSeed=receiverCapture("receivers_mrt_seed",left,right,packed,mrtView);
        const auto mrtMove=receiverCapture("receivers_mrt_move",movedLeft,movedRight,packed,mrtView);
        verifyReceivers(mrtSeed);verifyReceivers(mrtMove);
        require(mrtSeed.receiverMrtEncoded&&mrtMove.receiverMrtEncoded&&
                !mrtSeed.receiverReplayEncoded&&!mrtMove.receiverReplayEncoded&&
                mrtSeed.receiverHistoryStored&&!mrtSeed.receiverHistoryUsed&&
                mrtMove.receiverHistoryUsed&&mrtMove.receiverMatchedSources==2,
            "actual native MRT replaces replay and keeps receiver history");
        const auto seedParity=compareZoomReference(first,mrtSeed);
        const auto moveParity=compareZoomReference(second,mrtMove);
        verifyStored(mrtSeed);verifyStored(mrtMove);
        // MDI-enabled scenes still retain the proven receiver replay route.
        // Changing the current buffer format must not stale history.
        renderer.setModelMultiDrawEnabled(true);
        const auto replayFallback=receiverCapture("receivers_mrt_fallback",movedLeft,movedRight,packed,mrtView);
        renderer.setModelMultiDrawEnabled(false);
        verifyReceivers(replayFallback);
        require(replayFallback.receiverReplayEncoded&&!replayFallback.receiverMrtEncoded&&
                replayFallback.receiverHistoryUsed&&replayFallback.receiverMatchedSources==2,
            "unsupported native batching route retains replay/history");
        (void)compareZoomReference(second,replayFallback);
        std::printf("[macro-materials] native MRT parity hdrMax=%g depthUlps=%u\n",
            double(std::max(seedParity.hdrMax,moveParity.hdrMax)),std::max(seedParity.depthUlps,moveParity.depthUlps));
        prisma.retireView(mrtView);
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
        std::puts("[macro-materials] PASS native receiver MRT colour depth parity, mixed motion and replay fallback");
        // All logical screen tiers, at unchanged resolution/material. The
        // mode-0/1 retreat must not lose the native receiver source table.
        {
            constexpr uint64_t autoRawView=981,autoMrtView=982;
            const std::array<float,7> halfHeights{.24f,.10f,.04f,.012f,.04f,.10f,.24f};
            const std::array<uint8_t,7> expectedModes{0,1,3,4,3,1,0};
            std::vector<macro::TemporalReceiverSource> previous;
            std::array<Capture,4> approach{};
            const auto autoCapture=[&](size_t pose,bool native){
                setEnv("AIVERSE_MACRO_TEMPORAL_MRT",native?"1":"0");
                auto camera=receiverCam;camera.orthoHalfHeightOverride=halfHeights[pose];
                const std::string label="receivers_auto_"+std::to_string(pose)+(native?"_mrt":"_ordinary");
                return captureView(dev,renderer,prisma,*model,&automatic,camera,96,96,
                    native?autoMrtView:autoRawView,false,0,label.c_str(),folder,
                    true,false,left,true,true,&right,&off);
            };
            for(size_t pose=0;pose<halfHeights.size();++pose){
                const auto raw=autoCapture(pose,false);
                auto native=autoCapture(pose,true);
                const auto expected=expectedModes[pose];
                expectTier(raw,macro::logicalScreenDetail(expected),1);
                expectTier(native,macro::logicalScreenDetail(expected),1);
                (void)compareZoomReference(raw,native);
                require(native.receiverMrtEncoded&&!native.receiverReplayEncoded&&native.receiversRequested&&
                    native.receiverSources.size()==2&&macro::validCompactReceiverTable(native.receiverSources),
                    "actual auto native MRT source table at every tier");
                require(native.receivers.success()&&native.receivers.format==gfx::PixelFormat::RGBA16F&&
                    native.receivers.pixels.size()==8*native.pixels(),"auto compact metadata bytes");
                verifyStored(native);
                std::array<bool,2> visible{};
                for(size_t p=0;p<native.pixels();++p){
                    float4 rawMeta{};const auto* bytes=native.receivers.pixels.data()+8*p;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    if(native.depthAt(p)==1.f){
                        require(!macro::unpackTemporalReceiverHistory(encoded,rawMeta),"auto MRT background invalid");continue;
                    }
                    require(macro::unpackTemporalReceiverHistory(encoded,rawMeta),"auto MRT owner decode");
                    const auto* owner=macro::decodeTemporalReceiver(rawMeta,native.depthAt(p),native.receiverSources);
                    require(owner&&owner->historyEligible&&
                        ((owner->key.entity==913&&owner->mode==expected)||(owner->key.entity==914&&owner->mode==0)),
                        "auto mode and actual receiver depth");
                    visible[owner->key.entity==913?0:1]=true;
                }
                require(visible[0]&&visible[1],"both auto receivers visible");
                if(!previous.empty()){
                    for(const auto& source:native.receiverSources){
                        const auto* prior=macro::matchPreviousTemporalReceiver(source,previous);
                        require((prior!=nullptr)==(source.key.entity==914),
                            "tier transition rejects only changed source mapping");
                    }
                }
                previous=native.receiverSources;
                if(pose<4)approach[pose]=std::move(native);
                else (void)compareZoomReference(approach[6-pose],native);
            }
            prisma.retireView(autoRawView);prisma.retireView(autoMrtView);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            std::puts("[macro-materials] PASS automatic native MRT base colour height composite approach and retreat");
        }
        // Depth-based macro lens acceptance: actual near MACRO chart and
        // far high-frequency material on a separate rigid opaque Model.
        // Verify this optional pass never changes native HDR/D32 or the
        // canonical receiver history. The visible foreground stays sharp.
        {
            auto background=makeReliefScene();
            background->path="macro-focus-far-checker";
            background->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
            auto& image=background->images[0];
            image.name="macro-focus-checker.png";image.width=image.height=64;
            std::vector<uint8_t> checker(64u*64u*4u,255);
            for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
                const uint8_t v=((x/4+y/4)&1u)?235:20;
                const size_t p=(size_t(y)*64+x)*4;
                checker[p]=checker[p+1]=checker[p+2]=v;
            }
            image.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(checker));
            image.rgba.clear();
            auto& material=background->materials[0];
            material.macro={};material.macroDerivedHeightTex=-1;
            material.normalTex=-1;material.baseTex=0;material.baseColor={1,1,1,1};
            material.shading=ShadingModel::Unlit;material.vertexColors=false;
            require(uploadModel(dev,*background),"actual far checker model");
            ModelDraw farDraw;farDraw.model=background.get();farDraw.world=mat4::translate({0,0,-.08f});
            farDraw.persistentId=914;farDraw.primitiveMaterialFilter=0;
            const std::array<ModelDraw,1> extras{farDraw};
            const auto camera=cameraAt(0,0,.018f);
            const auto nearWorld=mat4::translate({-.016f,0,0});
            // Compare display bytes with identical sub-LSB output dither. The
            // static, zero-strength film grain keeps the composite seed fixed.
            const auto priorDither=prisma.settings();
            auto fixedDither=priorDither;
            fixedDither.effects.push_back(parsePrismaEffect(Json::parse(
                R"({"type":"grain","intensity":0,"animated":false})"),true));
            prisma.setSettings(fixedDither);
            Prisma::MacroFocusSettings enabledFocus;
            enabledFocus.minSharpRangeMetres=.002f;enabledFocus.sharpRangeFraction=.10f;
            enabledFocus.maxBlurPixels=18.f;
            auto disabledFocus=enabledFocus;disabledFocus.enabled=false;
            const std::array<const std::vector<Material>*,4> materials{&off,&macro1,&normal2,&macro3};
            float lastRadius=0.f;
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
            for(unsigned tier=0;tier<4;++tier){
                const uint64_t rawView=1000+tier*2,blurView=rawView+1;
                prisma.setViewMacroFocus(rawView,disabledFocus);
                prisma.setViewMacroFocus(blurView,enabledFocus);
                const std::string label="macro_focus_tier"+std::to_string(tier);
                const auto run=[&](uint64_t id,const char* suffix){
                    return captureView(dev,renderer,prisma,*model,materials[tier],camera,96,96,id,
                        false,0,(label+suffix).c_str(),folder,false,true,nearWorld,true,false,
                        nullptr,nullptr,extras,0);
                };
                const auto raw=run(rawView,"_sharp");
                const auto focused=run(blurView,"_blur");
                require(!raw.macroFocusEncoded&&focused.macroFocusEncoded==(tier!=0),
                    "macro focus opt-in and actual detail gate");
                require(raw.depth==focused.depth&&raw.hdr.pixels==focused.hdr.pixels,
                    "post-only lens cannot change native scene colour or D32");
                if(tier!=0){
                    require(focused.macroFocusAutoDepth&&focused.macroFocusTier==tier&&
                        focused.macroFocusRadius>lastRadius,"stronger far blur at higher MACRO tier");
                    lastRadius=focused.macroFocusRadius;
                }
                if(raw.receiverHistoryStored||focused.receiverHistoryStored){
                    require(raw.receiverHistoryStored&&focused.receiverHistoryStored&&
                        raw.receiverColor.pixels==focused.receiverColor.pixels&&
                        raw.receiverHistory.pixels==focused.receiverHistory.pixels,
                        "macro focus never contaminates canonical colour or receiver history");
                }
                uint64_t rawEdges=0,blurEdges=0;size_t changed=0,sharp=0;
                for(int y=12;y<84;++y)for(int x=8;x<88;++x){
                    const size_t p=size_t(y)*96+x;
                    if(x<32){
                        require(std::memcmp(raw.display.pixels.data()+4*p,focused.display.pixels.data()+4*p,4)==0,
                            "foreground macro surface exactly sharp");++sharp;
                    }else if(x>=66){
                        changed+=std::memcmp(raw.display.pixels.data()+4*p,focused.display.pixels.data()+4*p,4)!=0;
                        if(x>66){
                            rawEdges+=unsigned(std::abs(int(raw.display.pixels[4*p])-int(raw.display.pixels[4*(p-1)])));
                            blurEdges+=unsigned(std::abs(int(focused.display.pixels[4*p])-int(focused.display.pixels[4*(p-1)])));
                        }
                    }
                }
                require(sharp>100&&rawEdges>0,"visible sharp foreground and far checker contrast");
                if(tier==0)require(changed==0,"Base has no far blur");
                else require(changed>32&&blurEdges<rawEdges,"actual far checker softens");
                prisma.retireView(rawView);prisma.retireView(blurView);
            }
            // Exercise the new disk kernel with matched native HDR/D32,
            // using fixed metric focus so meter variation is not a factor.
            {
                auto optics=enabledFocus;
                optics.focusDistanceMetres=1.f;optics.autofocus=false;
                const auto runBokeh=[&](uint64_t id,Prisma::MacroFocusSettings policy,const char* name,
                        std::span<const ModelDraw> draws){
                    prisma.setViewMacroFocus(id,policy);
                    auto result=captureView(dev,renderer,prisma,*model,&macro3,camera,96,96,id,
                        false,0,name,folder,false,true,nearWorld,false,false,nullptr,nullptr,draws,0);
                    prisma.retireView(id);return result;
                };
                auto legacyPolicy=optics;legacyPolicy.bokehMode=macro::MacroBokehMode::LegacyRings;
                auto diskPolicy=optics;diskPolicy.bokehMode=macro::MacroBokehMode::UniformDisk;
                optics.bokehMode=macro::MacroBokehMode::AdaptiveDisk;
                const auto raw=runBokeh(1013,disabledFocus,"macro_bokeh_sharp",extras);
                const auto legacy=runBokeh(1014,legacyPolicy,"macro_bokeh_legacy_rings",extras);
                const auto disk=runBokeh(1015,diskPolicy,"macro_bokeh_uniform_disk",extras);
                const auto adaptive=runBokeh(1016,optics,"macro_bokeh_adaptive_disk",extras);
                const auto repeat=runBokeh(1017,optics,"macro_bokeh_adaptive_repeat",extras);
                require(legacy.macroFocusBokehMode==0&&legacy.macroFocusBokehTapLimit==24&&
                    disk.macroFocusBokehMode==1&&disk.macroFocusBokehTapLimit==24&&
                    adaptive.macroFocusBokehMode==2&&adaptive.macroFocusBokehTapLimit==48,
                    "actual encoded legacy uniform and adaptive bokeh modes");
                require(adaptive.macroFocusRadius>16.f,"actual requested large blur reference");
                require(adaptive.display.pixels==repeat.display.pixels&&adaptive.hdr.pixels==repeat.hdr.pixels&&
                    adaptive.depth==repeat.depth,"frame-independent deterministic bokeh");
                uint64_t rawEdges=0,diskEdges=0,adaptiveEdges=0;size_t changed=0;
                for(const auto* focused:{&legacy,&disk,&adaptive}){
                    require(focused->macroFocusEncoded&&!focused->macroFocusMeterEncoded&&
                        raw.hdr.pixels==focused->hdr.pixels&&raw.depth==focused->depth,
                        "bokeh is post-only with explicit fixed focus");
                }
                for(int y=12;y<84;++y)for(int x=8;x<88;++x){
                    const size_t p=size_t(y)*96+x;
                    if(x<32){
                        for(const auto* focused:{&legacy,&disk,&adaptive})
                            require(std::memcmp(raw.display.pixels.data()+4*p,focused->display.pixels.data()+4*p,4)==0,
                                "all bokeh modes preserve sharp foreground exactly");
                    }else if(x>=66){
                        changed+=std::memcmp(disk.display.pixels.data()+4*p,adaptive.display.pixels.data()+4*p,4)!=0;
                        if(x>66){
                            rawEdges+=unsigned(std::abs(int(raw.display.pixels[4*p])-int(raw.display.pixels[4*(p-1)])));
                            diskEdges+=unsigned(std::abs(int(disk.display.pixels[4*p])-int(disk.display.pixels[4*(p-1)])));
                            adaptiveEdges+=unsigned(std::abs(int(adaptive.display.pixels[4*p])-int(adaptive.display.pixels[4*(p-1)])));
                        }
                    }
                }
                require(rawEdges>0&&diskEdges<rawEdges&&adaptiveEdges<rawEdges&&changed>32,
                    "both disks soften real checker and extra samples change large-radius output");
                // Actual isolated bright patch on the far opaque chart.
                auto highlight=makeReliefScene();
                highlight->path="macro-focus-far-highlight";
                highlight->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
                auto& im=highlight->images[0];im.name="macro-focus-highlight.png";im.width=im.height=64;
                std::vector<uint8_t> pixels(64u*64u*4u,255);
                for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
                    const uint8_t v=(x>=47&&x<51&&y>=30&&y<34)?255:0;
                    const size_t i=(size_t(y)*64+x)*4;
                    pixels[i]=pixels[i+1]=pixels[i+2]=v;
                }
                im.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(pixels));im.rgba.clear();
                auto& hm=highlight->materials[0];
                hm.macro={};hm.macroDerivedHeightTex=-1;hm.normalTex=-1;hm.baseTex=0;hm.baseColor={1,1,1,1};
                hm.shading=ShadingModel::Unlit;hm.vertexColors=false;
                require(uploadModel(dev,*highlight),"real far isolated highlight model");
                ModelDraw highlightDraw=farDraw;highlightDraw.model=highlight.get();
                const std::array<ModelDraw,1> highlightExtras{highlightDraw};
                const auto bright=runBokeh(1018,disabledFocus,"macro_bokeh_highlight_sharp",highlightExtras);
                const auto halo=runBokeh(1019,optics,"macro_bokeh_highlight_disk",highlightExtras);
                require(halo.macroFocusEncoded&&halo.macroFocusBokehMode==2&&bright.hdr.pixels==halo.hdr.pixels&&
                    bright.depth==halo.depth,"highlight gather preserves native inputs");
                unsigned rawPeak=0,blurPeak=0;size_t spread=0;
                for(int y=12;y<84;++y)for(int x=8;x<96;++x){
                    const size_t p=size_t(y)*96+x;
                    if(x<32){
                        require(std::memcmp(bright.display.pixels.data()+4*p,halo.display.pixels.data()+4*p,4)==0,
                            "bright far aperture cannot change near grains");
                    }else if(x>=66){
                        const unsigned a=bright.display.pixels[4*p],b=halo.display.pixels[4*p];
                        rawPeak=std::max(rawPeak,a);blurPeak=std::max(blurPeak,b);spread+=b>a+3u;
                    }
                }
                require(rawPeak>0&&blurPeak<rawPeak&&spread>12,"actual far highlight spreads into neighbouring dark pixels");
                require(dev.waitForResourceIdle(),"macro bokeh highlight resource lifetime");
                releaseModel(dev,*highlight);
                std::puts("[macro-materials] PASS PRISMA macro bokeh adaptive disk checker highlight and sharp foreground");
                auto economyPolicy=optics;economyPolicy.bokehBudget=macro::MacroBokehBudget::Economy;
                auto maxPolicy=optics;maxPolicy.bokehBudget=macro::MacroBokehBudget::MaximumQuality;
                const auto economy=runBokeh(1020,economyPolicy,"macro_bokeh_budget_economy",extras);
                const auto maxQuality=runBokeh(1021,maxPolicy,"macro_bokeh_budget_maximum",extras);
                require(economy.macroFocusEncoded&&economy.macroFocusBokehTapLimit==12&&economy.macroFocusBokehCompact&&
                    economy.macroFocusBokehBudget==2&&maxQuality.macroFocusEncoded&&maxQuality.macroFocusBokehTapLimit==48&&
                    !maxQuality.macroFocusBokehCompact&&maxQuality.macroFocusBokehBudget==1,
                    "actual encoded economy and maximum quality aperture budgets");
                require(economy.hdr.pixels==raw.hdr.pixels&&economy.depth==raw.depth&&
                    maxQuality.hdr.pixels==raw.hdr.pixels&&maxQuality.depth==raw.depth,
                    "aperture budget cannot change scene HDR or depth");
                size_t different=0;uint64_t economyEdges=0;
                for(int y=12;y<84;++y)for(int x=8;x<88;++x){
                    const size_t p=size_t(y)*96+x;
                    if(x<32){
                        require(std::memcmp(raw.display.pixels.data()+4*p,economy.display.pixels.data()+4*p,4)==0&&
                            std::memcmp(raw.display.pixels.data()+4*p,maxQuality.display.pixels.data()+4*p,4)==0,
                            "both budgets preserve sharp foreground");
                    }else if(x>=66){
                        different+=std::memcmp(economy.display.pixels.data()+4*p,maxQuality.display.pixels.data()+4*p,4)!=0;
                        if(x>66)economyEdges+=unsigned(std::abs(int(economy.display.pixels[4*p])-int(economy.display.pixels[4*(p-1)])));
                    }
                }
                require(different>32&&economyEdges<rawEdges,"bounded economy gather still defocuses the far checker");
                // Expensive native-resolution review is explicit. It uses
                // real renderer/PRISMA output, not fake dimensions or CPU timing.
                if(const char* review=std::getenv("AIVERSE_MACRO_BOKEH_BUDGET_REVIEW");review&&std::strcmp(review,"1")==0){
                    for(int scale:{1,2}){
                        const int width=1920*scale,height=1080*scale;
                        const uint64_t id=1022+uint64_t(scale);
                        const auto reviewCamera=cameraAt(0,0,.010f);
                        prisma.setViewMacroFocus(id,optics);
                        const auto frame=captureView(dev,renderer,prisma,*model,&macro3,reviewCamera,width,height,id,
                            false,0,scale==1?"macro_bokeh_budget_fhd":"macro_bokeh_budget_4k",folder,
                            false,true,nearWorld,false,false,nullptr,nullptr,extras,0);
                        require(frame.macroFocusEncoded&&frame.macroFocusBokehCompact&&
                            frame.macroFocusBokehTapLimit==(scale==1?48:24),"actual FHD/4K admitted aperture limit");
                        std::printf("[macro-materials] PASS macro bokeh native budget extent=%dx%d taps=%u\n",width,height,unsigned(frame.macroFocusBokehTapLimit));
                        prisma.retireView(id);
                    }
                }
                std::puts("[macro-materials] PASS PRISMA macro bokeh economy and maximum native budget");
                // Inject deterministic timing values through the actual host
                // scoped timing API, with real completed fence stamps. This
                // proves policy integration, NOT measured GPU milliseconds.
                constexpr uint64_t gv=1025,iv=1026;
                auto governed=optics;governed.bokehTargetGpuMs=16.f;
                const auto govFrame=[&](uint64_t id,Prisma::MacroFocusSettings policy,double injected,
                        const char* label,uint8_t cap,bool timingUsed){
                    prisma.setViewMacroFocus(id,policy);
                    if(injected>0.){
                        require(dev.gpuCompletedFence()!=0,"actual completed fence for injected timing");
                        prisma.acceptViewGpuTiming(id,injected);
                    }
                    const auto c=captureView(dev,renderer,prisma,*model,&macro3,camera,96,96,id,
                        false,0,label,folder,false,true,nearWorld,false,false,nullptr,nullptr,extras,0);
                    require(c.macroFocusEncoded&&c.macroFocusBokehCeiling==48&&
                        c.macroFocusBokehTapLimit==cap&&c.macroFocusBokehTimingUsed==timingUsed&&
                        c.macroFocusBokehTimingLimited==(cap<48),"actual renderer bokeh governor cap");
                    require(c.macroFocusBokehGpuMs==(timingUsed?injected:0.),"only newly consumed scoped timing reported");
                    require(c.hdr.pixels==raw.hdr.pixels&&c.depth==raw.depth,"governor must preserve native HDR/D32");
                    return c;
                };
                require(govFrame(gv,governed,30.,"macro_bokeh_governor_seed",48,false).macroFocusBokehTimingAdaptive,
                    "cold automatic governor baselines prior timing");
                govFrame(gv,governed,30.,"macro_bokeh_governor_slow1",48,true);
                govFrame(gv,governed,0.,"macro_bokeh_governor_duplicate",48,false);
                govFrame(gv,governed,30.,"macro_bokeh_governor_slow2",48,true);
                govFrame(gv,governed,30.,"macro_bokeh_governor_slow3",24,true);
                govFrame(iv,governed,0.,"macro_bokeh_governor_independent",48,false);
                govFrame(gv,governed,8.,"macro_bokeh_governor_cooldown",24,true);
                require(!govFrame(gv,maxPolicy,30.,"macro_bokeh_governor_override",48,false).macroFocusBokehTimingAdaptive,
                    "MaximumQuality bypasses timing pressure");
                govFrame(gv,governed,30.,"macro_bokeh_governor_resume",48,false);
                prisma.resetMotionHistory(gv);
                govFrame(gv,governed,30.,"macro_bokeh_governor_cut",48,false);
                prisma.retireView(gv);prisma.retireView(iv);
                std::puts("[macro-materials] PASS PRISMA macro bokeh scoped timing injection hysteresis and view isolation");
            }
            // Read actual GPU focus between metric planes, not only host counters.
            if(dev.supports(gfx::PixelFormat::RGBA32F)){
                constexpr uint64_t av=1009,bv=1010;
                auto smooth=enabledFocus;smooth.responseSeconds=2.f;
                prisma.setViewMacroFocus(av,smooth);prisma.setViewMacroFocus(bv,smooth);
                const auto runFocus=[&](uint64_t id,float z,const char* name){
                    return captureView(dev,renderer,prisma,*model,&macro3,camera,96,96,id,
                        false,0,name,folder,false,true,mat4::translate({0,0,z}),false,false,
                        nullptr,nullptr,extras,0);
                };
                const auto state=[](const Capture& c){
                    std::array<float,4> v{};
                    require(c.macroFocusEncoded&&c.macroFocusMeterEncoded&&c.macroFocusRead.success()&&
                        c.macroFocusRead.width==1&&c.macroFocusRead.height==1&&
                        c.macroFocusRead.format==gfx::PixelFormat::RGBA32F&&c.macroFocusRead.pixels.size()==16,
                        "actual full precision focus meter bytes");
                    std::memcpy(v.data(),c.macroFocusRead.pixels.data(),16);
                    require(std::isfinite(v[0])&&std::isfinite(v[1])&&v[2]>0.f&&v[2]<=18.f&&v[3]>.5f,"valid focus state");
                    return v;
                };
                const auto a=runFocus(av,0,"macro_focus_adapt_seed");const auto sa=state(a);
                const auto b=runFocus(bv,-.035f,"macro_focus_adapt_other_view");const auto sb=state(b);
                require(!a.macroFocusHistoryUsed&&!b.macroFocusHistoryUsed&&sa[0]==sa[1]&&sb[0]==sb[1]&&
                    std::abs(sa[1]-sb[1])>.01f,"cold metric focus and independent views");
                const auto moved=runFocus(av,-.035f,"macro_focus_adapt_moved");const auto sm=state(moved);
                require(moved.macroFocusHistoryUsed&&std::abs(sm[1]-sb[1])<.002f&&
                    std::abs(sm[0]-sa[0])<std::abs(sm[1]-sa[0])&&std::abs(sm[0]-sm[1])>.005f,
                    "actual GPU focus adapts instead of jumping to the new plane");
                prisma.resetMotionHistory(av);
                const auto cut=runFocus(av,-.035f,"macro_focus_adapt_cut");const auto sc=state(cut);
                require(!cut.macroFocusHistoryUsed&&sc[0]==sc[1],"camera cut seeds current focus");
                prisma.setViewMacroFocus(av,disabledFocus);
                const auto skipped=runFocus(av,0,"macro_focus_adapt_disabled");
                require(!skipped.macroFocusEncoded&&!prisma.macroFocusHistoryForDiagnostics(av).valid(),"disabled autofocus cannot publish stale state");
                prisma.setViewMacroFocus(av,smooth);
                const auto resumed=runFocus(av,0,"macro_focus_adapt_resume");const auto sr=state(resumed);
                require(!resumed.macroFocusHistoryUsed&&sr[0]==sr[1],"resumed focus cold seeds");
                prisma.retireView(av);prisma.retireView(bv);
                require(!prisma.macroFocusHistoryForDiagnostics(av).valid()&&!prisma.macroFocusHistoryForDiagnostics(bv).valid(),"focus view retirement");
                std::puts("[macro-materials] PASS PRISMA macro autofocus GPU adaptation, cut and view isolation");
                // Actual edge of the near quad crosses the nine-probe spot
                // but misses the centre pixel. The ordinary far checker fills it.
                constexpr uint64_t edgeView=1011,centerView=1012;
                auto spot=smooth;spot.autofocusSpotPixels=3.f;
                auto centerOnly=spot;centerOnly.autofocusSpotPixels=0.f;
                prisma.setViewMacroFocus(edgeView,spot);
                prisma.setViewMacroFocus(centerView,centerOnly);
                const auto edgeCapture=[&](uint64_t id,const char* name){
                    return captureView(dev,renderer,prisma,*model,&macro3,camera,96,96,id,
                        false,0,name,folder,false,true,mat4::translate({-.02075f,0,0}),false,false,
                        nullptr,nullptr,extras,0);
                };
                const auto edge=edgeCapture(edgeView,"macro_focus_spot_edge");
                const auto single=edgeCapture(centerView,"macro_focus_spot_center");
                const auto se=state(edge),ss=state(single);
                require(edge.macroFocusSpotPixels==3.f&&single.macroFocusSpotPixels==0.f&&
                    !edge.macroFocusHistoryUsed&&!single.macroFocusHistoryUsed,
                    "actual spot and centre-only meter modes");
                require(edge.depth==single.depth&&edge.hdr.pixels==single.hdr.pixels,
                    "spot policy cannot change native scene colour or D32");
                // Orthographic native D32 is monotonic. Verify the scene
                // actually has a far centre and >=2 near support pixels.
                std::array<float,9> rawProbes{};
                for(int i=0;i<9;++i){
                    const int x=48+(i%3-1)*3,y=48+(i/3-1)*3;
                    rawProbes[size_t(i)]=edge.depthAt(size_t(y)*96+x);
                }
                require(macro::macroFocusSpotDepth(rawProbes)<rawProbes[4]&&se[1]<ss[1]-.05f,
                    "near supported edge wins over actual far centre");
                prisma.setViewMacroFocus(edgeView,centerOnly);
                const auto changed=edgeCapture(edgeView,"macro_focus_spot_changed");
                const auto sk=state(changed);
                require(!changed.macroFocusHistoryUsed&&changed.macroFocusSpotPixels==0.f&&
                    sk[0]==sk[1]&&std::abs(sk[1]-ss[1])<.002f,"spot policy change cold seeds");
                prisma.retireView(edgeView);prisma.retireView(centerView);
                std::puts("[macro-materials] PASS PRISMA macro autofocus nine-probe edge support and policy reset");
            }else{
                std::puts("[macro-materials] PRISMA macro autofocus RGBA32F unsupported; stateless fallback");
            }
            // Existing authored camera lens takes priority over the
            // automatic lens even when a view explicitly requests it.
            constexpr uint64_t lensView=1008;
            prisma.setViewMacroFocus(lensView,enabledFocus);
            auto lensSettings=prisma.settings();
            lensSettings.effects.push_back(defaultPrismaEffect(PrismaType::TiltShift));
            prisma.setSettings(lensSettings);
            const auto lens=captureView(dev,renderer,prisma,*model,&macro3,camera,96,96,lensView,
                false,0,"macro_focus_authored_lens_priority",folder,false,true,nearWorld,true,false,
                nullptr,nullptr,extras,0);
            require(!lens.macroFocusEncoded,"authored tilt-shift wins over macro focus");
            prisma.retireView(lensView);prisma.setSettings(priorDither);
            require(dev.waitForResourceIdle(),"macro lens fixture resource lifetime");
            releaseModel(dev,*background);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            std::puts("[macro-materials] PASS PRISMA macro focus tier blur sharp foreground and clean temporal history");
        }
        // Both models now share the same primitive/material and must
        // actually use one CPU-instanced batch. Compare against native
        // ordinary instancing + raw replay, including per-pixel stable
        // entity identity (not the transient compact owner word).
        constexpr uint64_t batchReplayView=925,batchMrtView=926;
        renderer.setModelInstancingEnabled(true);
        const auto batchCapture=[&](const char* label,const mat4& a,const mat4& b,uint64_t id){
            return captureView(dev,renderer,prisma,*model,&packed,receiverCam,96,96,id,
                false,0,label,folder,false,true,a,true,true,&b,&packed);
        };
        const auto rawBatchSeed=batchCapture("receivers_batch_raw_seed",left,right,batchReplayView);
        const auto rawBatchMove=batchCapture("receivers_batch_raw_move",movedLeft,movedRight,batchReplayView);
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
        const auto mrtBatchSeed=batchCapture("receivers_batch_mrt_seed",left,right,batchMrtView);
        const auto mrtBatchMove=batchCapture("receivers_batch_mrt_move",movedLeft,movedRight,batchMrtView);
        const auto compareBatch=[&](const Capture& raw,const Capture& actual){
            require(raw.receiverReplayEncoded&&!raw.receiverMrtEncoded&&actual.receiverMrtEncoded&&
                !actual.receiverReplayEncoded&&raw.receiversRequested&&actual.receiversRequested,
                "native instanced MRT replaces raw replay");
            require(raw.instancedDraws>0&&raw.drawnInstances>=2&&
                actual.instancedDraws==raw.instancedDraws&&actual.drawnInstances==raw.drawnInstances,
                "native MRT preserves actual CPU instance batching");
            require(raw.receiverSources.size()==2&&actual.receiverSources.size()==2&&
                macro::validCompactReceiverTable(raw.receiverSources)&&
                macro::validCompactReceiverTable(actual.receiverSources),
                "complete independent instance source tables");
            require(raw.receivers.success()&&raw.receivers.format==gfx::PixelFormat::RGBA32F&&
                raw.receivers.pixels.size()==16*raw.pixels()&&actual.receivers.success()&&
                actual.receivers.format==gfx::PixelFormat::RGBA16F&&actual.receivers.pixels.size()==8*actual.pixels(),
                "raw and compact instance receiver images");
            (void)compareZoomReference(raw,actual);
            size_t ownerA=0,ownerB=0;
            for(size_t p=0;p<actual.pixels();++p){
                float4 a{},b{};
                std::memcpy(&a,raw.receivers.pixels.data()+16*p,16);
                const auto* bytes=actual.receivers.pixels.data()+8*p;
                const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                if(actual.depthAt(p)==1.f){
                    require(!macro::unpackTemporalReceiverHistory(encoded,b)&&
                        !macro::decodeTemporalReceiver(a,raw.depthAt(p),raw.receiverSources),
                        "instance receiver background invalid");
                    continue;
                }
                require(macro::unpackTemporalReceiverHistory(encoded,b),"instance metadata compact decode");
                const auto* expected=macro::decodeTemporalReceiver(a,raw.depthAt(p),raw.receiverSources);
                const auto* observed=macro::decodeTemporalReceiver(b,actual.depthAt(p),actual.receiverSources);
                require(expected&&observed&&expected->key==observed->key&&expected->revision==observed->revision&&
                    observed->mode>=2&&expected->mode==observed->mode,"per-pixel instance owner and native depth parity");
                if(observed->key.entity==913)++ownerA;
                else {require(observed->key.entity==914,"second persistent instance owner");++ownerB;}
            }
            require(ownerA>32&&ownerB>32,"both independently visible instanced owners");
        };
        compareBatch(rawBatchSeed,mrtBatchSeed);compareBatch(rawBatchMove,mrtBatchMove);
        verifyStored(mrtBatchSeed);verifyStored(mrtBatchMove);
        require(mrtBatchSeed.receiverHistoryStored&&!mrtBatchSeed.receiverHistoryUsed&&
            mrtBatchMove.receiverHistoryUsed&&mrtBatchMove.receiverMatchedSources==2,
            "independent rigid instance motion uses both stable mappings");
        prisma.retireView(batchReplayView);prisma.retireView(batchMrtView);
        renderer.setModelInstancingEnabled(false);
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
        std::puts("[macro-materials] PASS native instanced receiver MRT batch parity and independent owner motion");
        // Pooled Metal explicitly enables CPU MDI in CTest. Vulkan tests
        // exercise it when the real backend advertises the capability.
        if(dev.supportsMultiDrawIndirect()){
            auto mdi=makeReliefScene();
            mdi->path="macro-native-mdi-16-charts";
            mdi->materials[0].macro.mode=macro::MaterialMode::Granular;
            mdi->materials[0].macro.maxDetail=3;
            mdi->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
            mdi->vertices.clear();mdi->indices.clear();mdi->meshes[0].primitives.clear();
            // Sixteen different primitive runs; two independently moving
            // instances per run exercise nonzero firstInstance and ordinals.
            for(unsigned q=0;q<16;++q){
                const float x=-.02f+.0025f*float(q);
                macro_fixture::addQuad(*mdi,mdi->meshes[0],x,x+.0025f,-.005f,.005f,0,0);
            }
            mdi->materials[0].macro.tileMetresU=.0025f;
            mdi->materials[0].macro.tileMetresV=.01f;
            require(macro::validMaterialProfile(mdi->materials[0].macro),"metric MDI strip material");
            mdi->finalize();
            const auto mdiPixels=mdi->images[0].sharedRgba;
            require(bool(mdiPixels)&&uploadModel(dev,*mdi)&&mdi->meshes[0].primitives.size()==16,
                "actual 16 MDI primitive runs");
            const auto savedLimit=renderer.instanceLimit();
            renderer.setInstanceLimit(32);
            require(renderer.instanceLimit()>=32,"32 native instance slots");
            renderer.setModelInstancingEnabled(true);renderer.setModelMultiDrawEnabled(true);
            const auto oldAdaptive=renderer.cpuMdiAdaptiveMode();
            renderer.setCpuMdiAdaptiveMode(Renderer3D::CpuMdiPolicyMode::Forbid);
            const auto a=mat4::translate({0,-.006f,0}),b=mat4::translate({0,.006f,0});
            const auto aMoved=mat4::translate({.0001f,-.006f,0}),bMoved=mat4::translate({-.0001f,.006f,0});
            constexpr uint64_t rawMdiView=927,mrtMdiView=928;
            const auto mdiCapture=[&](const char* label,const mat4& aWorld,const mat4& bWorld,uint64_t id){
                return captureView(dev,renderer,prisma,*mdi,nullptr,cameraAt(0,0,.024f),96,96,id,
                    false,0,label,folder,false,false,aWorld,true,true,&bWorld,nullptr,{},0);
            };
            const auto rawMdiSeed=mdiCapture("receivers_mdi_raw_seed",a,b,rawMdiView);
            const auto rawMdiMove=mdiCapture("receivers_mdi_raw_move",aMoved,bMoved,rawMdiView);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
            const auto mrtMdiSeed=mdiCapture("receivers_mdi_mrt_seed",a,b,mrtMdiView);
            const auto mrtMdiMove=mdiCapture("receivers_mdi_mrt_move",aMoved,bMoved,mrtMdiView);
            const auto compareMdi=[&](const Capture& raw,const Capture& actual){
                require(raw.receiverReplayEncoded&&!raw.receiverMrtEncoded&&actual.receiverMrtEncoded&&
                    !actual.receiverReplayEncoded,"actual indirect native MRT, not expanded replay");
                require(raw.multiDrawSubmissions==1&&raw.indirectCommands==16&&raw.instancedDraws==16&&
                    raw.drawnInstances==32&&actual.multiDrawSubmissions==raw.multiDrawSubmissions&&
                    actual.indirectCommands==raw.indirectCommands&&actual.instancedDraws==raw.instancedDraws&&
                    actual.drawnInstances==raw.drawnInstances,"exact 16 indirect runs, 32 instances, one submission");
                require(raw.receiverSources.size()==32&&actual.receiverSources.size()==32&&
                    macro::validCompactReceiverTable(raw.receiverSources)&&macro::validCompactReceiverTable(actual.receiverSources),
                    "all 32 source identities");
                require(raw.receivers.success()&&raw.receivers.format==gfx::PixelFormat::RGBA32F&&
                    raw.receivers.pixels.size()==16*raw.pixels()&&actual.receivers.success()&&
                    actual.receivers.format==gfx::PixelFormat::RGBA16F&&actual.receivers.pixels.size()==8*actual.pixels(),
                    "raw and compact MDI bytes");
                (void)compareZoomReference(raw,actual);
                std::array<bool,32> visible{};
                for(size_t p=0;p<actual.pixels();++p){
                    float4 rawPixel{},compact{};
                    std::memcpy(&rawPixel,raw.receivers.pixels.data()+16*p,16);
                    const auto* bytes=actual.receivers.pixels.data()+8*p;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    if(actual.depthAt(p)==1.f){
                        require(!macro::unpackTemporalReceiverHistory(encoded,compact),"MDI background invalid");
                        continue;
                    }
                    require(macro::unpackTemporalReceiverHistory(encoded,compact),"MDI compact decode");
                    const auto* expected=macro::decodeTemporalReceiver(rawPixel,raw.depthAt(p),raw.receiverSources);
                    const auto* observed=macro::decodeTemporalReceiver(compact,actual.depthAt(p),actual.receiverSources);
                    require(expected&&observed&&expected->key==observed->key&&expected->revision==observed->revision&&
                        observed->mode==2&&expected->mode==2,"per-pixel firstInstance + member owner and native depth");
                    visible[observed->owner-1]=true;
                }
                require(std::all_of(visible.begin(),visible.end(),[](bool v){return v;}),"every indirect source visible");
            };
            compareMdi(rawMdiSeed,mrtMdiSeed);compareMdi(rawMdiMove,mrtMdiMove);
            require(mrtMdiSeed.receiverHistoryStored&&!mrtMdiSeed.receiverHistoryUsed&&
                mrtMdiMove.receiverHistoryUsed&&mrtMdiMove.receiverMatchedSources==32,"32 independent stable mappings");
            verifyStored(mrtMdiMove);
            prisma.retireView(rawMdiView);prisma.retireView(mrtMdiView);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            // Derive and publish a real resident height map on the same
            // source Model. Two 16-command groups select modes 3 and 4.
            auto mdiHeight=mdi->materials;
            mdiHeight[0].macro.mode=macro::MaterialMode::Normal;
            mdiHeight[0].macro.maxDetail=2;
            {
                ModelImageUploadTransaction tx(dev,rollback,lease);
                require(macro::stageResidentNormalRelief(dev,tx,*mdi,mdiHeight[0],
                    "periodic-normal.png",&error)&&tx.commit()==1,"resident MDI height chart");
            }
            auto mdiComposite=mdiHeight;
            mdiComposite[0].macro.mode=macro::MaterialMode::Granular;
            mdiComposite[0].macro.maxDetail=3;
            require(macro::residentHeightReliefTexture(dev,*mdi,mdiHeight[0]).valid()&&
                macro::residentHeightReliefTexture(dev,*mdi,mdiComposite[0]).valid()&&
                macro::analyticSurfaceEnabled(mdiComposite[0].macro),"actual height/composite MDI inputs");
            const auto verifyMixed=[&](const Capture& raw,const Capture& actual,
                    size_t members,uint64_t groups,uint64_t runs,uint64_t instanced,uint64_t instances,
                    size_t heightMembers,size_t compositeMembers){
                require(raw.receiverReplayEncoded&&!raw.receiverMrtEncoded&&actual.receiverMrtEncoded&&
                    !actual.receiverReplayEncoded,"actual mixed native CPU MRT");
                require(raw.multiDrawSubmissions==groups&&actual.multiDrawSubmissions==groups&&
                    raw.indirectCommands==runs&&actual.indirectCommands==runs&&
                    raw.instancedDraws==instanced&&actual.instancedDraws==instanced&&
                    raw.drawnInstances==instances&&actual.drawnInstances==instances,
                    "exact mixed indirect/instanced submission counts");
                require(raw.receiverSources.size()==members&&actual.receiverSources.size()==members&&
                    macro::validCompactReceiverTable(raw.receiverSources)&&
                    macro::validCompactReceiverTable(actual.receiverSources),"complete mixed source tables");
                require(raw.receivers.success()&&raw.receivers.format==gfx::PixelFormat::RGBA32F&&
                    raw.receivers.pixels.size()==16*raw.pixels()&&actual.receivers.success()&&
                    actual.receivers.format==gfx::PixelFormat::RGBA16F&&actual.receivers.pixels.size()==8*actual.pixels(),
                    "mixed native metadata formats");
                (void)compareZoomReference(raw,actual);
                std::array<bool,32> visible{};
                size_t mode3=0,mode4=0;
                for(const auto& s:actual.receiverSources){mode3+=s.mode==3;mode4+=s.mode==4;}
                require(mode3==heightMembers&&mode4==compositeMembers,"actual native height and composite modes");
                for(size_t p=0;p<actual.pixels();++p){
                    float4 rawPixel{},compact{};
                    std::memcpy(&rawPixel,raw.receivers.pixels.data()+16*p,16);
                    const auto* bytes=actual.receivers.pixels.data()+8*p;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    if(actual.depthAt(p)==1.f){
                        require(!macro::unpackTemporalReceiverHistory(encoded,compact),"mixed MRT background invalid");continue;
                    }
                    require(macro::unpackTemporalReceiverHistory(encoded,compact),"mixed compact metadata");
                    const auto* expected=macro::decodeTemporalReceiver(rawPixel,raw.depthAt(p),raw.receiverSources);
                    const auto* observed=macro::decodeTemporalReceiver(compact,actual.depthAt(p),actual.receiverSources);
                    require(expected&&observed&&expected->key==observed->key&&expected->revision==observed->revision&&
                        expected->mode==observed->mode,"mixed per-pixel source/route/depth parity");
                    visible[observed->owner-1]=true;
                }
                require(std::count(visible.begin(),visible.end(),true)==int(members),"all mixed sources visible");
            };
            constexpr uint64_t dualRawView=929,dualMrtView=930;
            const auto dualCapture=[&](const char* label,uint64_t id){
                return captureView(dev,renderer,prisma,*mdi,&mdiHeight,cameraAt(0,0,.024f),96,96,id,
                    false,0,label,folder,false,false,a,true,true,&b,&mdiComposite,{},0);
            };
            const auto dualRaw=dualCapture("receivers_dual_mdi_raw",dualRawView);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
            const auto dualMrt=dualCapture("receivers_dual_mdi_mrt",dualMrtView);
            verifyMixed(dualRaw,dualMrt,32,2,32,0,0,16,16);
            verifyStored(dualMrt);
            prisma.retireView(dualRawView);prisma.retireView(dualMrtView);

            // One composite MDI group plus two conventional instances and
            // an independent direct PBR draw. Dedicated storage and material
            // states prevent an accidental cross-model indirect group.
            auto extra=makeReliefScene();extra->path="macro-mixed-ordinary-chart";
            extra->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
            extra->vertices.clear();extra->indices.clear();extra->meshes[0].primitives.clear();
            macro_fixture::addQuad(*extra,extra->meshes[0],-.003f,.003f,-.003f,.003f,0,0);
            extra->materials[0].macro={};extra->finalize();
            require(uploadModel(dev,*extra),"ordinary mixed route model");
            auto accent=extra->materials;accent[0].baseColor={.10f,.55f,.25f,1.f};
            std::array<ModelDraw,3> extras{};
            for(size_t n=0;n<extras.size();++n){
                extras[n].model=extra.get();extras[n].persistentId=915+n;
                extras[n].primitiveMaterialFilter=0;
                extras[n].world=mat4::translate({-.012f+.012f*float(n),.014f,0});
            }
            extras[2].materials=&accent;
            constexpr uint64_t mixedRawView=931,mixedMrtView=932;
            const auto mixedCapture=[&](const char* label,uint64_t id,const mat4& pose){
                return captureView(dev,renderer,prisma,*mdi,&mdiComposite,cameraAt(0,0,.024f),96,96,id,
                    false,0,label,folder,false,false,pose,true,false,nullptr,nullptr,extras,0);
            };
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            const auto mixedRawSeed=mixedCapture("receivers_mixed_routes_raw_seed",mixedRawView,a);
            extras[0].world=mat4::translate({-.0119f,.014f,0});
            const auto mixedRawMove=mixedCapture("receivers_mixed_routes_raw_move",mixedRawView,aMoved);
            extras[0].world=mat4::translate({-.012f,.014f,0});
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
            const auto mixedMrtSeed=mixedCapture("receivers_mixed_routes_mrt_seed",mixedMrtView,a);
            extras[0].world=mat4::translate({-.0119f,.014f,0});
            const auto mixedMrtMove=mixedCapture("receivers_mixed_routes_mrt_move",mixedMrtView,aMoved);
            verifyMixed(mixedRawSeed,mixedMrtSeed,19,1,16,1,2,0,16);
            verifyMixed(mixedRawMove,mixedMrtMove,19,1,16,1,2,0,16);
            require(mixedMrtSeed.receiverHistoryStored&&!mixedMrtSeed.receiverHistoryUsed&&
                mixedMrtMove.receiverHistoryUsed&&mixedMrtMove.receiverMatchedSources==19,
                "mixed CPU routes independent motion");
            verifyStored(mixedMrtMove);
            prisma.retireView(mixedRawView);prisma.retireView(mixedMrtView);
            require(dev.waitForResourceIdle(),"mixed route resources retired");
            releaseModel(dev,*extra);
            std::puts("[macro-materials] PASS native mixed CPU routes and height composite MDI owner parity");
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            renderer.setModelMultiDrawEnabled(false);renderer.setModelInstancingEnabled(false);
            renderer.setCpuMdiAdaptiveMode(oldAdaptive);renderer.setInstanceLimit(savedLimit);
            require(dev.waitForResourceIdle(),"MDI fixture resource lifetime");
            releaseModel(dev,*mdi);
            std::puts("[macro-materials] PASS native CPU MDI receiver MRT exact runs and firstInstance owner parity");
        }else std::puts("[macro-materials] native CPU MDI receiver capability unavailable");
#if defined(AIVERSE_MACRO_TEST_VULKAN)
        if(dev.supportsCompute()&&dev.supportsMultiDrawIndirect()&&dev.canUpdateSharedBuffers()){
            // Same production metadata/pooled index owner and guarded
            // single-source GPU compute contract as GeometryScene.
            auto gpu=makeReliefScene();gpu->path="macro-gpu-strata-receiver";
            gpu->materials[0].macro.mode=macro::MaterialMode::Granular;
            gpu->materials[0].macro.maxDetail=3;
            require(uploadModel(dev,*gpu,true)&&gpu->geometryPoolPage,"actual pooled STRATA source");
            const auto gpuAsset=exactFrontiers(*gpu);
            strata::GpuMetadataScene metadataScene;
            const std::string sourceKey="macro-gpu-strata-receiver";
            require(metadataScene.stage(dev,sourceKey,*gpu,gpuAsset),"production GPU metadata stage");
            strata::GpuMetadataScene::IndexBinding binding{};
            require(metadataScene.indexBinding(sourceKey,*gpu,binding),"real GPU pooled index binding");
            const auto metadata=metadataScene.find(sourceKey,*gpu);
            require(metadata.valid(),"resident GPU metadata");
            strata::GpuClusterCulling selector;
            const auto gpuCam=cameraAt(0,0,.003f);
            const auto gpuLeft=mat4::translate({-.02f,0,0});
            const auto gpuRight=mat4::translate({.019f,0,-.002f});
            const auto gpuRightMoved=mat4::translate({.0188f,0,-.002f});
            const auto gpuCapture=[&](const char* label,uint64_t id,float threshold,
                    const mat4& ordinaryWorld,uint32_t expectedClusters,bool invalidView=false){
                ModelDraw ordinary;ordinary.model=model.get();ordinary.materials=&off;
                ordinary.world=ordinaryWorld;ordinary.persistentId=914;
                ordinary.primitiveMaterialFilter=0;
                const std::array<ModelDraw,1> extras{ordinary};
                strata::GpuSelectionReadback selection{};
                bool readbackReady=false;
                const auto prepare=[&](ModelDraw& draw){
                    const mat4 selectedWorld=draw.world*gpu->bindWorld[0];
                    strata::GpuPassConfig config;
                    config.viewProjection=renderer.viewProj();
                    config.width=renderer.sceneWidth();config.height=renderer.sceneHeight();
                    config.clipDepthZeroToOne=renderer.clipDepthZeroToOne();
                    config.errorThresholdPixels=threshold;config.maxOutputClusters=16;
                    strata::VulkanIndirectContract contract{};strata::GpuPassConfig guarded{};
                    require(strata::prepareVulkanIndirectPrimitiveContract(dev,*gpu,gpuAsset,binding,0,
                        config,false,contract,guarded,&error),"guarded GPU STRATA draw contract");
                    strata::GpuSelectionSubmission submission{};
                    require(selector.dispatch(dev,metadata,{strata::makeGpuSceneInstance(selectedWorld,0,1)},
                        guarded,dev.frameSerial(),submission)&&
                        strata::validateVulkanIndirectSubmission(dev,*gpu,contract,submission,&error),
                        "actual GPU STRATA selection dispatch");
                    require(selector.requestReadback(dev,submission,[&](strata::GpuSelectionReadback read){
                        selection=std::move(read);readbackReady=true;
                    }),"diagnostic completed-cut readback request");
                    GpuIndexedSelectionPacket packet{};
                    packet.commands=submission.indirect;packet.vertex=contract.vertex;packet.index=contract.index;
                    packet.selectedWorld=selectedWorld;packet.viewProjection=guarded.viewProjection;
                    if(invalidView)packet.viewProjection.m[0]+=.01f;
                    packet.viewWidth=guarded.width;packet.viewHeight=guarded.height;
                    packet.frameSerial=contract.expectedFrameSerial;packet.geometryRevision=contract.geometryRevision;
                    packet.materialRevision=contract.materialRevision;packet.commandCapacity=submission.capacity;
                    packet.sourceFirstIndex=contract.originalFirstIndex-gpu->gpuFirstIndex;
                    packet.sourceIndexCount=contract.originalIndexCount;packet.sourceBaseVertex=contract.pooledBaseVertex;
                    packet.sourceMesh=0;packet.sourcePrimitive=0;packet.expectedMaterial=contract.expectedMaterial;
                    packet.metadata=metadata;packet.selector=&selector;packet.instanceToken=1;
                    packet.errorThresholdPixels=threshold;packet.exclusive=true;
                    draw.gpuIndexed=packet;draw.flags|=kDrawStatic;
                    // Match GeometryScene's deliberate lack of a persistent
                    // render-cache identity on GPU-selected ModelDraws.
                    draw.persistentId=0;
                };
                auto c=captureView(dev,renderer,prisma,*gpu,nullptr,gpuCam,96,96,id,false,0,label,folder,
                    false,false,gpuLeft,true,false,nullptr,nullptr,extras,0,prepare);
                require(readbackReady&&selection.valid()&&selection.ranges.size()==expectedClusters,
                    "actual completed parent/leaf GPU cut (diagnostic only)");
                return c;
            };
            constexpr uint64_t strataRawView=933,strataMrtView=934,strataColdView=935;
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
            const auto strataRawParent=gpuCapture("receivers_gpu_strata_raw_parent",strataRawView,100000.f,gpuRight,1);
            const auto strataRawLeaf=gpuCapture("receivers_gpu_strata_raw_leaf",strataRawView,.001f,gpuRightMoved,2);
            require(strataRawParent.strataGpuSubmitted==1&&strataRawLeaf.strataGpuSubmitted==1&&
                !strataRawParent.receiversRequested&&!strataRawLeaf.receiversRequested,
                "ordinary selected GPU frontier without receiver MRT");
            prisma.retireView(strataRawView);
            setEnv("AIVERSE_MACRO_TEMPORAL_MRT","1");
            const auto strataParent=gpuCapture("receivers_gpu_strata_mrt_parent",strataMrtView,100000.f,gpuRight,1);
            const auto strataLeaf=gpuCapture("receivers_gpu_strata_mrt_leaf",strataMrtView,.001f,gpuRightMoved,2);
            const auto strataCold=gpuCapture("receivers_gpu_strata_mrt_cold",strataColdView,.001f,gpuRightMoved,2);
            const auto verifyStrata=[&](const Capture& reference,const Capture& actual,const Capture* cold){
                require(actual.strataGpuSubmitted==1&&!actual.strataGpuRejected&&!actual.strataGpuFallbackDraws&&
                    actual.receiverMrtEncoded&&!actual.receiverReplayEncoded&&actual.receiversRequested,
                    "one original GPU-selected STRATA submission, native receiver MRT");
                require(actual.receiverSources.size()==2&&macro::validCompactReceiverTable(actual.receiverSources)&&
                    actual.receivers.success()&&actual.receivers.format==gfx::PixelFormat::RGBA16F&&
                    actual.receivers.pixels.size()==8*actual.pixels(),"current STRATA and stable direct source table");
                (void)compareZoomReference(reference,actual);
                verifyStored(actual);
                size_t gpuVisible=0,stableVisible=0;
                for(size_t p=0;p<actual.pixels();++p){
                    float4 raw{};const auto* bytes=actual.receivers.pixels.data()+8*p;
                    const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
                    if(actual.depthAt(p)==1.f){
                        require(!macro::unpackTemporalReceiverHistory(encoded,raw),"STRATA background invalid");continue;
                    }
                    require(macro::unpackTemporalReceiverHistory(encoded,raw),"STRATA compact decode");
                    const auto* observed=macro::decodeTemporalReceiver(raw,actual.depthAt(p),actual.receiverSources);
                    require(observed!=nullptr,"actual native depth/owner match");
                    if(observed->key.frameLocal){
                        require(!observed->historyEligible&&observed->mode==2,"GPU-selected current-only receiver");
                        ++gpuVisible;
                        if(cold)require(std::memcmp(actual.receiverColor.pixels.data()+8*p,
                            cold->receiverColor.pixels.data()+8*p,8)==0,"changed cut uses cold current colour");
                    }else{
                        require(observed->historyEligible&&observed->key.entity==914&&observed->mode==0,
                            "stable ordinary receiver unaffected");
                        ++stableVisible;
                    }
                }
                require(gpuVisible>32&&stableVisible>32,"both independently visible receiver classes");
            };
            verifyStored(strataCold);
            verifyStrata(strataRawParent,strataParent,nullptr);
            verifyStrata(strataRawLeaf,strataLeaf,&strataCold);
            require(strataParent.receiverHistoryStored&&!strataParent.receiverHistoryUsed&&
                strataLeaf.receiverHistoryStored&&strataLeaf.receiverHistoryUsed&&
                strataLeaf.receiverMatchedSources==1&&!strataCold.receiverHistoryUsed,
                "only stable direct receiver matches across GPU frontier change");
            prisma.retireView(strataColdView);
            const auto stalePacket=gpuCapture("receivers_gpu_strata_wrong_view",strataMrtView,.001f,gpuRightMoved,2,true);
            require(!stalePacket.strataGpuSubmitted&&stalePacket.strataGpuRejected==1&&
                stalePacket.strataGpuFallbackDraws==1&&!stalePacket.receiverMrtEncoded&&
                !stalePacket.receiversRequested,"wrong-view packet follows ordinary fallback");
            prisma.retireView(strataMrtView);
            require(dev.waitForResourceIdle(),"STRATA receiver resources completed");
            selector.shutdown(dev);metadataScene.shutdown(dev);releaseModel(dev,*gpu);
            std::puts("[macro-materials] PASS Vulkan GPU STRATA native receiver exact cut and current-only history");
        }else std::puts("[macro-materials] Vulkan GPU STRATA receiver capability unavailable");
#endif
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT","0");
        setEnv("AIVERSE_MACRO_TEMPORAL_RECEIVERS","0");
        const auto disabled=receiverCapture("receivers_disabled",left,right,packed,receiverView);
        require(!disabled.receiversRequested&&!disabled.receiverReplayEncoded&&!disabled.receiverHistoryStored&&
            !prisma.macroReceiverHistoryForDiagnostics(receiverView).valid(),"no stale metadata after opt-out");
        setEnv("AIVERSE_PRISMA_JITTER","1");
        setEnv("AIVERSE_MACRO_TEMPORAL_RECEIVERS",hadR?savedR.c_str():nullptr);
        setEnv("AIVERSE_MACRO_TEMPORAL_MRT",hadMrt?savedMrt.c_str():nullptr);
        prisma.retireView(receiverView);
        std::puts("[macro-materials] PASS receiver-aware temporal motion, local material rejection and history lifetime");
        std::puts("[macro-materials] PASS native receiver identity, depth agreement, stable source lookup and opt-out");
        prisma.retireView(viewA);prisma.retireView(viewB);prisma.retireView(viewMixed);
        setEnv("AIVERSE_PRISMA_JITTER",hadJ?savedJ.c_str():nullptr);
        setEnv("AIVERSE_PRISMA_TEMPORAL",hadT?savedT.c_str():nullptr);
        prisma.setSettings(savedSettings);
        std::puts("[macro-materials] PASS canonical temporal history static pan, rigid depth motion, mixed rejection, material tier cut and view isolation");
    }
    // Stage exact STRATA frontiers over the SAME uploaded source chart.
    // No new height texture, no file-cache ownership, no duplicate VB.
    model->materials=macro3;model->markMaterialChanged();
    strata::PortableSource portable;
    require(portable.stage(dev,*model,asset,&error),"combined relief STRATA staging");
    requireStrataStorage(*model,portable,pooled);
    const bool zeroToOne=dev.info().clipDepthZeroToOne;
    const strata::PortablePassView pass{cam.proj(1.f,zeroToOne)*cam.view(),96,96,zeroToOne,100000.f};
    Model parent,leaves;
    require(portable.prepareModel(mat4::identity(),{pass},false,parent,&error)&&
        portable.prepareModel(mat4::identity(),{pass},true,leaves,&error),"combined exact frontiers");
    require(parent.meshes[0].primitives.size()==1&&leaves.meshes[0].primitives.size()==2,
            "combined distinct parent and leaf commands");
    const auto height=macro::residentHeightReliefTexture(dev,*model,macro3[0]);
    for(const Model* alias:{&parent,&leaves}){
        require(portable.ownsAlias(*alias)&&alias->vb==model->vb&&alias->ib==portable.indexBuffer(),
                "certified alias borrows source VB");
        require(alias->images[0].borrowedTexture&&alias->images.back().borrowedTexture&&
            !alias->images.back().textureLease&&macro::residentHeightReliefTexture(dev,*alias,macro3[0])==height,
            "same exclusive derived chart with live source proof, no fake cache lease");
        require(!macro::residentHeightReliefTexture(dev,*alias,stale[0]).valid(),"alias rejects stale physical scale");
        const bool fine=alias==&leaves;
        const auto c2=captureView(dev,renderer,prisma,*alias,&normal2,cam,96,96,17,false,0,
            fine?"combined_leaves_macro2":"combined_parent_macro2",folder);
        equalCapture(two,c2,"derived height native frontier parity");
        const auto l2=captureView(dev,renderer,prisma,*alias,&normal2,cam,96,96,17,true,2,
            fine?"combined_leaves_macro2_local":"combined_parent_macro2_local",folder);
        compareLocal(c2,l2,"combined Macro2 local",false);
        const auto c3=captureView(dev,renderer,prisma,*alias,&macro3,cam,96,96,17,false,0,
            fine?"combined_leaves_macro3":"combined_parent_macro3",folder);
        equalCapture(three,c3,"composite native frontier parity");
        const auto l3=captureView(dev,renderer,prisma,*alias,&macro3,cam,96,96,17,true,4,
            fine?"combined_leaves_macro3_local":"combined_parent_macro3_local",folder);
        require(l3.stats.replayDrawsPerPass>=unsigned(fine?2:1),"actual combined replay frontier commands");
        compareLocal(c3,l3,"combined Macro3 local",true);
        const auto opticalAlias=captureView(dev,renderer,prisma,*alias,&microfacetComposite,cam,96,96,17,false,0,
            fine?"microfacet_leaves":"microfacet_parent",folder);
        equalCapture(microfacetCompositeNative,opticalAlias,"optical microstructure native frontier parity");
        const auto dielectricAlias=captureView(dev,renderer,prisma,*alias,&dielectricComposite,cam,96,96,17,false,0,
            fine?"microoptics_leaves":"microoptics_parent",folder);
        equalCapture(dielectricNative,dielectricAlias,"dielectric microstructure native frontier parity");
        const auto coatedAlias=captureView(dev,renderer,prisma,*alias,&coatedComposite,cam,96,96,17,false,0,
            fine?"coating_leaves":"coating_parent",folder);
        equalCapture(coatedNative,coatedAlias,"coating native frontier parity");
        const auto variedAlias=captureView(dev,renderer,prisma,*alias,&varied,cam,96,96,17,false,0,
            fine?"layout2_leaves":"layout2_parent",folder);
        equalCapture(variedNative,variedAlias,"varied layout native frontier parity");
        const auto variedAliasLocal=captureView(dev,renderer,prisma,*alias,&varied,cam,96,96,17,true,4,
            fine?"layout2_leaves_local":"layout2_parent_local",folder);
        compareLocal(variedAlias,variedAliasLocal,"layout2 STRATA local",true);
        const auto facetedAlias=captureView(dev,renderer,prisma,*alias,&faceted,cam,96,96,17,false,0,
            fine?"layout3_leaves":"layout3_parent",folder);
        equalCapture(facetedNative,facetedAlias,"faceted layout native frontier parity");
        const auto facetedAliasLocal=captureView(dev,renderer,prisma,*alias,&faceted,cam,96,96,17,true,4,
            fine?"layout3_leaves_local":"layout3_parent_local",folder);
        compareLocal(facetedAlias,facetedAliasLocal,"layout3 STRATA local",true);
        const auto packedAlias=captureView(dev,renderer,prisma,*alias,&packed,cam,96,96,17,false,0,
            fine?"layout4_leaves":"layout4_parent",folder);
        equalCapture(packedNative,packedAlias,"packed layout native frontier parity");
        const auto packedAliasLocal=captureView(dev,renderer,prisma,*alias,&packed,cam,96,96,17,true,4,
            fine?"layout4_leaves_local":"layout4_parent_local",folder);
        compareLocal(packedAlias,packedAliasLocal,"layout4 STRATA local",true);
        const auto fibreAlias=captureView(dev,renderer,prisma,*alias,&fibresU3,fibreCamera,96,96,17,false,0,
            fine?"fibre_leaves":"fibre_parent",folder);
        equalCapture(fibreComposite,fibreAlias,"fibre native frontier parity");
        const auto fibreAliasLocal=captureView(dev,renderer,prisma,*alias,&fibresU3,fibreCamera,96,96,17,true,4,
            fine?"fibre_leaves_local":"fibre_parent_local",folder);
        compareLocal(fibreAlias,fibreAliasLocal,"fibre STRATA local",true);
        const auto poreAlias=captureView(dev,renderer,prisma,*alias,&pores,poreCamera,96,96,17,false,0,
            fine?"pore_leaves":"pore_parent",folder);
        equalCapture(poreComposite,poreAlias,"pore native frontier parity");
        const auto poreAliasLocal=captureView(dev,renderer,prisma,*alias,&pores,poreCamera,96,96,17,true,4,
            fine?"pore_leaves_local":"pore_parent_local",folder);
        compareLocal(poreAlias,poreAliasLocal,"pore STRATA local",true);
        const auto flakeAlias=captureView(dev,renderer,prisma,*alias,&snowflakeCrystals,crystalCamera,96,96,17,false,0,
            fine?"crystal_snowflake_leaves":"crystal_snowflake_parent",folder);
        equalCapture(flakeComposite,flakeAlias,"snowflake native frontier parity");
        const auto flakeAliasLocal=captureView(dev,renderer,prisma,*alias,&snowflakeCrystals,crystalCamera,96,96,17,true,4,
            fine?"crystal_snowflake_leaves_local":"crystal_snowflake_parent_local",folder);
        compareLocal(flakeAlias,flakeAliasLocal,"snowflake STRATA local",true);
        renderer.lighting.sunDir=normalize(float3{.96f,0.f,.28f});
        renderer.lighting.sunIntensity=1.1f;
        const auto microAlias=captureView(dev,renderer,prisma,*alias,&micro,shadowCamera,96,96,17,false,0,
            fine?"microshadow_leaves":"microshadow_parent",folder);
        equalCapture(microNative,microAlias,"micro-shadow native frontier parity");
        const auto microAliasLocal=captureView(dev,renderer,prisma,*alias,&micro,shadowCamera,96,96,17,true,4,
            fine?"microshadow_leaves_local":"microshadow_parent_local",folder);
        compareLocal(microAlias,microAliasLocal,"microshadow STRATA local",true);
        renderer.lighting=savedLighting;
        const auto mid=captureView(dev,renderer,prisma,*alias,&automatic,wide,48,48,38,false,0,
            fine?"auto_leaves_macro2":"auto_parent_macro2",folder,true);
        expectTier(mid,2,fine?2:1);equalCapture(autoMid,mid,"automatic height frontier native parity");
        const auto midLocal=captureView(dev,renderer,prisma,*alias,&automatic,wide,48,48,38,true,2,
            fine?"auto_leaves_macro2_local":"auto_parent_macro2_local",folder,true);
        expectTier(midLocal,2,fine?2:1);compareLocal(mid,midLocal,"automatic STRATA height replay",false);
    }
    Model forged;forged.images=parent.images;
    require(!macro::residentHeightReliefTexture(dev,forged,macro3[0]).valid(),"arbitrary borrowed chart rejected");
    Model tampered=parent;tampered.images.back().tex=model->images[0].tex;
    require(!macro::residentHeightReliefTexture(dev,tampered,macro3[0]).valid(),"tampered alias handle rejected");
    require(dev.waitForResourceIdle()&&rollback.drain(dev),"resident image rollback pool drained");
    portable.shutdown(dev);
    require(!macro::residentHeightReliefTexture(dev,parent,macro3[0]).valid(),"shutdown revokes proof");
    require(portable.stage(dev,*model,asset,&error),"restage source after shutdown");
    Model fresh;
    require(portable.prepareModel(mat4::identity(),{pass},false,fresh,&error)&&
        macro::residentHeightReliefTexture(dev,fresh,macro3[0])==height&&
        !macro::residentHeightReliefTexture(dev,parent,macro3[0]).valid(),"new stage never revives old alias");
    model->markMaterialChanged();
    require(!portable.validFor(*model)&&!macro::residentHeightReliefTexture(dev,fresh,macro3[0]).valid()&&
        !portable.prepareModel(mat4::identity(),{pass},false,fresh,&error),"material revision revokes alias");
    portable.shutdown(dev);releaseModel(dev,*model);
    std::puts("[macro-materials] PASS varied grain layout native, repeat, local and STRATA parity");
    std::puts("[macro-materials] PASS faceted grain layout native, repeat, local and STRATA parity");
    std::puts("[macro-materials] PASS packed grain layout native, repeat, local and STRATA parity");
    std::puts("[macro-materials] PASS analytical fibre U V standalone anchored local and STRATA parity");
    std::puts("[macro-materials] PASS analytical pore rim floor standalone anchored local and STRATA parity");
    std::puts("[macro-materials] PASS snow granular aggregate native depth and deterministic repeat");
    std::puts("[macro-materials] PASS hex crystal snowflake gaps standalone anchored repeat local and STRATA parity");
    std::puts("[macro-materials] PASS optical microfacet anisotropic U V roughness direct sun depth and STRATA parity");
    std::puts("[macro-materials] PASS dielectric microoptics IOR coupling metal isolation depth and STRATA parity");
    std::puts("[macro-materials] PASS layered coating coverage thickness unresolved mean depth and STRATA parity");
    std::puts("[macro-materials] PASS micro-shadow direct sun, depth, repeat, local and STRATA parity");
    std::puts("[macro-materials] PASS automatic screen tiers, authored cap, retreat and STRATA replay");
    std::puts("[macro-materials] PASS combined derived-relief STRATA parent/leaf and source provenance");
    std::puts("[macro-materials] PASS resident bake, caps 1/2/3, downgrade/promotion, stale fallback, resize and view recreation");
}

// Exact parent and leaf frontiers over the very same source indices.
// The real PortableSource owns sidecar allocation and frontier selection;
// no test-created substitute GPU mesh, no geometry simplification error.
strata::ModelAsset exactFrontiers(const Model& source){
    strata::ModelAsset asset;
    for(uint32_t i=0;i<source.meshes[0].primitives.size();++i){
        const auto& p=source.meshes[0].primitives[i];
        require(p.indexCount==6&&size_t(p.firstIndex)+6<=source.indices.size(),"exact source quad");
        strata::ModelPrimitiveAsset entry;
        entry.mesh=0;entry.primitive=i;entry.material=uint32_t(p.material);
        auto& g=entry.geometry;
        for(unsigned repeat=0;repeat<2;++repeat)
            for(unsigned k=0;k<6;++k)g.indices.push_back(source.indices[p.firstIndex+k]);
        g.roots={0};g.nodes.resize(3);g.bounds.resize(3);
        g.nodes[0].firstIndex=0;g.nodes[0].indexCount=6;
        g.nodes[0].firstChild=1;g.nodes[0].childCount=2;g.nodes[0].geometricError=.001f;
        g.nodes[1].firstIndex=6;g.nodes[1].indexCount=3;
        g.nodes[2].firstIndex=9;g.nodes[2].indexCount=3;
        for(unsigned n=0;n<3;++n){
            g.nodes[n].resident=true;g.nodes[n].materialGroup=entry.material;
            g.bounds[n]={{p.boundsMin.x,p.boundsMin.y,p.boundsMin.z},
                         {p.boundsMax.x,p.boundsMax.y,p.boundsMax.z}};
        }
        asset.primitives.push_back(std::move(entry));
    }
    return asset;
}

// A separate explicit two-sided sheet proves sub-texel geometry in
// native depth from both faces, not a smooth tinted back-face fallback.
void fineSheetCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const std::filesystem::path& folder,bool pooled){
    auto model=makeReliefScene();
    if(!pooled)model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    Image image;image.name="fine-sheet-height";image.width=image.height=normalSide;
    image.rgba.resize(size_t(normalSide)*normalSide*4,170);
    for(size_t i=3;i<image.rgba.size();i+=4)image.rgba[i]=255;
    image.repeat=true;image.nearest=false;image.preserveAlphaCoverage=false;
    model->images.push_back(std::move(image));
    auto& mat=model->materials[0];
    mat.macro.mode=macro::MaterialMode::NormalHeight;mat.macro.heightTex=1;
    mat.macro.maxDisplacementMetres=.00004f;mat.macro.maxDetail=2;
    mat.macro.fineRelief={4,2,.000005f,true};
    mat.subsurface=subsurfacePreset("grass");mat.doubleSided=true;
    model->markMaterialChanged();
    require(uploadModel(dev,*model)&&macro::residentHeightReliefTexture(dev,*model,mat).valid(),
            "fine sheet resident explicit linear height");
    auto fine=model->materials,base=fine,coarse=fine;
    base[0].macro={};coarse[0].macro.fineRelief={1,1,0.f,true};
    for(unsigned side=0;side<2;++side){
        Camera c=cameraAt(0,0,.001f);c.ortho=false;c.distance=.0015f;c.fovY=.7f;
        c.yaw=side?3.14159265359f:0.f;c.zNear=.000025f;c.zFar=.1f;
        const auto label=std::string("fine_sheet_")+(side?"back":"front");
        const auto a=captureView(dev,renderer,prisma,*model,&base,c,96,96,83,false,0,(label+"_base").c_str(),folder);
        const auto b=captureView(dev,renderer,prisma,*model,&coarse,c,96,96,83,false,0,(label+"_coarse").c_str(),folder);
        const auto d=captureView(dev,renderer,prisma,*model,&fine,c,96,96,83,false,0,label.c_str(),folder);
        require(selectedZoomTier(d)==2,"fine sheet native route");
        require(nearerDepth(a,d,label.c_str())>d.pixels()*.9,"both sides write positive depth");
        require(b.depth!=d.depth&&changedHdr(b,d)>32,"procedural subcell depth and shading");
    }
    require(dev.waitForResourceIdle(),"fine sheet GPU idle before release");
    releaseModel(dev,*model);
}

void strataCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        const std::filesystem::path& folder,bool pooled){
    auto source=macro_fixture::makeScene();
    if(!pooled)source->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    require(uploadModel(dev,*source,true),"source Model upload with test-only CPU geometry retained");
    const auto asset=exactFrontiers(*source);
    strata::PortableSource portable;
    std::string error;
    require(portable.stage(dev,*source,asset,&error),"production portable STRATA staging");
    requireStrataStorage(*source,portable,pooled);
    portable.setMergeAdjacentClusters(false);
    const auto cam=cameraAt(0,0,.006f);
    const bool zeroToOne=dev.info().clipDepthZeroToOne;
    const strata::PortablePassView pass{cam.proj(1.f,zeroToOne)*cam.view(),96,96,zeroToOne,100000.f};
    Model coarse,fine;
    require(portable.prepareModel(mat4::identity(),{pass},false,coarse,&error),"actual coarse STRATA frontier");
    require(portable.prepareModel(mat4::identity(),{pass},true,fine,&error),"actual fine STRATA frontier");
    require(coarse.meshes[0].primitives.size()==2&&fine.meshes[0].primitives.size()==4,
            "distinct parent and leaf selections");
    for(const Model* alias:{&coarse,&fine}){
        require(alias->vb==source->vb&&alias->ib==portable.indexBuffer()&&
            alias->gpuBaseVertex==source->gpuBaseVertex&&alias->gpuFirstIndex==portable.firstIndex()&&
            alias->images[0].tex==source->images[0].tex,"same source vertex/normal ownership and selected index binding");
    }
    const auto run=[&](const Model& model,bool local,const char* label){
        return captureView(dev,renderer,prisma,model,nullptr,cam,96,96,31,local,local?4:0,label,folder);
    };
    const auto direct=run(*source,false,"strata_source_native");
    const auto parent=run(coarse,false,"strata_parent_native");
    const auto leaves=run(fine,false,"strata_leaves_native");
    equalCapture(direct,parent,"exact parent frontier native parity");
    equalCapture(direct,leaves,"exact leaf frontier native parity");
    const auto parentLocal=run(coarse,true,"strata_parent_local");
    const auto leavesLocal=run(fine,true,"strata_leaves_local");
    require(parentLocal.stats.replayDrawsPerPass>=2&&leavesLocal.stats.replayDrawsPerPass>=4,
            "replay inventory uses actual selected cluster draws");
    compareLocal(parent,parentLocal,"STRATA parent replay",true);
    compareLocal(leaves,leavesLocal,"STRATA leaves replay",true);
    // Aliases only borrow source resources. Never releaseModel(alias).
    require(dev.waitForResourceIdle(),"STRATA alias consumers completed");
    portable.shutdown(dev);releaseModel(dev,*source);
    std::puts("[macro-materials] PASS actual portable STRATA parent/leaf granular replay");
}
// Focused physical Metal GPU ICB case. Unlike the CPU MDI fixture,
// these opaque commands really use the GPU-generated ICB token.
void gpuIcbReceiverCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        RenderDeviceLifetime::Lease lease,const std::filesystem::path& folder){
    require(dev.info().backend==gfx::Backend::Metal&&dev.supportsGpuEncodedIcb(),
        "explicit physical GPU ICB capability required");
    auto macroModel=makeReliefScene();
    macroModel->path="macro-icb-stable-receiver";
    macroModel->materials[0].macro.mode=macro::MaterialMode::Granular;
    macroModel->materials[0].macro.maxDetail=3;
    macroModel->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    require(uploadModel(dev,*macroModel),"actual MACRO source upload");
    auto ordinary=makeReliefScene();ordinary->path="macro-icb-current-only";
    ordinary->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    auto fusedMaterials=ordinary->materials;
    fusedMaterials[0].macro.tileMetresU=fusedMaterials[0].macro.tileMetresV=.012f;
    ordinary->materials[0].macro={};
    ordinary->vertices.clear();ordinary->indices.clear();ordinary->meshes[0].primitives.clear();
    macro_fixture::addQuad(*ordinary,ordinary->meshes[0],-.006f,.006f,-.006f,.006f,0,0);
    ordinary->finalize();
    const auto normalPixels=ordinary->images[0].sharedRgba;
    require(bool(normalPixels)&&uploadModel(dev,*ordinary),"actual base-material ICB source upload");
    auto settings=prisma.settings();
    settings.effects.push_back(defaultPrismaEffect(PrismaType::TemporalResolve));prisma.setSettings(settings);
    renderer.setModelInstancingEnabled(true);renderer.setModelMultiDrawEnabled(true);
    renderer.setGpuAuthoredDrawEnabled(true);renderer.setCpuMdiAdaptiveMode(Renderer3D::CpuMdiPolicyMode::Forbid);
    const auto setMrt=[](bool enabled){
#if defined(_WIN32)
        _putenv_s("AIVERSE_MACRO_TEMPORAL_MRT",enabled?"1":"0");
#else
        setenv("AIVERSE_MACRO_TEMPORAL_MRT",enabled?"1":"0",1);
#endif
    };
    const auto cam=cameraAt(0,0,.024f);
    const auto left=mat4::translate({-.02f,0,0});
    std::array<ModelDraw,2> extras{};
    for(size_t n=0;n<extras.size();++n){
        extras[n].model=ordinary.get();extras[n].persistentId=914+n;
        extras[n].primitiveMaterialFilter=0;extras[n].flags=kDrawStatic;
        extras[n].world=mat4::translate({.012f,n==0?-.010f:.010f,0});
    }
    const auto capture=[&](const char* label,uint64_t id){
        // A 12 mm chart covers one quarter of the frame. At 96 px even
        // the largest 0.95 mm grain falls below the 2 px visibility cutoff.
        constexpr int extent=384;
        return captureView(dev,renderer,prisma,*macroModel,nullptr,cam,extent,extent,id,false,0,label,folder,
            false,false,left,true,false,nullptr,nullptr,extras,0);
    };
    constexpr uint64_t referenceView=940,nativeView=941,coldView=942;
    setMrt(false);
    const auto raw=capture("gpu_icb_receiver_reference",referenceView);
    require(raw.gpuIcbSubmissions==1&&raw.gpuIcbCommands==2&&!raw.gpuIcbExecuteFailed&&
        !raw.receiversRequested,"ordinary GPU ICB prefix without receiver transaction");
    prisma.retireView(referenceView);
    setMrt(true);
    const auto seed=capture("gpu_icb_receiver_native",nativeView);
    extras[1].world=mat4::translate({.0118f,.010f,0});
    const auto moved=capture("gpu_icb_receiver_move",nativeView);
    const auto cold=capture("gpu_icb_receiver_cold",coldView);
    (void)compareZoomReference(raw,seed);
    (void)compareZoomReference(cold,moved);
    const auto validate=[&](const Capture& c,const Capture* coldReference,uint8_t expectedMode=0){
        require(c.gpuIcbSubmissions==1&&c.gpuIcbCommands==2&&!c.gpuIcbExecuteFailed&&
            c.receiverMrtEncoded&&!c.receiverReplayEncoded&&c.receiversRequested,
            "actual original GPU ICB submission inside native MRT");
        require(c.receiverSources.size()==3&&macro::validCompactReceiverTable(c.receiverSources)&&
            c.receivers.success()&&c.receivers.format==gfx::PixelFormat::RGBA16F&&
            c.receivers.pixels.size()==8*c.pixels(),"complete compact source table");
        require(c.receiverHistoryStored&&c.receiverColor.success()&&
            c.receiverColor.pixels.size()==8*c.pixels(),"actual canonical HDR history bytes");
        std::array<bool,32> visible{};size_t currentOnly=0,stable=0;
        for(const auto& source:c.receiverSources){
            if(source.key.frameLocal){
                require(!source.historyEligible&&source.mode==expectedMode,"ICB current-only source actual physical mode");++currentOnly;
            }else{
                require(source.key.entity==913&&source.historyEligible&&source.mode==2,"stable MACRO source");++stable;
            }
        }
        require(currentOnly==2&&stable==1,"distinct current-only ICB members");
        for(size_t p=0;p<c.pixels();++p){
            float4 decoded{};const auto* bytes=c.receivers.pixels.data()+8*p;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            if(c.depthAt(p)==1.f){require(!macro::unpackTemporalReceiverHistory(encoded,decoded),"ICB background invalid");continue;}
            require(macro::unpackTemporalReceiverHistory(encoded,decoded),"ICB compact decode");
            const auto* source=macro::decodeTemporalReceiver(decoded,c.depthAt(p),c.receiverSources);
            require(source!=nullptr,"ICB actual native depth and source owner");
            visible[source->owner-1]=true;
            if(source->key.frameLocal&&coldReference)
                require(std::memcmp(c.receiverColor.pixels.data()+8*p,coldReference->receiverColor.pixels.data()+8*p,8)==0,
                    "ICB current-only pixel rejects old HDR history");
        }
        require(std::count(visible.begin(),visible.end(),true)==3,"all three receivers visible");
    };
    validate(seed,nullptr);validate(moved,&cold);validate(cold,nullptr);
    require(!seed.receiverHistoryUsed&&moved.receiverHistoryUsed&&moved.receiverMatchedSources==1&&
        !cold.receiverHistoryUsed,"only stable MACRO source maps between frames");
    prisma.retireView(coldView);
    setMrt(false);
    const auto optOut=capture("gpu_icb_receiver_optout",nativeView);
    require(optOut.gpuIcbSubmissions==1&&optOut.gpuIcbCommands==2&&!optOut.gpuIcbExecuteFailed&&
        !optOut.receiversRequested&&!optOut.receiverHistoryStored,"ordinary ICB retained on native opt-out");
    prisma.retireView(nativeView);
    std::puts("[macro-materials] PASS Metal GPU ICB native receiver exact token and independent current-only owners");

    // Four real physical fused modes over the same uploaded chart. The
    // resident height image is created by the production transaction,
    // never a test-only texture binding or CPU relief mesh.
    auto colour=fusedMaterials;colour[0].macro.maxDetail=1;
    auto grains=fusedMaterials;grains[0].macro.mode=macro::MaterialMode::Granular;grains[0].macro.maxDetail=3;
    auto height=fusedMaterials;height[0].macro.mode=macro::MaterialMode::Normal;height[0].macro.maxDetail=2;
    ModelImageRollbackPool rollback;std::string error;
    {
        ModelImageUploadTransaction tx(dev,rollback,lease);
        require(macro::stageResidentNormalRelief(dev,tx,*ordinary,height[0],
            "periodic-normal.png",&error)&&tx.commit()==1,"resident GPU ICB derived height");
    }
    auto composite=height;
    composite[0].macro.mode=macro::MaterialMode::Granular;composite[0].macro.maxDetail=3;
    require(macro::appearanceEnabled(colour[0].macro)&&macro::analyticSurfaceEnabled(grains[0].macro)&&
        macro::residentHeightReliefTexture(dev,*ordinary,height[0]).valid()&&
        macro::residentHeightReliefTexture(dev,*ordinary,composite[0]).valid()&&
        macro::analyticSurfaceEnabled(composite[0].macro),"actual four fused ICB material permutations");
    const char* macroFlag=std::getenv("AIVERSE_MACRO_GPU_ICB");
    require(macroFlag&&std::strcmp(macroFlag,"1")==0,"explicit fused GPU ICB opt-in");
    const std::array<const std::vector<Material>*,4> modes{&colour,&grains,&height,&composite};
    for(uint8_t mode=1;mode<=4;++mode){
        for(auto& extra:extras)extra.materials=modes[mode-1];
        extras[1].world=mat4::translate({.012f,.010f,0});
        const uint64_t cpuView=950+mode*4,icbView=cpuView+1,mrtView=cpuView+2,coldModeView=cpuView+3;
        const std::string prefix="gpu_icb_fused_mode"+std::to_string(mode);
        // Full CPU ordinary control, then actual GPU ICB control without
        // MRT, then native MRT with identical current pose and material.
        renderer.setGpuAuthoredDrawEnabled(false);renderer.setModelMultiDrawEnabled(false);
        setMrt(false);
        const auto cpu=capture((prefix+"_cpu").c_str(),cpuView);
        require(!cpu.gpuIcbSubmissions&&!cpu.gpuIcbCommands,"CPU control does not execute ICB");
        prisma.retireView(cpuView);
        renderer.setModelMultiDrawEnabled(true);renderer.setGpuAuthoredDrawEnabled(true);
        const auto gpu=capture((prefix+"_icb").c_str(),icbView);
        require(gpu.gpuIcbSubmissions==1&&gpu.gpuIcbCommands==2&&!gpu.gpuIcbExecuteFailed&&
            !gpu.receiversRequested,"actual ordinary fused GPU ICB without MRT");
        prisma.retireView(icbView);
        const auto tier=macro::logicalScreenDetail(mode);
        require(gpu.detailDraws[tier]>=(tier==3?3u:2u),"actual ordinary ICB logical MACRO tier counters");
        (void)compareZoomReference(cpu,gpu);
        setMrt(true);
        const auto native=capture((prefix+"_mrt").c_str(),mrtView);
        validate(native,nullptr,mode);
        require(native.detailDraws[tier]==gpu.detailDraws[tier],"native fused tier matches ordinary ICB");
        (void)compareZoomReference(gpu,native);
        extras[1].world=mat4::translate({.0118f,.010f,0});
        const auto motion=capture((prefix+"_motion").c_str(),mrtView);
        const auto coldMode=capture((prefix+"_cold").c_str(),coldModeView);
        validate(motion,&coldMode,mode);validate(coldMode,nullptr,mode);
        (void)compareZoomReference(motion,coldMode);
        require(native.receiverHistoryStored&&!native.receiverHistoryUsed&&
            motion.receiverHistoryUsed&&motion.receiverMatchedSources==1&&!coldMode.receiverHistoryUsed,
            "only stable CPU receiver maps for fused GPU ICB");
        // Verify actual relief (not a colour-only downgrade) on ICB
        // pixels against the same base-material ICB capture.
        size_t changed=0,nearer=0;
        for(size_t p=0;p<native.pixels();++p){
            float4 decoded{};const auto* bytes=native.receivers.pixels.data()+8*p;
            const float4 encoded{decodeHalf(bytes),decodeHalf(bytes+2),decodeHalf(bytes+4),decodeHalf(bytes+6)};
            if(!macro::unpackTemporalReceiverHistory(encoded,decoded))continue;
            const auto* source=macro::decodeTemporalReceiver(decoded,native.depthAt(p),native.receiverSources);
            if(!source||!source->key.frameLocal)continue;
            changed+=std::memcmp(native.hdr.pixels.data()+8*p,seed.hdr.pixels.data()+8*p,8)!=0;
            if(mode==1)require(native.depthAt(p)==seed.depthAt(p),"colour ICB preserves native depth");
            else nearer+=native.depthAt(p)<std::nextafter(seed.depthAt(p),0.f);
        }
        require(changed>32&&(mode==1||nearer>32),"visible fused ICB appearance/positive relief");
        prisma.retireView(mrtView);prisma.retireView(coldModeView);
        std::printf("[macro-materials] PASS Metal GPU ICB fused physical mode %u\n",unsigned(mode));
    }
    // The GPU ICB token remains the selected path during automatic
    // retreat to Base. Use a smaller grain diameter than height pitch so
    // increasing screen resolution visits all four logical tiers.
    auto autoComposite=composite;
    auto& autoProfile=autoComposite[0].macro;
    autoProfile.appearance.firstScaleMetres=.006f;
    autoProfile.grain.cellMetres=.00048f;autoProfile.grain.minDiameter=.00031f;
    autoProfile.grain.maxDiameter=.00045f;autoProfile.grain.maxHeight=.00020f;
    require(macro::validMaterialProfile(autoProfile)&&macro::analyticSurfaceEnabled(autoProfile)&&
        macro::residentHeightReliefTexture(dev,*ordinary,autoComposite[0]).valid(),"auto ICB metric profile");
    for(auto& extra:extras)extra.materials=&autoComposite;
    extras[1].world=mat4::translate({.012f,.010f,0});
    const std::array<int,4> autoSizes{8,32,160,256};
    const std::array<uint8_t,4> autoModes{0,1,3,4};
    for(size_t level=0;level<autoSizes.size();++level){
        const int size=autoSizes[level];const uint8_t mode=autoModes[level];
        const auto runAuto=[&](bool native,uint64_t id){
            setMrt(native);
            const std::string label="gpu_icb_auto_"+std::to_string(level)+(native?"_mrt":"_ordinary");
            return captureView(dev,renderer,prisma,*macroModel,nullptr,cam,size,size,id,false,0,label.c_str(),
                folder,true,false,left,true,false,nullptr,nullptr,extras,0);
        };
        const uint64_t rawView=985+2*level,nativeAutoView=rawView+1;
        const auto raw=runAuto(false,rawView);
        const auto native=runAuto(true,nativeAutoView);
        require(raw.gpuIcbSubmissions==1&&raw.gpuIcbCommands==2&&!raw.gpuIcbExecuteFailed&&
            native.gpuIcbSubmissions==1&&native.gpuIcbCommands==2&&!native.gpuIcbExecuteFailed,
            "actual GPU ICB retained on every automatic tier");
        require(native.receiverMrtEncoded&&native.receiverHistoryStored&&
            native.receiverSources.size()==3&&macro::validCompactReceiverTable(native.receiverSources)&&
            native.receivers.success()&&native.receivers.format==gfx::PixelFormat::RGBA16F&&
            native.receivers.pixels.size()==8*native.pixels(),"auto ICB native source table");
        unsigned gpuMembers=0;
        for(const auto& source:native.receiverSources)if(source.key.frameLocal){
            require(source.mode==mode&&!source.historyEligible,"actual auto GPU ICB physical mode");++gpuMembers;
        }
        require(gpuMembers==2&&raw.detailDraws==native.detailDraws,"auto ICB counters match ordinary");
        (void)compareZoomReference(raw,native);
        prisma.retireView(rawView);prisma.retireView(nativeAutoView);
    }
    std::puts("[macro-materials] PASS automatic GPU ICB native MRT base colour height composite");
    for(auto& extra:extras)extra.materials=&composite;
    // Disabling only the fused opt-in preserves CPU analytical shading;
    // GPU-authored selection stays enabled for supported ordinary groups.
#if defined(_WIN32)
    _putenv_s("AIVERSE_MACRO_GPU_ICB","0");
#else
    setenv("AIVERSE_MACRO_GPU_ICB","0",1);
#endif
    // Keep GPU authoring and MDI enabled: only the fused opt-in changed.
    // Restore the exact seed pose for the CPU fallback comparison.
    extras[1].world=mat4::translate({.012f,.010f,0});
    setMrt(false);
    const auto disabled=capture("gpu_icb_fused_disabled",980);
    require(!disabled.gpuIcbSubmissions&&disabled.detailDraws[3]>=3,
        "disabled fused ICB keeps CPU analytical surface");
    prisma.retireView(980);
    require(dev.waitForResourceIdle(),"ICB receiver resources completed");
    releaseModel(dev,*ordinary);releaseModel(dev,*macroModel);
    std::puts("[macro-materials] PASS Metal GPU ICB fused colour grain height composite and opt-out");
}

// Separate full-HD review workload; do not make a short correctness test
// silently expensive. Material names describe procedural swatches, not
// scanned photographs or a claim of artistic realism.
void galleryCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
        RenderDeviceLifetime::Lease lease,const std::filesystem::path& folder){
    using namespace macro_fixture;
    constexpr int width=1920,height=1080;
    struct Pose { const char* name; float halfHeight,yaw,pitch; float3 sun; bool grazing; };
    const std::array<Pose,5> poses{{
        {"overview",.022f,0.f,0.f,{.38f,.42f,.82f},false},
        {"oblique",.0045f,.53f,.20f,{.88f,.24f,.31f},false},
        {"extreme",.0005f,-.27f,.12f,{-.76f,.45f,.34f},false},
        {"grazing",.0012f,1.14f,0.f,{.91f,.18f,.27f},false},
        {"horizon",.00045f,1.42f,0.f,{.91f,.18f,.27f},true},
    }};
    const auto sourceDir=folder/"sources";
    std::filesystem::create_directories(sourceDir);
    std::ofstream metrics(folder/"metrics.csv",std::ios::trunc);
    require(bool(metrics),"gallery metrics destination");
    metrics<<"material,pose,width,height,half_height_m,yaw_rad,pitch_rad,logical_tier,covered_pixels,hdr_changed_pixels,depth_nearer_pixels,depth_max_back_ulps,max_hdr_abs,max_display_delta\n";
    metrics<<std::setprecision(9);
    std::ofstream layouts(folder/"layout2.csv",std::ios::trunc);
    require(bool(layouts),"gallery varied layout report");
    std::ofstream facets(folder/"layout3.csv",std::ios::trunc);
    require(bool(facets),"gallery faceted layout report");
    std::ofstream packing(folder/"layout4.csv",std::ios::trunc);
    require(bool(packing),"gallery packed layout report");
    packing<<"material,pose,width,height,hdr_changed_pixels,depth_changed_pixels,depth_nearer_pixels,depth_max_back_ulps\n";
    std::ofstream shadows(folder/"microshadow.csv",std::ios::trunc);
    require(bool(shadows),"gallery micro-shadow report");
    shadows<<"material,pose,width,height,hdr_changed_pixels,hdr_darkened_pixels,max_hdr_decrease,max_hdr_increase\n";
    shadows<<std::setprecision(9);
    layouts<<"material,pose,width,height,hdr_changed_pixels,depth_changed_pixels,depth_nearer_pixels,depth_max_back_ulps\n";
    facets<<"material,pose,width,height,hdr_changed_pixels,depth_changed_pixels,depth_nearer_pixels,depth_max_back_ulps\n";
    unsigned index=0;
    for(const auto& spec:galleryMaterials){
        auto model=makeGallerySwatch(spec);
        auto pixels=model->images[0].sharedRgba;
        require(bool(pixels),"gallery source normal generation");
        for(size_t i=0;i<model->images.size();++i){
            const auto& image=model->images[i];
            const auto& bytes=i==0?*pixels:image.rgba;
            require(cameraWritePngRgba8((sourceDir/image.name).string(),
                image.width,image.height,bytes),"write actual authored source map");
        }
        require(uploadModel(dev,*model),"gallery Model upload");
        auto material=model->materials;
        ModelImageRollbackPool rollback;
        std::string error;Image preview;
        const auto& normal=model->images[0];
        const std::string normalName=normal.name;
        const bool solved=macro::makeResidentNormalReliefImage(normal,material[0],normalName,preview,&error);
        require(solved,error.empty()?"gallery resident relief solve":error.c_str());
        // Pick a reproducible positive patch for close-ups, not the
        // strongest possible pixel on every individual view.
        float maximum=-1.f;int bestX=0,bestY=0;
        std::vector<uint8_t> heightPreview(size_t(gallerySide)*gallerySide*4);
        for(int y=0;y<gallerySide;++y)for(int x=0;x<gallerySide;++x){
            const size_t i=(size_t(y)*gallerySide+x)*4;
            const float h=macro::decodeDerivedRelief(preview.rgba[i],preview.rgba[i+1],spec.relief);
            const uint8_t grey=galleryByte(.5+.5*h/spec.relief);
            heightPreview[i]=heightPreview[i+1]=heightPreview[i+2]=grey;heightPreview[i+3]=255;
            if(x>=gallerySide/4&&x<3*gallerySide/4&&y>=gallerySide/4&&y<3*gallerySide/4&&h>maximum){
                maximum=h;bestX=x;bestY=y;
            }
        }
        require(maximum>spec.relief*.015f,"nonflat positive derived gallery relief");
        require(cameraWritePngRgba8((sourceDir/(std::string(spec.name)+"-derived-height.png")).string(),
            gallerySide,gallerySide,heightPreview),"write derived height preview");
        {
            ModelImageUploadTransaction tx(dev,rollback,lease);
            const bool ok=macro::stageResidentNormalRelief(dev,tx,*model,material[0],normalName,&error);
            require(ok,error.empty()?"gallery resident relief upload":error.c_str());
            require(tx.commit()==1,"one derived gallery texture published");
        }
        pixels.reset();
        require(macro::residentHeightReliefTexture(dev,*model,material[0]).valid(),"native gallery relief");
        if(spec.granular)require(macro::analyticSurfaceEnabled(material[0].macro),"gallery granular admission");
        auto off=material;off[0].macro={};off[0].macroDerivedHeightTex=-1;
        const float cx=galleryMetres*((bestX+.5f)/gallerySide-.5f);
        const float cy=galleryMetres*((bestY+.5f)/gallerySide-.5f);
        for(unsigned poseIndex=0;poseIndex<poses.size();++poseIndex){
            const auto& pose=poses[poseIndex];
            Camera camera=cameraAt(poseIndex?cx:0.f,poseIndex?cy:0.f,pose.halfHeight);
            camera.yaw=pose.yaw;camera.pitch=pose.pitch;
            renderer.lighting.sunDir=normalize(pose.sun);
            renderer.lighting.sunIntensity=1.1f;
            renderer.lighting.sunColor={1.f,.96f,.9f};
            renderer.lighting.skyColor={.25f,.29f,.34f};
            renderer.lighting.groundColor={.20f,.18f,.16f};
            const auto stem=std::string(spec.name)+"_"+pose.name;
            const uint64_t view=1000+index*poses.size()+poseIndex;
            auto base=captureView(dev,renderer,prisma,*model,&off,camera,width,height,view,
                false,0,(stem+"_off").c_str(),folder,false,false);
            auto on=captureView(dev,renderer,prisma,*model,&material,camera,width,height,view,
                false,0,(stem+"_macro").c_str(),folder,true,false);
            const unsigned tier=selectedZoomTier(on);
            require(tier==(spec.granular?3u:2u),"actual full-HD logical material tier");
            size_t covered=0,nearer=0,changed=0;
            uint32_t backUlps=0,displayMax=0;float hdrMax=0;
            for(size_t p=0;p<base.pixels();++p){
                const float a=base.depthAt(p),b=on.depthAt(p);
                require((a<1.f)==(b<1.f),"gallery preserves source coverage");
                covered+=a<1.f;
                uint32_t x=0,y=0;std::memcpy(&x,&a,sizeof(x));std::memcpy(&y,&b,sizeof(y));
                if(y>x)backUlps=std::max(backUlps,y-x);
                if(x>y+2u)++nearer;
                changed+=std::memcmp(base.hdr.pixels.data()+p*8,on.hdr.pixels.data()+p*8,8)!=0;
                for(unsigned channel=0;channel<4;++channel){
                    const size_t offset=p*8+channel*2;
                    const float h0=decodeHalf(base.hdr.pixels.data()+offset),h1=decodeHalf(on.hdr.pixels.data()+offset);
                    require(std::isfinite(h0)&&std::isfinite(h1),"finite full-HD HDR");
                    hdrMax=std::max(hdrMax,std::abs(h0-h1));
                    const size_t d=p*4+channel;
                    displayMax=std::max(displayMax,uint32_t(std::abs(int(base.display.pixels[d])-int(on.display.pixels[d]))));
                }
            }
            require(covered>0&&backUlps<=2,"gallery relief keeps base depth");
            if(pose.grazing)require(nearer==0,"near-horizon angle preserves native base depth");
            else require(nearer>32&&changed>32,"visible full-HD relief and colour, not fallback");
            metrics<<spec.name<<','<<pose.name<<','<<width<<','<<height<<','<<pose.halfHeight<<','
                   <<pose.yaw<<','<<pose.pitch<<','<<tier<<','<<covered<<','<<changed<<','<<nearer<<','
                   <<backUlps<<','<<hdrMax<<','<<displayMax<<'\n';
            std::printf("[macro-gallery] PASS %s %s extent=1920x1080 tier=%u covered=%zu changed=%zu nearer=%zu backUlps=%u\n",
                spec.name,pose.name,tier,covered,changed,nearer,backUlps);
            if(spec.granular){
                Capture previous;
                for(uint8_t version:{uint8_t(2),uint8_t(3),uint8_t(4)}){
                const auto& reference=version==2?on:previous;
                auto varied=material;varied[0].macro.grain.layoutVersion=version;
                const auto suffix=std::string("_layout")+std::to_string(version);
                require(macro::residentHeightReliefTexture(dev,*model,varied[0])==macro::residentHeightReliefTexture(dev,*model,material[0]),"gallery layout2 same chart");
                auto alternate=captureView(dev,renderer,prisma,*model,&varied,camera,width,height,view,
                    false,0,(stem+suffix).c_str(),folder,true,false);
                require(selectedZoomTier(alternate)==3,"gallery layout2 actual tier");
                size_t differentDepth=0,nearer2=0;
                uint32_t backward2=0;
                for(size_t p=0;p<base.pixels();++p){
                    const float a=base.depthAt(p),b=alternate.depthAt(p);
                    require((a<1.f)==(b<1.f),"gallery layout2 source coverage");
                    uint32_t x=0,y=0;std::memcpy(&x,&a,sizeof(x));std::memcpy(&y,&b,sizeof(y));
                    if(y>x)backward2=std::max(backward2,y-x);
                    if(x>y+2u)++nearer2;
                    differentDepth+=reference.depthAt(p)!=b;
                    for(unsigned channel=0;channel<4;++channel)
                        require(std::isfinite(decodeHalf(alternate.hdr.pixels.data()+p*8+channel*2)),"finite layout2 HDR");
                }
                const auto differentHdr=changedHdr(reference,alternate);
                require(backward2<=2,"gallery layout2 bounded backward depth");
                if(pose.grazing){
                    require(nearer2==0,"gallery layout horizon fallback");
                    equalCapture(reference,alternate,"layout horizon identical to previous layout");
                }else{
                    require(nearer2>32,"gallery layout2 actual positive relief");
                    if(poseIndex==0)require(differentDepth>32&&differentHdr>32,"layout2 changes real overview grains");
                }
                auto& output=version==2?layouts:(version==3?facets:packing);
                output<<spec.name<<','<<pose.name<<','<<width<<','<<height<<','<<differentHdr<<','<<differentDepth<<','<<nearer2<<','<<backward2<<'\n';
                std::printf("[macro-gallery] PASS layout%u %s %s extent=1920x1080 hdrChanged=%zu depthChanged=%zu nearer=%zu backUlps=%u\n",
                    unsigned(version),spec.name,pose.name,differentHdr,differentDepth,nearer2,backward2);
                if(version==3){
                    auto shadowMaterial=varied;shadowMaterial[0].macro.grain.microShadowStrength=.85f;
                    const auto shadow=captureView(dev,renderer,prisma,*model,&shadowMaterial,camera,width,height,view,
                        false,0,(stem+"_microshadow").c_str(),folder,true,false);
                    require(selectedZoomTier(shadow)==3,"gallery micro-shadow actual tier");
                    const auto effect=compareMicroShadows(alternate,shadow);
                    if(pose.grazing)equalCapture(alternate,shadow,"micro-shadow horizon fallback");
                    // The oblique gallery light is a raking direction and
                    // the visible chart spans many cells. Require actual
                    // occlusion there; other poses may contain no blocker.
                    if(poseIndex==1)require(effect.darkened>32,"gallery raking light micro-shadows");
                    shadows<<spec.name<<','<<pose.name<<','<<width<<','<<height<<','<<effect.changed<<','
                           <<effect.darkened<<','<<effect.maxDecrease<<','<<effect.maxIncrease<<'\n';
                    std::printf("[macro-gallery] PASS microshadow %s %s extent=1920x1080 hdrChanged=%zu darkened=%zu depthEqual=1\n",
                        spec.name,pose.name,effect.changed,effect.darkened);
                }
                previous=std::move(alternate);
                }
            }
            prisma.retireView(view);
        }
        require(dev.waitForResourceIdle()&&rollback.drain(dev),"gallery resources completed");
        releaseModel(dev,*model);++index;
    }
    metrics.flush();require(bool(metrics),"complete gallery CSV");
    layouts.flush();require(bool(layouts),"complete gallery layout2 CSV");
    facets.flush();require(bool(facets),"complete gallery layout3 CSV");
    packing.flush();require(bool(packing),"complete gallery layout4 CSV");
    shadows.flush();require(bool(shadows),"complete gallery micro-shadow CSV");
    std::puts("[macro-gallery] PASS microshadow 15 matched full-HD views");
    std::puts("[macro-gallery] PASS layout2 15 matched full-HD views");
    std::puts("[macro-gallery] PASS layout3 15 matched full-HD views");
    std::puts("[macro-gallery] PASS layout4 15 matched full-HD views");
    std::puts("[macro-gallery] PASS five procedural materials, 25 matched full-HD views");
}

// Render the same native grain field twice with only the substrate image changed.
void explicitGrainSubstrateCases(gfx::Device& dev,Renderer3D& renderer,ObservedPrisma& prisma,
                                 const std::filesystem::path& folder,float cameraDistance,bool metricFixture){
    Camera cam=cameraAt(0,0,.002f);
    cam.ortho=false;cam.distance=cameraDistance;cam.fovY=.72f;cam.zNear=.00025f;cam.zFar=.02f;
    const auto sample=[&](const char* name,int tier,bool denseOblique=false,bool fullBound=false){
        std::vector<std::string> warnings;
        auto model=loadModel((folder/(std::string(name)+".gltf")).string(),[](const std::string& path,std::string& bytes){
            std::ifstream f(path,std::ios::binary);if(!f)return false;
            bytes.assign(std::istreambuf_iterator<char>(f),{});return f.good()||f.eof();
        },&warnings);
        require(model&&!model->materials.empty()&&warnings.empty(),"imported explicit grain substrate");
        auto& m=model->materials[0];m.macro.maxDetail=uint8_t(tier);
        if(denseOblique){
            m.macro.grain.layoutVersion=10;m.macro.grain.cellMetres=.0001f;
            m.macro.grain.minDiameter=.00014f;m.macro.grain.maxDiameter=.00018f;
            m.macro.grain.maxHeight=.00004f;m.macro.maxDisplacementMetres=.004f;
        }
        require(m.macro.heightTex>=0&&m.macroDerivedHeightTex<0&&uploadModel(dev,*model)&&
                macro::residentHeightReliefTexture(dev,*model,m).valid(),"using resident authored R8 height");
        if(fullBound){
            const auto height=macro::residentHeightReliefTexture(dev,*model,m);
            for(auto& image:model->images)if(image.tex==height)image.invalidateRayAlphaCoverage();
        }
        const auto label=std::string(name)+"-m"+std::to_string(tier)+(denseOblique?"-swept":"")+(fullBound?"-full-bound":"");
        const auto result=captureView(dev,renderer,prisma,*model,nullptr,cam,256,256,704,false,0,label.c_str(),folder,true);
        require(result.detailDraws[tier]>0,"requested native height/composite shader executed");
        require(dev.waitForResourceIdle(),"finished explicit substrate readback");
        releaseModel(dev,*model);return result;
    };
    Capture previousReal,previousFlat;
    for(int tier:{2,3}){
        const auto real=sample("substrate-real",tier),flat=sample("substrate-flat",tier);
        size_t distinct=0;float maxDifference=0;
        for(size_t p=0;p<real.pixels();++p){
            const auto z=real.depthAt(p),reference=flat.depthAt(p);
            require(std::isfinite(z)&&std::isfinite(reference),"finite substrate D32");
            const auto delta=std::abs(z-reference);
            distinct+=delta>8.f*(std::nextafter(reference,1.f)-reference);
            maxDifference=std::max(maxDifference,delta);
        }
        std::printf("[macro-substrate] tier=%d different D32 %zu/%zu max %.9g\n",tier,distinct,real.pixels(),maxDifference);
        require(distinct>real.pixels()/100&&changedHdr(real,flat)>64,"native substrate drives actual D32 and HDR");
        if(metricFixture){
            require(distinct==real.pixels(),"uniform physical substrate covers every 1 mm fragment");
            const auto badReal=sample("substrate-miscalibrated-real",tier);
            const auto badFlat=sample("substrate-miscalibrated-flat",tier);
            require(badReal.depth==badFlat.depth,"incompatible metric chart still rejects both height sources");
        }
        if(tier==2){previousReal=real;previousFlat=flat;}
        else{
            size_t onReal=0,onFlat=0;
            std::vector<std::pair<float,bool>> elevations;
            elevations.reserve(real.pixels());
            for(size_t p=0;p<real.pixels();++p){
                const bool protrudes=real.depthAt(p)<previousReal.depthAt(p);
                onReal+=protrudes;elevations.emplace_back(previousReal.depthAt(p),protrudes);
                onFlat+=flat.depthAt(p)<previousFlat.depthAt(p);
            }
            std::printf("[macro-substrate] protruding grains D32 real %zu flat %zu / %zu\n",onReal,onFlat,real.pixels());
            require(onFlat>100&&onReal>100,"grain depth protrudes over both actual substrates");
            std::stable_sort(elevations.begin(),elevations.end(),[](auto a,auto b){return a.first>b.first;});
            for(size_t q=0;q<4;++q){
                size_t count=0;
                for(size_t i=q*elevations.size()/4;i<(q+1)*elevations.size()/4;++i)count+=elevations[i].second;
                std::printf("[macro-substrate] substrate D32 quartile %zu protruding %zu/%zu\n",
                            q+1,count,elevations.size()/4);
            }
        }
    }
    if(metricFixture){
        // The large authored height envelope saturates substrate travel.
        // On this low plateau the dense grains must still move real D32.
        cam.yaw=.9272952f;cam.fovY=.30f;
        const auto base=sample("substrate-flat",2,true);
        const auto grains=sample("substrate-flat",3,true);
        const auto full=sample("substrate-flat",3,true,true);
        size_t equalOwners=0,closeDepth=0;
        for(size_t p=0;p<base.pixels();++p){
            const bool grain=grains.depthAt(p)<base.depthAt(p)-1e-6f;
            equalOwners+=grain==(full.depthAt(p)<base.depthAt(p)-1e-6f);
            closeDepth+=std::abs(grains.depthAt(p)-full.depthAt(p))<2e-6f;
        }
        std::printf("[macro-substrate] certified/full equivalent owners %zu depth %zu/%zu\n",
                    equalOwners,closeDepth,base.pixels());
        require(equalOwners==base.pixels()&&closeDepth==base.pixels(),"bounded search retains full-bound owners and D32");
        size_t raised=0;
        for(size_t p=0;p<base.pixels();++p)
            raised+=grains.depthAt(p)<base.depthAt(p)-1e-6f;
        std::printf("[macro-substrate] dense swept plateau protruding %zu/%zu\n",raised,base.pixels());
        require(raised>base.pixels()/8,"dense neighbours protrude at oblique view despite conservative height bound");
        // Both dense tiers use the same height field below the ordinary
        // height-only cutoff while the camera still resolves its texels.
        cam.yaw=std::acos(.10f);cam.fovY=.12f;cam.zNear=.000025f;
        for(int tier:{2,3}){
            const auto mapped=sample("substrate-real",tier,true);
            const auto level=sample("substrate-flat",tier,true);
            size_t different=0;
            for(size_t p=0;p<mapped.pixels();++p)different+=std::abs(mapped.depthAt(p)-level.depthAt(p))>1e-6f;
            std::printf("[macro-substrate] dense grazing tier %d distinct D32 %zu/%zu\n",tier,different,mapped.pixels());
            require(different>mapped.pixels()/2,"resolved authored substrate anchors dense grains at grazing angle");
        }
    }
}
#include "MacroParticleMixNative.h"

} // namespace

int aiverseMain(int argc,char** argv){
    std::puts("CTEST_FULL_OUTPUT");
    require(argc==3||argc==4,"capture directory, dedicated/pooled mode and optional gallery");
    const bool gallery=argc==4&&std::strcmp(argv[3],"gallery")==0;
    const bool icb=argc==4&&std::strcmp(argv[3],"icb")==0;
    const bool particleMix=argc==4&&std::strcmp(argv[3],"particle-mix")==0;
    const bool metricFixture=argc==4&&std::strcmp(argv[3],"substrate-metric")==0;
    const bool substrateNear=metricFixture||(argc==4&&std::strcmp(argv[3],"substrate-1mm")==0);
    const bool substrate=substrateNear||(argc==4&&std::strcmp(argv[3],"substrate")==0);
    require(argc==3||gallery||icb||particleMix||substrate,"known optional fixture mode");
    const bool pooled=std::strcmp(argv[2],"pooled")==0;
    require(pooled||std::strcmp(argv[2],"dedicated")==0,"explicit geometry allocation mode");
    require(!gallery||!pooled,"gallery uses dedicated source storage");
    require(!icb||pooled,"ICB fixture requires explicitly enabled Metal indirect backend");
    require(!std::getenv("AIVERSE_MACRO_LOCAL_TILES")||
        std::strcmp(std::getenv("AIVERSE_MACRO_LOCAL_TILES"),"1")!=0,"explicit opt-in only");
    #if defined(AIVERSE_MACRO_TEST_VULKAN)
    std::string error;auto device=gfx::createVulkanDevice({},&error);
    if(!device){std::fprintf(stderr,"[macro-materials] Vulkan unavailable: %s\n",error.c_str());return 77;}
    require(device->info().backend==gfx::Backend::Vulkan,"native Vulkan backend");
    require(!pooled||device->supportsMultiDrawIndirect(),"Vulkan pooled capability");
    #else
    auto device=gfx::createMetalDevice(nullptr);
    require(device&&device->info().backend==gfx::Backend::Metal,"real Metal backend");
    require(device->supportsMultiDrawIndirect()==pooled,"explicit Metal MDI capability matches fixture mode");
    #endif
    auto& dev=*device;
    std::printf(gallery?"[macro-gallery] device: %s\n":"[macro-materials] device: %s\n",dev.info().name.c_str());
    RenderDeviceLifetime lifetime(dev);
    Renderer3D renderer;ObservedPrisma prisma;
    renderer.setGpuDeviceLease(lifetime.lease());prisma.setGpuDeviceLease(lifetime.lease());
    require(renderer.init(dev)&&prisma.init(dev),"real Renderer3D / PRISMA");
    renderer.setShadowQuality(ShadowQuality::Off);renderer.setMaterialQuality(MaterialQuality::High);
    renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);
    renderer.setGpuAuthoredDrawEnabled(false);renderer.setModelLodEnabled(false);
    renderer.setModelReflectionsEnabled(false);renderer.setTraceEnabled(false);
    renderer.setSceneSelectionOutline(false);
    renderer.setStaticCrossModelBatchMode(Renderer3D::StaticCrossModelBatchMode::Forbid);
    renderer.lighting.fogDensity=0;renderer.lighting.tonemap=true;
    renderer.lighting.sunDir=normalize(float3{.35f,.45f,.85f});
    PrismaSettings settings;settings.hdr=HdrMode::On;
    prisma.setQuality(PrismaQuality::High);prisma.setSettings(settings);
    require(prisma.active(),"HDR PRISMA active");
    const std::filesystem::path folder(argv[1]);std::filesystem::create_directories(folder);
    if(substrate)explicitGrainSubstrateCases(dev,renderer,prisma,folder,substrateNear?.001f:.003f,metricFixture);
    else if(particleMix)particleMixCases(dev,renderer,prisma,folder);
    else if(gallery)galleryCases(dev,renderer,prisma,lifetime.lease(),folder);
    else if(icb){
        surfaceRayBatchCases(dev,renderer,prisma,folder,true);
        gpuIcbReceiverCases(dev,renderer,prisma,lifetime.lease(),folder);
    }
    else{
        surfaceRayCases(dev,renderer,prisma,folder,pooled);
        surfaceRayBatchCases(dev,renderer,prisma,folder,false);
        materialCases(dev,renderer,prisma,lifetime.lease(),folder,pooled);
        fineSheetCases(dev,renderer,prisma,folder,pooled);
        strataCases(dev,renderer,prisma,folder,pooled);
    }
    require(dev.waitForResourceIdle(),"real idle before teardown");
    renderer.shutdown();prisma.shutdown();lifetime.retire();
    std::puts(gallery?"[macro-gallery] native gallery PASS":
        icb?"[macro-materials] native GPU ICB receiver fixture PASS":
        "[macro-materials] native material and portable STRATA scene PASS");
    return 0;
}
