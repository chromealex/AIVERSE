#pragma once
// Source-specialization building blocks. The renderer must still own the
// native PSO, exact selected-command receipt, view admission and retirement.
#include "MacroSurfaceRayGpu.h"
#include <memory>
#include <string>
#include <vector>

namespace nemi::render::macro {
inline constexpr size_t maxSurfaceRaySourceVariants=16;
inline constexpr size_t maxSurfaceRaySourceBytes=512u*1024u;

struct SurfaceRayShaderSource {
    const std::string key,msl,glsl;
    explicit SurfaceRayShaderSource(const SurfaceRayProgram& p)
        :key(p.specializationKey()),msl(texture_graph::gpu::metalSource(surfaceRayShaderFunctions(p))),
         glsl(texture_graph::gpu::materializedGlsl(surfaceRayShaderFunctions(p))){}
    size_t bytes()const noexcept{return key.size()+msl.size()+glsl.size();}
};

// Owner-thread source cache with a hard, fail-closed budget. No LRU eviction
// or recompilation storm inside a frame. A native PSO cache needs its own
// backend/phase/render-state key and GPU-fenced retirement.
class SurfaceRaySourceCache {
public:
    std::shared_ptr<const SurfaceRayShaderSource> acquire(const SurfaceRayProgram& p){
        const auto key=p.specializationKey();
        for(const auto& v:entries_)if(v->key==key)return v;
        if(entries_.size()>=maxSurfaceRaySourceVariants)return {};
        auto source=std::make_shared<const SurfaceRayShaderSource>(p);
        if(source->bytes()>maxSurfaceRaySourceBytes-bytes_)return {};
        entries_.push_back(source);bytes_+=source->bytes();return source;
    }
    void clear()noexcept{entries_.clear();bytes_=0;}
    size_t size()const noexcept{return entries_.size();}
    size_t bytes()const noexcept{return bytes_;}
private:
    std::vector<std::shared_ptr<const SurfaceRayShaderSource>> entries_;
    size_t bytes_=0;
};

} // namespace nemi::render::macro
