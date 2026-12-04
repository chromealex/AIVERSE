#pragma once
#include "TextureGraphPatch.h"
#include <chrono>
#include <mutex>
#if !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
#include <thread>
#endif

namespace aiverse::livepatch {
enum class TextureRoute { Cpu, Gpu, Refused };
// Prefer GPU only for the existing resident Metal/Vulkan compute routes
// when the graph's size/work justifies dispatch, readback and transfer.
inline TextureRoute chooseTextureRoute(bool healthy,bool residentCompute,
        std::size_t side,std::size_t nodes) noexcept {
    if(!healthy||side<8||side>512||!nodes||nodes>32||
       side*side*nodes>4194304)return TextureRoute::Refused;
    return residentCompute&&side*side*nodes>=65536?TextureRoute::Gpu:TextureRoute::Cpu;
}
struct CpuTextureSet {
    render::texture_graph::Program program;
    std::vector<render::Image> images; // map order, not node order
};
inline CpuTextureSet evaluateCpuTextureSet(const Json& graph) {
    auto program=render::texture_graph::compile(graph);
    if(chooseTextureRoute(true,false,std::size_t(program.size),program.nodes.size())!=TextureRoute::Cpu||
       program.outputs.empty()||program.outputs.size()>5)
        throw std::invalid_argument("LivePatch CPU texture budget");
    std::vector<std::size_t> targets;
    for(const auto& [name,index]:program.outputs){(void)name;targets.push_back(index);}
    auto images=render::texture_graph::evaluateMany(program,targets);
    return {std::move(program),std::move(images)};
}
// At most one outstanding CPU bake per host. Native worker owns only a
// graph value and result; never the host, Model, ECS or graphics device.
// Cancellation discards delivery, but the bounded computation may finish.
// Keep the shared slot occupied until the worker has completed.
class CpuTextureJob {
    struct Shared {
        std::mutex mutex;
        bool done=false,cancelled=false;
        std::optional<CpuTextureSet> result;
    };
public:
    bool start(const Json& graph) {
        if(state_) {
            std::lock_guard lock(state_->mutex);
            if(!state_->done)return false;
        }
        auto state=std::make_shared<Shared>();
        auto work=[state,graph] {
            std::optional<CpuTextureSet> result;
            try {result=evaluateCpuTextureSet(graph);}catch(...){}
            std::lock_guard lock(state->mutex);
            if(!state->cancelled)state->result=std::move(result);
            state->done=true;
        };
        state_=state;
        deadline_=std::chrono::steady_clock::now()+std::chrono::seconds(30);
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
        // No worker threads in the baseline Web build. Keep the existing
        // bounded evaluator; run on a later owner callback, not in stage().
        deferred_=std::move(work);
#else
        try {std::thread(std::move(work)).detach();}
        catch(...){state_.reset();return false;}
#endif
        return true;
    }
    Preparation poll() {
        if(!state_)return Preparation::Failed;
        if(std::chrono::steady_clock::now()>=deadline_){cancel();return Preparation::Failed;}
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
        if(deferred_){auto work=std::exchange(deferred_,{});work();}
#endif
        if(std::chrono::steady_clock::now()>=deadline_){cancel();return Preparation::Failed;}
        std::lock_guard lock(state_->mutex);
        if(!state_->done)return Preparation::Pending;
        return state_->result&&!state_->cancelled?Preparation::Ready:Preparation::Failed;
    }
    std::optional<CpuTextureSet> take() {
        if(!state_)return {};
        std::lock_guard lock(state_->mutex);
        if(!state_->done||state_->cancelled)return {};
        return std::exchange(state_->result,{});
    }
    void cancel() noexcept {
        if(!state_)return;
        std::lock_guard lock(state_->mutex);
        state_->cancelled=true;state_->result.reset();
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
        if(deferred_){deferred_={};state_->done=true;}
#endif
    }
    ~CpuTextureJob(){cancel();}
private:
    std::shared_ptr<Shared> state_;
    std::chrono::steady_clock::time_point deadline_{};
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
    std::function<void()> deferred_;
#endif
};
} // namespace aiverse::livepatch
