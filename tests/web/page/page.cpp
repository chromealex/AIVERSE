// The page of a web game (engine/platform/web/PlatformWeb.cpp with haptics, pads and speech) in a real browser: an app that writes down what it
// hears, and commands from tests/web/page/run.mjs, which acts as the player.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/webgpu/WebGPU.h"
#include "engine/platform/Gamepad.h"
#include "engine/platform/Haptics.h"
#include "engine/platform/Platform.h"
#include "engine/platform/Plugins.h"
#include "engine/platform/PlatformCommon.h"
#include "engine/platform/SystemSpeech.h"

#include <emscripten.h>

#include <cstdio>
#include <cstring>
#include <fstream>

namespace nemi::platform::haptics::detail { const Backend& platformBackend(); }
namespace nemi::platform::detail { void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]); }

namespace {
using namespace nemi;
struct NoDevice final : gfx::Device {
    gfx::DeviceInfo info_;
    std::string error;
    const gfx::DeviceInfo& info() const override { return info_; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {}; }
    void updateBuffer(gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return error; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int, gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};
long frames = 0;
bool lost = false;
void call(const char* method, const char* args) {
    plugins::call("shop", method, args, [method = std::string(method)](const plugins::Result& r) {
        std::printf("answer %s %d %s|%s\n", method.c_str(), r.ok, r.data.c_str(), r.error.c_str());
    });
}
} // namespace

namespace nemi::gfx {
std::unique_ptr<Device> createGLDevice(Backend) { return std::make_unique<NoDevice>(); }
bool requestWebGPUDevice(const char*, WebGPUDeviceReady ready, WebGPUAdapterFilter) {
    std::printf("WebGPU asked\n");
    ready(std::make_unique<NoDevice>(), "");
    return true;
}
bool webGPUDeviceLost(const Device&) { return lost; }
bool webGPUWantsWebGL2(const Device&) { return false; }
}

extern "C" EMSCRIPTEN_KEEPALIVE void nemiTest(const char* what) {
    using namespace platform;
    const std::string s = what;
    if (s == "size") {
        const auto& S = platform::detail::state();
        std::printf("size %g %g %d %d scale %g safe %g %g %g %g touch %d\n", S.winW, S.winH, S.fbW, S.fbH, S.scale, S.safe.left, S.safe.top, S.safe.right, S.safe.bottom, S.touch);
    } else if (s == "small") { setenv("NEMI_RENDER_SCALE", "0.4", 1); }
    else if (s == "budget") { unsetenv("NEMI_RENDER_SCALE"); setenv("NEMI_WEB_MAX_PIXELS", "30000", 1); }
    else if (s == "free") { unsetenv("NEMI_WEB_MAX_PIXELS"); }
    else if (s == "type") { startTextInput({10, 20, 100, 24}); }
    else if (s == "stop typing") { stopTextInput(); }
    else if (s == "copy") { setClipboardText("скопировано"); }
    else if (s == "lose") { lost = true; }
    else if (s == "clip") { std::printf("clip %s\n", clipboardText().c_str()); }
    else if (s == "open") { std::printf("%d %d\n", openUrl("https://example.org/a?b"), openUrl("javascript:1")); }
    else if (s == "title") { setTitle("Игра"); }
    else if (s == "pointer") {
        uint8_t px[4 * 4 * 4];
        for (int i = 0; i < 64; ++i) px[i] = uint8_t(i % 4 == 3 ? 255 : i * 4);
        std::printf("pointer %d %d\n", setCursorImage(px, 4, 4, 1, 2), setCursorImage(px, 4, 4, 4, 0));
    } else if (s == "no pointer") { setCursorImage(nullptr, 0, 0, 0, 0); }
    else if (s == "lock") { std::printf("lock %d\n", setPointerLock(true)); }
    else if (s == "locked") { std::printf("locked %d\n", pointerLocked()); }
    else if (s == "unlock") { std::printf("unlock %d\n", setPointerLock(false)); }
    else if (s == "full") { setFullscreen(true); }
    else if (s == "window") { setFullscreen(false); }
    else if (s == "is full") { std::printf("full %d\n", isFullscreen()); }
    else if (s == "save") { std::ofstream(userDataDir() + "/a.txt") << "kept"; syncUserData(); syncUserData(); }
    else if (s == "plugins") {
        std::printf("has %d %d\n", plugins::available("shop"), plugins::available("none"));
        call("products", "{\"q\":\"я\"}"); call("later", "{}"); call("nothing", "{}"); call("throws", "{}"); call("refuses", "{}"); call("unknown", "{}"); call("init", "{}");
    } else if (s == "pads") {
        GamepadState pads[kMaxGamepads];
        platform::detail::pollGamepadBackend(pads);
        for (const auto& p : pads) {
            std::printf("pad %d %s", p.connected, p.name.c_str());
            for (const bool b : p.buttons) std::printf(" %d", b);
            for (const float a : p.axes) std::printf(" %g", a);
            std::printf("\n");
        }
    } else if (s == "haptics") {
        const auto& b = haptics::detail::platformBackend();
        haptics::DeviceInfo d[8];
        const int n = b.devices(d, 8);
        for (int i = 0; i < n; ++i) std::printf("device %d %s %d %d\n", d[i].index, d[i].name.c_str(), d[i].dualMotor, d[i].amplitude);
        b.motors(1, 0.5f, 7); b.motors(1, 0, 0); b.motors(2, 1, 1); b.stop(1);
        haptics::Pattern p;
        p.ms = {100, 50, 20, 5, 30}; p.amplitude = {255, 0, 10, 200, 0};
        b.pattern(haptics::kPhoneDevice, p);
        p.ms = {40}; p.amplitude = {0};
        b.pattern(haptics::kPhoneDevice, p);
        b.pattern(1, p);
        b.stop(haptics::kPhoneDevice);
    } else if (s == "speech") {
        std::printf("speech %d %d %d\n", systemSpeechAvailable(), systemSpeak("Привет", "ru", true), systemSpeak("", "", false));
        systemSpeak("two", "", false);
        systemSpeechStop();
    }
    std::fflush(stdout);
}

int nemiMain(int, char**) {
    platform::AppConfig config;
    platform::AppCallbacks on;
    on.init = [](gfx::Device&) {
        std::string kept;
        platform::detail::readFileStd(platform::userDataDir() + "/a.txt", kept);
        std::printf("init kept '%s'\n", kept.c_str());
        plugins::addListener("shop", [](const std::string& event, const std::string& data) { std::printf("news %s %s\n", event.c_str(), data.c_str()); });
        std::fflush(stdout);
    };
    on.shutdown = [] { std::printf("shutdown\n"); std::fflush(stdout); };
    on.frame = [](gfx::Device&, double) { if (++frames == 3) EM_ASM({ window.nemiReady = true; }); };
    on.event = [](const platform::Event& e) {
        std::printf("event %d at %g %g wheel %g %g moved %g %g button %d key %d char %u touch %lld mods %d again %d\n", int(e.type), e.x, e.y, e.wheelX, e.wheelY, e.deltaX, e.deltaY,
                    e.button, int(e.key), e.codepoint, static_cast<long long>(e.touchId), e.mods, e.repeat);
        std::fflush(stdout);
    };
    return platform::run(config, std::move(on));
}
