// macOS: the window, its input and its layer are Fledge (engine/platform/apple/fledge/apple/mac.fdg); here are the device and the program's callbacks.
//
// Window presence (engine/platform/WindowPresence.h), for runs that must not disturb the person at the Mac:
// NEMI_NO_FOCUS=1 (agents, tests): the window opens on screen in front of other windows, but the app never
// activates itself or becomes key; no Dock icon, keyboard focus stays where the person types. A click on the window
// activates it as usual. Window modes (maximized / fullscreen) are not applied: they would take the screen or a Space.
// NEMI_BACKGROUND=1 (scripted captures, CI): no Dock icon, no activation, no key window; the window is ordered in
// behind every other window and placed beyond all screens, so it renders (and NEMI_SCREENSHOT works) without
// ever being seen. It gets no mouse or keyboard input. Unset, "0" or empty: the normal foreground window.
#include "engine/platform/GraphicsSettings.h"
#include "engine/platform/apple/AppleCalls.h"

#include <cmath>
#include <cstring>
#include <memory>

namespace nemi::platform {
using detail::state;

namespace {
std::unique_ptr<gfx::Device> g_device;
void* g_window = nullptr;
bool g_locked = false;
double g_last = 0;

WindowPresence presence() {
    static const WindowPresence p = windowPresenceFromEnv();
    return p;
}

bool uncapped() {
    const char* v = std::getenv("NEMI_BENCH_UNCAPPED");
    return v && std::strcmp(v, "1") == 0;
}

// How often the window may draw; the display and the GPU still limit it. To be set, so that uneven frames can be repeated.
double turnsInSecond() {
    const char* rate = std::getenv("NEMI_MAC_FRAME_HZ");
    if (!rate || !*rate) return 120;
    char* end = nullptr;
    const double v = std::strtod(rate, &end);
    return *end == '\0' && std::isfinite(v) && v >= 15 && v <= 240 ? v : 120;
}

void configure(void*) {
    auto& S = state();
    if (S.cb.configure) S.cb.configure(S.cfg);   // game data: window size and mode (run() has set the content root)
}

double wish(void*, int32_t i) {   // the numbers of mac.fdg
    const AppConfig& c = state().cfg;
    const double all[] = {double(c.width), double(c.height), double(c.minWidth), double(c.minHeight), double(c.resizable), double(c.keepAspect),
                          double(c.windowMode), double(c.allowFullscreen), double(c.highDpi), c.clearColor[0], c.clearColor[1], c.clearColor[2],
                          turnsInSecond(), double(uncapped())};
    return all[i];
}

void opened(void*, void* window, void* layer) {
    auto& S = state();
    g_window = window;
    setTitle(S.cfg.title);
    resolveGpuPreference(S.cfg);
    g_device = gfx::createMetalDevice(layer);
    if (S.cb.init) S.cb.init(*g_device);
    g_last = apple::now();
    if (std::getenv("NEMI_FRAME_TRACE"))
        std::fprintf(stderr, "[mac-frame] timer=%.1f Hz, uncapped=%d, displaySync=%d (not an FPS guarantee)\n",
                     uncapped() ? 1000.0 : turnsInSecond(), int(uncapped()), int(!uncapped()));
}

void happened(void*, int32_t kind, float x, float y, float a, float b, int64_t code, int32_t mods) {
    detail::dispatch(apple::event(kind, x, y, a, b, code, mods, KeyCodes::MacOS));
}

// NEMI_FRAME_TRACE: the averages of 120 frames at once, as writing each one would change what is measured
struct Trace {
    double totals[5]{};
    unsigned samples = 0;
    void add(const double (&at)[6]) {
        for (int i = 0; i < 5; i++) totals[i] += (at[i + 1] - at[i]) * 1000;
        if (++samples < 120) return;
        std::fprintf(stderr, "[mac-frame] avg/120 events=%.3f ms prep=%.3f ms begin=%.3f ms editor=%.3f ms end=%.3f ms gpu=%.3f ms\n",
                     totals[0] / samples, totals[1] / samples, totals[2] / samples, totals[3] / samples, totals[4] / samples, g_device->gpuFrameMs());
        *this = {};
    }
};

// NEMI_SCREENSHOT / NEMI_EXIT_AFTER_FRAMES as on the other systems: steps of 1/60 s, then frame N goes to a file and the program ends.
void turn(void*) {
    auto& S = state();
    if (S.fbW <= 0 || S.fbH <= 0) return;
    static const detail::CaptureRequest capture = detail::captureRequestFromEnv();
    static const bool traced = std::getenv("NEMI_FRAME_TRACE") != nullptr;
    static Trace trace;
    static long frame = 0;
    double at[6]{apple::now()};
    apple::beforeFrame();
    at[1] = apple::now();
    const double dt = detail::frameTime(at[0], g_last, capture.active());
    g_last = at[0];
    if (capture.active() && ++frame == capture.frames)
        g_device->captureNextFrame([](int w, int h, std::vector<uint8_t> px) {
            if (!px.empty()) detail::writePPM(capture.path, w, h, px.data(), false);
            state().quit = true;
        });
    at[2] = apple::now();
    pulse::timed(pulse::Phase::Begin, [&] { g_device->beginFrame(S.fbW, S.fbH); });
    at[3] = apple::now();
    if (S.cb.frame) S.cb.frame(*g_device, dt);
    at[4] = apple::now();
    pulse::timed(pulse::Phase::End, [&] { g_device->endFrame(); });
    if (S.cb.afterFrame) S.cb.afterFrame(*g_device);
    at[5] = apple::now();
    if (traced) trace.add(at);
}

void closed(void*) {
    setPointerLock(false);
    if (state().cb.shutdown) state().cb.shutdown();
    g_device.reset();
}
} // namespace

const char* name() { return "macos"; }
void setTitle(const std::string& t) { if (g_window) nemi_apple_fdg_mac_title(g_window, apple::given(t)); }

void detail::applyFullscreen(bool on) {
    // A window that nobody sees never takes a Space; one without focus only when the person asks. The window tells when it is done.
    if (g_window && presence() != WindowPresence::Background) nemi_apple_fdg_mac_fill(g_window, on);
}

bool setCursorImage(const uint8_t* pixels, int w, int h, int x, int y) {
    if (!g_window || (pixels && !detail::pointerFits(w, h, x, y))) return false;
    return nemi_apple_fdg_mac_cursor(g_window, {const_cast<uint8_t*>(pixels), pixels ? int64_t(w) * h * 4 : 0}, w, h, x, y);
}

bool pointerLocked() { return g_locked; }
bool setPointerLock(bool enabled) {
    if (enabled != g_locked && !nemi_apple_fdg_mac_lock(enabled)) return false;
    g_locked = enabled;
    return true;
}

void resolveContentRoot() {
    std::string& root = state().contentRoot;
    if (const char* env = std::getenv("NEMI_CONTENT")) { root = env; return; }
    root = apple::text(nemi_apple_fdg_content());
    if (root.empty()) root = "content";
}

int run(const AppConfig& cfg, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfg; S.cb = std::move(cb);
    resolveContentRoot();
    if (const std::string support = apple::text(nemi_apple_fdg_folder(14)); !support.empty()) S.userDir = support + "/" + cfg.title;   // Application Support
    nemi_apple_fdg_mac_run(
        int32_t(presence()), {configure, nullptr}, {wish, nullptr}, {opened, nullptr}, {apple::sized, nullptr}, {happened, nullptr},
        {[](void*, fl_str path) { detail::requestOpenFile(apple::text(path)); }, nullptr},
        {[](void*, double l, double t, double r, double b) { detail::setSafeArea({float(l), float(t), float(r), float(b)}); }, nullptr},
        {[](void*, bool on) { state().fullscreen = on; }, nullptr}, {[](void*) { return state().quit; }, nullptr}, {turn, nullptr},
        {[](void*) { state().quit = true; }, nullptr}, {[](void*) { setPointerLock(false); }, nullptr}, {closed, nullptr});
    return 0;
}
} // namespace nemi::platform

int main(int argc, char** argv) { return nemiMain(argc, argv); }
