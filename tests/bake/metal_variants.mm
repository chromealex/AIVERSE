// Compile the runtime sources on the actual Metal device, including the normal-mapped path.
#import <Metal/Metal.h>
#include "engine/render/ModelProgram.h"
#include "engine/render/shaders/generated/planet.h"
#include "engine/gfx/ColorSpace.h"
#include <cstdio>
#include <cmath>

// Read back the same helper used by the planet vertex shader, including the
// case where the camera rotates the body-local wave vector into view space.
static bool checkSwell(id<MTLDevice> device) {
    const std::string planet = nemi::render::planet::plain().metal;
    const size_t found = planet.find(" swell_height("), end = planet.find("\n}\n", found);
    if (found == std::string::npos || end == std::string::npos) return false;
    const size_t begin = planet.rfind('\n', found) + 1;
    const std::string source = "#include <metal_stdlib>\nusing namespace metal;\n" + planet.substr(begin, end + 3 - begin) +
        R"(kernel void sampleSwell(device float* heights [[buffer(0)]],
                                   uint i [[thread_position_in_grid]]) {
            const float t = float(i % 80) / 80.0;
            const float3 n = i < 80 ? float3(0,0,1) : float3(1,0,0);
            const float3 k = i < 80 ? float3(2,0,0.125) : float3(0.125,0,-2);
            heights[i] = swell_height(n, float4(k,t), i < 160 ? 2.f : 0.f);
        })";
    NSError* error = nil;
    id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:source.c_str()] options:nil error:&error];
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
                nemi::render::ModelVariant model;
                model.normalMap = true; model.quality = quality; model.bakedLow = gi == 1;
                (std::string_view(variant) == "LIGHTMAP" ? model.lightmap : model.probes) = true;
                const auto source = nemi::gfx::colorShaderPrefix(true,hdr) + nemi::render::modelTexts(model).metal;
                NSError* error = nil;
                id<MTLLibrary> lib = [device newLibraryWithSource:[NSString stringWithUTF8String:source.c_str()]
                                                        options:nil error:&error];
                if (!lib || ![lib newFunctionWithName:@"vs_main"] || ![lib newFunctionWithName:@"fs_main"]) {
                    std::fprintf(stderr,"%s Q%d GI%d: %s\n", variant,quality,gi,error.localizedDescription.UTF8String);
                    return 1;
                }
                ++count;
            }
        namespace programs = nemi::render::planet;
        for (int tier : {0,1}) for (int detail : {0,1}) for (bool replay : {false,true}) for (bool hdr : {false,true}) {
            const auto text = replay ? (tier ? (detail ? programs::replay_detail_textured() : programs::replay_textured()) : detail ? programs::replay_detail() : programs::replay())
                : tier ? (detail ? programs::detail_textured() : programs::textured()) : detail ? programs::detail() : programs::plain();
            const auto source = nemi::gfx::colorShaderPrefix(true,hdr) + text.metal;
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
