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
// The existing material binding API consumes only size and ordered
// output names. For an imported set this is a binding descriptor, not
// an executable/compiled graph. Never feed it into a graph evaluator.
inline CpuTextureSet decodeImportedTextureSet(const ImportedTextureSet& source) {
    CpuTextureSet set;
    std::size_t pixels=0,encodedBytes=0;
    if(source.maps.empty()||source.maps.size()>5)throw std::invalid_argument("invalid imported texture set");
    for(const auto& map:source.maps) {
        if(!importedOutput(map.output)||map.encoded.size()>MaxImportedTextureBytes-encodedBytes||
           set.program.outputs.contains(map.output))
            throw std::invalid_argument("invalid imported texture map");
        encodedBytes+=map.encoded.size();
        render::Image image;
        if(!render::decodeTextureGraphRaster(map.encoded,
                std::min<std::size_t>(1024u*1024u,MaxImportedTexturePixels-pixels),image)||
           image.width!=image.height||image.width<8||image.width>1024||
           (set.images.size()&&image.width!=set.program.size)||
           image.rgba.size()!=std::size_t(image.width)*image.height*4)
            throw std::invalid_argument("imported maps require equal square 8..1024 raster extent");
        // Restrict initial upload to opaque pixels. Alpha coverage and
        // changes to transparent/cutout material policy are separate work.
        for(std::size_t i=3;i<image.rgba.size();i+=4)
            if(image.rgba[i]!=255)throw std::invalid_argument("imported map alpha must be opaque");
        if(!set.program.outputs.empty()&&map.output<=set.program.outputs.rbegin()->first)
            throw std::invalid_argument("imported maps must be sorted");
        pixels+=std::size_t(image.width)*image.height;
        set.program.size=image.width;
        set.program.outputs.emplace(map.output,set.images.size());
        set.images.push_back(std::move(image));
    }
    return set;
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
        return startWork([graph]{return evaluateCpuTextureSet(graph);});
    }
    bool startImported(std::shared_ptr<const ImportedTextureSet> source) {
        if(!source)return false;
        return startWork([source=std::move(source)]{return decodeImportedTextureSet(*source);});
    }
private:
    template<class Work>
    bool startWork(Work compute) {
        if(state_) {
            std::lock_guard lock(state_->mutex);
            if(!state_->done)return false;
        }
        auto state=std::make_shared<Shared>();
        auto work=[state,compute=std::move(compute)] {
            std::optional<CpuTextureSet> result;
            try {result=compute();}catch(...){}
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
public:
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
