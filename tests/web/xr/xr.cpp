// Sessions of WebXR with a headset that the page plays (run.mjs): the numbers of every frame as text. The reader of the frames is replaced
// by one that prints them; tests/xr/webxr_protocol_tests.cpp reads the two rows that run.mjs keeps in tests/xr/fixtures.
#include "engine/platform/input/XrInput.h"
#include "engine/xr/WebXrHost.h"

#include <emscripten.h>
#include <emscripten/html5.h>

#include <cstdio>
#include <string_view>

namespace wx = nemi::platform::webxr;
namespace {
int windowFrames = 0, blits = 0;
void row(const char* name, std::span<const float> data) {
    std::printf("%s %zu:", name, data.size());
    for (float x : data) std::printf(" %.9g", double(x));
    std::printf("\n");
}
} // namespace

namespace nemi::xr {
bool decodeWebXrFrame(std::span<const float> data, lib::gameplay::enhanced::XrFrame&, ArFrame*, WebXrDecoded*) {
    row("frame", data);
    return true;
}
std::vector<WebXrView> decodeWebXrViews(std::span<const float> data) {
    row("views", data);
    std::vector<WebXrView> views;
    for (size_t i = 0; i + 27 <= data.size(); i += 27) {
        WebXrView v;
        v.width = int(data[i + 2]);
        v.height = int(data[i + 3]);
        views.push_back(v);
    }
    return views;
}
} // namespace nemi::xr
namespace nemi::gfx {
bool blitGlColorToFramebuffer(Device&, TextureHandle, unsigned framebuffer, int, int, int w, int h) {
    std::printf("blit %d to %u %dx%d\n", blits++, framebuffer, w, h);
    return w > 0 && h > 0;
}
} // namespace nemi::gfx
namespace nemi::lib::gameplay::enhanced {
void XrInput::submit(const XrFrame&) {}
void InputFlow::cancelDevices(std::initializer_list<Device>, int) {}
} // namespace nemi::lib::gameplay::enhanced
namespace nemi::platform::detail {
void runWebFrame() {
    std::vector<gfx::TextureHandle> targets(wx::views().size());
    std::printf("run %d %d %d\n", wx::inXrFrame(), int(wx::mode()), wx::present(*reinterpret_cast<gfx::Device*>(&windowFrames), targets));   // the device is for the stub only
}
} // namespace nemi::platform::detail

extern "C" EMSCRIPTEN_KEEPALIVE void xrTest(const char* command) {
    const std::string_view what = command;
    if (what == "open") std::printf("available %d\n", wx::available());
    if (what == "vr" || what == "ar") std::printf("start %d\n", wx::start(what == "ar" ? wx::Mode::Ar : wx::Mode::Vr));
    if (what == "end") wx::end();
    const int before = windowFrames;
    std::printf("headset %d ar %d active %d\n", wx::supported(wx::Mode::Vr), wx::supported(wx::Mode::Ar), wx::active());
    if (what == "loop") emscripten_async_call([](void* was) { std::printf("window %s\n", windowFrames > int(intptr_t(was)) ? "runs" : "stands"); }, reinterpret_cast<void*>(intptr_t(before)), 200);
    std::fflush(stdout);
}

int main() {
    EmscriptenWebGLContextAttributes a;
    emscripten_webgl_init_context_attributes(&a);
    a.majorVersion = 2;
    emscripten_webgl_make_context_current(emscripten_webgl_create_context("#canvas", &a));
    emscripten_set_main_loop([] { ++windowFrames; }, 0, false);
    std::printf("ready\n");
}
