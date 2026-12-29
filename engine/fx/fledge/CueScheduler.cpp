// The C++ side of engine/fledge/fx_cues.fdg: names of effects and their definitions; the particles are those of BatchWorld.
#include "engine/fledge/AskDoor.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraCueScheduler.h"
#include <algorithm>
#include <new>

namespace nemi::spectra {
namespace {
// The questions ASK_ of fx_cues.fdg in their order.
enum CueAsk { CueAsk_READY, CueAsk_PLAY, CueAsk_MOVE, CueAsk_STOP, CueAsk_KILL, CueAsk_PLAYING, CueAsk_SET };

int64_t whole(size_t n) {return int64_t(std::min<size_t>(n,size_t(INT64_MAX)));}
fx::FxHandle handleOf(int64_t id) {return {uint32_t(id)};}

int64_t answer(fledge::AskDoor* d,int32_t what,int64_t a,int64_t b,const fledge::AskDoor::More* more) {
    auto& world=*static_cast<BatchWorld*>(d->self);
    const auto* v=more?static_cast<const float*>(more->data):nullptr;
    switch(what) {
    case CueAsk_READY:return world.ready();
    case CueAsk_PLAY: {
        std::array<float,8> params;
        std::copy_n(v+11,8,params.begin());
        return world.playWithProgramParameters(int(a),{v[0],v[1],v[2]},{v[3],v[4],v[5]},v[6],{v[7],v[8],v[9],v[10]},params).id;
    }
    case CueAsk_MOVE:world.move(handleOf(a),{v[0],v[1],v[2]},{v[3],v[4],v[5]});return 1;
    case CueAsk_STOP:world.stop(handleOf(a));return 1;
    case CueAsk_KILL:world.kill(handleOf(a));return 1;
    case CueAsk_PLAYING:return world.playing(handleOf(a));
    case CueAsk_SET:return world.setProgramParameter(handleOf(a),uint32_t(b),v[0],true);
    }
    return 0;
}

// The numbers of a cue in the order of fx_cues.fdg.
template<class Cue>
void write(std::vector<float>& to,const Cue& c,const fx::float4& tint) {
    to.insert(to.end(),{c.position.x,c.position.y,c.position.z,c.direction.x,c.direction.y,c.direction.z,c.scale,tint.x,tint.y,tint.z,tint.w});
    to.insert(to.end(),c.programParams.begin(),c.programParams.end());
}
} // namespace

struct CueScheduler::State {
    State(BatchWorld& world,const CueBudgets& b):door{&answer,nullptr,&world} {
        if(!memory)throw std::bad_alloc();
        const int64_t limits[]{whole(b.maxQueued),whole(b.maxPerTick),whole(b.maxPerFrame),whole(b.maxAttachments),whole(b.maxTrackedOneShots)};
        const Inside inside(memory);
        cues=nemi_fdg_fx_cues(&door,{const_cast<int64_t*>(limits),std::size(limits)});
        facts=reinterpret_cast<const int64_t*>(intptr_t(cues.fn(cues.ctx,CueDo_FACTS,0,0,nullptr,nullptr)));
    }
    ~State() {nemi_fdg_memory_free(memory);}
    BatchWorld& world() {return *static_cast<BatchWorld*>(door.self);}
    struct Inside {
        explicit Inside(fl_memory* m):before(nemi_fdg_memory_use(m)) {}
        ~Inside() {nemi_fdg_memory_use(before);}
        fl_memory* before;
    };
    fledge::AskDoor door;
    fl_memory* memory=nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_cues({},{})) cues{};
    const int64_t* facts=nullptr;
};

CueScheduler::CueScheduler(BatchWorld& world,CueBudgets budgets):state_(std::make_unique<State>(world,budgets)) {
    const int64_t* most=state_->facts+15;
    budgets_={size_t(most[0]),size_t(most[1]),size_t(most[2]),size_t(most[3]),size_t(most[4])};
}
CueScheduler::~CueScheduler() {resetForRollback();}

int64_t CueScheduler::call(int what,int64_t a,int64_t b,const std::vector<float>* numbers,const std::vector<int64_t>* words)const {
    const State::Inside inside(state_->memory);
    return state_->cues.fn(state_->cues.ctx,CueDo(what),a,b,numbers?const_cast<float*>(numbers->data()):nullptr,
        words?const_cast<int64_t*>(words->data()):nullptr);
}
void CueScheduler::count() {
    const int64_t* n=state_->facts;
    haveTick_=n[0]!=0;
    stats_={uint64_t(n[1]),uint64_t(n[2]),uint64_t(n[3]),uint64_t(n[4]),uint64_t(n[5]),uint64_t(n[6]),uint64_t(n[7]),uint64_t(n[8]),uint64_t(n[9]),
        uint64_t(n[10]),uint64_t(n[11]),size_t(n[12]),size_t(n[13]),size_t(n[14])};
}

bool CueScheduler::registerEffect(const std::string& name,const fx::EffectDef& definition) {
    if(name.empty()||name.size()>128) {error_="invalid SpectraFX cue effect name";return false;}
    if(!state_->world().ready()) {error_="SpectraFX BatchWorld is not initialized";return false;}
    const int id=state_->world().defineEffect(definition);
    if(id<0) {
        error_=state_->world().error();
        return false;
    }
    const int which=effects_.emplace(name,int(effects_.size())).first->second;
    call(CueDo_NAME,which,id);
    error_.clear();
    return true;
}
bool CueScheduler::registerGraph(const std::string& name,const Json& graph,const Json& overrides,const fx::SdfResourceReader& sdfReader) {
    fx::EffectDef compiled;
    std::vector<std::string> errors;
    if(!fx::compileSpectraGraph(graph,overrides,compiled,errors,sdfReader)) {
        error_=errors.empty()?"SpectraFX graph validation failed":errors.front();
        return false; // the effect that had the name stays
    }
    return registerEffect(name,compiled);
}
bool CueScheduler::bindCue(uint32_t type,const std::string& name) {
    const auto effect=effects_.find(name);
    if(effect==effects_.end()) {
        error_="SpectraFX cue binding references an unregistered effect: "+name;
        return false;
    }
    call(CueDo_BIND,type,effect->second);
    error_.clear();
    return true;
}
void CueScheduler::unbindCue(uint32_t type) {call(CueDo_UNBIND,type);}

bool CueScheduler::acceptTick(uint64_t tick,std::span<const CueEvent> events) {
    numbers_.clear();
    words_.clear();
    for(const CueEvent& c:events) {
        write(numbers_,c,c.tint);
        words_.insert(words_.end(),{int64_t(c.type),int64_t(c.programParamMask)});
    }
    const bool taken=call(CueDo_TICK,int64_t(events.size()),int64_t(tick),&numbers_,&words_);
    count();
    return taken;
}
size_t CueScheduler::flush() {
    const int64_t started=call(CueDo_FLUSH);
    count();
    if(started<0)error_="SpectraFX BatchWorld is not initialized";
    return started<0?0:size_t(started);
}
void CueScheduler::syncAttachments(std::span<const AttachedCue> sources) {
    numbers_.clear();
    words_.clear();
    for(const AttachedCue& c:sources) {
        const auto effect=c.effect.empty()?effects_.end():effects_.find(c.effect);
        write(numbers_,c,{1,1,1,1});
        words_.insert(words_.end(),{int64_t(c.key),c.effect.empty()?-1:effect==effects_.end()?-2:effect->second,int64_t(c.revision),
            int64_t(c.programParamMask),int64_t(c.killOnDetach)});
    }
    call(CueDo_HOLD,int64_t(sources.size()),0,&numbers_,&words_);
    count();
}
void CueScheduler::resetForRollback() {
    call(CueDo_RESET);
    count();
    error_.clear();
}
} // namespace nemi::spectra
