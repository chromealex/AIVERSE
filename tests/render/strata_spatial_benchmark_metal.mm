#include "engine/gfx/Gfx.h"
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

namespace nemi::platform {
bool readContentFile(const std::string&,std::string& out){out.clear();return false;}
}
int runStrataSpatialBenchmark(nemi::gfx::Device&);
int main() {
    @autoreleasepool {
        setenv("NEMI_METAL_CPU_MDI","1",1);
        auto layer=[CAMetalLayer layer];
        layer.device=MTLCreateSystemDefaultDevice();
        if (!layer.device) return 1;
        layer.drawableSize=CGSizeMake(8,8);
        auto d=nemi::gfx::createMetalDevice((__bridge void*)layer);
        if (!d) return 1;
        return runStrataSpatialBenchmark(*d);
    }
}
