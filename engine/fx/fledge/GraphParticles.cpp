// The C++ side of engine/fledge/graph_cloud.fdg: the particles of a graph on the GPU, with the way back to the CPU and what is read for others.
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/emitter.h"
#include "engine/compute/shaders/generated/gas.h"
#include "engine/compute/shaders/generated/puff_order.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuMaterial.h"
#include "engine/fx/SpectraGpuParticles.h"
#include "engine/fx/SpectraGpuProgram.h"
#include "engine/fx/SpectraGpuVolumeGrid.h"
#include "engine/render/shaders/generated/particle_graph_sources.h"
#include "engine/render/shaders/generated/particle_quads.h"
#include "engine/render/shaders/generated/particle_records.h"
#include "engine/render/shaders/generated/particle_sources.h"
#include "engine/render/shaders/generated/particle_volumes.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <new>
#include <string>
#include <utility>

namespace nemi::spectra {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::given;
using fledge::detail::text;

const int64_t ComputeParticles::kNothing[96]={};
static_assert(sizeof(GpuCheckpointParticle)==128);
static_assert(offsetof(VolumetricParticleMaterial,sparseTexture)-offsetof(VolumetricParticleMaterial,density)==84);

namespace {
bool finite(float x) {return std::isfinite(x);}
bool finite(fx::float3 v) {return finite(v.x)&&finite(v.y)&&finite(v.z);}
bool finite(fx::float4 v) {return finite(v.x)&&finite(v.y)&&finite(v.z)&&finite(v.w);}
int64_t address(const void* p) {return int64_t(reinterpret_cast<intptr_t>(p));}
template<class T> fl_arr_f32 floats(const T* rows,size_t bytes) {return {reinterpret_cast<float*>(const_cast<T*>(rows)),int64_t(bytes/4)};}
template<class T> fl_arr_u32 words(const T* rows,size_t bytes) {return {reinterpret_cast<uint32_t*>(const_cast<T*>(rows)),int64_t(bytes/4)};}
std::string said(int code) {
    const SmallMemory memory;
    return text(nemi_fdg_cloud_text(code));
}
// In the order of the K_ numbers of graph_cloud.fdg.
int64_t kernels() {
    namespace k=compute::emitter;
    static const std::array<compute::Kernel,14> all{k::admit(),k::givePlaces(),k::birth(),k::stepSparks(),k::gatherLiving(),k::kill(),k::killSource(),
        k::grow(),k::command(),k::draw(),k::packRows(),k::packLists(),compute::gas::toParticles(),compute::puff_order::sortPuffs()};
    static const auto at=[]{std::array<int64_t,14> a{};for(size_t i=0;i<a.size();++i)a[i]=address(&all[i]);return a;}();
    return address(at.data());
}
} // namespace

// The questions ASK_ of graph_cloud.fdg in their order.
namespace { enum CloudAsk { CloudAsk_LEDGER, CloudAsk_RESERVE, CloudAsk_RETIRE, CloudAsk_SHARE, CloudAsk_SHARE_OFFSET, CloudAsk_SHARE_READY, CloudAsk_PROVE }; }

struct ComputeParticles::State {
    struct Inside {
        explicit Inside(fl_memory* m):before(nemi_fdg_memory_use(m)) {}
        ~Inside() {nemi_fdg_memory_use(before);}
        fl_memory* before;
    };
    explicit State(ComputeParticles* owner):host{&answer,nullptr,owner} {if(!memory)throw std::bad_alloc();}
    static int64_t answer(fledge::AskDoor* d,int32_t what,int64_t a,int64_t b,const fledge::AskDoor::More* more) {
        (void)more;return static_cast<ComputeParticles*>(d->self)->asked(what,a,b);
    }
    ~State() {nemi_fdg_memory_free(memory);}
    fledge::AskDoor host;
    fl_memory* memory=nemi_fdg_memory_new(0);
    decltype(nemi_fdg_graph_cloud({},{},{},{},{},{},{})) cloud{};
    std::vector<uint32_t> sources; // for the numbers of the graph, its curves and distances
};

ComputeParticles::ComputeParticles()=default;
ComputeParticles::~ComputeParticles() {shutdown();}

int64_t ComputeParticles::asked(int what,int64_t a,int64_t b) {
    auto& budget=desc_.allocationBudget;
    switch(what) {
    case CloudAsk_LEDGER:budget=device_->acquireGpuAllocationBudget(budget);return bool(budget);
    case CloudAsk_RESERVE:
        if(b)budget->collect(device_->gpuCompletedFence());
        return budget->reserve(size_t(a));
    case CloudAsk_RETIRE:
        if(budget){budget->retire(size_t(a),uint64_t(b));budget->collect(device_->gpuCompletedFence());}
        return 1;
    case CloudAsk_SHARE:
        sharedSdfPayload_=desc_.sharedSdfCache->acquire(*device_,budget,state_->sources);
        return sharedSdfPayload_?sharedSdfPayload_->buffer().id:0;
    case CloudAsk_SHARE_OFFSET:return sharedSdfPayload_->offsetWords();
    case CloudAsk_SHARE_READY:
        if(!sharedSdfPayload_->ensureUploaded())return 0;
        sharedSdfPayload_->markUsed(); // graph source buffer is read only by simulation
        return 1;
    case CloudAsk_PROVE:
        return requestAllocationCounters([this,a](bool ok,AllocationCounters c){
            const int64_t row[3]{a,c.alive,c.free};
            if(ok)call(CloudDo_OBSERVED,0,0,row);
        });
    }
    return 0;
}

int64_t ComputeParticles::call(int what,int64_t a,int64_t b,const void* data) {
    if(!state_)return 0;
    gfx::DeviceDoor door(*device_);
    int64_t r=0;
    {
        const State::Inside inside(state_->memory);
        r=state_->cloud.fn(state_->cloud.ctx,CloudDo(what),door.door(),a,b,const_cast<void*>(data));
    }
    told();
    pullStats();
    if(at(Lost)!=lost_){lost_=at(Lost);forgetCheckpoint();}
    return r;
}

void ComputeParticles::told() {
    const auto code=at(Said);
    if(code==1)reason_.clear();
    else if(code)reason_=code<100?said(int(code)):said(int(code))+device_->lastError();
}

void ComputeParticles::pullStats() {
    const int64_t* n=counted_;
    auto& s=stats_;
    const auto take=[&](int at,auto&... to){((to=std::remove_reference_t<decltype(to)>(n[at++])),...);};
    take(0,s.alive,s.dropped,s.gpuDispatches,s.drawCalls,s.gpuOwnedAllocation,s.gpuAllocationRequests,s.gpuFreeReservationDispatches,
        s.gpuAliveIndirectDispatches,s.hostActiveSlotVisits,s.hostOccupiedPages,s.submittedSlots);
    take(20,s.selectivelyKilled,s.killedSlotsReclaimed,s.gpuDeviceUnhealthy,s.gpuKillUploadFailures,s.gpuStagingUploadFailures,s.gpuComputeBeginFailures,
        s.gpuPassOrderRejections,s.gpuResetFailures,s.gpuKillScatterDispatches,s.gpuKillIndexBytes,s.gpuKillFencesPending);
    take(32,s.gpuCompactDispatches,s.gpuIndirectDraws);
    take(35,s.gpuVmErrorsKnown,s.gpuBytes,s.uploadedBytes);
    take(41,s.gpuPhysicalGrowths,s.gpuPhysicalGrowthFailures,s.gpuPhysicalShrinks,s.gpuPhysicalShrinkFailures,s.gpuIdleProofRequests,s.gpuLiveCompactions,
        s.gpuAllocationBudgetDenied,s.gpuBudgetLimitedBirths,s.gpuReclaimedBytes,s.gpuGrowthCopiedBytes);
}

bool ComputeParticles::readable() const {
    return sound()&&device_&&device_->gpuHealthy()&&device_->canUpdateSharedBuffers();
}
ComputeBackend chooseComputeBackend(gfx::Backend backend,bool computeAvailable,
                                    ComputePreference preference) {
    if(preference==ComputePreference::CpuOnly||!computeAvailable)return ComputeBackend::Cpu;
    if(backend==gfx::Backend::Metal)return ComputeBackend::Metal;
    if(backend==gfx::Backend::Vulkan)return ComputeBackend::Vulkan;
    return ComputeBackend::Cpu;
}
bool supportsSpectraCompute(const gfx::Device& device,bool ownedAllocation){
    if(!device.supportsCompute())return false;
    if(device.info().backend==gfx::Backend::Metal)return true;
    if(device.info().backend!=gfx::Backend::Vulkan)return false;
    return device.supportsStorageUniformCompute(9u)&&
        (!ownedAllocation||device.supportsGpuAuthoredIndirectDraw());
}
bool validComputeEmitter(const ComputeEmitterDesc& d,std::string* why) {
    const auto fail=[&](const char* msg){if(why)*why=msg;return false;};
    if(!d.volumeMaterial.valid()||(d.volumeMaterial.enabled&&
       (d.backend!=ComputePreference::RequireGpu||d.gpuMaterial||!d.shaderGraph.isNull()||!d.graphInputs.isNull())))
        return fail("Volumetric particles require dedicated GPU material and RequireGpu");
    if(d.capacity==0||d.capacity>kGpuEmitterMaxSlots)return fail("GPU emitter capacity exceeds allocation safety ceiling");
    if(d.burst==0||d.burst>64)return fail("GPU emitter burst must be 1..64");
    if(d.lifetime<0.01f||d.lifetime>60.f||!finite(d.lifetime))return fail("invalid lifetime");
    if(d.speed<0.f||d.speed>500.f||!finite(d.speed))return fail("invalid speed");
    if(d.size<=0.f||d.size>100.f||!finite(d.size))return fail("invalid size");
    if(!finite(d.gravityY)||std::abs(d.gravityY)>1000.f)return fail("invalid gravity");
    if(!finite(d.drag)||d.drag<0||d.drag>50.f)return fail("invalid drag");
    if(!validLegacyScalarKeys(d.legacySizeOverLife,1000.f)||!validLegacyColorKeys(d.legacyColor)||
       !validLegacyScalarKeys(d.legacyDragCurve,50.f)||(!d.legacyColorEnabled&&!d.legacyColor.empty()))
        return fail("invalid deterministic legacy curves");
    if(d.legacyCurvesActive()&&(d.volumeMaterial.enabled||d.depthCollision||d.staticSdf.dimension||
       d.staticSphereRadius>0||d.reportCollisionEvents))
        return fail("legacy curves require independent non-colliding billboard particles");
    if(d.burst>d.capacity)return fail("one burst exceeds available slots");
    if(!finite(d.staticSphereRadius)||d.staticSphereRadius<0||d.staticSphereRadius>10000||
       !finite(d.staticSphereCenter.x)||!finite(d.staticSphereCenter.y)||!finite(d.staticSphereCenter.z)||
       std::abs(d.staticSphereCenter.x)>1e6f||std::abs(d.staticSphereCenter.y)>1e6f||std::abs(d.staticSphereCenter.z)>1e6f||
       !finite(d.collisionBounce)||d.collisionBounce<0||d.collisionBounce>2||
       !finite(d.collisionDampen)||d.collisionDampen<0||d.collisionDampen>1||
       !finite(d.collisionRadiusScale)||d.collisionRadiusScale<0||d.collisionRadiusScale>10)
        return fail("invalid analytic sphere collision");
    if(d.depthCollision&&(d.backend!=ComputePreference::RequireGpu||d.staticSdf.dimension||d.staticSphereRadius>0||!d.particleProgram.isNull()))
        return fail("depth collision requires native RequireGpu and no static/VM collision");
    if(!d.staticSdf.valid()||(d.staticSdf.dimension&&d.staticSphereRadius>0))
        return fail("invalid or combined static SDF volume");
    if(why)why->clear();
    return true;
}

bool ComputeParticles::init(gfx::Device* dev,const ComputeEmitterDesc& config) {
    shutdown();
    desc_=config;
    if(!validComputeEmitter(config,&reason_))return false;
    programParams_={};
    device_=dev;
    backend_=ComputeBackend::Cpu;
    const bool wantsProgram=!desc_.particleProgram.isNull();
    std::string vmReason;
    bool vmCompatible=true;
    if(wantsProgram) {
        if(!desc_.gpuProgram) {
            vmCompatible=false;
            vmReason="GPU VM is disabled for this source; CPU particle program required";
        } else {
            gpu_program::Payload candidate;
            vmCompatible=gpu_program::prepareForMetal(desc_.particleProgram,
                                                       candidate,vmReason,desc_.gpuBirthRandom);
        }
    }
    if(!desc_.shaderGraph.isNull() || !desc_.graphInputs.isNull()) {
        if(!desc_.gpuMaterial || desc_.shaderGraph.isNull()) {
            vmCompatible=false;
            vmReason="GPU shaderGraph requires an explicit gpuMaterial opt-in and a supported particle graph";
        } else {
            gpu_material::Material material;
            std::string materialReason;
            if(!gpu_material::compile(desc_.shaderGraph,desc_.graphInputs,
                                      material,materialReason,desc_.gpuBirthRandom)) {
                vmCompatible=false;
                vmReason=materialReason;
            }
        }
    }
    const bool canGpu=dev&&supportsSpectraCompute(*dev,desc_.gpuOwnedAllocation)&&
                      desc_.quality>=fx::FxQuality::Medium&&vmCompatible;
    const auto selected=dev
        ?chooseComputeBackend(dev->info().backend,canGpu,desc_.backend)
        :ComputeBackend::Cpu;
    if(desc_.backend==ComputePreference::RequireGpu && selected==ComputeBackend::Cpu) {
        reason_=vmReason.empty()
            ?"GPU compute is unavailable; RequireGpu forbids CPU fallback"
            :vmReason+"; RequireGpu forbids CPU fallback";
        device_=nullptr;return false;
    }
    if(selected!=ComputeBackend::Cpu) {
        if(initGpu()) {
            backend_=selected;initialized_=true;reason_.clear();
            return true;
        }
        const std::string gpuFailure=reason_;
        releaseGpu();
        if(desc_.backend==ComputePreference::RequireGpu) {
            reason_="GPU setup failed: "+gpuFailure;
            device_=nullptr;return false;
        }
        reason_="GPU unavailable, CPU fallback: "+gpuFailure;
    } else if(desc_.backend!=ComputePreference::CpuOnly) {
        reason_=vmReason.empty()?"GPU compute unavailable or low-tier quality; CPU fallback"
                                :vmReason+"; CPU fallback";
    }
    if(!initCpu()) {
        if(reason_.empty())reason_="CPU particle fallback init failed";
        device_=nullptr;return false;
    }
    initialized_=true;return true;
}
bool ComputeParticles::initCpu() {
    cpu_.setQuality(desc_.quality);
    if(!cpu_.init(device_)) {
        reason_+=" CPU init: "+cpu_.lastError();
        return false;
    }
    fx::EffectDef effect;
    fx::EmitterDef emitter;
    emitter.texture="builtin:soft";
    emitter.blend=fx::FxBlend::Additive;
    emitter.burst=int(desc_.burst);
    emitter.life={desc_.lifetime,desc_.lifetime};
    emitter.speed={desc_.speed,desc_.speed};
    emitter.size={desc_.size,desc_.size};
    emitter.gravity={0,desc_.gravityY,0};
    emitter.drag={desc_.drag,desc_.drag};
    emitter.spread=0;
    if(desc_.staticSphereRadius>0||desc_.staticSdf.dimension) {
        emitter.collision.enabled=true;emitter.collision.ground=false;
        emitter.collision.staticSphereCenter=desc_.staticSphereCenter;
        emitter.collision.staticSphereRadius=desc_.staticSphereRadius;
        emitter.collision.staticSdf=desc_.staticSdf;
        emitter.collision.bounce=desc_.collisionBounce;
        emitter.collision.dampen=desc_.collisionDampen;
        emitter.collision.radius=desc_.collisionRadiusScale;
    }
    emitter.color={{0.f,{1,1,1,1}},{1.f,{1,1,1,0}}};
    if(desc_.legacyColorEnabled)emitter.color=desc_.legacyColor;
    if(!desc_.legacySizeOverLife.empty())emitter.sizeOverLife=desc_.legacySizeOverLife;
    if(!desc_.legacyDragCurve.empty()){
        emitter.drag.curve=desc_.legacyDragCurve;
        emitter.drag.min=emitter.drag.max=desc_.legacyDragCurve.front().k;
        for(const auto& key:desc_.legacyDragCurve){
            emitter.drag.min=std::min(emitter.drag.min,key.k);emitter.drag.max=std::max(emitter.drag.max,key.k);
        }
    }
    if(!desc_.particleProgram.isNull())emitter.particleProgram=desc_.particleProgram;
    if(!desc_.shaderGraph.isNull())emitter.shaderGraph=desc_.shaderGraph;
    if(!desc_.graphInputs.isNull())emitter.graphInputs=desc_.graphInputs;
    effect.emitters.push_back(std::move(emitter));
    cpuEffect_=cpu_.define("__spectrafx_compute_cpu_fallback",effect);
    return cpuEffect_>=0;
}
bool ComputeParticles::initGpu() {
    readbackLifetime_=std::make_shared<uint64_t>(0);
    revision_=0;
    checkpointRevision_=0;
    const bool checkpointPossible=desc_.gpuOwnedAllocation||desc_.capacity<=kGpuCheckpointCaptureMaxSlots;
    checkpointCadence_.configure(checkpointPossible?desc_.checkpointEveryFrames:0,
                                 checkpointPossible?desc_.adaptiveCheckpoint:AdaptiveCheckpointPolicy{});
    asyncCheckpointPending_=false;
    lastCheckpoint_={};
    if(!device_) {reason_="no RHI Device";return false;}
    gpu_program::Payload program;
    if(!gpu_program::prepareForMetal(desc_.particleProgram,program,reason_,desc_.gpuBirthRandom))return false;
    gpu_material::Material graph;
    const bool material=desc_.gpuMaterial&&!desc_.shaderGraph.isNull();
    if(material&&!gpu_material::compile(desc_.shaderGraph,desc_.graphInputs,graph,reason_,desc_.gpuBirthRandom))return false;
    auto made=std::make_unique<State>(this);
    auto& sources=made->sources;
    sources.assign(graph.sources.begin(),graph.sources.end());
    if(desc_.legacyCurvesActive()&&!appendLegacyCurvePayload(sources,desc_.legacySizeOverLife,desc_.legacyColor,desc_.legacyDragCurve)){
        reason_="Legacy curve payload rejected";return false;
    }
    if(desc_.depthCollision)sources.resize(4+kDepthCollisionBytes/sizeof(uint32_t),0);
    const auto& sdf=desc_.staticSdf;
    if(sdf.dimension) {
        sources.push_back(sdf.dimension);
        for(float v:{sdf.origin.x,sdf.origin.y,sdf.origin.z,sdf.spacing})sources.push_back(std::bit_cast<uint32_t>(v));
        for(float v:sdf.samples)sources.push_back(std::bit_cast<uint32_t>(v));
    }
    const auto& m=desc_.volumeMaterial;
    const auto backend=device_->info().backend;
    const bool records=(desc_.proceduralBillboards||m.enabled)&&!material&&(backend==gfx::Backend::Vulkan||backend==gfx::Backend::Metal);
    const bool expanded=desc_.hostGraphSourceTokens&&!records&&!m.enabled;
    SparseParticleVolume sparse;
    // In the order of the M_ numbers of graph_cloud.fdg.
    std::array<int64_t,29> n{desc_.capacity,desc_.gpuOwnedAllocation,desc_.gpuIndirect,records,material,expanded,desc_.hostGraphSourceTokens,m.enabled,
        desc_.sharedSdfCache&&sdf.dimension&&!desc_.depthCollision,desc_.gpuBirthSeed,kernels(),address(&program),int64_t(sizeof(program)),
        address(sources.data()),int64_t(sources.size()),m.enabled?3:material?5:1};
    if(m.enabled&&m.texture) {
        const auto& a=*m.texture;
        if(m.sparseTexture&&buildSparseParticleVolume(a,sparse)) {
            const int64_t of[13]{address(sparse.atlas.data()),sparse.atlasX*6,sparse.atlasY*6,sparse.atlasZ*6,int64_t(sparse.atlas.size()),
                address(sparse.map.data()),sparse.grid*sparse.grid,sparse.grid*a.frames,int64_t(sparse.map.size()),
                sparse.grid,sparse.atlasX,sparse.atlasY,sparse.atlasZ};
            std::copy_n(of,13,&n[16]);
        } else {
            const int64_t of[5]{address(a.density.data()),a.dimension,a.dimension,a.dimension*a.frames,int64_t(a.density.size())};
            std::copy_n(of,5,&n[16]);
        }
    }
    const auto& c=desc_.staticSphereCenter;
    // In the order of the W_ numbers, then the material.
    std::array<float,42> w{desc_.gravityY,desc_.drag,desc_.size,float(desc_.burst),c.x,c.y,c.z,desc_.staticSphereRadius,
        desc_.collisionBounce,desc_.collisionDampen,desc_.collisionRadiusScale,sdf.dimension?1.f:0.f,desc_.depthCollision?1.f:0.f,
        desc_.reportCollisionEvents?1.f:0.f,
        float((desc_.legacySizeOverLife.empty()?0:1)|(desc_.legacyColorEnabled?2:0)|(desc_.legacyDragCurve.empty()?0:4)),
        desc_.quality==fx::FxQuality::Medium?fx::limitsFor(desc_.quality).cullDistance:0.f,m.boundScale(),desc_.gpuBirthRandom?1.f:0.f,
        m.texture?float(m.texture->frames):0.f,m.texture?float(m.texture->dimension):0.f,
        m.density,m.emission,float(m.steps),float(uint32_t(m.shape)),m.axes.x,m.axes.y,m.axes.z,m.noiseFrequency,m.noiseStrength,float(m.noiseOctaves),
        float(m.adaptiveLod),float(m.minimumSteps),m.lodSmallPixels,m.lodFullPixels,float(m.sortBackToFront),float(m.depthAware),float(m.shadowSteps),
        m.shadowStrength,m.anisotropy,m.ambient,m.directIntensity,float(m.sparseTexture)};
    std::string fragment,metal;
    if(material) {
        fragment=render::graph::fill(render::particle_graph_sources::kFragment,graph.compiled,false);
        metal=render::graph::fill(render::particle_graph_sources::kMetal,graph.compiled,true);
    }
    struct Texts {std::string_view vertex,fragment,metal;};
    const Texts texts=m.enabled?Texts{render::particle_volumes::kVertex,render::particle_volumes::kFragment,render::particle_volumes::kMetal}
        :material?Texts{render::particle_graph_sources::kVertex,fragment,metal}
        :records?Texts{render::particle_records::kVertex,render::particle_records::kFragment,render::particle_records::kMetal}
        :expanded?Texts{render::particle_sources::kVertex,render::particle_sources::kFragment,render::particle_sources::kMetal}
        :Texts{render::particle_quads::kVertex,render::particle_quads::kFragment,render::particle_quads::kMetal};
    state_=std::move(made);
    {
        gfx::DeviceDoor door(*device_);
        const State::Inside inside(state_->memory);
        state_->cloud=nemi_fdg_graph_cloud(door.door(),{n.data(),int64_t(n.size())},{w.data(),int64_t(w.size())},given(texts.vertex),given(texts.fragment),
            given(texts.metal),&state_->host);
        const auto facts=[&](int64_t which){
            return reinterpret_cast<const int64_t*>(state_->cloud.fn(state_->cloud.ctx,CloudDo_FACTS,door.door(),which,0,nullptr));
        };
        now_=facts(0);
        counted_=facts(1);
    }
    lost_=0;
    told();
    pullStats();
    state_->sources={};
    if(!at(Ready))return false;
    stats_.sharedSdfBytes=sharedSdfPayload_?sharedSdfPayload_->bytes():0;
    stats_.sharedSdfOffsetWords=sharedSdfPayload_?sharedSdfPayload_->offsetWords():0;
    stats_.sharedSdfPacked=sharedSdfPayload_&&sharedSdfPayload_->packed();
    return true;
}
void ComputeParticles::releaseGpu() {
    ++collisionEpoch_;collisionReadPending_=false;
    checkpointHistory_.clear();
    readbackLifetime_.reset();
    asyncErrorPending_=asyncAllocationCountersPending_=asyncCheckpointPending_=false;
    if(state_) {
        revision_=uint64_t(at(Revision));
        const State::Inside inside(state_->memory);
        gfx::DeviceDoor door(*device_);
        state_->cloud.fn(state_->cloud.ctx,CloudDo_CLOSE,door.door(),0,0,nullptr);
    }
    now_=counted_=kNothing;
    state_.reset();
    sharedSdfPayload_.reset();stats_.sharedSdfBytes=0;stats_.sharedSdfOffsetWords=0;stats_.sharedSdfPacked=false;
    cpuHandles_.clear();
}
void ComputeParticles::shutdown() {
    cpu_.shutdown();cpuEffect_=-1;releaseGpu();device_=nullptr;
    initialized_=false;viewReady_=false;
    programParams_={};
    forgetCheckpoint();
    checkpointCadence_={};
    backend_=ComputeBackend::Cpu;stats_={};reason_.clear();
}
bool ComputeParticles::resetGpuAllocationSeed(uint32_t seed) {
    if(!gpuActive()) {
        reason_="Seeded GPU allocation requires active GPU backend";
        return false;
    }
    if(!at(Owned))++collisionEpoch_;
    return call(CloudDo_SHUFFLE,seed);
}
bool ComputeParticles::resetGpuShaderSeed(uint32_t seed) {
    if(!gpuActive())return false;
    ++collisionEpoch_;
    return call(CloudDo_SEED_BIRTHS,seed);
}
void ComputeParticles::clear() {
    (void)tryClear(); // preserve legacy ABI; status is available via reason()
}
bool ComputeParticles::tryClear() {
    ++collisionEpoch_;
    if(!initialized_)return false;
    if(backend_!=ComputeBackend::Cpu)return call(CloudDo_CLEAR);
    cpu_.clear();cpuHandles_.clear();
    stats_.alive=stats_.submittedSlots=0;
    return true;
}
bool ComputeParticles::setProgramParameter(uint32_t slot,float value,bool affectExisting) {
    if(!initialized_ || slot>=8 || !spectra::program::number(value) ||
       (desc_.particleProgram.isNull() && desc_.shaderGraph.isNull()))return false;
    if(at(Owned)&&affectExisting){
        reason_="GPU-owned allocation supports future birth parameters only";return false;
    }
    const bool changes=programParams_[slot]!=value;
    programParams_[slot]=value;
    if(backend_==ComputeBackend::Cpu) {
        if(affectExisting)
            for(const fx::FxHandle h:cpuHandles_)
                (void)cpu_.setProgramParameter(h,slot,value,true);
        return true;
    }
    if(affectExisting||(at(Owned)&&changes))call(CloudDo_PARAMETER,slot,affectExisting,&value);
    return true;
}
bool ComputeParticles::burstAt(fx::float3 position,fx::float3 direction,fx::float4 tint,uint64_t sourceToken,const fx::LiveGraphEmission* birthOverride) {
    if(!initialized_||desc_.quality==fx::FxQuality::Off||!finite(position)||!finite(direction)||!finite(tint))return false;
    if(birthOverride&&(!sourceToken||!gpuActive()||!birthOverride->valid()))return false;
    const float birthLife=birthOverride?birthOverride->particleLifetime:desc_.lifetime;
    const float birthSpeed=birthOverride?birthOverride->particleSpeed:desc_.speed;
    const float length=render::length(direction);
    const fx::float3 normal=length>1e-5f?direction*(1.0f/length):fx::float3{0,1,0};
    if(backend_==ComputeBackend::Cpu) {
        const fx::FxHandle h=cpu_.playWithProgramParameters(
            cpuEffect_,position,normal,1.f,tint,programParams_);
        if(!h.valid()) {stats_.dropped+=desc_.burst;return false;}
        // Drop finished instances (amortized) before falling back to
        // killing the oldest still-live handle at the hard cap.
        if(cpuHandles_.size()>=cpuHandlePruneAt_) {
            cpuHandles_.erase(std::remove_if(cpuHandles_.begin(),cpuHandles_.end(),
                [&](fx::FxHandle old){return !cpu_.alive(old);}),cpuHandles_.end());
            cpuHandlePruneAt_=std::max<size_t>(64,cpuHandles_.size()*2);
        }
        if(cpuHandles_.size()>=65536) {
            cpu_.kill(cpuHandles_.front());
            cpuHandles_.erase(cpuHandles_.begin());
        }
        cpuHandles_.push_back(h);
        return true;
    }
    float v[20]{position.x,position.y,position.z,normal.x,normal.y,normal.z,tint.x,tint.y,tint.z,tint.w,birthLife,birthSpeed};
    std::copy(programParams_.begin(),programParams_.end(),v+12);
    return call(CloudDo_BURST,int64_t(sourceToken),0,v);
}
bool ComputeParticles::killSourceParticles(uint64_t sourceToken) {return sourceToken&&gpuActive()&&call(CloudDo_KILL_OF,int64_t(sourceToken));}
void ComputeParticles::clearDepthCollisionSnapshot() {setDepthCollisionSnapshot({});}
bool ComputeParticles::setDepthCollisionSnapshot(const DepthCollisionSnapshot& snapshot) {
    if(!gpuActive()||!desc_.depthCollision)return false;
    const bool usable=snapshot.device==device_&&snapshot.valid();
    std::array<float,38> v{};
    std::copy_n(snapshot.viewProj.m,16,v.data());std::copy_n(snapshot.inverseViewProj.m,16,v.data()+16);
    const float rest[6]{snapshot.zeroToOne?1.f:0.f,snapshot.directControl?1.f:0.f,snapshot.maxSurfaceEdge,snapshot.eye.x,snapshot.eye.y,snapshot.eye.z};
    std::copy_n(rest,6,v.data()+32);
    return call(CloudDo_DEPTH,snapshot.depth.id,usable?int64_t(snapshot.fence):0,v.data());
}
void ComputeParticles::setView(const fx::SpectraFxView& view) {
    viewReady_=view.valid();
    std::array<float,28> v{};
    std::copy_n(view.viewProj.m,16,v.data());
    const float rest[12]{view.eye.x,view.eye.y,view.eye.z,view.right.x,view.right.y,view.right.z,view.up.x,view.up.y,view.up.z,
        float(view.width),float(view.height),viewReady_?1.f:0.f};
    std::copy_n(rest,12,v.data()+16);
    call(CloudDo_VIEW,0,0,v.data());
    if(viewReady_&&backend_==ComputeBackend::Cpu)cpu_.setView(view);
}
bool ComputeParticles::depositIntoVolume(volume::GpuGasGrid& gas,render::float3 rates,float dt){
    if(!at(Fresh)||!finite(dt)||dt<0||!finite(rates)||!readable()){
        reason_="Invalid particle deposition frame";return false;
    }
    if(dt==0)return true;
    call(CloudDo_MARK);
    if(!gas.depositParticles(*device_,buffer(States),allocatedCapacity(),rates,std::min(dt,.1f))){
        reason_=gas.error();return false;
    }
    return true;
}
bool ComputeParticles::stepWithVolume(float dt,volume::GpuGasGrid& gas,float dragPerSecond){
    if(!finite(dt)||dt<0||!finite(dragPerSecond)||dragPerSecond<0||dragPerSecond>100||
       !gpuActive()||at(Broken)||!device_->gpuHealthy()||!device_->canUpdateSharedBuffers()){
        reason_="Invalid GPU volume coupling request";return false;
    }
    if(dt==0||dragPerSecond==0)return step(dt);
    const auto field=gas.view();
    if(!field.valid()||field.device!=device_){reason_="Volume coupling requires published same-device field";return false;}
    const float v[6]{field.origin.x,field.origin.y,field.origin.z,field.cellSize,dragPerSecond,dt};
    if(!call(CloudDo_DRAG,int64_t(field.cells.id)|int64_t(field.solid.id)<<32,field.dimension,v))return false;
    if(step(dt))return true;
    call(CloudDo_BREAK);
    reason_=said(26);
    return false;
}
bool ComputeParticles::step(float dt){
    if(!stepImpl(dt))return false;
    // Simulation already accepted. A sort failure suppresses drawing rather
    // than returning a retryable simulation error and advancing twice.
    if(at(Sorts)&&at(Drawn)&&viewReady_)prepareVolumeSort();
    return true;
}
bool ComputeParticles::stepImpl(float dt) {
    if(!initialized_)return false;
    if(backend_==ComputeBackend::Cpu) {
        if(!finite(dt)||dt<0)return false;
        cpu_.update(std::min(dt,0.1f));
        stats_.alive=uint32_t(cpu_.stats().particles);
        return true;
    }
    collisionRead_=false;
    const auto done=call(CloudDo_STEP,0,0,&dt);
    if(done==2) {
        if(desc_.backend==ComputePreference::RequireGpu) {
            // Never claim a CPU backend when the caller explicitly required GPU.
            initialized_=false;
            reason_="GPU unhealthy; RequireGpu forbids CPU fallback";
        } else switchToCpu("GPU reported unhealthy"); // particles may be lost: never report a seamless step
        return false;
    }
    // Queue chunked readback only after the VM/integration/compact dispatches.
    // This is optional; never block the render loop on checkpoint collection.
    if(done==3&&checkpointCadence_.due(revision())&&(!at(Owned)||at(Room)<=kGpuCheckpointCaptureMaxSlots)) {
        if(!asyncCheckpointPending_&&requestGpuCheckpoint())checkpointCadence_.accepted(revision());
        else checkpointCadence_.deferred(revision());
        stats_.checkpointAdaptiveBackoffs=checkpointCadence_.backoffs();
        stats_.checkpointAdaptiveRecoveries=checkpointCadence_.recoveries();
    }
    return done!=0;
}
bool ComputeParticles::setVolumeLight(render::float3 direction,render::float3 color){
    if(!finite(direction)||!finite(color)||color.x<0||color.y<0||color.z<0||
       color.x>64||color.y>64||color.z>64)return false;
    const auto len=render::length(direction);
    if(!finite(len)||len<1e-5f)return false;
    const auto d=direction*(1.f/len);
    const float v[6]{d.x,d.y,d.z,color.x,color.y,color.z};
    call(CloudDo_LIGHT,0,0,v);
    return true;
}
bool ComputeParticles::prepareVolumeSort(){
    if(gpuActive())return call(CloudDo_SORT);
    reason_=said(13);
    return false;
}
bool ComputeParticles::drawWithVolumeDepth(gfx::TextureHandle opaqueDepth,const fx::FxFog& fog,const fx::LiveFxAppearance& appearance){
    if(!gpuActive()||!desc_.volumeMaterial.enabled){reason_=said(36);return false;}
    if(!call(CloudDo_BEHIND,opaqueDepth.id)||!validLiveVolumeAppearance(appearance))return false;
    drawFull(fog,appearance,{},opaqueDepth);
    return stats_.drawCalls!=0||at(Drawn)==0;
}
void ComputeParticles::draw(const fx::FxFog& fog,const fx::LiveFxAppearance& appearance,const GraphLiveAppearanceTable& sources) {
    drawFull(fog,appearance,sources,{});
}
void ComputeParticles::drawFull(const fx::FxFog& fog,const fx::LiveFxAppearance& appearance,const GraphLiveAppearanceTable& sources,gfx::TextureHandle depth) {
    noDraws();
    const bool plain=appearance==fx::LiveFxAppearance{};
    if(!plain&&(!validLiveVolumeAppearance(appearance)||
       (!desc_.volumeMaterial.enabled&&!liveDedicatedBillboardAppearanceEligible())||sources.count))return;
    if(sources.count&&(sources.count>kGraphLiveAppearanceLimit||!liveGraphAppearanceEligible()))return;
    if(!initialized_||!viewReady_||desc_.quality==fx::FxQuality::Off)return;
    if(backend_==ComputeBackend::Cpu) {
        cpu_.render(fog);stats_.drawCalls=uint32_t(cpu_.stats().drawCalls);return;
    }
    struct {float fog[4],tint[4];std::array<render::float4,kGraphLiveAppearanceLimit> keys,tints;} v{
        {fog.color.x,fog.color.y,fog.color.z,fog.density},{appearance.tint[0],appearance.tint[1],appearance.tint[2],appearance.tint[3]},
        sources.keys,sources.tints};
    call(CloudDo_DRAW,int64_t(sources.count)|int64_t(!plain)<<16,depth.id,&v);
}
bool ComputeParticles::requestProgramDrainProof(){
    if(!at(Owned)||!at(Submitted)||at(Empty)||at(Births)||at(SourceKills)||!sound())return false;
    const auto epoch=at(Epoch);
    // requestAllocationCounters owns the weak readback lifetime lease and
    // validates the allocator partition before invoking this callback.
    return requestAllocationCounters([this,epoch](bool ok,AllocationCounters observed){
        const int64_t row[3]{epoch,observed.alive,observed.free};
        if(ok)call(CloudDo_OBSERVED,1,0,row);
    });
}
bool ComputeParticles::requestAllocationCounters(std::function<void(bool,AllocationCounters)> callback){
    if(!callback||!at(Owned)||!readable()||asyncAllocationCountersPending_||!readbackLifetime_)return false;
    call(CloudDo_MARK);
    const auto revision=this->revision();
    const auto capacity=allocatedCapacity();
    std::weak_ptr<uint64_t> lifetime(readbackLifetime_);
    asyncAllocationCountersPending_=true;
    if(!device_->readBufferAsync(buffer(Counters),8*sizeof(uint32_t),
        [this,lifetime,revision,capacity,callback=std::move(callback)](std::vector<uint8_t> bytes) mutable{
            if(!lifetime.lock())return;
            asyncAllocationCountersPending_=false;
            AllocationCounters result{};result.revision=revision;
            bool ok=bytes.size()==8*sizeof(uint32_t);
            if(ok){
                std::array<uint32_t,8> raw{};
                std::memcpy(raw.data(),bytes.data(),bytes.size());
                result.alive=raw[0];result.free=raw[1];result.reservedBase=raw[2];result.admitted=raw[3];result.visible=raw[6];result.lodRejected=raw[7];
                ok=result.visible<=result.alive&&result.lodRejected<=result.alive-result.visible&&result.free<=capacity&&result.alive<=capacity&&result.reservedBase<=capacity&&
                   result.admitted<=capacity-result.reservedBase&&result.alive==capacity-result.free;
            }
            callback(ok,result);
        })){
        asyncAllocationCountersPending_=false;return false;
    }
    return true;
}
bool ComputeParticles::auditGpuAllocation(AllocationAudit& out){
    out={};
    std::array<int64_t,13> n{};
    if(!gpuActive()||!call(CloudDo_AUDIT,0,0,n.data()))return false;
    out.capacity=uint32_t(n[0]);out.vmErrors=uint32_t(n[7]);
    out.counters={uint32_t(n[1]),uint32_t(n[2]),uint32_t(n[3]),uint32_t(n[4]),revision(),uint32_t(n[5]),uint32_t(n[6])};
    out.draw.indexCount=uint32_t(n[8]);out.draw.instanceCount=uint32_t(n[9]);out.draw.firstIndex=uint32_t(n[10]);
    out.draw.baseVertex=int32_t(n[11]);out.draw.firstInstance=uint32_t(n[12]);
    const auto owners=reinterpret_cast<const uint64_t*>(at(ListAt));
    out.liveOwners.assign(owners,owners+at(List));
    return true;
}
void ComputeParticles::knowErrors(bool known) {
    stats_.gpuVmErrorsKnown=known;
    if(state_)const_cast<int64_t*>(counted_)[35]=known;
}
void ComputeParticles::noDraws() {
    stats_.drawCalls=0;
    if(state_)const_cast<int64_t*>(counted_)[3]=0;
}
bool ComputeParticles::readGpuVmErrors(uint32_t& count) {
    knowErrors(false);
    uint32_t observed=0;
    if(!readable()||!device_->readBuffer(buffer(Errors),&observed,sizeof(observed)))return false;
    count=observed;
    stats_.gpuVmErrorsLastRead=observed;
    knowErrors(true);
    return true;
}
bool ComputeParticles::requestGpuCollisionEvents(GpuCollisionCallback callback) {
    if(!callback||!at(HitsReady)||collisionRead_||collisionReadPending_||!readbackLifetime_||!readable())return false;
    const auto frame=device_->frameSerial();
    if(int64_t(frame)!=at(HitsFrame))return false;
    struct Reservation {
        std::shared_ptr<CheckpointReadbackBudget> budget;
        size_t returned=0;
        ~Reservation(){if(budget)budget->settle(kGpuCollisionEventBytes,1,returned);}
    };
    auto reserve=std::make_shared<Reservation>();
    if(desc_.checkpointBudget&&!desc_.checkpointBudget->tryReserve(frame,kGpuCollisionEventBytes,1))
        return false;
    reserve->budget=desc_.checkpointBudget;
    const auto epoch=collisionEpoch_,revision=this->revision();
    const auto capacity=allocatedCapacity();
    const std::weak_ptr<uint64_t> lifetime=readbackLifetime_;
    collisionReadPending_=collisionRead_=true;
    call(CloudDo_MARK);
    const bool accepted=device_->readBufferAsync(buffer(Errors),kGpuCollisionEventBytes,
        [this,lifetime,reserve,epoch,revision,frame,capacity,callback=std::move(callback)](std::vector<uint8_t> bytes)mutable{
            reserve->returned=bytes.size();
            if(!lifetime.lock())return;
            collisionReadPending_=false;
            if(epoch!=collisionEpoch_||!gpuActive())return;
            GpuCollisionBatch batch;batch.frameSerial=frame;batch.revision=revision;
            const bool ok=decodeGpuCollisionBatch(bytes,capacity,batch);
            callback(ok,std::move(batch));
        });
    if(!accepted)collisionReadPending_=collisionRead_=false;
    return accepted;
}

bool ComputeParticles::requestGpuVmErrors(
    std::function<void(bool,uint32_t)> callback) {
    if(!callback||asyncErrorPending_||!readbackLifetime_||!readable())return false;
    const uint64_t revision=this->revision();
    std::weak_ptr<uint64_t> lifetime(readbackLifetime_);
    asyncErrorPending_=true;
    if(!device_->readBufferAsync(buffer(Errors),sizeof(uint32_t),
         [this,lifetime,revision,callback=std::move(callback)](
             std::vector<uint8_t> bytes) mutable {
             if(!lifetime.lock())return; // shutdown/device loss
             asyncErrorPending_=false;
             uint32_t errors=0;
             const bool ok=bytes.size()==sizeof(errors);
             if(ok)std::memcpy(&errors,bytes.data(),sizeof(errors));
             // Result describes the requested frame, not a later frame.
             if(ok && revision==this->revision() && gpuActive()) {
                 stats_.gpuVmErrorsLastRead=errors;
                 knowErrors(true);
             }
             callback(ok,errors);
         })) {
        asyncErrorPending_=false;
        return false;
    }
    return true;
}

namespace {
// Of an owned cloud, from its lists: owners, free places, living ones, counters.
bool finishOwnedCheckpoint(GpuCheckpoint& result,const uint8_t* owners,const uint8_t* free,const uint8_t* alive,const uint8_t* counters){
    const size_t n=result.slots.size();
    std::array<uint32_t,8> raw{};std::memcpy(raw.data(),counters,sizeof(raw));
    if(raw[0]>n||raw[1]!=n-raw[0])return false;
    result.gpuOwnedAllocation=true;
    result.freeSlotOrder.resize(raw[1]);result.aliveSlotOrder.resize(raw[0]);
    if(raw[1])std::memcpy(result.freeSlotOrder.data(),free,size_t(raw[1])*4);
    if(raw[0])std::memcpy(result.aliveSlotOrder.data(),alive,size_t(raw[0])*4);
    result.remainingLifetime.assign(n,-1.f);result.sourceTokens.assign(n,0);
    const ThreadMemory memory;
    return nemi_fdg_cloud_weave_owned(floats(result.slots.data(),n*128),words(raw.data(),32),words(owners,n*8),words(result.freeSlotOrder.data(),size_t(raw[1])*4),
        words(result.aliveSlotOrder.data(),size_t(raw[0])*4),floats(result.remainingLifetime.data(),n*4),
        {reinterpret_cast<int64_t*>(result.sourceTokens.data()),int64_t(n)})&&validOwnedGpuCheckpoint(result);
}
void weave(GpuCheckpoint& c,size_t n,const void* states,const void* params,const void* attributes) {
    c.slots.resize(n);
    const SmallMemory memory;
    nemi_fdg_cloud_weave(floats(states,n*64),floats(params,n*32),floats(attributes,n*32),floats(c.slots.data(),n*128));
}
}
GpuCheckpoint ComputeParticles::hostCheckpoint() const {
    GpuCheckpoint c;
    if(!at(Owned)) {
        const auto n=at(Limit);
        const auto ages=reinterpret_cast<const float*>(at(AgesAt));
        const auto free=reinterpret_cast<const uint32_t*>(at(FreeAt));
        const auto tokens=reinterpret_cast<const uint64_t*>(at(TokensAt));
        c.remainingLifetime.assign(ages,ages+n);c.freeSlotOrder.assign(free,free+at(Free));c.sourceTokens.assign(tokens,tokens+n);
    }
    c.birthParameters=programParams_;
    c.shaderBirthSeed=uint32_t(at(Seed));c.shaderBirthOrdinal=uint32_t(at(Ordinal));c.shaderBirthSeedEnabled=at(Seeded);
    c.hostStateComplete=true;
    c.frameSerial=device_->frameSerial();
    return c;
}
bool ComputeParticles::settled() const {return !at(Births)&&!at(Kills)&&!at(SourceKills)&&!at(HeldKills);}
bool ComputeParticles::requestGpuCheckpoint(std::function<void(bool)> callback) {
    if(asyncCheckpointPending_||!readbackLifetime_||!readable()||!settled())return false;
    const bool owned=at(Owned);
    const size_t n=size_t(at(Room));
    if(!n||n>kGpuCheckpointCaptureMaxSlots)return false;
    const std::array<size_t,7> lengths{
        n*64,n*32,n*32,
        owned?n*8:0,owned?n*4:0,owned?n*4:0,owned?8*sizeof(uint32_t):0
    };
    constexpr size_t kChunkBytes=65536;
    size_t chunks=0;
    for(size_t bytes:lengths)chunks+=(bytes+kChunkBytes-1)/kChunkBytes;
    if(chunks==0 || chunks>16)return false;

    struct Pending {
        std::array<std::vector<uint8_t>,7> bytes;
        bool owned=false;
        size_t physicalSlots=0;
        GpuCheckpoint host;
        uint64_t frameRevision=0;
        size_t left=0;
        bool failed=false, acceptedAll=false;
        std::function<void(bool)> completion;
        std::shared_ptr<CheckpointReadbackBudget> budget;
        size_t reservedBytes=0, returnedBytes=0;
        uint32_t reservedChunks=0;
        ~Pending() {
            // All accepted callbacks release their captures before this
            // reservation is settled, even on partial enqueue or teardown.
            if(budget)budget->settle(reservedBytes,reservedChunks,returnedBytes);
        }
    };
    auto pending=std::make_shared<Pending>();
    pending->owned=owned;pending->physicalSlots=n;
    pending->host=hostCheckpoint();
    pending->frameRevision=revision();
    pending->completion=std::move(callback);
    pending->left=chunks;
    size_t totalBytes=0;
    for(size_t i=0;i<lengths.size();++i){pending->bytes[i].resize(lengths[i]);totalBytes+=lengths[i];}
    if(desc_.checkpointBudget &&
       !desc_.checkpointBudget->tryReserve(
            pending->host.frameSerial,totalBytes,uint32_t(chunks))) {
        ++stats_.checkpointBudgetDenied;
        return false; // cadence skips this capture; never block rendering
    }
    pending->budget=desc_.checkpointBudget;
    pending->reservedBytes=totalBytes;
    pending->reservedChunks=uint32_t(chunks);
    const std::weak_ptr<uint64_t> lifetime=readbackLifetime_;
    asyncCheckpointPending_=true;
    ++stats_.checkpointRequests;

    call(CloudDo_MARK);
    const std::array<gfx::BufferHandle,7> buffers{
        buffer(States),buffer(ProgramParams),buffer(Attributes),buffer(Owners),buffer(Stack),buffer(Living),buffer(Counters)
    };
    bool allAccepted=true;
    size_t acceptedChunks=0;
    for(size_t b=0;b<buffers.size() && allAccepted;++b) {
        for(size_t offset=0;offset<lengths[b];offset+=kChunkBytes) {
            const size_t length=std::min(kChunkBytes,lengths[b]-offset);
            const bool accepted=device_->readBufferRangeAsync(
                buffers[b],offset,length,
                [this,lifetime,pending,b,offset,length](
                    std::vector<uint8_t> data) {
                    const bool live=bool(lifetime.lock());
                    if(data.size()!=length)pending->failed=true;
                    else {
                        pending->returnedBytes+=length;
                        if(live) {
                            stats_.checkpointBytesReturned+=length;
                            std::memcpy(pending->bytes[b].data()+offset,
                                        data.data(),length);
                        }
                    }
                    if(!live)return; // destroyed/fallback; budget still settles
                    if(--pending->left!=0)return;
                    asyncCheckpointPending_=false;
                    bool complete=pending->acceptedAll && !pending->failed &&
                        gpuActive() && pending->owned==bool(at(Owned)) &&
                        (pending->owned||pending->host.remainingLifetime.size()==size_t(at(Limit)));
                    if(complete) {
                        GpuCheckpoint result=std::move(pending->host);
                        weave(result,pending->physicalSlots,pending->bytes[0].data(),pending->bytes[1].data(),pending->bytes[2].data());
                        if(pending->owned)complete=finishOwnedCheckpoint(result,pending->bytes[3].data(),
                            pending->bytes[4].data(),pending->bytes[5].data(),pending->bytes[6].data());
                        if(complete){
                            result.complete=true;
                            lastCheckpoint_=std::move(result);
                            checkpointRevision_=pending->frameRevision;
                            ++stats_.checkpointCompleted;
                        }
                    }
                    if(!complete&&pending->acceptedAll)++stats_.checkpointFailed;
                    if(pending->acceptedAll) {
                        checkpointCadence_.completed(complete);
                        stats_.checkpointAdaptiveBackoffs=checkpointCadence_.backoffs();
                        stats_.checkpointAdaptiveRecoveries=checkpointCadence_.recoveries();
                    }
                    if(pending->completion)pending->completion(complete);
                });
            if(!accepted) {allAccepted=false;break;}
            ++acceptedChunks;
        }
    }
    if(!allAccepted) {
        // Already accepted readbacks remain in-flight. They finish without
        // publishing a checkpoint or invoking a callback for a rejected API
        // request. A new request is permitted once they have all completed.
        pending->failed=true;
        pending->completion={};
        pending->left=acceptedChunks;
        if(acceptedChunks==0)asyncCheckpointPending_=false;
        ++stats_.checkpointFailed;
        return false;
    }
    pending->acceptedAll=true;
    return true;
}

GpuCheckpointStatus ComputeParticles::checkpointStatus() const {
    GpuCheckpointStatus status;
    status.gpuActive=gpuActive();
    status.pending=asyncCheckpointPending_;
    status.complete=lastCheckpoint_.complete;
    status.unsentBirths=at(Births)!=0;
    status.stagingRecoveryPending=at(Unsent)!=0;
    status.currentRevision=revision();
    status.capturedRevision=checkpointRevision_;
    status.physicalSlots=uint32_t(at(Room));
    status.killsAwaitingGpuFence=uint32_t(at(HeldKills));
    status.checkpointIntervalFrames=checkpointCadence_.intervalFrames();
    status.nextCheckpointRevision=checkpointCadence_.nextDueRevision();
    if(status.complete) {
        status.frameSerial=lastCheckpoint_.frameSerial;
        status.framesBehind=status.currentRevision>=status.capturedRevision
            ?status.currentRevision-status.capturedRevision : 0;
        status.fresh=status.currentRevision==status.capturedRevision;
    }
    status.restoreEligible=status.gpuActive && status.fresh &&
        sound() && settled() && lastCheckpoint_.gpuOwnedAllocation==bool(at(Owned)) &&
        lastCheckpoint_.slots.size()==status.physicalSlots &&
        lastCheckpoint_.remainingLifetime.size()==status.physicalSlots;
    return status;
}

bool ComputeParticles::exportFreshCheckpoint(
    std::vector<uint8_t>& bytes,size_t maxBytes,std::string* why) const {
    const auto reject=[&](const char* reason) {
        if(why)*why=reason;
        return false; // never modify caller's previous byte buffer
    };
    if(!gpuActive() || !device_ || !device_->gpuHealthy() ||
       at(Broken))return reject("GPU device unavailable or reset incomplete");
    const GpuCheckpointStatus status=checkpointStatus();
    if(!status.restoreEligible || status.pending)
        return reject("no complete fresh checkpoint at current GPU revision");
    if(!encodeGpuCheckpointDiagnostic(lastCheckpoint_,checkpointRevision_,
                                       bytes,maxBytes))
        return reject("checkpoint exceeds diagnostic byte limit or has invalid slots");
    if(why)why->clear();
    return true;
}

bool ComputeParticles::exportRestoreCheckpoint(const std::string& identity,std::vector<uint8_t>& bytes) const {
    const auto status=checkpointStatus();
    if(!status.restoreEligible||status.pending||!device_||!device_->gpuHealthy())return false;
    // External source tokens are process-local and cannot be imported safely.
    for(auto token:lastCheckpoint_.sourceTokens)if(token!=0)return false;
    return encodeRestoreCheckpoint(lastCheckpoint_,identity,bytes);
}
bool ComputeParticles::importRestoreCheckpoint(const std::string& expectedIdentity,const std::vector<uint8_t>& bytes) {
    GpuCheckpoint snapshot;
    if(!decodeRestoreCheckpoint(bytes,expectedIdentity,snapshot))return false;
    for(auto token:snapshot.sourceTokens)if(token!=0)return false;
    return restoreGpuSnapshot(snapshot);
}
bool ComputeParticles::restoreFreshGpuCheckpoint() {
    const auto status=checkpointStatus();
    if(!status.restoreEligible||status.pending||!device_||
       !device_->gpuHealthy()||!device_->canUpdateSharedBuffers()||
       !lastCheckpoint_.hostStateComplete)return false;
    return restoreGpuSnapshot(lastCheckpoint_);
}
bool ComputeParticles::retainFreshGpuCheckpoint() {
    const auto status=checkpointStatus();
    if(!status.restoreEligible||status.pending||!lastCheckpoint_.hostStateComplete)return false;
    if(checkpointHistory_.size()>=8)checkpointHistory_.pop_front();
    checkpointHistory_.push_back({nextHistoricalCheckpointId_++,lastCheckpoint_});
    return true;
}
std::vector<uint64_t> ComputeParticles::historicalGpuCheckpointIds() const {
    std::vector<uint64_t> ids;
    for(const auto& entry:checkpointHistory_)ids.push_back(entry.id);
    return ids;
}
bool ComputeParticles::restoreHistoricalGpuCheckpoint(uint64_t id) {
    for(const auto& entry:checkpointHistory_)if(entry.id==id)return restoreGpuSnapshot(entry.snapshot);
    reason_="Unknown or evicted historical checkpoint";return false;
}
bool ComputeParticles::restoreGpuSnapshot(const GpuCheckpoint& c) {
    ++collisionEpoch_;
    const bool owned=at(Owned);
    const size_t n=c.slots.size();
    if(!readable()||asyncCheckpointPending_||!c.complete||!c.hostStateComplete||c.gpuOwnedAllocation!=owned||
       c.remainingLifetime.size()!=n||c.sourceTokens.size()!=n)return false;
    if(owned?!n||n>kGpuCheckpointCaptureMaxSlots||!validOwnedGpuCheckpoint(c):!std::all_of(c.birthParameters.begin(),c.birthParameters.end(),[](float v){return finite(v);}))
        return false;
    const auto birth=c.birthParameters; // `c` may be the copy that the call makes forgotten
    const auto slots=c.slots;const auto left=c.remainingLifetime;const auto free=c.freeSlotOrder,alive=c.aliveSlotOrder;const auto tokens=c.sourceTokens;
    const int64_t row[11]{address(slots.data()),address(left.data()),address(free.data()),int64_t(free.size()),address(alive.data()),int64_t(alive.size()),
        address(tokens.data()),int64_t(n),c.shaderBirthSeed,c.shaderBirthOrdinal,c.shaderBirthSeedEnabled};
    if(!call(CloudDo_RESTORE,0,0,row))return false;
    programParams_=birth;
    return true;
}
bool ComputeParticles::captureGpuCheckpoint(GpuCheckpoint& out) {
    out={};
    if(asyncCheckpointPending_||!readable()||!settled())return false;
    const size_t n=size_t(at(Room));
    if(!n||n>kGpuCheckpointCaptureMaxSlots)return false;
    // A checkpoint must include all physical slots, not merely those that
    // survived the previous draw or the CPU-estimated indirect draw count.
    const auto read=[&](Buffer from,std::vector<float>& to){return device_->readBuffer(buffer(from),to.data(),to.size()*4);};
    std::vector<float> states(n*16),params(n*8),attributes(n*8);
    if(!read(States,states)||!read(ProgramParams,params)||!read(Attributes,attributes))return false;
    GpuCheckpoint next=hostCheckpoint();
    weave(next,n,states.data(),params.data(),attributes.data());
    if(at(Owned)){
        std::vector<uint8_t> owners(n*8),free(n*4),alive(n*4);
        std::array<uint8_t,32> counters{};
        if(!device_->readBuffer(buffer(Owners),owners.data(),owners.size())||
           !device_->readBuffer(buffer(Stack),free.data(),free.size())||
           !device_->readBuffer(buffer(Living),alive.data(),alive.size())||
           !device_->readBuffer(buffer(Counters),counters.data(),counters.size())||
           !finishOwnedCheckpoint(next,owners.data(),free.data(),alive.data(),counters.data()))return false;
    }
    next.complete=true;
    out=next;
    lastCheckpoint_=std::move(next);
    checkpointRevision_=revision();
    return true;
}

void ComputeParticles::switchToCpu(const std::string& why) {
    ++stats_.gpuFallbacks;
    knowErrors(false);
    // Restore only a complete checkpoint captured after the LAST submitted
    // GPU frame, with no pending unsent births. A stale checkpoint must never
    // resurrect particles that have died or silently omit recent births.
    const GpuCheckpointStatus capture=checkpointStatus();
    const bool canRestore=capture.restoreEligible&&(!at(Owned)||
        std::none_of(lastCheckpoint_.sourceTokens.begin(),lastCheckpoint_.sourceTokens.end(),[](uint64_t token){return token!=0;}));
    std::vector<fx::FxImportedParticle> restored;
    if(canRestore) {
        restored.reserve(lastCheckpoint_.slots.size());
        for(size_t i=0;i<lastCheckpoint_.slots.size();++i) {
            const auto& src=lastCheckpoint_.slots[i];
            if(src.positionAge.w<0.f || lastCheckpoint_.remainingLifetime[i]<=0.f)
                continue;
            fx::FxImportedParticle p;
            p.pos={src.positionAge.x,src.positionAge.y,src.positionAge.z};
            p.vel={src.velocityLife.x,src.velocityLife.y,src.velocityLife.z};
            p.age=src.positionAge.w;
            p.lifetime=src.velocityLife.w;
            p.size=src.size.x;
            p.tint={src.tint.x,src.tint.y,src.tint.z,src.tint.w};
            p.programParams=src.programParams;
            p.customAttributes=src.attributes;
            restored.push_back(p);
        }
    }
    // A slot intentionally queued for selective kill is not a lost particle.
    const uint32_t owned=at(Owned)?stats_.alive:uint32_t(at(Limit)-at(Free)-at(Kills)-at(HeldKills));
    releaseGpu();backend_=ComputeBackend::Cpu;
    const bool ok=initCpu();
    bool imported=false;
    if(ok && canRestore)
        imported=cpu_.importLiveParticles(cpuEffect_,restored);
    const uint32_t recovered=imported?uint32_t(restored.size()):0u;
    stats_.recoveredOnFallback+=recovered;
    stats_.lostOnFallback+=owned>=recovered?owned-recovered:0u;
    reason_=why+(ok
        ?(imported?"; restored particles from current GPU checkpoint"
                   :capture.complete && !capture.fresh
                    ?"; CPU fallback: stale GPU checkpoint ("+
                      std::to_string(capture.framesBehind)+" submissions behind); particles lost"
                    :capture.unsentBirths
                     ?"; CPU fallback: unsent GPU births; particles lost"
                     :"; CPU fallback active; checkpoint missing/incompatible")
        :"; CPU fallback init failed");
    initialized_=ok;stats_.alive=recovered;stats_.gpuBytes=0;
    stats_.submittedSlots=0;
    forgetCheckpoint();
}

} // namespace nemi::spectra
