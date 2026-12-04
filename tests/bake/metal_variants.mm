// Compile the runtime sources on the actual Metal device, including the normal-mapped path.
#import <Metal/Metal.h>
#include "engine/render/ModelShaders.h"
#include "engine/view/game/GamePlanetShaders.h"
#include "engine/gfx/ColorSpace.h"
#include <cstdio>
#include <cmath>

// Read back the same helper used by the planet vertex shader, including the
// case where the camera rotates the body-local wave vector into view space.
static bool checkSwell(id<MTLDevice> device) {
    const char* source = "#include <metal_stdlib>\nusing namespace metal;\n"
        AIVERSE_NEREID_SWELL("float3","float4")
        R"(kernel void sampleSwell(device float* heights [[buffer(0)]],
                                   uint i [[thread_position_in_grid]]) {
            const float t = float(i % 80) / 80.0;
            const float3 n = i < 80 ? float3(0,0,1) : float3(1,0,0);
            const float3 k = i < 80 ? float3(2,0,0.125) : float3(0.125,0,-2);
            heights[i] = nereidSwell(n, float4(k,t), i < 160 ? 2.f : 0.f);
        })";
    NSError* error = nil;
    id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:source] options:nil error:&error];
    if (!lib) { std::fprintf(stderr, "%s\n", error.localizedDescription.UTF8String); return false; }
    auto pipeline = [device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"sampleSwell"] error:&error];
    auto buffer = [device newBufferWithLength:sizeof(float)*240 options:MTLResourceStorageModeShared];
    auto queue = [device newCommandQueue];
    auto cmd = [queue commandBuffer];
    auto encoder = [cmd computeCommandEncoder];
    if (!pipeline || !buffer || !encoder) return false;
    [encoder setComputePipelineState:pipeline];
    [encoder setBuffer:buffer offset:0 atIndex:0];
    [encoder dispatchThreadgroups:MTLSizeMake(15,1,1) threadsPerThreadgroup:MTLSizeMake(16,1,1)];
    [encoder endEncoding];
    [cmd commit]; [cmd waitUntilCompleted];
    if (cmd.status != MTLCommandBufferStatusCompleted) return false;
    const auto* data = static_cast<const float*>(buffer.contents);
    for (int i=0;i<240;++i) {
        const double expected = i<160 ? 2*std::sin(6.283185307179586*(.125+(i%80)/80.)) : 0.;
        if (!std::isfinite(data[i]) || std::abs(data[i]-expected) > .001) return false;
    }
    std::puts("NEREID: 240 Metal swell samples passed");
    return true;
}
int main() {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device) { std::puts("No Metal device"); return 77; }
        if (!checkSwell(device)) return 1;
        int count = 0;
        for (const char* variant : {"LIGHTMAP", "PROBES"})
            for (int quality : {0,1,2}) for (int gi : {1,2}) for (bool hdr : {false,true}) {
                const auto source = aiverse::gfx::colorShaderPrefix(true,hdr) + std::string("#define ") + variant + " 1\n#define AIVERSE_Q " +
                    std::to_string(quality) + "\n#define AIVERSE_GIQ " + std::to_string(gi) +
                    "\n#define NORMALMAP 1\n" + aiverse::render::shaders::kModelMSL;
                NSError* error = nil;
                id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:source.c_str()]
                                                        options:nil error:&error];
                if (!lib || ![lib newFunctionWithName:@"vs_main"] || ![lib newFunctionWithName:@"fs_main"]) {
                    std::fprintf(stderr,"%s Q%d GI%d: %s\n", variant,quality,gi,error.localizedDescription.UTF8String);
                    return 1;
                }
                ++count;
            }
        for (int tier : {0,1,2}) for (int detail : {0,1}) for (bool replay : {false,true}) for (bool hdr : {false,true}) {
            auto source = aiverse::gfx::colorShaderPrefix(true,hdr) +
                std::string(replay ? "#define PLANET_AO_REPLAY 1\n" : "") +
                "#define PLANET_TIER " + std::to_string(tier) +
                "\n#define PLANET_DETAIL " + std::to_string(detail) + "\n" +
                aiverse::game::shaders::kPlanetMSL;
            NSError* error = nil;
            id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:source.c_str()]
                                                      options:nil error:&error];
            if (!lib || ![lib newFunctionWithName:@"vs_main"] || ![lib newFunctionWithName:@"fs_main"]) {
                std::fprintf(stderr,"Planet tier %d detail %d: %s\n",tier,detail,error.localizedDescription.UTF8String);
                return 1;
            }
            ++count;
        }
        std::printf("%s: %d Metal shader variants compiled\n",device.name.UTF8String,count);
    }
}
