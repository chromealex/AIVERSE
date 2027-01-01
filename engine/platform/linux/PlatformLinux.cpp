// Linux: the window is X11 + EGL in Fledge (engine/system/fledge/window_x11.fdg); here are the device and the program's callbacks. OpenGL ES 3,
// or Vulkan on request (GraphicsSettings.h). Used for development and CI (works under Xvfb with Mesa: llvmpipe for GL, lavapipe for Vulkan).
// Debug hooks (env):  NEMI_SCREENSHOT=out.ppm  NEMI_EXIT_AFTER_FRAMES=N  -> capture frame N and exit.
#include "engine/platform/DesktopWindow.h"
#include "engine/platform/GraphicsSettings.h"
#include "engine/platform/linux/GpuOffload.h"
#if defined(NEMI_WITH_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif

#include <GLES3/gl3.h>

#include <cstring>
#include <filesystem>
#include <memory>

namespace nemi::platform {
using detail::state;
using namespace native;

namespace {
enum { kDisplay = 1, kWindow = 2, kLocked = 5 };   // window_x11.fdg
detail::WindowRow g_row{};

void happened(void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods) {
    auto& S = state();
    if (EventType(kind) == EventType::Resized) S.winW = x, S.winH = y, S.fbW = int(x), S.fbH = int(y);
    const Event e = detail::windowEvent(kind, x, y, a, b, code, mods, KeyCodes::X11);
    detail::dispatch(e);
    if (e.type == EventType::QuitRequested) S.quit = true;
    if (e.type == EventType::KeyDown && e.key == Key::F11 && S.cfg.allowFullscreen) detail::applyFullscreen(!S.fullscreen);
}

void typed(void*, fl_str bytes) {
    for (const int32_t c : detail::typedText(text(bytes)))
        if (c > 0) detail::dispatch(detail::windowEvent(int32_t(EventType::Char), 0, 0, 0, 0, c, 0, KeyCodes::X11));   // keys came above
}
} // namespace

const char* name() { return "linux"; }
void setTitle(const std::string& t) { const Memory memory; nemi_system_fdg_x11_title(detail::given(g_row), given(t)); }

void detail::applyFullscreen(bool on) {
    if (!g_row[kWindow]) return;
    const Memory memory;
    nemi_system_fdg_x11_fullscreen(given(g_row), on);
    state().fullscreen = on;
}

void resolveContentRoot() {
    namespace fs = std::filesystem;
    if (const char* c = std::getenv("NEMI_CONTENT")) { state().contentRoot = c; return; }
    std::error_code ec;
    const std::string beside = (fs::read_symlink("/proc/self/exe", ec).parent_path() / "content").string();
    state().contentRoot = fs::exists(beside, ec) ? beside : "content";
}

int run(const AppConfig& cfgIn, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfgIn; S.cb = std::move(cb);
    const AppConfig& cfg = S.cfg;   // configure (below) may change it
    resolveContentRoot();
    if (const char* h = std::getenv("HOME")) S.userDir = std::string(h) + "/.local/share/nemi";
    // NEMI_TOUCH_EMULATE=1 (tests): the left button is a finger (no hover) on a touch device, so the mobile input paths can be driven by
    // XTEST on a desktop / Xvfb. With Ctrl held at the press it is two (pinch, as the iOS Simulator's Option key).
    if (const char* touch = std::getenv("NEMI_TOUCH_EMULATE"); touch && touch[0] == '1') S.touch = true;
    if (S.cb.configure) S.cb.configure(S.cfg);   // game data: window size and mode

    const Memory memory;
    // NEMI_NO_FOCUS / NEMI_BACKGROUND (WindowPresence.h): agent and test runs map the window without focus, in the asked size.
    const WindowPresence presence = windowPresenceFromEnv();
    detail::WindowWish wish(cfg, presence);
    const fl_arr_long row = detail::given(g_row);
    if (!nemi_system_fdg_x11_open(row, wish, given(cfg.title))) { std::fprintf(stderr, "cannot open X display\n"); return 1; }
    if (windowTakesFocus(presence) && cfg.windowMode == AppConfig::WindowMode::Fullscreen) detail::applyFullscreen(true);
    S.winW = float(cfg.width); S.winH = float(cfg.height);
    S.fbW = cfg.width; S.fbH = cfg.height; S.scale = 1.0f;

    const gfx::GpuPreference gpu = resolveGpuPreference(cfg);
    std::unique_ptr<gfx::Device> device;
#if defined(NEMI_WITH_VULKAN)
    if (wantVulkan(cfg)) {   // GraphicsSettings.h; GL when the machine has no Vulkan
        gfx::VulkanWindow vw;
        vw.kind = gfx::VulkanWindow::Kind::Xlib;
        vw.display = reinterpret_cast<void*>(g_row[kDisplay]);
        vw.window = uint64_t(g_row[kWindow]);
        std::string err;
        device = gfx::createVulkanDevice(vw, &err);
        if (!device) std::fprintf(stderr, "[gfx] %s, using OpenGL\n", err.c_str());
    }
#endif
    const bool vulkan = device != nullptr;
    if (!vulkan) {
        const GpuOffload offload = applyGpuOffload(gpu);
        if (!offload.variable.empty())
            std::fprintf(stderr, "[gfx] discrete GPU %s (%s=%s)\n", offload.address.c_str(), offload.variable.c_str(), offload.value.c_str());
        // NEMI_GL=desktop: desktop GL 3.3 core through EGL (the GL33 backend used on Windows) - for Mesa
        // builds without GLES (dev VMs, CI images); the default stays GLES3 like Android/web.
        const char* gl = std::getenv("NEMI_GL");
        const bool desktop = gl && std::strcmp(gl, "desktop") == 0;
        if (!nemi_system_fdg_x11_gl_start(row, desktop)) { std::fprintf(stderr, "no EGL config\n"); return 1; }
        device = gfx::createGLDevice(desktop ? gfx::Backend::GL33 : gfx::Backend::GLES3);
    }
    if (vulkan) std::fprintf(stderr, "[gfx] %s\n", device->info().name.c_str());
    if (S.cb.init) S.cb.init(*device);
    detail::runFrames(*device, vulkan, [&] { nemi_system_fdg_x11_events(row, {happened, nullptr}, {typed, nullptr}); return true; },
                      [&] { nemi_system_fdg_x11_gl_show(row); },
                      [&](uint8_t* px) { glReadPixels(0, 0, S.fbW, S.fbH, GL_RGBA, GL_UNSIGNED_BYTE, px); });
    device.reset();
    if (!vulkan) nemi_system_fdg_x11_gl_stop(row);
    nemi_system_fdg_x11_close(row);
    return 0;
}

bool setCursorImage(const uint8_t* pixels, int w, int h, int x, int y) {
    std::vector<uint8_t> ready;
    if (pixels) {
        if (!detail::pointerFits(w, h, x, y)) return false;
        ready.resize(size_t(w) * size_t(h) * 4);
        detail::pointerPixels(pixels, ready.data(), w, h);
    }
    const Memory memory;
    const auto n = int64_t(ready.size());
    return nemi_system_fdg_x11_cursor(detail::given(g_row), {const_cast<uint8_t*>(pixels), n}, {ready.data(), n}, w, h, x, y);
}
bool pointerLocked() { return g_row[kLocked] != 0; }
bool setPointerLock(bool enabled) { const Memory memory; return nemi_system_fdg_x11_lock(detail::given(g_row), enabled); }
} // namespace nemi::platform

int main(int argc, char** argv) { return nemiMain(argc, argv); }
