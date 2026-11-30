#include "Bench.h"
#include "BenchSplash.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
int aiverseMain(int argc,char** argv) {
    try {
        aiverse::bench::Bench bench(aiverse::bench::Options::parse(argc,argv));
        bench.ownsFrame=false; // platform::run wraps the callback in beginFrame/endFrame
#if defined(__APPLE__)
        {   // packaged Metal libraries / pipeline archive of the scene (museum_metal.py): read before any shader
            const auto lib=std::filesystem::path(bench.content.contentRoot)/"engine"/"metal";
            std::error_code ec;
            if(std::filesystem::is_directory(lib,ec))setenv("AIVERSE_METAL_LIBRARIES",lib.string().c_str(),0);
        }
        {   // the runtime pipeline archive lives with the scene (museum_prepare.py fills it; a packaged scene carries it)
            const auto cache=std::filesystem::path(bench.content.contentRoot)/".cache"/"metal";
            std::error_code ec;std::filesystem::create_directories(cache,ec);
            if(!ec)setenv("AIVERSE_METAL_SHADER_CACHE",cache.string().c_str(),0);
        }
#endif
        aiverse::gfx::Device* device=nullptr;
        aiverse::platform::AppConfig c;c.title=bench.options.walk?"AIVERSE — museum (click: mouse look, WASD, Shift, Space, F fly, 1-4 morning/day/evening/night, E light switch, Esc)":"AIVERSE — Sponza benchmark";c.width=bench.width;c.height=bench.height;c.highDpi=bench.options.walk;c.resizable=false; // walking renders at the display's real pixel size
        // --gfx gl|vulkan picks the RHI backend (AIVERSE_GFX wins, GraphicsSettings.h). Windows starts on Vulkan
        // (LUMA GPU corridor, planar mirror, compute passes); the platform falls back to OpenGL when no Vulkan
        // driver is present. Linux keeps GL unless asked (its CI hosts run this on software GL).
        c.graphics=bench.options.gfx;
#if defined(_WIN32)
        if(c.graphics.empty())c.graphics="vulkan";
#endif
        aiverse::platform::AppCallbacks cb;
        aiverse::bench::BenchSplash splash;   // --walk: engine loading screen while the scene loads (BenchSplash.h)
        cb.init=[&](aiverse::gfx::Device& d){device=&d;
            const auto b=d.info().backend;
            std::fprintf(stderr,"[renderbench] graphics backend: %s\n",d.info().name.c_str());
#if defined(_WIN32)
            if(b!=aiverse::gfx::Backend::Vulkan)std::fprintf(stderr,"[renderbench] Vulkan is not available (no Vulkan driver or device creation failed, see [gfx] above); running on OpenGL: GPU LUMA and compute effects fall back or are off. Update the GPU driver for Vulkan.\n");
#else
            (void)b;
#endif
            splash.init(d,bench);};   // without the screen: bench.init(d) here, as before
        cb.frame=[&](aiverse::gfx::Device& d,double dt){
            if(splash.active)splash.frame(d,bench,dt);else bench.draw(d);
            if(bench.done)aiverse::platform::requestQuit();};
        cb.event=[&](const aiverse::platform::Event& e){
            if(splash.active&&splash.boot.loading()){   // loading: only the window close / Esc reach the demo
                if(e.type==aiverse::platform::EventType::KeyDown&&e.key==aiverse::platform::Key::Escape)aiverse::platform::requestQuit();
                return;
            }
            bench.walkEvent(e);bench.streaming.event(e);};
        cb.shutdown=[&]{if(splash.active)splash.boot.shutdown();bench.shutdown(*device);};
        aiverse::platform::run(c,cb);return bench.failed?1:0;
    }catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
}
