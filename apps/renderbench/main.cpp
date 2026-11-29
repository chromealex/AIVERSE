#include "Bench.h"
int aiverseMain(int argc,char** argv) {
    try {
        aiverse::bench::Bench bench(aiverse::bench::Options::parse(argc,argv));
        bench.ownsFrame=false; // platform::run wraps the callback in beginFrame/endFrame
        aiverse::gfx::Device* device=nullptr;
        aiverse::platform::AppConfig c;c.title=bench.options.walk?"AIVERSE — museum (click: mouse look, WASD, Shift, Space, F fly, 1-4 morning/day/evening/night, E light switch, Esc)":"AIVERSE — Sponza benchmark";c.width=bench.width;c.height=bench.height;c.highDpi=bench.options.walk;c.resizable=false; // walking renders at the display's real pixel size
        aiverse::platform::AppCallbacks cb;
        cb.init=[&](aiverse::gfx::Device& d){device=&d;bench.init(d);};
        cb.frame=[&](aiverse::gfx::Device& d,double){bench.draw(d);if(bench.done)aiverse::platform::requestQuit();};
        cb.event=[&](const aiverse::platform::Event& e){bench.walkEvent(e);bench.streaming.event(e);};
        cb.shutdown=[&]{bench.shutdown(*device);};
        aiverse::platform::run(c,cb);return bench.failed?1:0;
    }catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
}
