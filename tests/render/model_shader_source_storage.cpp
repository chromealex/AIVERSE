// CPU-only contract test, also built with simulated Web storage and opt-out.
#include "engine/render/shaders/generated/model_draw.h"
#include "engine/render/shaders/generated/model_shadow.h"
#include "engine/render/shaders/generated/ray_mirror.h"
#include "engine/render/shaders/generated/ray_asks.h"
#include "engine/render/LumaWeaveHybridMaterialQuery.h"
#include "engine/render/LumaWeaveHybridAoNativeAssist.h"
#include "engine/render/LumaWeaveHybridAoNativeDiagnostic.h"
#include "engine/compute/shaders/generated/ray_view.h"
#include "engine/render/shaders/generated/particle_crystals.h"
#include "engine/compute/shaders/generated/emitter.h"
#include "engine/compute/shaders/generated/macro_screen.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fx/SpectraFxGpuAlphaSort.h"
#include "engine/fx/SpectraFxGpuCompaction.h"
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

using namespace nemi::render;
static bool unique(std::string_view text,std::string_view anchor) {
    const auto at=text.find(anchor);
    return at!=std::string_view::npos &&
        text.find(anchor,at+anchor.size())==std::string_view::npos;
}
// Web opt-out affects comments, not unsupported native backends.
constexpr const char* kNativeOnlySources[]={
    nemi::compute::macro_screen::kGlsl[1],nemi::compute::macro_screen::kMetal[1]
};
constexpr bool nativeStorageContract(){
    for(const auto* source:kNativeOnlySources){
#if defined(__EMSCRIPTEN__)
        if(!source||source[0]!='\0')return false;
#else
        if(!source||std::string_view(source).size()<50)return false;
#endif
    }
    return true;
}
static_assert(nativeStorageContract());
// Too long to measure in a constant expression.
constexpr bool modelMetalContract(){
    for(const auto* source:{model_draw::whole::kMetal,model_draw::macro::kMetal,model_shadow::whole::kMetal})
#if defined(__EMSCRIPTEN__)
        if(source[0]!='\0')return false;
#else
        if(source[0]=='\0')return false;
#endif
    return true;
}
static_assert(modelMetalContract());
constexpr const char* kNativeRaySources[]={
    nemi::compute::ray_view::kGlsl[2],nemi::compute::ray_view::kMetal[1]
};
constexpr bool raySourceContract(){
    for(const auto* source:kNativeRaySources){
#if defined(__EMSCRIPTEN__)
        if(!source||source[0]!='\0')return false;
#else
        if(!source||std::string_view(source).size()<50)return false;
#endif
    }
    return true;
}
static_assert(raySourceContract());
constexpr const char* kSpectraNativeComputeSources[]={
    nemi::compute::particles::kGlsl[1],nemi::compute::particles::kMetal[5],
    nemi::compute::emitter::kGlsl[1],nemi::compute::emitter::kMetal[1]
};
constexpr bool spectraComputeStorageContract(){
    for(const auto* source:kSpectraNativeComputeSources){
#if defined(__EMSCRIPTEN__)
        if(!source||source[0]!='\0')return false;
#else
        if(!source||std::string_view(source).size()<100)return false;
#endif
    }
    return true;
}
static_assert(spectraComputeStorageContract());
constexpr const char* kNativeQuerySources[]={
    nemi::compute::ray_mirror::kGlsl[2],nemi::compute::ray_mirror::kMetal[2],
    nemi::compute::ray_asks::kGlsl[7],nemi::compute::ray_asks::kMetal[6]
};
constexpr bool nativeQueryStorageContract(){
    for(const auto* source:kNativeQuerySources){
#if defined(__EMSCRIPTEN__)
        if(!source||source[0]!='\0')return false;
#else
        if(!source||std::string_view(source).size()<100)return false;
#endif
    }
    return true;
}
static_assert(nativeQueryStorageContract());
int main() {
    const auto asks=nemi::compute::withTextures(nemi::compute::ray_asks::thingsMet(),32),
        mirror=nemi::compute::withTextures(nemi::compute::ray_mirror::mirror(),32);
    for(const auto* kernel:{&asks,&mirror}){
#if defined(__EMSCRIPTEN__)
        if(!kernel->glsl.empty()||!kernel->metal.empty()){
            std::cerr<<"FAIL native ray query source retained\n";return 1;
        }
#else
        if(kernel->glsl.find("rayQueryEXT")==std::string::npos||
           kernel->metal.find("metal_raytracing")==std::string::npos){
            std::cerr<<"FAIL native ray query source missing\n";return 1;
        }
#endif
    }
    const std::string vs=model_draw::whole::kVertex,fs=model_draw::whole::kFragment,
        sv=model_shadow::whole::kVertex,sf=model_shadow::whole::kFragment;
    if(!unique(vs,"/*vertex_graph*/\n")||!unique(sv,"/*vertex_graph*/\n")||
       !unique(fs,"/*fragment_graph*/\n")||!unique(sf,"/*fragment_graph*/\n")) {
        std::cerr<<"FAIL places of a shader graph\n";return 1;
    }
    const std::string_view crystalMetal=nemi::render::particle_crystals::kMetal;
    const std::string_view crystalFragment=nemi::render::particle_crystals::kFragment;
    if(crystalFragment.find("crystal_hit(")==std::string_view::npos){
        std::cerr<<"FAIL SpectraFX GLSL crystal kernel\n";return 1;
    }
#if defined(__EMSCRIPTEN__)
    if(!crystalMetal.empty()){
        std::cerr<<"FAIL native MSL retained or generated\n";return 1;
    }
#else
    if(crystalMetal.size()<1000||
       crystalMetal.find("crystal_hit(")==std::string_view::npos){
        std::cerr<<"FAIL native MSL missing\n";return 1;
    }
#endif
    // The texts for GL are always there; those for Metal are checked above.
    for(const char* source:{model_draw::whole::kVertex,model_draw::whole::kFragment,model_draw::macro::kVertex,model_draw::macro::kFragment,
                            model_shadow::whole::kVertex,model_shadow::whole::kFragment})
        if(std::string_view(source).size()<50){
            std::cerr<<"FAIL GLSL of a model missing\n";return 1;
        }
    std::cout<<"PASS model shader source storage GLSL="<<fs.size()<<'\n';
    return 0;
}
