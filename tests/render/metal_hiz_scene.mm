// Standalone Renderer3D A/B/A scene. See tools/strata/metal-hiz-scene.py.
#include "engine/render/Renderer3D.h"
#include "engine/render/Model.h"
#include "engine/render/GlobalGeometryPool.h"
#include "engine/render/StrataCooked.h"
#include "engine/render/StrataPortableRender.h"
#import <QuartzCore/CAMetalLayer.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <numeric>
#include <stdexcept>
#include <vector>
using namespace aiverse;
using namespace aiverse::render;
namespace {
constexpr int W=960,H=540,frames=96,warm=64,snapshots=16;
using Clock=std::chrono::steady_clock;
using Pixels=std::vector<uint8_t>;
using Film=std::array<Pixels,snapshots>;
double ms(Clock::time_point t){return std::chrono::duration<double,std::milli>(Clock::now()-t).count();}
void check(bool ok,const std::string& reason){if(!ok)throw std::runtime_error(reason);}
double quantile(std::vector<double> v,double q){
    std::sort(v.begin(),v.end());return v.at(size_t(std::ceil(q*v.size()))-1);
}
void makeTile(Model& m,int n,bool lod=false) {
    m.batching.autoLod=false;
    m.path=n==1?"wall":"relief";
    Material mat;mat.doubleSided=true;mat.roughness=.88f;
    m.materials.push_back(mat);
    for(int j=0;j<=n;++j)for(int i=0;i<=n;++i){
        float x=float(i)/n,y=float(j)/n;
        ModelVertex v{};
        v.pos={x-.5f,y-.5f,n==1?0.f:.08f*std::sin(16*x)*std::sin(16*y)};
        v.nrm={0,0,1};v.uv={x,y};m.vertices.push_back(v);
        if(i<n&&j<n){
            uint32_t a=j*(n+1)+i,b=a+n+1;
            m.indices.insert(m.indices.end(),{a,a+1,b,b,a+1,b+1});
        }
    }
    Primitive p{};p.material=0;p.indexCount=m.indices.size();p.vertexCount=m.vertices.size();
    p.boundsMin={-.5f,-.5f,-.081f};p.boundsMax={.5f,.5f,.081f};
    MeshDef mesh;mesh.primitives.push_back(p);mesh.boundsMin=p.boundsMin;mesh.boundsMax=p.boundsMax;
    m.meshes.push_back(mesh);
    if(lod) {
        // Four authored index grids share one material and vertex stream.
        check(n>=8 && n%8==0,"LOD grid requires multiples of eight");
        const float thresholds[]={50.f,35.f,22.f};
        for(int level=0;level<3;++level){
            const uint32_t step=2u<<level;
            auto& far=mesh.primitives.front();
            far.firstIndex=uint32_t(m.indices.size());
            for(uint32_t j=0;j<uint32_t(n);j+=step)for(uint32_t i=0;i<uint32_t(n);i+=step){
                const uint32_t a=j*(n+1)+i,b=a+step*(n+1);
                m.indices.insert(m.indices.end(),{a,a+step,b,b,a+step,b+step});
            }
            far.indexCount=uint32_t(m.indices.size())-far.firstIndex;
            m.meshes[0].lods.push_back({level+1,thresholds[level],{}});
            m.meshes.push_back(mesh);
        }
    }
    Node node;node.mesh=0;m.nodes.push_back(node);m.finalize();
}
void save(const Pixels& image,const std::string& file){
    std::ofstream f(file,std::ios::binary);f<<"P6\n"<<W<<" "<<H<<"\n255\n";
    for(size_t i=0;i<image.size();i+=4)f.write(reinterpret_cast<const char*>(&image[i]),3);
    check(bool(f),"image write");
}
template<class Device> uint64_t tableDraws(const Device& d){
    if constexpr(requires { d.meshletTableDrawCount(); })return d.meshletTableDrawCount();
    return 0;
}
template<class Device> bool requiresTables(const Device& d){
    if constexpr(requires { d.meshletTableDrawCount(); })return true;
    return false;
}
void leg(gfx::Device& d,int run,Film& baseline,const std::string& out,int segments,bool meshTest,bool lodTest=false,bool combined=false){
    const bool hiz=!meshTest&&(!lodTest||combined)&&run==1;
    const bool gpuLod=lodTest&&run==1;
    const bool mesh=meshTest&&run==1;
    const char* cycles=std::getenv("BENCH_CYCLES");
    const int timedFrames=frames*(cycles?std::clamp(std::atoi(cycles),1,10):1);
    auto renderer=std::make_unique<Renderer3D>();auto& r=*renderer;
    check(r.init(d),"init: "+d.lastError());
    r.setProfiling(true);r.setShadowQuality(ShadowQuality::Off);
    r.setTraceEnabled(false);r.setModelReflectionsEnabled(false);
    const bool instancing=std::getenv("BENCH_INSTANCING")!=nullptr;
    const bool invalidMeshRange=meshTest && instancing && std::getenv("BENCH_MESH_BAD_RANGE");
    const bool grouped=std::getenv("BENCH_UNMERGED")==nullptr;
    r.setModelMultiDrawEnabled(!meshTest);
    r.setModelInstancingEnabled(instancing);
    if(meshTest && instancing) {
        if(const char* limit=std::getenv("BENCH_MESH_BATCH"))
            r.setInstanceLimit(std::clamp(std::atoi(limit),2,256));
        std::printf("mesh_capacity=%u tail=%u\n",r.instanceLimit(),1728u%r.instanceLimit());
    }
    r.setGpuAuthoredDrawEnabled(lodTest?gpuLod:!meshTest);r.setGpuTwoPassOcclusionEnabled(hiz);
    if(lodTest){r.setModelLodEnabled(true);r.setModelLodFadeWidth(.15f);}
    r.setStaticCrossModelBatchMode(Renderer3D::StaticCrossModelBatchMode::Forbid);
    r.lighting.fogDensity=0;
    Model relief,wall;makeTile(relief,segments,lodTest);makeTile(wall,1);
    Model alias;
    strata::ModelAsset asset;
    strata::PortableSource portable;
    strata::PortableCompactBuffer compact;
    check(uploadModel(d,wall),"wall upload");
    if(meshTest){
        // Prepare once outside the timed loop. Draw a frozen full-detail cut
        // in both variants so neither LOD nor camera updates change geometry.
        strata::prepareStrataOnlySource(relief);
        strata::ModelAsset cooked;
        strata::BuildOptions opts{};
        std::string why;
        if(!strata::buildModelAsset(relief,opts,cooked,&why,true,true))throw std::runtime_error("cook: "+why);
        const auto key=strata::cookKey(relief,opts,true,true);
        const auto bytes=strata::encodeCookedAsset(cooked,key);
        if(!strata::decodeCookedAsset(bytes,key,asset,&why))throw std::runtime_error("archive: "+why);
        check(uploadModelToGeometryPool(d,relief),"upload pooled relief");
        portable.setCompactSelection(grouped);
        if(!portable.stage(d,relief,asset,&why))throw std::runtime_error("stage: "+why);
        portable.setMergeAdjacentClusters(grouped);
        if(!portable.prepareModel(mat4{}, {},true,alias,&why,nullptr,0.f,grouped?&compact:nullptr))throw std::runtime_error("alias: "+why);
        auto& prims=alias.meshes.at(0).primitives;
        if(invalidMeshRange) {
            check(grouped && 1728u%r.instanceLimit()!=1,"bad-range check requires full instanced groups");
            for(auto& p:prims)p.meshletRange.first=UINT32_MAX;
        }
        size_t count=0;for(auto& p:prims)count+=p.indexCount;
        check(count==size_t(6*segments*segments),"full-detail cut changed");
        std::printf("archive_bytes=%zu index_and_table_bytes=%zu compact_bytes=%zu alias_ranges=%zu leaf_meshlets=%zu\n",
            bytes.size(),portable.gpuIndexBytes(),compact.capacityBytes,prims.size(),asset.primitives.at(0).geometry.meshlets.size());
    }else check(uploadModel(d,relief),"relief upload");
    std::vector<ModelDraw> scene;
    for(int z=0;z<3;++z)for(int y=0;y<18;++y)for(int x=0;x<32;++x){
        ModelDraw draw{};draw.model=meshTest?&alias:&relief;draw.flags=kDrawStatic;
        draw.world=mat4::translate({1.12f*(x-15.5f)+.18f*z,1.12f*(y-8.5f),-2.f*z});
        draw.tint={.2f+.35f*z,.2f+.08f*((x+3*y)%9),.23f+.11f*(y%6),1};
        scene.push_back(draw);
    }
    for(int i=-3;i<=3;++i){
        ModelDraw draw{};draw.model=&wall;draw.flags=kDrawStatic;
        draw.world=mat4::translate({i*5.f,0,8})*mat4::scale({3.75f,19.f,1.f});
        draw.tint={.1f,.16f,.22f,1};scene.push_back(draw);
    }
    gfx::TextureDesc td{};td.width=W;td.height=H;td.renderTarget=true;
    gfx::PassDesc pass{};pass.colorTarget=d.createTexture(td);td.format=gfx::PixelFormat::Depth;
    pass.depthTarget=d.createTexture(td);check(pass.colorTarget.valid()&&pass.depthTarget.valid(),"targets");
    std::vector<double> cpu,gpu,draws,slots,sceneMs,selectMs,sortMs,drawMs,upload;Film captures;
    // Count API submissions separately from the logical slots retested on GPU.
    // A single ICB execution can cover many nonempty commands.
    std::vector<double> submissionRatios;
    size_t maxTransitions=0,maxCoarse=0,maxGpuLod=0,transitionFrames=0;
    auto collect=[&](){for(auto t:d.takeGpuTimings()){check(t.valid&&t.milliseconds>0,"GPU timestamp failed");gpu.push_back(t.milliseconds);}};
    auto render=[&](int frame,int snap,bool timed){
        @autoreleasepool {
            check(d.beginOffscreenFrame(),"offscreen frame");
            const auto meshStart=d.meshDrawCount(),tableStart=tableDraws(d);
            auto start=Clock::now();
            Camera c;c.distance=30;c.pitch=0;c.yaw=0;c.fovY=.85f;
            c.target.x=4.3f*std::sin(6.2831853f*frame/frames);
            if(lodTest)c.distance=30.f+7.f*std::cos(6.2831853f*frame/frames);
            r.beginScene(c,W,H);for(auto& item:scene)r.drawModel(item);
            const double setupMs=ms(start);
            r.render(pass);d.endPass();
            auto stats=r.gpuModelDrawStats();
            check(r.modelError().empty(),"model: "+r.modelError());
            const auto meshNow=d.meshDrawCount()-meshStart,tableNow=tableDraws(d)-tableStart;
            if(meshTest){
                const auto expected=instancing ? (1728u+r.instanceLimit()-1)/r.instanceLimit() : 1728u;
                const bool hardware=mesh && !invalidMeshRange;
                const bool batched=grouped ? meshNow==expected : meshNow>=expected;
                check(hardware ? (instancing ? batched : meshNow>1000) : meshNow==0,
                    "incorrect mesh shader route: "+std::to_string(meshNow));
                if(instancing && grouped)check(r.profile().draws[1]==expected+(7u+r.instanceLimit()-1)/r.instanceLimit(),
                                    "indexed and mesh controls must share the same instance groups");
                if(requiresTables(d)&&std::getenv("BENCH_ALLOW_FALLBACK")==nullptr)check(tableNow==meshNow,"mesh draws missed archive tables: "+std::to_string(tableNow)+"/"+std::to_string(meshNow));
                if(timed&&frame==0&&draws.empty())std::printf("mesh_draws=%llu table_draws=%llu table_api=%d\n",
                    (unsigned long long)meshNow,(unsigned long long)tableNow,requiresTables(d));
            }else if(lodTest) {
                check(meshNow==0,"LOD comparison must isolate mesh shaders");
                if(gpuLod)check(stats.prepared && stats.gpuLodEligible>500 && stats.submitted>=stats.gpuLodEligible,
                    "missing GPU LOD submissions: "+std::to_string(stats.gpuLodEligible)+"/"+std::to_string(stats.submitted));
                else check(!stats.prepared && !stats.submitted,"CPU control used GPU indirect");
                if(timed){
                    maxGpuLod=std::max(maxGpuLod,size_t(stats.gpuLodEligible));
                    maxTransitions=std::max(maxTransitions,size_t(r.profile().lodTransitionNodes));
                    maxCoarse=std::max(maxCoarse,size_t(r.profile().lodNodes));
                    transitionFrames+=r.profile().lodTransitionNodes>0;
                }
            }else check(stats.prepared&&stats.submitted>1000,"indirect draws="+std::to_string(stats.submitted)+" eligible="+std::to_string(stats.eligible));
            if(timed){
                if(sceneMs.size()<size_t(timedFrames)){
                    sceneMs.push_back(setupMs);
                    selectMs.push_back(r.profile().selectMs[1]);
                    sortMs.push_back(r.profile().sortMs[1]);
                    drawMs.push_back(r.profile().drawMs[1]);
                    upload.push_back(double(stats.uploadBytes));
                }
                check(d.timeGpuFrame(frame+1),"timing rejected");
                draws.push_back(r.profile().draws[1]);slots.push_back(r.gpuOcclusionRetestSlots());
                // Camera motion changes frustum membership. A settled LOD
                // item reserves two slots, a fading item or wall reserves one.
                // Every logical early slot must be retested exactly once.
                // The fixed relief workload contains long homogeneous runs
                // whose two passes together must beat single-slot encoding.
                if(hiz&&!lodTest)check(r.profile().draws[1]<stats.submitted,"Hi-Z batches not submitted");
                const auto replay=r.gpuOcclusionRetestSlots();
                if(hiz&&combined){
                    const auto submissions=r.profile().draws[1];
                    check(stats.gpuIcbPrepared>=2 && stats.gpuEncodedSubmissions>=2 &&
                          !stats.gpuIcbExecuteFailed,"missing early/late ordered LOD execution");
                    check(replay>=stats.submitted && replay<=2*stats.submitted &&
                          submissions>0 && submissions<=2*replay,"incomplete LOD pair replay");
                    if(submissionRatios.size()<size_t(timedFrames))
                        submissionRatios.push_back(double(submissions)/(2.0*replay));
                }else check(replay==(hiz?stats.submitted:0),"unexpected replay count");
            }
            if(snap>=0)check(d.readTextureAsync(pass.colorTarget,{},[&captures,snap](auto image){
                if(image.success())captures[snap]=std::move(image.pixels);
            }),"capture rejected");
            d.endFrame();
            if(timed)cpu.push_back(ms(start));
            collect();
        }
    };
    for(int i=-warm;i<0;++i)render(i,-1,false);
    check(d.waitForResourceIdle(),"warmup idle");
    auto start=Clock::now();
    for(int i=0;i<timedFrames;++i)render(i%frames,-1,true);
    check(d.waitForResourceIdle(),"timed idle");
    const double wallMs=ms(start)/timedFrames;
    collect();check(gpu.size()==size_t(timedFrames),"missing timestamps");
    auto memory=r.residentMemoryStats();
    const auto queuedCpu=cpu,queuedGpu=gpu;
    cpu.clear();gpu.clear();
    // No overlapping command buffers in this second timing window.
    for(int i=0;i<24;++i){
        render(i*frames/24,-1,true);
        check(d.waitForResourceIdle(),"serialized GPU idle");collect();
    }
    check(gpu.size()==24,"missing serialized timestamps");
    for(int i=0;i<snapshots;++i)render(i*frames/snapshots,i,false);
    check(d.waitForResourceIdle(),"capture idle");check(d.beginOffscreenFrame(),"offscreen frame");d.endFrame();
    check(d.waitForResourceIdle()&&d.gpuHealthy(),"device error: "+d.lastError());
    size_t diff=0,changes=0;
    for(int i=0;i<snapshots;++i){
        auto& p=captures[i];check(p.size()==W*H*4,"capture missing");
        if(run==0)baseline[i]=p;
        if(meshTest){
            const auto path=out+"/baseline-"+std::to_string(i)+".rgba";
            if(run==0){
                std::ofstream file(path,std::ios::binary);
                file.write(reinterpret_cast<const char*>(p.data()),p.size());
                check(bool(file),"reference write");
            }else{
                baseline[i].resize(p.size());
                std::ifstream file(path,std::ios::binary);
                file.read(reinterpret_cast<char*>(baseline[i].data()),p.size());
                check(bool(file),"reference read");
            }
        }
        for(size_t j=0;j<p.size();j+=4){
            diff+=std::memcmp(&p[j],&baseline[i][j],4)!=0;
            if(i)changes+=std::memcmp(&p[j],&captures[i-1][j],4)!=0;
        }
    }
    if(hiz&&combined){
        const double ratio=quantile(submissionRatios,.5);
        std::printf("lod_hiz_api_fraction_p50=%.6f\n",ratio);
        check(ratio<1.0,"LOD and Hi-Z used only sparse submissions");
    }
    if(lodTest){
        std::printf("lod_owner=%s max_gpu_lod_items=%zu max_cpu_fallback_fades=%zu max_coarse_nodes=%zu transition_frames=%zu/%d\n",
            gpuLod?"GPU":"CPU",maxGpuLod,maxTransitions,maxCoarse,transitionFrames,timedFrames+24);
        check(maxTransitions>0&&maxCoarse>0,"camera did not exercise the LOD chain and crossfade");
    }
    std::printf("cpu_scene_ms=%.4f cpu_select_ms=%.4f cpu_sort_ms=%.4f cpu_opaque_draw_ms=%.4f command_upload_bytes=%.0f\n",
                quantile(sceneMs,.5),quantile(selectMs,.5),quantile(sortMs,.5),quantile(drawMs,.5),quantile(upload,.5));
    save(captures[2],out+"/frame-"+std::to_string(run)+".ppm");
    std::printf("leg=%d hiz=%d frames=%d cpu_encode_p50_ms=%.4f cpu_encode_p95_ms=%.4f gpu_p50_ms=%.4f gpu_p95_ms=%.4f isolated_gpu_p50_ms=%.4f wall_ms=%.4f draws_p50=%.0f replay_p50=%.0f gpu_command_and_hiz_bytes=%llu renderer_known_bytes=%llu different_pixels=%zu motion_pixels=%zu\n",
        run,hiz,timedFrames,quantile(queuedCpu,.5),quantile(queuedCpu,.95),quantile(queuedGpu,.5),quantile(queuedGpu,.95),quantile(gpu,.5),wallMs,quantile(draws,.5),quantile(slots,.5),
        (unsigned long long)memory.gpuAuthoredKnownBytes,(unsigned long long)(memory.liveBufferKnownBytes+memory.liveTextureKnownBytes),diff,changes);
    std::fflush(stdout);
    r.shutdown();
    if(meshTest){alias=Model{};compact.release(d);portable.shutdown(d);releaseModelGeometryPool(d,relief);}
    else releaseModel(d,relief);
    releaseModel(d,wall);d.destroyTexture(pass.colorTarget);d.destroyTexture(pass.depthTarget);
    check(changes>W*H,"no meaningful motion");check(diff==0,"pixel parity failed");
}
}
int aiverseMain(int argc,char** argv){
    @autoreleasepool {
        try {
            check(argc==4,"output dir, tessellation and leg required");
            const int segments=std::atoi(argv[2]);check(segments>=1&&segments<=128,"invalid tessellation");
            auto layer=[CAMetalLayer layer];layer.device=MTLCreateSystemDefaultDevice();
            layer.drawableSize=CGSizeMake(W,H);check(layer.device!=nil,"no Metal");
            auto dev=gfx::createMetalDevice((__bridge void*)layer);check(bool(dev),"device");
            std::printf("device=%s scene=32x18x3 relief_tiles=1728 occluders=7 source_triangles=%d resolution=%dx%d warmup=%d captures=%d\n",
                layer.device.name.UTF8String,1728*segments*segments*2+14,W,H,warm,snapshots);
            Film baseline;
            const int meshLeg=std::atoi(argv[3]);
            if(meshLeg<0)for(int run=0;run<3;++run)leg(*dev,run,baseline,argv[1],segments,false,meshLeg<=-2,meshLeg==-3);
            else leg(*dev,meshLeg,baseline,argv[1],segments,true);
            std::puts("PASS scene pixel parity and routing");return 0;
        }catch(const std::exception& error){std::fprintf(stderr,"FAIL %s\n",error.what());return 1;}
    }
}
