#include "HdrScene.h"
#include "engine/platform/Platform.h"
int nemiMain(int, char**) {
    nemi::test::HdrScene scene;scene.ownsFrame=false;
    nemi::gfx::Device* device=nullptr;
    nemi::platform::AppConfig cfg; cfg.title="HDR validation";cfg.width=960;cfg.height=640;cfg.highDpi=false;
    nemi::platform::AppCallbacks cb;
    cb.init=[&](nemi::gfx::Device& d){device=&d;scene.init(d);};
    cb.frame=[&](nemi::gfx::Device& d,double){scene.draw(d,nemi::platform::framebufferWidth(),nemi::platform::framebufferHeight());if(scene.captured||scene.failed||
        scene.frame>(scene.prismaStressVerify || scene.prismaGhostVerify ? 400 : std::getenv("NEMI_PHYSICAL_SKY_TIMING") ? 100 : 60))
        nemi::platform::requestQuit();};
    cb.shutdown=[&]{scene.shutdown(*device);};
    nemi::platform::run(cfg,cb);
    return scene.failed||!scene.captured?1:0;
}
