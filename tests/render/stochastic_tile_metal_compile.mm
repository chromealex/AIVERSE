// Offline Metal compile of every MSL source that uses the shared stochastic
// tiling kernel: every variant of the ground of large worlds (land.fdg)
// and the game terrain splat tiers (Low/Medium/High, detail, HDR).
#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include "engine/gfx/ColorSpace.h"
#include "engine/view/game/GameTerrainProgram.h"
#include "tests/render/LandVariants.h"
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
    const std::string color=nemi::gfx::colorShaderPrefix(true,false);
    for(const auto& [name,variant]:nemi::test::landVariants())
        compile(name,color+nemi::render::landTexts(variant).metal);
    for(int tier=0;tier<3;++tier)for(int detail=0;detail<2;++detail)for(int hdr=0;hdr<2;++hdr)
        compile("game terrain tier="+std::to_string(tier)+" detail="+std::to_string(detail)+" hdr="+std::to_string(hdr),
                nemi::gfx::colorShaderPrefix(true,hdr)+nemi::game::terrainProgram({.tier=tier,.detail=detail!=0}).metal);
    std::printf("%s: %d/%d Metal libraries\n",failures?"FAIL":"PASS",count-failures,count);
    return failures?1:0;
}}
