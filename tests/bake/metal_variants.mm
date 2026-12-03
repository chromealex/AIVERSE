// Compile the runtime sources on the actual Metal device, including the normal-mapped path.
#import <Metal/Metal.h>
#include "engine/render/ModelShaders.h"
#include "engine/gfx/ColorSpace.h"
#include <cstdio>
int main() {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device) { std::puts("No Metal device"); return 77; }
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
        std::printf("%s: %d Metal shader variants compiled\n",device.name.UTF8String,count);
    }
}
