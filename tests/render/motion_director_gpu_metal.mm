// Motion Director GPU twin on Metal.
#include "motion_director_gpu_fixture.h"
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
namespace nemi::platform {
bool readContentFile(const std::string&,std::string& out){out.clear();return false;}
}
int main() {
    @autoreleasepool {
        auto layer=[CAMetalLayer layer];
        layer.device=MTLCreateSystemDefaultDevice();
        if(!layer.device)return 77;
        layer.drawableSize=CGSizeMake(8,8);
        auto d=nemi::gfx::createMetalDevice((__bridge void*)layer);
        if(!d)return 1;
        return nemi::computegpu::test::runMotionDirectorGpu(*d);
    }
}
