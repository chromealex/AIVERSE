// Windows: the window, its messages, pointer and clipboard are Fledge (engine/system/fledge/window_win32.fdg); here are the device and the
// program's callbacks. WGL OpenGL 3.3 core (GL backend) or Vulkan.
#include "engine/platform/DesktopWindow.h"
#include "engine/platform/GraphicsSettings.h"
#if defined(NEMI_WITH_VULKAN)
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#include "engine/gfx/gl/WglWindow.h"

#include <memory>

#if defined(_MSC_VER)
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#endif

namespace nemi::platform {
using detail::state;
using namespace native;

namespace {
enum { kWindow = 0, kHdc = 1, kWidth = 2, kHeight = 3, kDpi = 4, kFull = 5, kLocked = 6 };   // window_win32.fdg
detail::WindowRow g_row{};

void sync() {
    auto& S = state();
    S.scale = float(g_row[kDpi]) / 96.0f;
    S.fbW = int(g_row[kWidth]); S.fbH = int(g_row[kHeight]);
    S.winW = float(S.fbW) / S.scale; S.winH = float(S.fbH) / S.scale;
    S.fullscreen = g_row[kFull] != 0;
}

void happened(void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods) {
    auto& S = state();
    if (EventType(kind) == EventType::Resized) sync();
    Event e = detail::windowEvent(kind, x, y, a, b, code, mods, KeyCodes::Windows);
    if (mods & 0x400) e.key = Key(int(e.key) + 1);   // the right one of two
    detail::dispatch(e);
    if (e.type == EventType::QuitRequested) S.quit = true;
    // F11 and Alt+Enter: the usual fullscreen toggles on Windows
    if (e.type == EventType::KeyDown && !e.repeat && S.cfg.allowFullscreen && (code == VK_F11 || ((mods & 0x200) && code == VK_RETURN)))
        detail::applyFullscreen(!S.fullscreen);
}

void shape(void*, void* edges, int32_t edge, int32_t frameW, int32_t frameH) {   // the dragged edge decides, the other side follows
    const AppConfig& c = state().cfg;
    if (c.width > 0 && c.height > 0) detail::keepWindowShape(*static_cast<int32_t (*)[4]>(edges), edge, frameW, frameH, float(c.width) / float(c.height));
}

LRESULT CALLBACK messages(HWND h, UINT kind, WPARAM w, LPARAM l) {
    const Memory memory;
    return LRESULT(nemi_system_fdg_win32_message(detail::given(g_row), int64_t(h), kind, int64_t(w), int64_t(l), {happened, nullptr}, {shape, nullptr}));
}

std::string variable(const std::string& name) {
    std::string out;
    nemi_system_fdg_win32_variable(given(name), into(out));
    return out;
}
} // namespace

const char* name() { return "windows"; }
void setTitle(const std::string& t) { const Memory memory; nemi_system_fdg_win32_title(detail::given(g_row), given(t)); }

void detail::applyFullscreen(bool on) {
    const Memory memory;
    nemi_system_fdg_win32_fullscreen(given(g_row), on);
    state().fullscreen = g_row[kFull] != 0;
}

bool openUrl(const std::string& url) { const Memory memory; return detail::urlAllowed(url) && nemi_system_fdg_win32_browse(given(url)); }

std::string clipboardText() {
    const Memory memory;
    std::string out;
    nemi_system_fdg_win32_copied(detail::given(g_row), into(out));
    return out;
}
void setClipboardText(const std::string& s) { const Memory memory; nemi_system_fdg_win32_copy_text(detail::given(g_row), given(s)); }

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
bool setClipboardPng(const std::vector<uint8_t>& png) {
    const Memory memory;
    return !png.empty() && png.size() <= 32u * 1024u * 1024u &&
           nemi_system_fdg_win32_copy_png(detail::given(g_row), {const_cast<uint8_t*>(png.data()), int64_t(png.size())});
}
#endif

void resolveContentRoot() {
    const Memory memory;
    auto& root = state().contentRoot;
    root = variable("NEMI_CONTENT");
    if (root.empty()) nemi_system_fdg_win32_content(into(root));
}

int run(const AppConfig& cfgIn, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfgIn; S.cb = std::move(cb);
    const AppConfig& cfg = S.cfg;   // configure (below) may change it
    const Memory memory;
    resolveContentRoot();
    if (const std::string data = variable("APPDATA"); !data.empty()) S.userDir = data + "\\" + cfg.title;
    if (S.cb.configure) S.cb.configure(S.cfg);   // game data: window size and mode

    // NEMI_NO_FOCUS / NEMI_BACKGROUND (WindowPresence.h): agent and test runs show the window without taking
    // the foreground from the person at this computer; background windows never activate, not even on a click.
    const WindowPresence presence = windowPresenceFromEnv();
    detail::WindowWish wish(cfg, presence);
    const fl_arr_long row = detail::given(g_row);
    nemi_system_fdg_win32_open(row, wish, given(cfg.title), reinterpret_cast<void*>(messages), cfg.highDpi);
    resolveGpuPreference(cfg);
    std::unique_ptr<gfx::Device> device;
#if defined(NEMI_WITH_VULKAN)
    if (wantVulkan(cfg)) {   // GraphicsSettings.h; GL when the machine has no Vulkan
        gfx::VulkanWindow vw;
        vw.kind = gfx::VulkanWindow::Kind::Win32;
        vw.display = GetModuleHandleW(nullptr);
        vw.window = uint64_t(g_row[kWindow]);
        std::string err;
        device = gfx::createVulkanDevice(vw, &err);
        if (!device) std::fprintf(stderr, "[gfx] %s, using OpenGL\n", err.c_str());
    }
#endif
    const bool vulkan = device != nullptr;
    const HGLRC gl = vulkan ? nullptr : gfx::createWglCoreContext(reinterpret_cast<HDC>(g_row[kHdc]), 1);
    if (!vulkan && !gl) { nemi_system_fdg_win32_complain(given("OpenGL 3.3 is required")); return 1; }
    nemi_system_fdg_win32_show(row, int32_t(cfg.windowMode), int32_t(presence));
    sync();

    if (!vulkan) device = gfx::createGLDevice(gfx::Backend::GL33);
    if (S.cb.init) S.cb.init(*device);
    detail::runFrames(*device, vulkan, [&] {
                          const int what = nemi_system_fdg_win32_events(row);
                          sync();
                          if (what == 1) S.quit = true;
                          if (what == 2 && !S.quit) nemi_system_fdg_win32_wait(row, 16);
                          return what != 2;
                      },
                      [&] { nemi_system_fdg_win32_gl_show(row); },
                      [&](uint8_t* px) { glReadPixels(0, 0, S.fbW, S.fbH, GL_RGBA, GL_UNSIGNED_BYTE, px); });
    device.reset();
    if (gl) { wglMakeCurrent(nullptr, nullptr); wglDeleteContext(gl); }
    nemi_system_fdg_win32_close(row);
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
    return nemi_system_fdg_win32_cursor(detail::given(g_row), {ready.data(), int64_t(ready.size())}, w, h, x, y);
}
bool pointerLocked() { return g_row[kLocked] != 0; }
bool setPointerLock(bool enabled) { const Memory memory; return nemi_system_fdg_win32_lock(detail::given(g_row), enabled); }
} // namespace nemi::platform

// Laptops with two GPUs: the NVIDIA and AMD drivers look for these exports of the .exe and then run it on the
// discrete GPU. OpenGL has no other way to ask. The user's own choice for the game in the driver panel or in
// Windows settings still wins. A build made for another preference has no exports at all: some NVIDIA drivers
// only check that the symbol exists.
#if !defined(NEMI_GPU_LOW_POWER) && !defined(NEMI_GPU_SYSTEM)
extern "C" {
__declspec(dllexport) DWORD NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

int main(int argc, char** argv) { return nemiMain(argc, argv); }
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) { return nemiMain(__argc, __argv); }
