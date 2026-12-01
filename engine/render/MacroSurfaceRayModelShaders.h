#pragma once
// Source-specialization building blocks. The renderer must still own the
// native PSO, exact selected-command receipt, view admission and retirement.
#include "MacroSurfaceRayGpu.h"
#include "MacroReliefShaders.h"

namespace aiverse::render::macro {
inline constexpr size_t maxSurfaceRaySourceVariants=16;
inline constexpr size_t maxSurfaceRaySourceBytes=512u*1024u;

struct SurfaceRayShaderSource {
    const std::string key,msl,glsl;
    explicit SurfaceRayShaderSource(const SurfaceRayProgram& p)
        :key(p.specializationKey()),msl(surfaceRayShaderFunctions(p)),
         glsl(texture_graph::gpu::materializedGlsl(msl)){}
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

// Standalone opaque baked-height PBR permutation. Its chart/derivative,
// source coverage, depth output and texture fallback stay intact. Only a
// bracketed direct hit replaces the mapped normal, without doubling slope.
// NearContact, Invalid, Indeterminate or invalid projected depth use baked.
inline bool injectSurfaceRayModelShaders(std::string& fs,std::string& msl,
        const SurfaceRayShaderSource& source){
    if(fs.find("srTrace(")!=std::string::npos||msl.find("srTrace(")!=std::string::npos||
       msl.find("#define AIVERSE_ICB_PBR")!=std::string::npos)return false;
    std::string g=fs,m=msl;
    if(!injectHeightReliefShaders(g,m))return false;
    const auto initialize=[](std::string& s){
        const std::string from="result.grainHit=false;result.traceComplete=true;";
        const std::string to=from+"result.surfaceGraphHit=false;";
        size_t pos=0,count=0;
        while((pos=s.find(from,pos))!=std::string::npos){
            s.replace(pos,from.size(),to);pos+=to.size();++count;
        }
        return count==2;
    };
    if(!replaceAppearanceAnchor(g,"bool grainHit,traceComplete;","bool grainHit,traceComplete,surfaceGraphHit;")||
       !replaceAppearanceAnchor(m,"bool grainHit,traceComplete;","bool grainHit,traceComplete,surfaceGraphHit;")||
       !initialize(g)||!initialize(m)||
       !replaceAppearanceAnchor(g,"float macroHeightTexel(",source.glsl+"\nfloat macroHeightTexel(")||
       !replaceAppearanceAnchor(m,"float macroHeightTexel(",source.msl+"\nfloat macroHeightTexel("))return false;
    constexpr const char* anchor="    // The full-resolution linear red channel represents signed metres:";
    const std::string direct=R"MSL(
    // Reuse the baked kernel's metric frame and original derivatives.
    if(dir.z>=.6f&&metric.x==srMetric().x&&metric.y==srMetric().y&&relief.w==srBound()){
        float graphFp=max(length(mx),length(my));
        SurfaceRayShaderResult graphRay=srTrace(float4(uv,graphFp,maxRay),float4(dir,0.0f));
        if(graphRay.hit.y==1.0f)return result;
        if(graphRay.hit.y==2.0f){
            float3 offset=toward*graphRay.hit.x;
            float3 hitPosition=position+offset;
            float4 clip=viewProj*float4(hitPosition,1.0f);
            if(macroFinite3(clip.xyz)&&srFinite(clip.w)&&clip.w>0.0f){
                float depth=clip.z/clip.w;
                if(shape.z<0.5f)depth=depth*0.5f+0.5f;
                float3 n=normalize(U*graphRay.normal.x+V*graphRay.normal.y+N*graphRay.normal.z);
                if(depth>=0.0f&&depth<=baseDepth&&macroFinite3(n)){
                    result.position=hitPosition;result.normal=n;
                    result.uv=uv+float2(dot(offset,U),dot(offset,V))/metric.xy;
                    result.depth=depth;result.hit=true;result.surfaceGraphHit=true;
                    result.rayMetres=graphRay.hit.x;
                    result.localFootprint=graphFp/max(0.05f,dot(graphRay.normal.xyz,dir));
                    result.visibility=1.0f;return result;
                }
            }
        }
    }
)MSL";
    const auto gl=texture_graph::gpu::materializedGlsl(direct);
    constexpr const char* normal="// Height geometry: retain the authored normal-map shading, not a second slope.";
    if(!replaceAppearanceAnchor(g,anchor,gl+"\n"+anchor)||
       !replaceAppearanceAnchor(m,anchor,direct+"\n"+anchor)||
       !replaceAppearanceAnchor(g,normal,"if(macroHit.surfaceGraphHit) n=macroHit.normal;")||
       !replaceAppearanceAnchor(m,normal,"if(macroHit.surfaceGraphHit) n=macroHit.normal;"))return false;
    fs.swap(g);msl.swap(m);return true;
}
} // namespace aiverse::render::macro
