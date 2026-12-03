// Stage 18B2a: native GPU scoped timing + moving multi-view MACRO load.
// The existing 18B1 pixel oracle is separate. NO image/geometry readback,
// explicit idle wait or CPU timing inside the measured submissions.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/RenderDeviceLifetime.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "MacroRendererTestScene.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
constexpr int side=192;
constexpr unsigned views=3,warmup=24,measured=60,frames=warmup+measured;
constexpr unsigned phases=3;
constexpr unsigned requests=phases*frames*views;
constexpr uint64_t maxSamples=2ull*macro::screenTileSide*macro::screenTileSide*16;
constexpr std::array<const char*,phases> phaseNames{"material_off","native_analytic","local_replay"};
constexpr std::array<uint64_t,views> viewIds{101,202,303};
constexpr unsigned minimumValid=54; // 90% of each measured view; never replace invalid timestamps

void require(bool ok,const char* why){
    if(ok)return;
    std::fprintf(stderr,"[macro-multiview] FAIL %s\n",why);
    std::fflush(nullptr);std::abort();
}
struct Row {
    bool requested=false,received=false,valid=false;
    double ms=0;
    Renderer3D::MacroLocalTileStats macroStats{};
    uint32_t blockers=0,demand=0;
    uint64_t rendererBytes=0,prismaBytes=0;
    size_t unknownRenderer=0,unknownPrisma=0;
};
constexpr size_t rowIndex(unsigned phase,unsigned frame,unsigned view){
    return (size_t(phase)*frames+frame)*views+view;
}

// Only this fixture owns the scoped timing queue. Record by unique tag,
// never reuse a stale query for another camera or infer time from FPS.
// Feed the latest completed LOCAL query per view to the actual governor.
void poll(gfx::Device& dev,Prisma& prisma,std::vector<Row>& rows,
          std::array<uint64_t,views>& lastFed){
    std::array<uint64_t,views> newest{};
    for(const auto& timing:dev.takeGpuScopeTimings()){
        require(timing.tag>0&&timing.tag<=rows.size(),"unexpected scoped query tag");
        const size_t index=size_t(timing.tag-1);
        auto& row=rows[index];
        require(row.requested&&!row.received,"duplicate or unsolicited scoped query");
        row.received=true;
        row.valid=timing.valid&&std::isfinite(timing.milliseconds)&&timing.milliseconds>0&&timing.milliseconds<=250;
        if(!row.valid)continue;
        row.ms=timing.milliseconds;
        const unsigned phase=unsigned(index/(frames*views));
        const unsigned view=unsigned(index%views);
        if(phase==2&&timing.tag>lastFed[view])
            newest[view]=std::max(newest[view],timing.tag);
    }
    for(unsigned view=0;view<views;++view)if(newest[view]){
        const auto& row=rows[size_t(newest[view]-1)];
        // PRISMA also checks real completion-fence freshness.
        prisma.acceptViewGpuTiming(viewIds[view],row.ms);
        lastFed[view]=newest[view];
    }
}

Camera cameraFor(unsigned frame,unsigned view){
    // Identical trajectory for all three phases: approach, pan, retreat.
    // 10x orthographic zoom with the metric surface always in view.
    const float t=float(frame)/float(frames-1);
    const float triangle=1.f-std::abs(2.f*t-1.f);
    Camera camera;
    camera.target={.003f*float(int(view)-1)+.0004f*std::sin(t*6.283185307f),0,0};
    camera.distance=1.f;camera.yaw=0;camera.pitch=0;camera.ortho=true;
    camera.orthoHalfHeightOverride=.006f*std::pow(.1f,triangle);
    return camera;
}

void renderView(gfx::Device& dev,Renderer3D& renderer,Prisma& prisma,
                const Model& model,const std::vector<Material>& off,
                const gfx::PassDesc& output,unsigned phase,unsigned frame,unsigned view,
                std::vector<Row>& rows){
    const auto index=rowIndex(phase,frame,view);
    auto& row=rows[index];
    const uint64_t tag=uint64_t(index)+1;
    require(dev.beginGpuScope(tag),"native per-view GPU timestamp scope unavailable");
    row.requested=true;
    prisma.setViewId(viewIds[view]);
    renderer.setPresentationTime(float(frame)/60.f);
    renderer.beginScene(cameraFor(frame,view),side,side);
    renderer.clearModelError();
    ModelDraw draw;draw.model=&model;draw.world=mat4::identity();
    if(phase==0)draw.materials=&off;
    renderer.drawModel(draw);
    if(phase==2)require(renderer.enableMacroLocalTiles(maxSamples,2),"local replay admission");
    renderer.render(output,&prisma);
    row.macroStats=renderer.macroLocalTileStats();
    row.blockers=renderer.macroOpaqueReplayBlockers();
    row.demand=renderer.macroTileDemandStats().uniqueTiles;
    if(!renderer.modelError().empty())
        std::fprintf(stderr,"[macro-multiview] model error: %s\n",renderer.modelError().c_str());
    require(renderer.modelError().empty(),"real model pipeline");
    renderer.resolvePrisma();
    dev.endPass();
    dev.endGpuScope();
    // Metadata accounting is outside the GPU scope; it is not readback.
    const auto memory=renderer.residentMemoryStats();
    const auto postMemory=prisma.memoryStats();
    row.rendererBytes=memory.liveTextureKnownBytes+memory.liveBufferKnownBytes;
    row.prismaBytes=postMemory.liveKnownBytes;
    row.unknownRenderer=memory.unknownTextures+memory.unknownBuffers;
    row.unknownPrisma=postMemory.unknownTextures;
    const auto& s=row.macroStats;
    if(phase!=2){
        require(!s.encoded,"reference unexpectedly used local replay");
    }else{
        if(row.blockers||s.unsupportedScene||s.failed||s.scratchUnavailable||!row.demand){
            std::fprintf(stderr,"[macro-multiview] frame=%u view=%u demand=%u blockers=%u "
                "unsupported=%u failed=%u scratchUnavailable=%u grant=%u\n",
                frame,view,row.demand,row.blockers,unsigned(s.unsupportedScene),
                s.failed,s.scratchUnavailable,s.fairness.jobs);
            require(false,"eligible scene must not fail local replay");
        }
        require(s.encoded==s.planned&&s.encoded<=s.fairness.jobs&&
                s.encodedSamples<=s.adaptiveSampleBudget&&
                !s.fairness.duplicate&&!s.fairness.registryFull,
                "encoded work within current view grant");
        if(frame>=2)require(s.fairness.previousContenders==views&&s.encoded<=1,
                            "three-view rotating roster / one job per admitted view");
    }
}

double percentile(const std::vector<double>& sorted,unsigned percent){
    require(!sorted.empty()&&percent>=1&&percent<=100,"valid timing percentile input");
    return sorted[(sorted.size()*percent+99u)/100u-1u];
}

void summarize(const std::vector<Row>& rows){
    for(unsigned phase=0;phase<phases;++phase){
        uint64_t phaseRendererBytes=0,phasePrismaBytes=0;
        size_t unknownRenderer=0,unknownPrisma=0;
        for(unsigned view=0;view<views;++view){
            std::vector<double> times;
            unsigned grantedFrames=0,freshFrames=0,deferredFrames=0,invalid=0,missing=0;
            unsigned maxGap=0,gap=0;
            uint64_t tiles=0,samples=0,reused=0,created=0;
            std::array<unsigned,4> tiers{};
            for(unsigned frame=warmup;frame<frames;++frame){
                const auto& row=rows[rowIndex(phase,frame,view)];
                if(row.valid)times.push_back(row.ms);
                else if(row.received)++invalid;
                else ++missing;
                phaseRendererBytes=std::max(phaseRendererBytes,row.rendererBytes);
                phasePrismaBytes=std::max(phasePrismaBytes,row.prismaBytes);
                unknownRenderer=std::max(unknownRenderer,row.unknownRenderer);
                unknownPrisma=std::max(unknownPrisma,row.unknownPrisma);
                const auto& s=row.macroStats;
                tiles+=s.encoded;samples+=s.encodedSamples;
                if(s.encoded){++grantedFrames;gap=0;}else{++gap;maxGap=std::max(gap,maxGap);}
                freshFrames+=unsigned(s.adaptive.timingFresh);
                deferredFrames+=unsigned(s.fairness.deferred);
                const auto tier=unsigned(s.adaptive.tier);
                require(tier<tiers.size(),"valid replay tier");
                ++tiers[tier];
                reused+=s.scratch.reusedTextures+s.scratch.reusedBuffers;
                created+=s.scratch.createdTextures+s.scratch.createdBuffers;
            }
            std::printf("[macro-multiview] timing phase=%s view=%llu valid=%zu/%u invalid=%u missing=%u\n",
                        phaseNames[phase],static_cast<unsigned long long>(viewIds[view]),
                        times.size(),measured,invalid,missing);
            require(times.size()>=minimumValid,"at least 90% valid native GPU scopes per measured view");
            std::sort(times.begin(),times.end());
            double sum=0;for(double ms:times)sum+=ms;
            std::printf("[macro-multiview] gpu_ms phase=%s view=%llu mean=%.6f p50=%.6f p95=%.6f max=%.6f\n",
                phaseNames[phase],static_cast<unsigned long long>(viewIds[view]),
                sum/double(times.size()),percentile(times,50),percentile(times,95),times.back());
            if(phase==2){
                std::printf("[macro-multiview] admission view=%llu grantedFrames=%u/%u deferred=%u maxGap=%u "
                    "fresh=%u tiles=%llu samples=%llu reused=%llu created=%llu tiers=%u,%u,%u,%u\n",
                    static_cast<unsigned long long>(viewIds[view]),grantedFrames,measured,deferredFrames,maxGap,
                    freshFrames,static_cast<unsigned long long>(tiles),static_cast<unsigned long long>(samples),
                    static_cast<unsigned long long>(reused),static_cast<unsigned long long>(created),
                    tiers[0],tiers[1],tiers[2],tiers[3]);
                require(grantedFrames>0,"every requesting camera eventually encodes local work");
                require(freshFrames>0,"governor consumed real completed per-view timing");
            }
        }
        std::printf("[macro-multiview] known_memory phase=%s rendererPeakBytes=%llu prismaPeakBytes=%llu "
                    "rendererUnknown=%zu prismaUnknown=%zu\n",phaseNames[phase],
                    static_cast<unsigned long long>(phaseRendererBytes),static_cast<unsigned long long>(phasePrismaBytes),
                    unknownRenderer,unknownPrisma);
    }
    std::puts("[macro-multiview] PASS completed scoped GPU timings, moving views and bounded rotating admission");
}

} // namespace

int aiverseMain(int,char**){
    std::puts("CTEST_FULL_OUTPUT");
    require(!std::getenv("AIVERSE_MACRO_LOCAL_TILES")||
            std::strcmp(std::getenv("AIVERSE_MACRO_LOCAL_TILES"),"1")!=0,
            "disable inherited global local tile opt-in");
    auto device=gfx::createMetalDevice(nullptr);
    require(device&&device->info().backend==gfx::Backend::Metal,"real Metal backend");
    auto& dev=*device;
    std::printf("[macro-multiview] device: %s\n",dev.info().name.c_str());
    RenderDeviceLifetime lifetime(dev);
    Renderer3D renderer;Prisma prisma;
    renderer.setGpuDeviceLease(lifetime.lease());prisma.setGpuDeviceLease(lifetime.lease());
    require(renderer.init(dev)&&prisma.init(dev),"real Renderer3D / PRISMA");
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
    auto model=macro_fixture::makeScene();
    require(uploadModel(dev,*model)&&model->images[0].tex.valid(),"actual PBR model upload");
    auto off=model->materials;off[0].macro={};
    std::array<gfx::PassDesc,views> outputs{};
    for(auto& output:outputs){
        gfx::TextureDesc target;target.width=side;target.height=side;
        target.renderTarget=true;target.format=gfx::PixelFormat::RGBA8;
        output.colorTarget=dev.createTexture(target);
        target.format=gfx::PixelFormat::Depth;output.depthTarget=dev.createTexture(target);
        require(output.colorTarget.valid()&&output.depthTarget.valid(),"separate per-view output targets");
    }
    std::vector<Row> rows(requests);
    std::array<uint64_t,views> lastFed{};
    for(unsigned phase=0;phase<phases;++phase){
        std::printf("[macro-multiview] phase=%s warmup=%u measured=%u views=%u extent=%dx%d\n",
                    phaseNames[phase],warmup,measured,views,side,side);
        for(unsigned frame=0;frame<frames;++frame){
            dev.beginFrame(side,side);
            poll(dev,prisma,rows,lastFed);
            require(dev.gpuHealthy()&&dev.gpuSubmissionFence()!=0,"live native GPU submission");
            unsigned tiles=0;
            // Deliberately keep the same render order; late cameras must
            // receive reserved work without relying on a shuffled host.
            for(unsigned view=0;view<views;++view){
                renderView(dev,renderer,prisma,*model,off,outputs[view],phase,frame,view,rows);
                tiles+=rows[rowIndex(phase,frame,view)].macroStats.encoded;
            }
            if(phase==2)require(tiles<=macro::stableTileScratchJobsPerSubmission,
                                "shared submission cap across all three views");
            dev.endFrame();
        }
    }
    // Only after the last measured submission: drain real query completion.
    require(dev.waitForResourceIdle()&&dev.gpuHealthy(),"GPU completion before analysis / teardown");
    poll(dev,prisma,rows,lastFed);
    summarize(rows);
    renderer.shutdown();prisma.shutdown();releaseModel(dev,*model);
    for(const auto& output:outputs){
        dev.destroyTexture(output.colorTarget);dev.destroyTexture(output.depthTarget);
    }
    lifetime.retire();
    std::puts("[macro-multiview] native multi-view timing fixture PASS");
    return 0;
}
