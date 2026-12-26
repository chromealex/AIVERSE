#include "compute_gpu_fixture.h"
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
namespace nemi::platform {
bool readContentFile(const std::string&,std::string& out){out.clear();return false;}
}
int main(int argc, char** argv) {
    @autoreleasepool {
        auto layer=[CAMetalLayer layer];
        layer.device=MTLCreateSystemDefaultDevice();
        if(!layer.device)return 77;
        layer.drawableSize=CGSizeMake(8,8);
        auto d=nemi::gfx::createMetalDevice((__bridge void*)layer);
        if(!d)return 1;
        return nemi::computegpu::test::run(*d, argc, argv);
    }
}
