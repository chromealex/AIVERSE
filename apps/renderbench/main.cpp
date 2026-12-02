#include "Bench.h"
#include <cstdio>
#include <chrono>
int aiverseMain(int argc,char** argv) {
    try {
        aiverse::bench::Bench bench(aiverse::bench::Options::parse(argc,argv));
        bench.ownsFrame=false; // platform::run wraps the callback in beginFrame/endFrame
        aiverse::gfx::Device* device=nullptr;
        aiverse::platform::AppConfig c;c.title=bench.options.macroReview?"AIVERSE MACRO — click: mouse look | WASD fly | Q/E up/down | wheel speed | Shift/Alt | PgUp/PgDn presets | F2 HUD | Esc release":bench.options.walk?"AIVERSE — museum (click: mouse look, WASD, Shift, Space, F fly, 1-4 morning/day/evening/night, E light switch, Esc)":"AIVERSE — Sponza benchmark";c.width=bench.width;c.height=bench.height;c.highDpi=bench.options.walk;c.resizable=false; // walking renders at the display's real pixel size
        // --gfx gl|vulkan picks the RHI backend (AIVERSE_GFX wins, GraphicsSettings.h). Windows starts on Vulkan
        // (LUMA GPU corridor, planar mirror, compute passes); the platform falls back to OpenGL when no Vulkan
        // driver is present. Linux keeps GL unless asked (its CI hosts run this on software GL).
        c.graphics=bench.options.gfx;
#if defined(_WIN32)
        if(c.graphics.empty())c.graphics="vulkan";
#endif
        aiverse::platform::AppCallbacks cb;
        cb.init=[&](aiverse::gfx::Device& d){device=&d;
            const auto b=d.info().backend;
            std::fprintf(stderr,"[renderbench] graphics backend: %s\n",d.info().name.c_str());
#if defined(_WIN32)
            if(b!=aiverse::gfx::Backend::Vulkan)std::fprintf(stderr,"[renderbench] Vulkan is not available (no Vulkan driver or device creation failed, see [gfx] above); running on OpenGL: GPU LUMA and compute effects fall back or are off. Update the GPU driver for Vulkan.\n");
#else
            (void)b;
#endif
            bench.init(d);};
        using Clock = std::chrono::steady_clock;
        Clock::time_point previous{};
        cb.frame=[&](aiverse::gfx::Device& d,double){
            const auto start = Clock::now();
            const auto count = bench.rows.size();
            bench.draw(d);
            if (bench.rows.size() > count) {
                if (previous != Clock::time_point{}) {
                    const double ms = std::chrono::duration<double,std::milli>(start-previous).count();
                    bench.rows.at(count).set("submissionIntervalMs", aiverse::Json::number(ms));
                }
                previous = start;
            }
            if(bench.done)aiverse::platform::requestQuit();
        };
        cb.event=[&](const aiverse::platform::Event& e){bench.walkEvent(e);bench.streaming.event(e);};
        cb.shutdown=[&]{bench.shutdown(*device);};
        aiverse::platform::run(c,cb);return bench.failed?1:0;
    }catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
}
