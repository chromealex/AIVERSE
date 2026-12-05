// Offline Metal compile of every MSL source that uses the shared stochastic
// tiling kernel: TerraWeave clipmap direct and virtual-texture PBR (colour and
// feedback) and the game terrain splat tiers (Low/Medium/High, detail, HDR).
#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include "engine/gfx/ColorSpace.h"
#include "engine/render/GeometryClipmapVirtualShaders.h"
#include "engine/view/game/GameTerrainShaders.h"
#include <cstdio>
#include <string>

int main() { @autoreleasepool {
    id<MTLDevice> device=MTLCreateSystemDefaultDevice();
    if(!device){std::puts("No Metal device");return 77;}
    int failures=0,count=0;
    auto compile=[&](const std::string& label,const std::string& source){
        NSError* error=nil;++count;
        id<MTLLibrary> library=[device newLibraryWithSource:[NSString stringWithUTF8String:source.c_str()] options:nil error:&error];
        std::printf("%s: %s\n",label.c_str(),library?"OK":"FAILED");
        if(!library){++failures;std::fprintf(stderr,"%s\n",[[error localizedDescription] UTF8String]);}
    };
    using namespace aiverse::render::shaders;
    const std::string color=aiverse::gfx::colorShaderPrefix(true,false);
    for(bool transition:{false,true}){
        const std::string t=transition?" transition":"";
        compile("clipmap direct PBR"+t,color+geometryClipmapPbrShaderSource(transition).metal);
        compile("clipmap virtual PBR"+t,color+geometryClipmapVirtualShaderSource(transition).metal);
        compile("clipmap virtual feedback"+t,color+geometryClipmapVirtualShaderSource(transition,true).metal);
    }
    for(int tier=0;tier<3;++tier)for(int detail=0;detail<2;++detail)for(int hdr=0;hdr<2;++hdr)
        compile("game terrain tier="+std::to_string(tier)+" detail="+std::to_string(detail)+" hdr="+std::to_string(hdr),
                aiverse::gfx::colorShaderPrefix(true,hdr)+"#define TERRAIN_TIER "+std::to_string(tier)+"\n#define TERRAIN_DETAIL "+
                std::to_string(detail)+"\n#define TERRAIN_GL_NORMAL_ATLAS 0\n"+aiverse::game::shaders::kTerrainMSL);
    std::printf("%s: %d/%d Metal libraries\n",failures?"FAIL":"PASS",count-failures,count);
    return failures?1:0;
}}
