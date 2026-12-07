// CPU-only contract test, also built with simulated Web storage and opt-out.
#include "engine/render/ModelShaders.h"
#include "engine/render/SubsurfaceShaders.h"
#include "engine/render/SurfaceGBuffer.h"
#include "engine/render/MacroSlabTransmissionShaders.h"
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

using namespace aiverse::render;
static bool unique(std::string_view text,std::string_view anchor) {
    const auto at=text.find(anchor);
    return at!=std::string_view::npos &&
        text.find(anchor,at+anchor.size())==std::string_view::npos;
}
int main(int argc,char** argv) {
    const std::string vs=shaders::kModelVS,fs=shaders::kModelFS,
        sv=shaders::kModelShadowVS,sf=shaders::kModelShadowFS;
    if(!unique(vs,"    // SG_VERTEX\n")||!unique(sv,"    // SG_VERTEX\n")||
       !unique(fs,"    // SG_COLOR\n")||!unique(sf,"    // SG_COLOR\n")||
       !unique(fs,"    // SG_SURFACE\n")||!unique(fs,"// Actor aperture:")||
       !unique(fs,"    } // lit material\n")) {
        std::cerr<<"FAIL source injection markers\n";return 1;
    }
    auto v=vs,g=fs;
    if(!subsurface::injectGlslVertex(v)||!subsurface::injectGlsl(g)){
        std::cerr<<"FAIL Subsurface GLSL injection\n";return 1;
    }
    g=fs;
    if(!macro::injectAppearanceGlsl(g)){
        std::cerr<<"FAIL MACRO appearance GLSL injection\n";return 1;
    }
    g=fs;
    if(!macro::injectSlabTransmissionGlsl(g)){
        std::cerr<<"FAIL MACRO slab GLSL injection\n";return 1;
    }
    g=fs;
    if(!gbuffer::injectModelGlsl(g)||!gbuffer::injectIndirectDiffuseGlsl(g,true)){
        std::cerr<<"FAIL GBuffer GLSL injection\n";return 1;
    }
    constexpr std::string_view ordinary="// A single opaque Unlit draw";
#if defined(__EMSCRIPTEN__) && !defined(AIVERSE_WEB_KEEP_SHADER_COMMENTS)
    if(fs.find(ordinary)!=std::string::npos){
#else
    if(fs.find(ordinary)==std::string::npos){
#endif
        std::cerr<<"FAIL comment storage mode\n";return 1;
    }
    if(argc==2){
        const std::string root=argv[1];
        const std::string* sources[]={&vs,&fs,&sv,&sf};
        const char* names[]={"vs","fs","shadow-vs","shadow-fs"};
        for(unsigned i=0;i<4;++i){
            std::ofstream out(root+"."+names[i],std::ios::binary);
            out.write(sources[i]->data(),static_cast<std::streamsize>(sources[i]->size()));
            if(!out)return 2;
        }
    }else if(argc!=1)return 2;
    std::cout<<"PASS model shader source storage GLSL="<<fs.size()<<'\n';
    return 0;
}
