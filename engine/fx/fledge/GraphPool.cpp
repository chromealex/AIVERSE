// The C++ side of engine/fledge/graph_pool.fdg: the clouds, effects and texts of the pool, which are C++ for as long as their owners are.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuPoolWorld.h"
#include "engine/fx/SpectraGpuProgram.h"
#include "engine/fx/SpectraParticleProgram.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <limits>
#include <new>
#include <utility>

namespace nemi::spectra {
using fledge::detail::SmallMemory;
using fledge::detail::text;

const int64_t GpuPoolWorld::kNothing[32]={};
const int GpuPoolWorld::kGroup=SwarmDo_GROUP;

namespace {
std::atomic<uint64_t> nextSourceWorldEpoch{1};
std::string said(int code) {
    const SmallMemory memory;
    return text(nemi_fdg_pool_text(code));
}
int64_t whole(size_t n) {return int64_t(std::min<size_t>(n,size_t(INT64_MAX)));}
template<class T> const T* rowAt(int64_t address) {return reinterpret_cast<const T*>(intptr_t(address));}
// Flags of graph_pool.fdg: what can be done with an effect while its sources live.
int abilities(const PoolRecoveryEffect& e) {
    int flags=0;
    if(e.effect.emitters.size()==1) {
        const auto& o=e.options;const auto& m=e.effect.emitters[0];
        if(o.gpuProgram&&!o.gpuBirthRandom&&!o.reportCollisionEvents&&!o.volumeMaterial.enabled&&!m.collision.enabled&&m.subEmitters.empty())flags|=256;
        if(m.particleProgram.isObject()&&m.particleProgram.dump(-1).size()<=8192)flags|=512;
    }
    if(e.authoredGraph.isObject()) {
        flags|=1024;
        if(e.authoredGraph.dump(-1).size()<=16384&&e.graphOverrides.dump(-1).size()<=4096)flags|=2048;
    }
    return flags;
}
bool takesParameters(const fx::EffectDef& effect) {
    return effect.emitters.size()==1&&(!effect.emitters[0].particleProgram.isNull()||!effect.emitters[0].shaderGraph.isNull());
}
std::vector<float> rulesOf(const std::array<float,8>& values,const ComputeEmitterDesc& gpu,const InstanceParameterTable& named) {
    std::vector<float> v(values.begin(),values.end());
    v.insert(v.end(),{gpu.lifetime,gpu.speed,float(named.size())});
    for(const auto& [name,p]:named)v.insert(v.end(),{float(p.slot),p.minimum,p.maximum});
    return v;
}
std::string groupKey(const fx::EffectDef& effect,const GraphRuntimeOptions& options) {
    const std::string serialized=fx::effectToJson(effect,false).dump(-1);
    // A short identity instead of all distances: exact equality is checked before a group is shared.
    uint64_t sdfHash=kFnv64Offset;
    if(effect.emitters.size()==1) {
        const auto& sdf=effect.emitters[0].collision.staticSdf;
        const auto mix=[&](float value){sdfHash=fnvMix64(sdfHash,std::bit_cast<uint32_t>(value));};
        sdfHash=fnvMix64(sdfHash,sdf.dimension);
        mix(sdf.origin.x);mix(sdf.origin.y);mix(sdf.origin.z);mix(sdf.spacing);
        for(float value:sdf.samples)mix(value);
    }
    std::string key=std::to_string(serialized.size())+":"+serialized+"|"+std::to_string(sdfHash);
    const auto& a=options.adaptiveCheckpoint;
    for(const uint64_t n:{uint64_t(options.capacity),uint64_t(options.quality),uint64_t(options.gpuProgram),uint64_t(options.reportCollisionEvents),
            uint64_t(options.routePoolCollisionChildren),uint64_t(options.gpuMaterial),uint64_t(options.gpuIndirect),uint64_t(options.proceduralBillboards),
            uint64_t(options.gpuOwnedAllocation),uint64_t(options.checkpointEveryFrames),uint64_t(a.enabled),uint64_t(a.maxIntervalFrames),
            uint64_t(a.recoverAfterCompletions)})
        key+="|"+std::to_string(n);
    return key;
}
} // namespace

struct GpuPoolWorld::Wish {
    std::string key;
    const ComputeEmitterDesc* gpu=nullptr;
    const std::string* why=nullptr; // it cannot run on the GPU
    std::string collisionChild;
    const fx::EffectDef* effect=nullptr;
    PoolRecoveryEffect* own=nullptr;
};

// The questions ASK_ of graph_pool.fdg in their order.
namespace { enum SwarmAsk { SwarmAsk_SAY, SwarmAsk_SAY_IF_SILENT, SwarmAsk_EXPLAIN, SwarmAsk_OUT_OF_RANGE, SwarmAsk_MATCH, SwarmAsk_MAKE, SwarmAsk_CPU_DEFINE,
    SwarmAsk_CPU_RELEASE, SwarmAsk_LOOK, SwarmAsk_SHARE, SwarmAsk_SAMPLE, SwarmAsk_BIRTH, SwarmAsk_CPU_PLAY, SwarmAsk_CPU_ALIVE, SwarmAsk_CPU_KILL,
    SwarmAsk_KILL, SwarmAsk_VIEW, SwarmAsk_CPU_VIEW, SwarmAsk_COLLECT, SwarmAsk_READING, SwarmAsk_PROVE, SwarmAsk_RETIRE, SwarmAsk_FREE,
    SwarmAsk_CPU_STEP, SwarmAsk_STEP, SwarmAsk_ASK_CHILDREN, SwarmAsk_CPU_DRAW, SwarmAsk_DRAW, SwarmAsk_CLEAR, SwarmAsk_CPU_CLEAR,
    SwarmAsk_PUBLICATION }; }

struct GpuPoolWorld::State {
    struct Inside {
        explicit Inside(fl_memory* m):before(nemi_fdg_memory_use(m)) {}
        ~Inside() {nemi_fdg_memory_use(before);}
        fl_memory* before;
    };
    explicit State(GpuPoolWorld* owner):host{&answer,nullptr,owner} {if(!memory)throw std::bad_alloc();}
    static int64_t answer(fledge::AskDoor* d,int32_t what,int64_t a,int64_t b,const fledge::AskDoor::More* more) {
        return static_cast<GpuPoolWorld*>(d->self)->asked(what,a,b,more->to());
    }
    ~State() {nemi_fdg_memory_free(memory);}
    fledge::AskDoor host;
    fl_memory* memory=nemi_fdg_memory_new(0);
    decltype(nemi_fdg_graph_pool({},{},{})) pool{};
};
GpuPoolWorld::GpuPoolWorld() = default;
GpuPoolWorld::~GpuPoolWorld() {shutdown();}

void GpuPoolWorld::say(int code) {
    if(code)reason_=said(code);else reason_.clear();
}
int64_t GpuPoolWorld::query(int what,int64_t a,int64_t b,const void* data)const {
    if(!state_)return 0;
    const auto run=[&](void* door){
        const State::Inside inside(state_->memory);
        return state_->pool.fn(state_->pool.ctx,SwarmDo(what),door,a,b,const_cast<void*>(data));
    };
    if(!device_)return run(nullptr);
    gfx::DeviceDoor door(*device_);
    return run(door.door());
}
int64_t GpuPoolWorld::call(int what,int64_t a,int64_t b,const void* data) {
    const auto r=query(what,a,b,data);
    if(!state_)return r;
    resetReport_={bool(at(Retry)),bool(at(IsLost)),uint32_t(at(ResetGroups)),uint32_t(at(Accepted)),uint32_t(at(FailedGroup)),uint64_t(at(Attempts))};
    const int64_t* n=counted_;
    auto& s=stats_;
    // In the order of the places in `stats` of graph_pool.fdg.
    const auto take=[&](auto&... to){((to=std::remove_reference_t<decltype(to)>(*n++)),...);};
    take(s.gpuGroups,s.cpuDefinitions,s.activeSources,s.continuousBursts,s.continuousSkipped,s.pressureSkipped,s.continuousFrameBudget,s.pressureActive,
        s.particlePressureLatched,s.readbackPressureLatched,s.pressureHeldFrames,s.sourceCapacity,s.selectiveKillRequests,s.collisionChildRequests,
        s.collisionChildrenPlayed,s.collisionChildrenDropped,s.submittedBursts,s.rejectedBursts,s.frameBursts,s.cpuDrawCalls,s.gpuDrawCalls,
        s.cpuParticles,s.gpuParticlesEstimated,s.gpuBytes,s.sharedSdfBytes,s.sharedSdfEntries,s.sharedSdfPayloadBytes,s.sdfAtlasBytes,s.sdfAtlasPages);
    return r;
}
int64_t GpuPoolWorld::ofSource(int what,PoolSourceId id,const void* data) {
    return call(what,slotOf(id),id.generation,data);
}
const PoolRecoveryEffect& GpuPoolWorld::definition(int64_t which)const {
    return which>>32?*clouds_[size_t((which>>32)-1)].own:effects_.at(nameOf(which)).recipe;
}

void GpuPoolWorld::make(Cloud& cloud,const Wish& wish) {
    cloud.key=wish.key;
    cloud.collisionChild=wish.collisionChild;
    if(!cloud.collisionChild.empty())cloud.collisionInbox=std::make_shared<GpuCollisionBatch>();
    if(wish.own)cloud.own=std::move(*wish.own);
}

int64_t GpuPoolWorld::asked(int what,int64_t a,int64_t b,void* data) {
    const auto particles=[&]()->ComputeParticles& {return *clouds_[size_t(a)].particles;};
    const auto place=[](const float* v){return fx::float3{v[0],v[1],v[2]};};
    const auto* v=static_cast<float*>(data);
    switch(what) {
    case SwarmAsk_SAY:say(int(a));return 1;
    case SwarmAsk_SAY_IF_SILENT:if(reason_.empty())say(int(a));return 1;
    case SwarmAsk_EXPLAIN:reason_=*wish_->why;return 1;
    case SwarmAsk_OUT_OF_RANGE:
        reason_="out-of-range SpectraFX pooled runtime parameter '"+std::next(definition(a).named.begin(),b)->first+"'";
        return 1;
    case SwarmAsk_MATCH:return clouds_[size_t(a)].key==wish_->key&&particles().sameStaticSdf(wish_->gpu->staticSdf);
    case SwarmAsk_MAKE: {
        auto made=std::make_unique<ComputeParticles>();
        ComputeEmitterDesc desc=*wish_->gpu;
        desc.backend=ComputePreference::RequireGpu;
        desc.hostGraphSourceTokens=true; // pool source metadata, compact or expanded
        if(!made->init(device_,desc)||!made->gpuActive()) {
            reason_=(b?"":"GPU pool group initialization failed: ")+made->reason();
            return 0;
        }
        if(size_t(a)==clouds_.size())clouds_.emplace_back();
        auto& cloud=clouds_[size_t(a)]=Cloud{};
        cloud.particles=std::move(made);
        make(cloud,*wish_);
        return 1;
    }
    case SwarmAsk_CPU_DEFINE: {
        const int id=cpu_.defineEffect(*wish_->effect); // retains entire original EffectDef
        if(id<0)reason_+="; shared CPU fallback rejected full effect: "+cpu_.error();
        return id;
    }
    case SwarmAsk_CPU_RELEASE:cpu_.releaseEffect(int(a));return 1;
    case SwarmAsk_LOOK: {
        const auto& p=particles();
        const int64_t seen[]{p.stats().alive,int64_t(p.stats().gpuBytes),p.gpuActive(),p.liveGraphAppearancePublished(),p.liveGraphAppearanceEligible(),
            p.liveGraphAppearanceEmpty(),p.programAllocationDrained()};
        std::copy(std::begin(seen),std::end(seen),const_cast<int64_t*>(rowAt<int64_t>(at(SeenAt))));
        return 1;
    }
    case SwarmAsk_SHARE: {
        const auto* c=sharedSdfCache_.get();
        const int64_t shared[]{c?int64_t(c->liveBytes()):0,c?int64_t(c->liveEntries()):0,c?int64_t(c->livePayloadBytes()):0,c?int64_t(c->atlasBytes()):0,
            c?int64_t(c->atlasPages()):0,int64_t(cpu_.stats().particles)};
        std::copy(std::begin(shared),std::end(shared),const_cast<int64_t*>(rowAt<int64_t>(at(SeenAt)))+8);
        return 1;
    }
    case SwarmAsk_SAMPLE: {
        dataStats_={};
        if(a<0)return 1;
        std::array<float,8> before,after;
        std::copy_n(v+10,8,before.begin());
        after=before;
        const auto& d=definition(a);
        if(!sampleDataInterfaces(d.dataBindings,d.named,dataRegistry_,place(v),before,after,reason_,&dataStats_))return 0;
        std::copy(after.begin(),after.end(),static_cast<float*>(data)+10);
        return 1;
    }
    case SwarmAsk_BIRTH: {
        auto& p=particles();
        if(b&1)for(uint32_t i=0;i<8;++i)
            // Only births to come: what lives in this group keeps its numbers.
            if(!p.setProgramParameter(i,v[10+i],false)) {reason_="failed to set pooled GPU per-source parameter";return 0;}
        const fx::LiveGraphEmission birth{v[18],v[19],v[20]};
        const bool ok=p.burstAt(place(v),place(v+3),{v[6],v[7],v[8],v[9]},uint64_t(at(Token)),b&2?&birth:nullptr);
        if(!ok&&reason_.empty())reason_=p.reason();
        return ok;
    }
    case SwarmAsk_CPU_PLAY: {
        std::array<float,8> params;
        std::copy_n(v+10,8,params.begin());
        return cpu_.playWithProgramParameters(int(a),place(v),place(v+3),1.f,{v[6],v[7],v[8],v[9]},params).id;
    }
    case SwarmAsk_CPU_ALIVE:return cpu_.alive({uint32_t(a)});
    case SwarmAsk_CPU_KILL:cpu_.kill({uint32_t(a)});return 1;
    case SwarmAsk_KILL:return particles().killSourceParticles(uint64_t(b));
    case SwarmAsk_VIEW:particles().setView(*view_);return 1;
    case SwarmAsk_CPU_VIEW:cpu_.setView(*view_);return 1;
    case SwarmAsk_COLLECT:if(allocationBudget_&&device_)allocationBudget_->collect(device_->gpuCompletedFence());return 1;
    case SwarmAsk_READING:return checkpointBudget_?int64_t(checkpointBudget_->stats().bytesInFlight):0;
    case SwarmAsk_PROVE:return particles().requestProgramDrainProof();
    case SwarmAsk_RETIRE:clouds_[size_t(a)].collisionInbox.reset();return 1;
    case SwarmAsk_FREE:clouds_[size_t(a)]=Cloud{};return 1;
    case SwarmAsk_CPU_STEP:cpu_.update(dt_);return 1;
    case SwarmAsk_STEP:
        if(particles().step(dt_))return 1;
        reason_="GPU pool group step: "+particles().reason();
        return 0;
    case SwarmAsk_ASK_CHILDREN: {
        auto& cloud=clouds_[size_t(a)];
        if(!cloud.collisionInbox)cloud.collisionInbox=std::make_shared<GpuCollisionBatch>();
        return particles().requestGpuCollisionEvents([inbox=std::weak_ptr<GpuCollisionBatch>(cloud.collisionInbox)](bool ok,GpuCollisionBatch batch){
            if(auto target=inbox.lock();ok&&target)*target=std::move(batch);
        });
    }
    case SwarmAsk_CPU_DRAW:cpu_.draw(*fog_,renderer_);return int64_t(cpu_.stats().drawCalls);
    case SwarmAsk_DRAW: {
        GraphLiveAppearanceTable table;
        const auto* tokens=rowAt<int64_t>(at(TokensAt));
        const auto* tints=rowAt<float>(at(TintsAt));
        for(int64_t i=0;i<b;++i) {
            fx::LiveFxAppearance look;
            std::copy_n(tints+i*4,4,look.tint.begin());
            table.add(uint64_t(tokens[i]),look);
        }
        particles().draw(*fog_,{},table);
        return particles().stats().drawCalls;
    }
    case SwarmAsk_CLEAR:
        if(particles().tryClear())return 1;
        reason_="SpectraFX pooled rollback partially prepared ("+std::to_string(b)+"/"+std::to_string(at(ResetGroups))+
            " groups accepted), failed group "+std::to_string(a)+": "+particles().reason();
        return 0;
    case SwarmAsk_CPU_CLEAR:cpu_.clear();return 1;
    case SwarmAsk_PUBLICATION: {
        fx::LiveGpuFxAppearanceData look;
        fx::LiveGpuFxAppearanceState::activate(look);
        return int64_t(look.publication_);
    }
    }
    return 0;
}

bool GpuPoolWorld::init(gfx::Device* device, PoolWorldBudgets budgets) {
    shutdown();
    // Safety ceilings, not preallocated storage. Admission also checks bytes.
    budgets.maxGpuGroups=std::min<uint32_t>(budgets.maxGpuGroups,4096);
    budgets.maxGroupCapacity=std::clamp<uint32_t>(budgets.maxGroupCapacity,1,kGpuEmitterMaxSlots);
    budgets.maxBurstsPerFrame=std::min<uint32_t>(budgets.maxBurstsPerFrame,262144);
    budgets.maxSources=std::clamp<uint32_t>(budgets.maxSources,1,1048576);
    auto& shed=budgets.loadShedding;
    if(shed.enabled) {
        shed.recoverBelowPercent=std::clamp<uint32_t>(shed.recoverBelowPercent,1u,100u);
        shed.maxContinuousBurstsPerFrame=std::min(shed.maxContinuousBurstsPerFrame,budgets.maxBurstsPerFrame);
        shed.reserveManualBursts=std::min(shed.reserveManualBursts,budgets.maxBurstsPerFrame);
    }
    budgets_=budgets;
    stats_.sourceCapacity=budgets_.maxSources;
    device_=device;
    if(!cpu_.init(device_,budgets_.quality)) {
        reason_="SpectraFX pooled CPU world init failed: "+cpu_.error();
        device_=nullptr;
        return false;
    }
    checkpointBudget_=budgets_.sharedCheckpointBudget
        ?budgets_.sharedCheckpointBudget
        :std::make_shared<CheckpointReadbackBudget>(budgets_.checkpointReadback);
    allocationBudget_=device_?device_->acquireGpuAllocationBudget(budgets_.sharedAllocationBudget,budgets_.maxGpuAllocationBytes):
        (budgets_.sharedAllocationBudget?budgets_.sharedAllocationBudget:std::make_shared<GpuAllocationBudget>(budgets_.maxGpuAllocationBytes));
    if(!allocationBudget_) {
        reason_="SpectraFX allocation budget conflicts with canonical Device ledger";cpu_.shutdown();device_=nullptr;return false;
    }
    if(device_)sharedSdfCache_=std::make_shared<SharedSdfGpuCache>(*device_,true);
    sourceWorldEpoch_=nextSourceWorldEpoch.fetch_add(1,std::memory_order_relaxed);
    state_=std::make_unique<State>(this);
    // In the order of the places in the limits of graph_pool.fdg.
    int64_t limits[]{budgets_.maxGpuGroups,budgets_.maxBurstsPerFrame,budgets_.maxSources,shed.enabled,budgets_.loadShedding.maxContinuousBurstsPerFrame,
        budgets_.loadShedding.reserveManualBursts,budgets_.loadShedding.estimatedParticleSoftLimit,whole(budgets_.loadShedding.maxReadbackBytesInFlight),
        budgets_.loadShedding.recoverBelowPercent};
    {
        const State::Inside inside(state_->memory);
        state_->pool=nemi_fdg_graph_pool(device_!=nullptr,{limits,int64_t(std::size(limits))},
            &state_->host);
    }
    now_=rowAt<int64_t>(query(SwarmDo_FACTS,0));
    counted_=rowAt<int64_t>(query(SwarmDo_FACTS,1));
    reason_.clear();
    return true;
}

void GpuPoolWorld::shutdown() {
    // Destroy GPU resources before the caller's graphics Device.
    clouds_.clear();
    now_=kNothing;counted_=nullptr;
    state_.reset();
    resetReport_={};
    dataRegistry_=nullptr;dataStats_={};
    names_.clear();effects_.clear();
    sourceWorldEpoch_=0;
    checkpointBudget_.reset();
    sharedSdfCache_.reset();
    allocationBudget_.reset();
    cpu_.shutdown();
    device_=nullptr;
    stats_={};
    reason_.clear();
}

bool GpuPoolWorld::defineGraph(const std::string& name,const Json& graph,
                              const Json& overrides,
                              const GraphRuntimeOptions& options) {
    if(!at(Ready) || at(Open) || presentationBlocked()) {
        reason_="define pooled SpectraFX graph requires a healthy, unblocked presentation world";
        return false;
    }
    InstanceParameterTable named;
    DataInterfaceBindings dataBindings;
    std::vector<std::string> errors;
    if(graph.getInt("version")==2 &&
       (!loadInstanceParameterTable(graph["instanceParameters"],named,errors) ||
        !loadDataInterfaceBindings(graph["dataInterfaces"],named,dataBindings,errors))) {
        reason_=errors.empty()?"invalid GPU pool instanceParameters":errors.front();
        return false;
    }
    fx::EffectDef effect;
    if(!fx::compileSpectraGraph(graph,overrides,effect,errors,options.sdfReader)) {
        reason_=errors.empty()?"SpectraFX graph compilation failed":errors.front();
        return false;
    }
    if(!defineCompiled(name,effect,options,named,dataBindings))return false;
    // Keep bounded authoring provenance for live graph replacement. The
    // compiled definition remains the recovery authority.
    if(graph.dump(-1).size()<=16384&&overrides.dump(-1).size()<=4096){
        auto& e=effects_.at(name);
        e.recipe.authoredGraph=graph;e.recipe.graphOverrides=overrides;
        call(SwarmDo_GRAPH_KNOWN,e.id,abilities(e.recipe));
    }
    return true;
}

bool GpuPoolWorld::defineEffect(const std::string& name,
                               const fx::EffectDef& effect,
                               const GraphRuntimeOptions& options) {
    if(!at(Ready) || at(Open) || presentationBlocked()) {
        reason_="define pooled SpectraFX effect requires a healthy, unblocked presentation world";
        return false;
    }
    return defineCompiled(name,effect,options,{});
}

GraphRuntimeOptions GpuPoolWorld::bounded(const GraphRuntimeOptions& options)const {
    // Never more than what a group may have, also if a caller asks for it. All groups of a device share one limiter.
    GraphRuntimeOptions actual=options;
    actual.capacity=std::min(options.capacity,budgets_.maxGroupCapacity);
    actual.quality=std::min(options.quality,budgets_.quality);
    actual.checkpointBudget=checkpointBudget_;
    actual.allocationBudget=allocationBudget_;
    actual.sharedSdfCache=sharedSdfCache_;
    return actual;
}

bool GpuPoolWorld::defineCompiled(const std::string& name,
                                 const fx::EffectDef& effect,
                                 const GraphRuntimeOptions& options,
                                 const InstanceParameterTable& named,
                                 const DataInterfaceBindings& dataBindings) {
    if(name.empty()||name.size()>128) {
        reason_="SpectraFX pool effect name must be 1..128 bytes";
        return false;
    }
    const auto actual=bounded(options);
    Wish wish;
    const GraphGpuEligibility eligible=inspectPoolGraphGpuEligibility(effect,actual,&wish.collisionChild);
    const bool available=device_&&supportsSpectraCompute(*device_,actual.gpuOwnedAllocation)&&actual.quality>=fx::FxQuality::Medium;
    wish.gpu=&eligible.gpu;wish.why=&eligible.reason;wish.effect=&effect;
    if(eligible.eligible&&available)wish.key=groupKey(effect,actual);
    // Only CPU-side authoring, so that a new pool can declare the effect again after the host rebuilt gfx::Device.
    PoolRecoveryEffect recipe;
    recipe.name=name;recipe.effect=effect;recipe.options=options;
    recipe.options.checkpointBudget.reset();
    recipe.options.allocationBudget.reset();
    recipe.options.sdfReader={};
    recipe.options.sharedSdfCache.reset();
    recipe.named=named;
    for(const auto& [key,p]:named)recipe.defaults[p.slot]=p.initial;
    recipe.dataBindings=dataBindings;
    const int flags=(options.preference!=ComputePreference::CpuOnly?1:0)|(eligible.eligible?2:0)|(available?4:0)|
        (options.preference==ComputePreference::RequireGpu?8:0)|(takesParameters(effect)?16:0)|(dataBindings.empty()?0:32)|
        (wish.collisionChild.empty()?0:64)|abilities(recipe);
    const auto known=effects_.find(name);
    const int id=known!=effects_.end()?known->second.id:int(names_.size());
    const auto v=rulesOf(recipe.defaults,eligible.gpu,named);
    wish_=&wish;
    const bool ok=call(SwarmDo_DEFINE,id,flags,v.data());
    wish_=nullptr;
    if(!ok)return false;
    if(known!=effects_.end())known->second.recipe=std::move(recipe);
    else names_.push_back(&effects_.emplace(name,Effect{id,std::move(recipe)}).first->first);
    return true;
}

bool GpuPoolWorld::setLoadShedding(PoolLoadSheddingPolicy policy) {
    const int64_t v[]{policy.enabled,policy.maxContinuousBurstsPerFrame,policy.reserveManualBursts,policy.estimatedParticleSoftLimit,
        whole(policy.maxReadbackBytesInFlight),policy.recoverBelowPercent};
    if(!state_)say(13);
    if(!call(SwarmDo_SHED,0,0,v))return false;
    budgets_.loadShedding=policy;
    return true;
}

bool GpuPoolWorld::setNamedParameter(const std::string& effectName,
                                     const std::string& parameterName,float value) {
    const auto it=effects_.find(effectName);
    if(it==effects_.end()) {
        reason_="unknown SpectraFX pool effect '"+effectName+"'";
        return false;
    }
    auto& recipe=it->second.recipe;
    const auto param=recipe.named.find(parameterName);
    if(param==recipe.named.end()||!checkInstanceParameterValue(param->second,value)) {
        reason_="invalid or out-of-range pooled instance parameter '"+parameterName+"'";
        return false;
    }
    recipe.defaults[param->second.slot]=value;
    call(SwarmDo_DEFAULT,it->second.id,param->second.slot,&value);
    reason_.clear();
    return true;
}

PoolSourceId GpuPoolWorld::createSource(const std::string& effectName) {
    const auto it=effects_.find(effectName);
    if(!state_)say(7);
    const auto slot=state_?call(SwarmDo_MAKE_SOURCE,it==effects_.end()?-1:it->second.id):-1;
    if(slot<0)return {};
    return {sourceWorldEpoch_,uint32_t(slot),uint32_t(at(Given))};
}
bool GpuPoolWorld::sourceBindingCurrent(PoolSourceId id) const {return query(SwarmDo_IS_CURRENT,slotOf(id),id.generation);}
bool GpuPoolWorld::sourceActive(PoolSourceId id) const {return query(SwarmDo_IS_ACTIVE,slotOf(id),id.generation);}
bool GpuPoolWorld::pauseSource(PoolSourceId id) {return ofSource(SwarmDo_PAUSE,id);}
bool GpuPoolWorld::resumeSource(PoolSourceId id) {return ofSource(SwarmDo_RESUME,id);}
bool GpuPoolWorld::retireSource(PoolSourceId id) {return ofSource(SwarmDo_RETIRE,id);}
bool GpuPoolWorld::killSourceParticles(PoolSourceId id) {return ofSource(SwarmDo_KILL,id);}
bool GpuPoolWorld::canStopSource(PoolSourceId id,bool killLiving) const {
    return killLiving?query(SwarmDo_CAN_STOP,slotOf(id),id.generation):query(SwarmDo_EXISTS,slotOf(id),id.generation);
}
bool GpuPoolWorld::stopSource(PoolSourceId id,bool killLiving) {
    return (!killLiving||killSourceParticles(id))&&ofSource(SwarmDo_PAUSE,id);
}
bool GpuPoolWorld::setSourceTransform(PoolSourceId id,fx::float3 p,fx::float3 d,fx::float4 t) {
    const float v[]{p.x,p.y,p.z,d.x,d.y,d.z,t.x,t.y,t.z,t.w};
    return ofSource(SwarmDo_PLACE,id,v);
}
bool GpuPoolWorld::detachSourceTransform(PoolSourceId id) {return ofSource(SwarmDo_DETACH,id);}
bool GpuPoolWorld::configureContinuous(PoolSourceId id,PoolContinuousEmission e) {
    const float v[]{e.burstsPerSecond,e.metresPerBurst,e.lifetimeSeconds,float(e.maxBurstsPerFrame)};
    return ofSource(SwarmDo_FLOW,id,v);
}
bool GpuPoolWorld::setSourceNamedParameter(PoolSourceId id,const std::string& name,float value) {
    const auto which=slotOf(id)<0?-1:query(SwarmDo_DEFINITION,slotOf(id),id.generation);
    if(which<0)return false;
    const auto& named=definition(which).named;
    const auto param=named.find(name);
    if(param==named.end()||!checkInstanceParameterValue(param->second,value))return false;
    const float v[]{float(param->second.slot),value};
    return ofSource(SwarmDo_VALUE,id,v); // future emissions only; existing GPU particles not changed
}
bool GpuPoolWorld::emitSource(PoolSourceId id,fx::float3 p,fx::float3 d,fx::float4 t) {
    if(!state_) {say(3);return false;}
    const float v[]{p.x,p.y,p.z,d.x,d.y,d.z,t.x,t.y,t.z,t.w};
    return ofSource(SwarmDo_EMIT,id,v);
}
bool GpuPoolWorld::burst(const std::string& effectName,fx::float3 p,fx::float3 d,fx::float4 t,const std::array<float,8>* params) {
    if(!state_) {++stats_.rejectedBursts;say(1);return false;}
    float v[18]{p.x,p.y,p.z,d.x,d.y,d.z,t.x,t.y,t.z,t.w};
    if(params)std::copy(params->begin(),params->end(),v+10);
    const auto it=effects_.find(effectName);
    return call(SwarmDo_BURST,it==effects_.end()?-1:it->second.id,params!=nullptr,v);
}

bool GpuPoolWorld::beginPresentationFrame(const fx::SpectraFxView& view) {
    if(!state_) {say(5);return false;}
    view_=&view;
    return call(SwarmDo_BEGIN,view.valid());
}
bool GpuPoolWorld::step(float dt) {
    if(!state_) {say(6);return false;}
    dt_=dt;
    return call(SwarmDo_STEP,0,0,&dt);
}
void GpuPoolWorld::draw(const fx::FxFog& fog,render::Renderer3D* renderer) {
    fog_=&fog;renderer_=renderer;
    call(SwarmDo_DRAW);
}
bool GpuPoolWorld::drawPrepared(const fx::FxFog& fog,render::Renderer3D* renderer) {
    fog_=&fog;renderer_=renderer;
    return call(SwarmDo_REDRAW);
}
void GpuPoolWorld::endPresentationFrame() {call(SwarmDo_END);}
bool GpuPoolWorld::liveAppearanceFrameReady() const noexcept {return !state_||query(SwarmDo_SHOWN);}

// ---- what can be changed while a source lives

int64_t GpuPoolWorld::find(uint64_t publication,int kind)const {
    return state_?query(SwarmDo_FIND,int64_t(publication),kind):-1;
}
std::vector<int64_t> GpuPoolWorld::targets(int kind,size_t limit)const {
    const auto n=query(SwarmDo_TARGETS,kind,whole(limit));
    const auto* list=rowAt<int64_t>(at(ListAt));
    return n?std::vector<int64_t>(list,list+n):std::vector<int64_t>{};
}
fx::LiveFxTarget GpuPoolWorld::appearanceOf(int64_t slot)const {
    query(SwarmDo_SOURCE,slot);
    const auto* n=rowAt<int64_t>(at(FactsAt));
    fx::LiveFxAppearance look;
    std::copy_n(rowAt<float>(at(ShapeAt)),4,look.tint.begin());
    // The logical source emitted, but its exact current live count is not
    // known without GPU readback. Never mislabel the group count as its own.
    return {-1,uint64_t(n[0]),uint64_t(n[1]),look,0,nameOf(n[4]),0,true};
}
fx::LiveGraphEmissionTarget GpuPoolWorld::emissionOf(int64_t slot)const {
    query(SwarmDo_SOURCE,slot);
    const auto* n=rowAt<int64_t>(at(FactsAt));
    const auto* v=rowAt<float>(at(ShapeAt));
    return {uint64_t(n[0]),uint64_t(n[2]),{v[4],v[5],v[6]},nameOf(n[4])};
}
LivePoolProgramTarget GpuPoolWorld::programOf(int64_t slot)const {
    query(SwarmDo_SOURCE,slot);
    const auto* n=rowAt<int64_t>(at(FactsAt));
    return {uint64_t(n[0]),uint64_t(n[3]),definition(n[5]).effect.emitters[0].particleProgram,nameOf(n[4])};
}
LivePoolGraphTarget GpuPoolWorld::graphOf(int64_t slot)const {
    query(SwarmDo_SOURCE,slot);
    const auto* n=rowAt<int64_t>(at(FactsAt));
    const auto& recipe=definition(n[6]?n[4]:n[5]);
    return {uint64_t(n[0]),uint64_t(n[3]),recipe.authoredGraph,recipe.graphOverrides,definition(n[5]).effect.emitters[0].particleProgram,n[6]!=0,nameOf(n[4])};
}
namespace {
template<class Of> auto each(const std::vector<int64_t>& slots,Of&& of) {
    std::vector<decltype(of(0))> result;
    for(const auto slot:slots)result.push_back(of(slot));
    return result;
}
} // namespace
std::vector<fx::LiveFxTarget> GpuPoolWorld::liveAppearanceTargets(size_t limit) const {
    return each(targets(0,limit),[&](int64_t s){return appearanceOf(s);});
}
std::optional<fx::LiveFxTarget> GpuPoolWorld::liveAppearanceTarget(uint64_t publication) const {
    const auto slot=find(publication,0);
    return slot<0?std::nullopt:std::optional(appearanceOf(slot));
}
bool GpuPoolWorld::publishLiveAppearance(uint64_t publication,uint64_t version,const fx::LiveFxAppearance& value) {
    if(!value.valid()||value.size!=1.f||at(Open))return false;
    const auto slot=find(publication,0);
    return slot>=0&&call(SwarmDo_SET_LOOK,slot,int64_t(version),value.tint.data());
}
std::vector<fx::LiveGraphEmissionTarget> GpuPoolWorld::liveEmissionTargets(size_t limit)const {
    return each(targets(1,limit),[&](int64_t s){return emissionOf(s);});
}
std::optional<fx::LiveGraphEmissionTarget> GpuPoolWorld::liveEmissionTarget(uint64_t publication)const {
    const auto slot=find(publication,1);
    return slot<0?std::nullopt:std::optional(emissionOf(slot));
}
bool GpuPoolWorld::publishLiveEmission(uint64_t publication,uint64_t version,const fx::LiveGraphEmission& value) {
    if(at(Open)||!value.valid())return false;
    const auto slot=find(publication,1);
    const float v[]{value.burstsPerSecond,value.particleLifetime,value.particleSpeed};
    return slot>=0&&call(SwarmDo_SET_BIRTH,slot,int64_t(version),v);
}
std::vector<LivePoolProgramTarget> GpuPoolWorld::liveProgramTargets(size_t limit)const{
    return each(targets(2,limit),[&](int64_t s){return programOf(s);});
}
std::optional<LivePoolProgramTarget> GpuPoolWorld::liveProgramTarget(uint64_t publication)const{
    const auto slot=find(publication,2);
    return slot<0?std::nullopt:std::optional(programOf(slot));
}
std::vector<LivePoolGraphTarget> GpuPoolWorld::liveGraphTargets(size_t limit)const{
    return each(targets(3,limit),[&](int64_t s){return graphOf(s);});
}
std::optional<LivePoolGraphTarget> GpuPoolWorld::liveGraphTarget(uint64_t publication)const{
    const auto slot=find(publication,3);
    return slot<0?std::nullopt:std::optional(graphOf(slot));
}

bool GpuPoolWorld::publishSuccessor(int64_t slot,uint64_t,PoolRecoveryEffect next,const std::array<float,8>& values){
    auto options=bounded(next.options);
    options.preference=ComputePreference::RequireGpu;
    const auto eligible=inspectPoolGraphGpuEligibility(next.effect,options);
    if(!eligible.eligible){reason_=eligible.reason;return false;}
    // Everything is compiled and admitted before births of the source go anywhere else.
    const int flags=(takesParameters(next.effect)?16:0)|(next.dataBindings.empty()?0:32)|abilities(next);
    const auto v=rulesOf(values,eligible.gpu,next.named);
    Wish wish;
    wish.gpu=&eligible.gpu;wish.own=&next;
    wish_=&wish;
    const bool ok=call(SwarmDo_SUCCEED,slot,flags,v.data());
    wish_=nullptr;
    return ok;
}
bool GpuPoolWorld::publishLiveProgram(uint64_t publication,uint64_t version,const Json& program){
    if(at(Open)||!device_||!device_->canUpdateSharedBuffers())return false;
    const auto old=liveProgramTarget(publication);
    if(!old||old->version!=version||program.dump(-1).size()>8192||
       old->program==program||!gpu_program::compatibleLiveProgram(old->program,program,reason_))return false;
    const auto slot=find(publication,2);
    query(SwarmDo_SOURCE,slot);
    auto next=definition(rowAt<int64_t>(at(FactsAt))[5]);
    next.effect.emitters[0].particleProgram=program;
    next.authoredGraph={};next.graphOverrides={}; // no longer exact authoring recipe
    std::array<float,8> values;
    query(SwarmDo_VALUES,slot,0,values.data());
    return publishSuccessor(slot,version,std::move(next),values);
}
bool GpuPoolWorld::publishLiveGraph(uint64_t publication,uint64_t version,const Json& graph,const Json& overrides){
    if(at(Open)||!device_||!device_->canUpdateSharedBuffers()||
       !graph.isObject()||!overrides.isObject()||graph.dump(-1).size()>16384||overrides.dump(-1).size()>4096||
       (graph.getInt("version")!=1&&graph.getInt("version")!=2))return false;
    const auto slot=find(publication,3);
    if(slot<0)return false;
    query(SwarmDo_SOURCE,slot);
    const auto* facts=rowAt<int64_t>(at(FactsAt));
    if(uint64_t(facts[3])!=version)return false;
    auto next=definition(facts[5]);
    InstanceParameterTable named;DataInterfaceBindings data;
    std::vector<std::string> errors;
    if(graph.getInt("version")==2&&
       (!loadInstanceParameterTable(graph["instanceParameters"],named,errors)||
        !loadDataInterfaceBindings(graph["dataInterfaces"],named,data,errors))){
        reason_=errors.empty()?"Invalid graph schema":errors.front();return false;
    }
    // Connected Data Interfaces are external inputs, not editable
    // graph resources. Preserve the existing contract exactly.
    if(!std::equal(data.begin(),data.end(),next.dataBindings.begin(),next.dataBindings.end(),[](const auto& x,const auto& y){
        const auto& a=x.second;const auto& b=y.second;
        return x.first==y.first&&a.provider==b.provider&&a.channel==b.channel&&a.scale==b.scale&&
            a.offset==b.offset&&a.fallback==b.fallback&&a.required==b.required;
    }))return false;
    std::array<float,8> before{},values{};
    query(SwarmDo_VALUES,slot,0,before.data());
    if(!migrateLiveInstanceParameters(next.named,named,before,values)){
        reason_="Incompatible live parameter schema";return false;
    }
    fx::EffectDef effect;
    // No resource reader: a remote graph may not open arbitrary files.
    if(!fx::compileSpectraGraph(graph,overrides,effect,errors)||effect.emitters.size()!=1){
        reason_=errors.empty()?"Live graph requires one supported emitter":errors.front();return false;
    }
    const auto& emitter=effect.emitters[0];
    if(emitter.collision.enabled||!emitter.subEmitters.empty())return false;
    gpu_program::Payload prior{},candidate{};
    if(!gpu_program::prepareForMetal(next.effect.emitters[0].particleProgram,prior,reason_,false)||
       !gpu_program::prepareForMetal(emitter.particleProgram,candidate,reason_,false))return false;
    uint32_t declared=0;for(const auto& [name,param]:named)declared|=uint32_t(1)<<param.slot;
    if(candidate.parameterMask&~(prior.parameterMask|declared)){
        reason_="Live graph reads an undeclared new parameter lane";return false;
    }
    if(!named.empty()&&!takesParameters(effect))return false;
    next.effect=std::move(effect);next.named=std::move(named);next.dataBindings=std::move(data);
    next.defaults={};for(const auto& [name,param]:next.named)next.defaults[param.slot]=param.initial;
    next.authoredGraph=graph;next.graphOverrides=overrides;
    return publishSuccessor(slot,version,std::move(next),values);
}
bool GpuPoolWorld::rollbackLiveProgram(uint64_t publication,uint64_t version){
    const auto slot=find(publication,-1);
    return slot>=0&&call(SwarmDo_BACK,slot,int64_t(version));
}

// ---- reset and another device

bool GpuPoolWorld::resetForRollback() {
    if(!state_) {
        reason_="SpectraFX rollback requires an initialized pool";
        return false;
    }
    discardCollisionChildren();
    if(!call(SwarmDo_RESET))return false;
    dataRegistry_=nullptr;dataStats_={};
    return true;
}

PoolRecoveryManifest GpuPoolWorld::exportRecoveryManifest() const {
    PoolRecoveryManifest manifest;
    manifest.budgets=budgets_;
    // The old per-device readback scheduler belongs to the old Device.
    // Import always provisions a fresh checkpoint budget.
    manifest.budgets.sharedCheckpointBudget.reset();
    manifest.budgets.sharedAllocationBudget.reset();
    for(const auto& [name,e]:effects_)manifest.effects.push_back(e.recipe);
    return manifest;
}

bool GpuPoolWorld::importRecoveryManifest(
    gfx::Device* recoveredDevice,const PoolRecoveryManifest& manifest) {
    if(!recoveredDevice || !recoveredDevice->gpuHealthy()) {
        reason_="SpectraFX recovery needs a new healthy graphics Device";
        return false;
    }
    // The caller must use a NEW pool and re-create the ECS presenter after
    // this import. Old GPU resources and renderer source handles cannot
    // be resurrected from a CPU-only authored-effect catalog.
    if(state_) {
        reason_="SpectraFX importRecoveryManifest requires a fresh uninitialized pool";
        return false;
    }
    PoolWorldBudgets requested=manifest.budgets;
    requested.sharedCheckpointBudget.reset();
    requested.sharedAllocationBudget.reset();
    if(!init(recoveredDevice,requested))return false;
    for(const auto& entry:manifest.effects) {
        if(!defineCompiled(entry.name,entry.effect,entry.options,entry.named,entry.dataBindings)) {
            const std::string why="SpectraFX failed to rebuild effect '"+entry.name+
                "' on recovered Device: "+reason_;
            shutdown();
            reason_=why;
            return false; // no partial renderer is publicly usable
        }
        auto& e=effects_.at(entry.name);
        e.recipe.defaults=entry.defaults;
        e.recipe.authoredGraph=entry.authoredGraph;e.recipe.graphOverrides=entry.graphOverrides;
        call(SwarmDo_DEFAULTS,e.id,0,entry.defaults.data());
        call(SwarmDo_GRAPH_KNOWN,e.id,abilities(e.recipe));
    }
    reason_.clear();
    return true;
}

// ---- effects where particles hit, and what is read back

void GpuPoolWorld::discardCollisionChildren(){
    for(auto& cloud:clouds_)cloud.collisionInbox.reset();
}
size_t GpuPoolWorld::drainCollisionChildren(fx::ParticleSystem& particles,size_t maxChildren){
    if(!state_||presentationBlocked()||!device_)return 0;
    size_t lost=0;
    size_t budget=std::min<size_t>(maxChildren,32),played=0;
    fx::SpectraFxCommandQueue commands(32);
    fx::SpectraFxEmitterEventRouter router;
    const auto frame=device_->frameSerial();
    for(size_t i=0;i<clouds_.size();++i){
        auto& group=clouds_[i];
        if(!live(i)||!group.collisionInbox||group.collisionChild.empty())continue;
        auto batch=std::move(*group.collisionInbox);*group.collisionInbox={};
        if(batch.events.empty())continue;
        lost+=batch.dropped;
        if(!budget||frame<batch.frameSerial||frame-batch.frameSerial>4){
            lost+=batch.events.size();continue;
        }
        // Only a bounded one-shot child asset. Missing, looping, or recursive
        // authored children are rejected rather than creating persistent FX.
        const auto id=particles.effect(group.collisionChild);
        const auto* def=particles.def(id);
        if(!def||def->emitters.empty()||std::any_of(def->emitters.begin(),def->emitters.end(),
            [](const fx::EmitterDef& e){return e.loop||e.ringBuffer||!e.subEmitters.empty();})){
            lost+=batch.events.size();continue;
        }
        const uint64_t key=i+1;
        router.link(key,fx::SpectraFxEmitterEvent::Impact,{0,group.collisionChild,1,true});
        const size_t count=std::min(budget,batch.events.size());
        for(size_t j=0;j<count;++j){
            fx::SpectraFxEmitterEventRecord event;
            event.emitterKey=key;event.type=fx::SpectraFxEmitterEvent::Impact;
            event.position=batch.events[j].position;
            // CPU authored collision child orientation: own +Y, not velocity.
            event.direction={0,1,0};
            if(router.publish(event))--budget;
        }
        lost+=batch.events.size()-count;
        router.drain(commands,count);
        router.unlink(key);
    }
    commands.flush(particles);
    played=commands.stats().played;
    call(SwarmDo_CHILDREN,int64_t(played),int64_t(lost+commands.stats().failed));
    return played;
}

bool GpuPoolWorld::requestGpuCollisionEvents(size_t groupIndex,GpuCollisionCallback callback){
    if(presentationBlocked()||!at(Open)||!at(Stepped)||(query(kGroup,whole(groupIndex))&3)!=3)return false;
    return clouds_[groupIndex].particles->requestGpuCollisionEvents(std::move(callback));
}
bool GpuPoolWorld::requestGpuCheckpoint(
    size_t groupIndex,std::function<void(bool)> completion) {
    if(presentationBlocked() || !live(groupIndex) ||
       !clouds_[groupIndex].particles->gpuActive()) {
        reason_="SpectraFX GPU checkpoint request requires an active healthy group";
        return false;
    }
    if(!clouds_[groupIndex].particles->requestGpuCheckpoint(
            std::move(completion))) {
        reason_="SpectraFX GPU checkpoint readback is pending, not ready or "
                "outside a safe graphics frame";
        return false;
    }
    reason_.clear();
    return true;
}

bool GpuPoolWorld::exportFreshCheckpoint(
    size_t groupIndex,std::vector<uint8_t>& bytes,
    size_t maxBytes,std::string* error) const {
    if(presentationBlocked() || groupIndex>=clouds_.size()) {
        if(error)*error="SpectraFX checkpoint export needs a healthy active pool and valid group";
        return false;
    }
    const auto& group=clouds_[groupIndex];
    if(!live(groupIndex) || !group.particles->gpuActive()) {
        if(error)*error="SpectraFX checkpoint group has no active GPU simulation";
        return false;
    }
    return group.particles->exportFreshCheckpoint(bytes,maxBytes,error);
}

bool GpuPoolWorld::gpuGroupSummary(
    size_t index,PoolGpuGroupSummary& result) const {
    const auto state=query(kGroup,whole(index));
    if(!(state&1))return false;
    const Cloud& group=clouds_[index];
    PoolGpuGroupSummary next;
    next.index=index;
    next.gpuActive=group.particles->gpuActive();
    next.stepAccepted=state&2;
    next.checkpoint=group.particles->checkpointStatus();
    next.estimatedAlive=group.particles->stats().alive;
    next.allocatedGpuBytes=group.particles->stats().gpuBytes;
    next.resetAccepted=state&4;
    next.exportReady=!presentationBlocked() && next.gpuActive &&
        next.checkpoint.restoreEligible && !next.checkpoint.pending &&
        device_ && device_->gpuHealthy();
    result=std::move(next);
    return true;
}

PoolCheckpointStats GpuPoolWorld::checkpointStats() const {
    PoolCheckpointStats result;
    if(checkpointBudget_)result.budget=checkpointBudget_->stats();
    result.gpuDeviceHealthKnown=device_&&supportsSpectraCompute(*device_,false);
    if(result.gpuDeviceHealthKnown)
        result.gpuDeviceHealthy=device_->gpuHealthy();
    for(size_t i=0;i<clouds_.size();++i) {
        if(!live(i))continue;
        const auto& group=clouds_[i];
        const GpuCheckpointStatus state=group.particles->checkpointStatus();
        const ComputeStats& stats=group.particles->stats();
        result.requests+=stats.checkpointRequests;
        result.completed+=stats.checkpointCompleted;
        result.failed+=stats.checkpointFailed;
        result.budgetDenied+=stats.checkpointBudgetDenied;
        result.adaptiveBackoffs+=stats.checkpointAdaptiveBackoffs;
        result.adaptiveRecoveries+=stats.checkpointAdaptiveRecoveries;
        result.killedSlotsAwaitingFence+=state.killsAwaitingGpuFence;
        result.killedSlotsReclaimed+=stats.killedSlotsReclaimed;
        result.gpuDeviceUnhealthy+=stats.gpuDeviceUnhealthy;
        result.gpuKillUploadFailures+=stats.gpuKillUploadFailures;
        result.gpuStagingUploadFailures+=stats.gpuStagingUploadFailures;
        result.gpuComputeBeginFailures+=stats.gpuComputeBeginFailures;
        result.gpuResetFailures+=stats.gpuResetFailures;
        result.gpuPassOrderRejections+=stats.gpuPassOrderRejections;
        result.killScatterDispatches+=stats.gpuKillScatterDispatches;
        result.killIndexBytes+=stats.gpuKillIndexBytes;
        result.maximumCurrentIntervalFrames=std::max(
            result.maximumCurrentIntervalFrames,state.checkpointIntervalFrames);
        result.bytesReturned+=stats.checkpointBytesReturned;
        if(!state.gpuActive)continue;
        ++result.activeGroups;
        if(state.pending)++result.pendingGroups;
        if(state.stagingRecoveryPending)++result.stagingRecoveryGroups;
        if(!state.complete)++result.missingGroups;
        else if(state.fresh)++result.freshGroups;
        else ++result.staleGroups;
        if(state.restoreEligible)++result.restoreEligibleGroups;
        if(!presentationBlocked() && state.restoreEligible && !state.pending &&
           device_ && device_->gpuHealthy())
            ++result.exportReadyGroups;
    }
    return result;
}

bool GpuPoolWorld::isGpuEffect(const std::string& name) const {
    const auto it=effects_.find(name);
    return it!=effects_.end()&&query(SwarmDo_ON_GPU,it->second.id);
}

} // namespace nemi::spectra
