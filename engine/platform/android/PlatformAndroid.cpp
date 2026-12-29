// Android: NativeActivity (android_native_app_glue) + EGL + OpenGL ES 3.
// Content is packed into the APK under assets/content and read through AAssetManager.
#include "../PlatformCommon.h"
#include "../../pulse/PlatformTiming.h"
#include "../../pack/ProtectedKey.h"
#include "AndroidGame.h"
#include "GpuExit.h"
#include "../GraphicsSettings.h"
#include "../KeyNames.h"
#include "../../gfx/Gfx.h"
#include "../../gfx/GpuTier.h"
#if defined(NEMI_WITH_VULKAN)
#include "../../gfx/vulkan/Vulkan.h"
#endif
#include <android/native_window.h>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/asset_manager.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <android/input.h>
#include <android/log.h>
#include <unistd.h>
#include <android_native_app_glue.h>
#include <jni.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <chrono>
#include <cstdio>
#include <thread>
#include <cstring>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace nemi::platform {
using detail::state;

namespace {
android_app* g_app = nullptr;
EGLDisplay g_dpy = EGL_NO_DISPLAY;
EGLContext g_ctx = EGL_NO_CONTEXT;
EGLSurface g_surf = EGL_NO_SURFACE;
EGLConfig g_cfg = nullptr;
std::unique_ptr<gfx::Device> g_device;
bool g_quarantineGpu = false;
bool g_inited = false;
bool g_vulkan = false;   // g_device is the Vulkan backend: no EGL, the swapchain follows the native window
// Input during long frames (InputWatchdog.h): the game thread holds g_inputMutex while it polls the looper
// (which reads the input queue); the watchdog finishes queued events itself only when it can take the mutex
// and the game thread has not polled for InputStall::kStallNs. androidHeld: what those dropped events may leave held.
std::mutex g_inputMutex;
std::atomic<int64_t> g_lastPollNs{0};
std::atomic<int> g_inputDropped{0};
float g_density = 1.0f;       // physical px per point (touches, insets and the keyboard arrive in physical px)
float g_renderScale = 1.0f;   // window buffer / physical size; the display hardware scales the buffer up
int g_bufW = 0, g_bufH = 0;      // window buffer size (render resolution); Vulkan reads it, not the window
bool g_weakGpu = false;       // gfx::isWeakMobileGpu: a lower render resolution (540 instead of 720 lines)
float g_scaleFactor = 1.0f;   // setRenderScaleFactor: run-time factor on top of the default render scale
float g_scaleRequest = -1.0f; // pending factor, applied between frames on the game thread

// Render resolution: the window's buffers are made smaller than the screen and the compositor / display
// controller scales them up for free (both GLES and Vulkan, no extra pass). A 2400x1080 phone drew
// 2.6 Mpx per frame, which entry-level GPUs can't fill at 60 fps. Default: the short side at most
// 720 px, 540 px on weak GPUs (GpuTier.h; Adreno 610: 65 -> 40 ms a frame);
// NEMI_RENDER_SCALE=<0.25..1> overrides (1 = native).
void applyRenderScale(ANativeWindow* win) {
    ANativeWindow_setBuffersGeometry(win, 0, 0, 0);   // back to the native size to measure it
    const int w = ANativeWindow_getWidth(win), h = ANativeWindow_getHeight(win);
    if (w <= 0 || h <= 0) return;
    float s = std::min(1.0f, (g_weakGpu ? 540.0f : 720.0f) / float(std::min(w, h))) * g_scaleFactor;
    if (const char* e = std::getenv("NEMI_RENDER_SCALE"); e && *e) s = std::clamp(float(std::atof(e)), 0.25f, 1.0f);
    const int bw = std::max(1, int(float(w) * s + 0.5f)), bh = std::max(1, int(float(h) * s + 0.5f));
    if (s < 1.0f) ANativeWindow_setBuffersGeometry(win, bw, bh, 0);
    g_renderScale = s < 1.0f ? float(bw) / float(w) : 1.0f;
    g_bufW = s < 1.0f ? bw : w; g_bufH = s < 1.0f ? bh : h;
    state().scale = g_density * g_renderScale;   // framebuffer px per point
    static int logged = -1;
    const int logKey = int(g_weakGpu) + 2 * int(g_scaleFactor * 1000.0f + 0.5f);
    if (logged != logKey) { logged = logKey; __android_log_print(ANDROID_LOG_INFO, "Nemi", "[gfx] screen %dx%d, render %dx%d (scale %.3f)", w, h, s < 1.0f ? bw : w, s < 1.0f ? bh : h, double(g_renderScale)); }
}

// ---- benchmarks over adb (NEMI_PERF_LOG=<seconds>): frame-time windows printed to logcat as
// "[perf] ..." lines. wall = time between frame starts (what the player sees), cpu = time spent in the
// frame callback + endFrame + swap on the game thread (GPU-bound frames show wall >> cpu).
struct PerfLog {
    double window = 0;          // seconds per printed window; 0 = off
    long exitAfter = 0;         // NEMI_EXIT_AFTER_FRAMES
    long frames = 0, windows = 0;
    double windowStart = -1, last = -1;
    std::vector<float> wall, cpu, allWall, allCpu;
    static float pct(std::vector<float> v, double q) {
        if (v.empty()) return 0;
        size_t i = std::min(v.size() - 1, size_t(q * double(v.size() - 1) + 0.5));
        std::nth_element(v.begin(), v.begin() + long(i), v.end());
        return v[i];
    }
    static void print(const char* what, const std::vector<float>& w, const std::vector<float>& c, double seconds) {
        if (w.empty()) return;
        double sum = 0, csum = 0; float mx = 0;
        for (float x : w) { sum += x; mx = std::max(mx, x); }
        for (float x : c) csum += x;
        long jank = 0; for (float x : w) if (x > 1000.0f / 30.0f) ++jank;
        __android_log_print(ANDROID_LOG_INFO, "Nemi",
            "[perf] %s backend=%s frames=%zu fps=%.1f wall_ms avg=%.2f p50=%.2f p95=%.2f p99=%.2f max=%.2f cpu_ms avg=%.2f p95=%.2f jank33=%ld",
            what, g_vulkan ? "vulkan" : "gles", w.size(), seconds > 0 ? double(w.size()) / seconds : 0.0,
            sum / double(w.size()), double(pct(w, 0.5)), double(pct(w, 0.95)), double(pct(w, 0.99)), double(mx),
            c.empty() ? 0.0 : csum / double(c.size()), double(pct(c, 0.95)), jank);
    }
    // true when the run should end (NEMI_EXIT_AFTER_FRAMES reached)
    bool frame(double start, double cpuMs) {
        if (window <= 0 && exitAfter <= 0) return false;
        ++frames;
        if (last >= 0 && frames > 30) {   // the first frames load the map: not part of the numbers
            float ms = float((start - last) * 1000.0);
            wall.push_back(ms); cpu.push_back(float(cpuMs));
            if (windows > 0) { allWall.push_back(ms); allCpu.push_back(float(cpuMs)); }   // summary: after the first window (splash, map load)
            if (windowStart < 0) windowStart = last;
        }
        last = start;
        if (window > 0 && windowStart >= 0 && start - windowStart >= window) {
            print("window", wall, cpu, start - windowStart); wall.clear(); cpu.clear(); windowStart = start; ++windows;
        }
        // with windows on, count the frames after the first one (splash / loading frames are ~1 ms)
        if (exitAfter > 0 && (window > 0 ? long(allWall.size()) : frames) >= exitAfter) {
            double total = 0; for (float x : allWall) total += double(x);
            print("summary", allWall, allCpu, total / 1000.0);
            return true;
        }
        return false;
    }
} g_perf;

// ---- on-screen keyboard (NemiActivity.java). Java calls arrive on the UI thread; they are queued
// and dispatched on the game thread, which owns the UI and the sim.
struct TextMsg { enum Kind { Text, Backspace, Enter, Keyboard, Ended, SafeArea } kind; std::string text; int px = 0; int inset[4] = {}; };
std::mutex g_textMutex;
std::vector<TextMsg> g_textQueue;
void pushText(TextMsg m) { std::lock_guard<std::mutex> l(g_textMutex); g_textQueue.push_back(std::move(m)); }

void drainTextQueue() {
    std::vector<TextMsg> q;
    { std::lock_guard<std::mutex> l(g_textMutex); q.swap(g_textQueue); }
    for (auto& m : q) {
        switch (m.kind) {
        case TextMsg::Text: detail::dispatchText(m.text); break;
        case TextMsg::Backspace: detail::dispatchKeyPress(Key::Backspace); break;
        case TextMsg::Enter: detail::dispatchKeyPress(Key::Enter); break;
        case TextMsg::Keyboard: detail::setKeyboardHeight(float(m.px) / g_density); break;
        case TextMsg::Ended: detail::textInputEndedByUser(); break;
        case TextMsg::SafeArea: {
            const float s = g_density;
            detail::setSafeArea({float(m.inset[0]) / s, float(m.inset[1]) / s, float(m.inset[2]) / s, float(m.inset[3]) / s});
            break;
        }
        }
    }
}

// The text of a java.lang.String
std::string utf8(jstring s) {
    const native::Memory memory;
    std::string out;
    nemi_system_fdg_java_text(detail::androidGame.vm, s, native::into(out));
    return out;
}
detail::FrameClock g_clock;

#if defined(NEMI_WITH_VULKAN)
// The GPU name is known only once the device exists: a weak one gets the lower resolution right away
// (before the renderer allocates its targets). True when the window buffers changed.
bool lowerResolutionForWeakGpu(ANativeWindow* win) {
    if (g_weakGpu || !g_device || !win) return false;
    if (const char* e = std::getenv("NEMI_RENDER_SCALE"); e && *e) return false;   // explicit choice
    if (!gfx::isWeakMobileGpu(g_device->info().name)) return false;
    g_weakGpu = true;
    applyRenderScale(win);
    return true;
}
#endif

bool initEGL() {
    if (g_dpy == EGL_NO_DISPLAY) {
        g_dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        eglInitialize(g_dpy, nullptr, nullptr);
        const EGLint attrs[] = {EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                                EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE};
        EGLint n = 0;
        if (!eglChooseConfig(g_dpy, attrs, &g_cfg, 1, &n) || n == 0) return false;
        const EGLint ctxAttrs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        g_ctx = eglCreateContext(g_dpy, g_cfg, EGL_NO_CONTEXT, ctxAttrs);
        // The GPU name before the window surface exists (EGL_KHR_surfaceless_context): a weak GPU gets its
        // lower render resolution now. Re-creating the surface afterwards left the window black on Adreno.
        const char* ext = eglQueryString(g_dpy, EGL_EXTENSIONS);
        if (ext && std::strstr(ext, "EGL_KHR_surfaceless_context") && !(std::getenv("NEMI_RENDER_SCALE") && *std::getenv("NEMI_RENDER_SCALE")) &&
            eglMakeCurrent(g_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, g_ctx)) {
            const char* r = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
            if (r && gfx::isWeakMobileGpu(r)) { g_weakGpu = true; applyRenderScale(g_app->window); }
            eglMakeCurrent(g_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        }
    }
    g_surf = eglCreateWindowSurface(g_dpy, g_cfg, g_app->window, nullptr);
    if (!eglMakeCurrent(g_dpy, g_surf, g_surf, g_ctx)) return false;
    if (const char* u = std::getenv("NEMI_BENCH_UNCAPPED"); u && *u == '1') eglSwapInterval(g_dpy, 0);   // benchmarks
    EGLint w = 0, h = 0;
    eglQuerySurface(g_dpy, g_surf, EGL_WIDTH, &w);
    eglQuerySurface(g_dpy, g_surf, EGL_HEIGHT, &h);
    auto& S = state();
    S.fbW = w; S.fbH = h;
    S.winW = float(w) / S.scale; S.winH = float(h) / S.scale;
    return true;
}

void termSurface() {
    if (g_surf != EGL_NO_SURFACE) {
        eglMakeCurrent(g_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        eglDestroySurface(g_dpy, g_surf);
        g_surf = EGL_NO_SURFACE;
    }
}

void onCmd(android_app* app, int32_t cmd) {
    auto& S = state();
    switch (cmd) {
    case APP_CMD_INIT_WINDOW:
        if (app->window) applyRenderScale(app->window);   // before the EGL surface / swapchain exist
#if defined(NEMI_WITH_VULKAN)
        if (app->window && (g_vulkan || (!g_device && wantVulkan(S.cfg)))) {   // GraphicsSettings.h
            gfx::VulkanWindow vw;
            vw.kind = gfx::VulkanWindow::Kind::Android;
            vw.window = uint64_t(reinterpret_cast<uintptr_t>(app->window));
            if (app->activity && app->activity->internalDataPath) vw.shaderCacheDir = std::string(app->activity->internalDataPath) + "/vk-shader-cache";
            if (const char* u = std::getenv("NEMI_BENCH_UNCAPPED"); u && *u == '1') vw.vsync = false;   // benchmarks: MAILBOX / IMMEDIATE when offered
            if (g_device) gfx::vulkanSetWindow(*g_device, &vw);
            else {
                std::string err;
                g_device = gfx::createVulkanDevice(vw, &err);
                if (g_device) {
                    g_vulkan = true;
                    if (lowerResolutionForWeakGpu(app->window)) gfx::vulkanSetWindow(*g_device, &vw);   // new swapchain size
                    if (S.cb.init) S.cb.init(*g_device);
                }
                else __android_log_print(ANDROID_LOG_WARN, "Nemi", "[gfx] %s, using OpenGL ES", err.c_str());
            }
            if (g_vulkan) {
                // the swapchain size is ours (GfxVulkan: Android swapchains take any extent, the compositor scales):
                // the window reports its physical size once a swapchain of that size was made
                S.fbW = g_bufW > 0 ? g_bufW : ANativeWindow_getWidth(app->window);
                S.fbH = g_bufH > 0 ? g_bufH : ANativeWindow_getHeight(app->window);
                S.winW = float(S.fbW) / S.scale; S.winH = float(S.fbH) / S.scale;
                g_inited = true;
                Event e; e.type = EventType::Resized; detail::dispatch(e);
                break;
            }
        }
#endif
        if (app->window && initEGL()) {
            if (!g_device) {
                // GfxGL.cpp program binary cache: linked programs kept in the app's files (an explicit
                // NEMI_GL_PROGRAM_CACHE wins; "0" turns it off).
                if (app->activity && app->activity->internalDataPath) {
                    const std::string dir = std::string(app->activity->internalDataPath) + "/gl-programs";
                    mkdir(dir.c_str(), 0700);
                    setenv("NEMI_GL_PROGRAM_CACHE", dir.c_str(), 0);
                }
                g_device = gfx::createGLDevice(gfx::Backend::GLES3);
                if (S.cb.init) S.cb.init(*g_device);
            }
            g_inited = true;
            Event e; e.type = EventType::Resized; detail::dispatch(e);
        }
        break;
    case APP_CMD_TERM_WINDOW:
#if defined(NEMI_WITH_VULKAN)
        if (g_vulkan && g_device) gfx::vulkanSetWindow(*g_device, nullptr);
#endif
        termSurface(); g_inited = false; g_clock.reset(); break;
    case APP_CMD_GAINED_FOCUS: { Event e; e.type = EventType::FocusGained; detail::dispatch(e); break; }
    case APP_CMD_LOST_FOCUS: { Event e; e.type = EventType::FocusLost; detail::dispatch(e); break; }
    case APP_CMD_DESTROY:
        __android_log_print(ANDROID_LOG_INFO, "Nemi", "[android] APP_CMD_DESTROY");
        S.quit = true; break;
    default: break;
    }
}

Key mapKeycode(int32_t k) { return keyFromCode(KeyCodes::Android, static_cast<unsigned long>(k)); }   // Back is Escape: pause / close a menu

int32_t onInput(android_app*, AInputEvent* ev) { return detail::androidEvent(ev, g_density); }
} // namespace

const char* name() { return "android"; }
bool setRenderScaleFactor(float factor) {
    if (const char* e = std::getenv("NEMI_RENDER_SCALE"); e && *e) return false;   // explicit absolute scale wins
    if (!std::isfinite(factor)) return false;
    factor = std::clamp(factor, 0.5f, 1.0f);
    if (factor == (g_scaleRequest > 0 ? g_scaleRequest : g_scaleFactor)) return true;
    g_scaleRequest = factor;
    return true;
}
float renderScaleFactor() { return g_scaleRequest > 0 ? g_scaleRequest : g_scaleFactor; }

void setTitle(const std::string&) {}

namespace {
// Packs inside the APK. `noCompress 'rpak'` in Gradle keeps them uncompressed in the APK, so
// AASSET_MODE_BUFFER maps the file instead of inflating it into memory.
class AssetSource final : public pack::Source {
public:
    explicit AssetSource(AAsset* a) : a_(a), size_(uint64_t(AAsset_getLength64(a))), map_(static_cast<const uint8_t*>(AAsset_getBuffer(a))) {}
    ~AssetSource() override { AAsset_close(a_); }
    uint64_t size() const override { return size_; }
    bool read(uint64_t off, void* dst, size_t n) override {
        if (off > size_ || n > size_ - off) return false;
        if (map_) {
            std::memcpy(dst, map_ + off, n);
            // The mapping is read-only and file-backed: once copied, release
            // the pages from this process (they stay in the page cache and
            // fault back in on the next access). Otherwise every byte ever
            // loaded from the pack stays counted in the app's memory (PSS).
            const uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
            const uintptr_t lo = (uintptr_t(map_ + off) + page - 1) & ~(page - 1);
            const uintptr_t hi = uintptr_t(map_ + off + n) & ~(page - 1);
            if (n >= 4 * page && hi > lo) madvise(reinterpret_cast<void*>(lo), hi - lo, MADV_DONTNEED);
            return true;
        }
        if (AAsset_seek64(a_, off64_t(off), SEEK_SET) < 0) return false;
        return AAsset_read(a_, dst, n) == int(n);
    }
    const uint8_t* mapped() const override { return map_; }

private:
    AAsset* a_;
    uint64_t size_;
    const uint8_t* map_;
};

std::unique_ptr<pack::Source> openAssetPack(const std::string& path) {
    if (!g_app) return nullptr;
    AAsset* a = AAssetManager_open(g_app->activity->assetManager, path.c_str(), AASSET_MODE_BUFFER);
    return a ? std::make_unique<AssetSource>(a) : nullptr;
}
} // namespace

bool mountPack(const std::string& path) {
    detail::ensurePacks(openAssetPack);
    return detail::mountPackWith(openAssetPack, path.rfind("content/", 0) == 0 ? path : "content/" + path);
}

static bool readOwnContentFile(const std::string& rel, std::string& out) {
    if (!state().packs.empty()) {
        if (state().packs.read(rel, out)) return true;
        detail::requestChunkFor(rel);
        if (state().packs.read(rel, out)) return true;
    }
    // Actor and voxel hosts name project files by full path (contentRoot()/file): same file, in the pack or loose.
    if (std::string inside; detail::insideContentRoot(rel, inside) && readOwnContentFile(inside, out)) return true;
    // Protected build: content comes only from its own encrypted pack — no loose files that could replace it.
    if (pack::isProtectedBuild()) return false;
    AAsset* a = AAssetManager_open(g_app->activity->assetManager, ("content/" + rel).c_str(), AASSET_MODE_BUFFER);
    if (!a) return false;
    const char* data = static_cast<const char*>(AAsset_getBuffer(a));
    const size_t n = size_t(AAsset_getLength(a));
    if (!data) { AAsset_close(a); return false; }
    out.assign(data, n);
    // Stored (uncompressed) assets are views into the APK mapping, which the
    // asset manager keeps for the whole process: drop the copied pages from
    // this process so loaded content does not stay counted in its memory.
    const uintptr_t page = uintptr_t(sysconf(_SC_PAGESIZE));
    const uintptr_t lo = (uintptr_t(data) + page - 1) & ~(page - 1);
    const uintptr_t hi = uintptr_t(data + n) & ~(page - 1);
    if (!AAsset_isAllocated(a) && n >= 4 * page && hi > lo) madvise(reinterpret_cast<void*>(lo), hi - lo, MADV_DONTNEED);
    AAsset_close(a);
    return true;
}

bool readContentFile(const std::string& rel, std::string& out) {
    if (!g_app) return false;
    detail::ensurePacks(openAssetPack);
    if (detail::overlayRead(rel, out, readOwnContentFile)) return true;   // player mods (docs/mods.md)
    return readOwnContentFile(rel, out);
}

namespace {
int64_t monotonicNs() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
// Watchdog thread: finishes the input events the game thread cannot read during a long frame. Keys the
// engine does not map (volume, media) go back to the system unhandled, as onKey leaves them; the rest are
// consumed, so Back does not finish the activity behind the game's back.
void inputWatchdog(std::atomic<bool>* stop) {
    while (!stop->load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        if (!detail::InputStall::stalled(g_lastPollNs.load(), monotonicNs())) continue;
        std::unique_lock<std::mutex> lock(g_inputMutex, std::try_to_lock);
        if (!lock.owns_lock()) continue;   // the game thread is polling: it reads them itself
        AInputQueue* q = g_app ? g_app->inputQueue : nullptr;
        if (!q) continue;
        int n = 0;
        AInputEvent* ev = nullptr;
        while (AInputQueue_getEvent(q, &ev) >= 0) {
            if (AInputQueue_preDispatchEvent(q, ev)) continue;
            int32_t handled = 1;
            if (AInputEvent_getType(ev) == AINPUT_EVENT_TYPE_KEY && mapKeycode(AKeyEvent_getKeyCode(ev)) == Key::Unknown) handled = 0;
            AInputQueue_finishEvent(q, ev, handled);
            ++n;
        }
        if (n) g_inputDropped.fetch_add(n);
    }
}
// Game thread, after a poll: release what dropped events may have left held (touches cancelled where they
// were last seen, keys up) and say once how many events a long frame swallowed.
void releaseDroppedInput() {
    const int n = g_inputDropped.exchange(0);
    if (!n) return;
    __android_log_print(ANDROID_LOG_WARN, "Nemi", "[android] %d input events arrived during a frame over %.0f s and were finished unread",
                        n, double(detail::InputStall::kStallNs) * 1e-9);
    for (const auto& t : detail::androidHeld.takeTouches()) {
        Event e; e.type = EventType::TouchCancel; e.x = t.x; e.y = t.y; e.touchId = t.id;
        detail::dispatch(e);
    }
    for (int k : detail::androidHeld.takeKeys()) {
        Event e; e.type = EventType::KeyUp; e.key = Key(k);
        detail::dispatch(e);
    }
}
} // namespace

void resolveContentRoot() { state().contentRoot = "content"; }

int run(const AppConfig& cfg, AppCallbacks cb) {
    auto& S = state();
    S.cfg = cfg; S.cb = std::move(cb);
    S.touch = true;
    resolveContentRoot();
    S.userDir = g_app->activity->internalDataPath ? g_app->activity->internalDataPath : ".";
    pack::setAndroidJavaVm(g_app->activity->vm);   // HTTP downloads of pack chunks
    AConfiguration* conf = AConfiguration_new();
    AConfiguration_fromAssetManager(conf, g_app->activity->assetManager);
    int32_t density = AConfiguration_getDensity(conf);
    AConfiguration_delete(conf);
    S.scale = density > 0 ? float(density) / 160.0f : 1.0f;
    g_density = S.scale;
    // game data: only the RHI backend matters here (game.json "graphics"); the window is the whole screen
    if (S.cb.configure) { AppConfig c = S.cfg; S.cb.configure(c); S.cfg.graphics = c.graphics; }

    if (const char* e = std::getenv("NEMI_PERF_LOG")) g_perf.window = std::atof(e);
    if (const char* e = std::getenv("NEMI_EXIT_AFTER_FRAMES")) g_perf.exitAfter = std::atol(e);
    g_app->onAppCmd = onCmd;
    g_app->onInputEvent = onInput;
    plugins::detail::setBackend(&androidPlugins());
    const char* loopExitReason = "quit requested";
    std::atomic<bool> watchdogStop{false};
    std::thread watchdog(inputWatchdog, &watchdogStop);
    struct WatchdogJoin {
        std::atomic<bool>& stop; std::thread& t;
        ~WatchdogJoin() { stop = true; if (t.joinable()) t.join(); }
    } watchdogJoin{watchdogStop, watchdog};
    while (!S.quit) {
        int events = 0;
        android_poll_source* src = nullptr;
        {
            std::lock_guard<std::mutex> inputLock(g_inputMutex);
            while (ALooper_pollOnce(g_inited ? 0 : -1, nullptr, &events, reinterpret_cast<void**>(&src)) >= 0) {
                if (src) src->process(g_app, src);
                if (g_app->destroyRequested) { loopExitReason = "activity destroyed"; S.quit = true; break; }
            }
            g_lastPollNs = monotonicNs();
        }
        releaseDroppedInput();
        if (g_device) drainTextQueue();
        if (!g_inited || S.quit) continue;
        EGLint w = 0, h = 0;
        if (g_vulkan) {
            w = g_bufW > 0 ? g_bufW : ANativeWindow_getWidth(g_app->window);
            h = g_bufH > 0 ? g_bufH : ANativeWindow_getHeight(g_app->window);
        }
        else {
            eglQuerySurface(g_dpy, g_surf, EGL_WIDTH, &w);
            eglQuerySurface(g_dpy, g_surf, EGL_HEIGHT, &h);
        }
        if (g_scaleRequest > 0 && g_app->window) {
            // setRenderScaleFactor: new window buffer size between frames. GLES: the next buffer the surface
            // dequeues has it (eglQuerySurface reports it after this swap); Vulkan: the swapchain follows g_bufW/H.
            g_scaleFactor = g_scaleRequest; g_scaleRequest = -1.0f;
            applyRenderScale(g_app->window);
            if (g_vulkan) { w = g_bufW; h = g_bufH; }
        }
        if (w != S.fbW || h != S.fbH) {
            S.fbW = w; S.fbH = h; S.winW = float(w) / S.scale; S.winH = float(h) / S.scale;
            Event e; e.type = EventType::Resized; detail::dispatch(e);
        }
        const double frameStart = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        double dt = g_clock.tick(frameStart);
        nemi::pulse::timed(nemi::pulse::Phase::Begin, [&] { g_device->beginFrame(S.fbW, S.fbH); });
        if (g_vulkan && !g_device->gpuHealthy()) { loopExitReason = "Vulkan beginFrame unhealthy"; break; }
        if (S.cb.frame) S.cb.frame(*g_device, dt);
        nemi::pulse::timed(nemi::pulse::Phase::End, [&] { g_device->endFrame(); });
        // Lost devices submit no work. Do not report empty frames as FPS.
        if (g_vulkan && !g_device->gpuHealthy()) { loopExitReason = "Vulkan endFrame unhealthy"; break; }
        if (S.cb.afterFrame) S.cb.afterFrame(*g_device);
        if (!g_vulkan) nemi::pulse::timed(nemi::pulse::Phase::Present, [&] { eglSwapBuffers(g_dpy, g_surf); });
        const double frameEnd = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if (g_perf.frame(frameStart, (frameEnd - frameStart) * 1000.0)) {
            loopExitReason = "benchmark frame limit"; S.quit = true;
        }
    }
    // Log directly, not through the detached stdio forwarding thread:
    // startup failures can otherwise exit before its final messages drain.
    __android_log_print(ANDROID_LOG_INFO, "Nemi",
        "[android] game loop exit: %s; backend=%s initialized=%d destroyRequested=%d gpuError=%s",
        loopExitReason, g_vulkan ? "vulkan" : "gles", int(g_inited),
        int(g_app->destroyRequested), g_device ? g_device->lastError().c_str() : "no device");
    if (!detail::finishAndroidGpu(g_device.get(), [&S] {
            if (S.cb.shutdown) S.cb.shutdown();
        })) {
        __android_log_print(ANDROID_LOG_ERROR, "Nemi",
            "[gpu] %s idle unavailable at exit; retaining device and owners until process exit",
            g_vulkan ? "vulkan" : "gles");
        g_quarantineGpu = true;
        return 0;
    }
    g_device.reset();
    termSurface();
    if (g_ctx != EGL_NO_CONTEXT) eglDestroyContext(g_dpy, g_ctx);
    if (g_dpy != EGL_NO_DISPLAY) eglTerminate(g_dpy);
    return 0;
}

} // namespace nemi::platform

// ---- JNI entry points of software.nemi.platform.NemiActivity (UI thread)

extern "C" {
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeText(JNIEnv*, jclass, jstring s) {
    nemi::platform::pushText({nemi::platform::TextMsg::Text, nemi::platform::utf8(s)});
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeKey(JNIEnv*, jclass, jint key) {
    nemi::platform::pushText({key == 0 ? nemi::platform::TextMsg::Backspace : nemi::platform::TextMsg::Enter, {}});
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeKeyboard(JNIEnv*, jclass, jint px) {
    nemi::platform::TextMsg m{nemi::platform::TextMsg::Keyboard, {}}; m.px = px;
    nemi::platform::pushText(std::move(m));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeSafeArea(JNIEnv*, jclass, jint l, jint t, jint r, jint b) {
    nemi::platform::TextMsg m{nemi::platform::TextMsg::SafeArea, {}};
    m.inset[0] = l; m.inset[1] = t; m.inset[2] = r; m.inset[3] = b;
    nemi::platform::pushText(std::move(m));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativePluginReply(JNIEnv*, jclass, jlong id, jboolean ok, jstring data) {
    nemi::plugins::detail::completeCall(uint64_t(id), ok != JNI_FALSE, nemi::platform::utf8(data));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativePluginEvent(JNIEnv*, jclass, jstring plugin, jstring event, jstring data) {
    nemi::plugins::emit(nemi::platform::utf8(plugin), nemi::platform::utf8(event), nemi::platform::utf8(data));
}
JNIEXPORT void JNICALL Java_software_nemi_platform_NemiActivity_nativeTextInputEnded(JNIEnv*, jclass) {
    nemi::platform::pushText({nemi::platform::TextMsg::Ended, {}});
}
}

namespace {
// stdout / stderr of the engine ("[gfx] Vulkan <GPU>", warnings) go to logcat under the Nemi tag
void redirectStdioToLogcat() {
    static int fds[2] = {-1, -1};
    if (fds[0] >= 0 || pipe(fds) != 0) return;
    setvbuf(stdout, nullptr, _IOLBF, 0); setvbuf(stderr, nullptr, _IONBF, 0);
    dup2(fds[1], 1); dup2(fds[1], 2);
    std::thread([] {
        char buf[1024]; std::string line;
        for (ssize_t n; (n = read(fds[0], buf, sizeof buf)) > 0;) {
            line.append(buf, size_t(n));
            for (size_t nl; (nl = line.find('\n')) != std::string::npos; line.erase(0, nl + 1))
                __android_log_write(ANDROID_LOG_INFO, "Nemi", line.substr(0, nl).c_str());
        }
    }).detach();
}
} // namespace

void android_main(android_app* app) {
    nemi::platform::g_app = app;
    nemi::platform::detail::androidGame = {reinterpret_cast<intptr_t>(app->activity->vm), reinterpret_cast<intptr_t>(app->activity->clazz), {}};
    redirectStdioToLogcat();
    std::vector<std::string> args{"nemi"};
    {
        const nemi::native::Memory memory;
        nemi_system_fdg_android_wishes({[](void* to, fl_str one) { static_cast<std::vector<std::string>*>(to)->push_back(nemi::native::text(one)); }, &args});
        nemi_system_fdg_android_fast_cores();
    }
    std::vector<char*> argv;
    for (auto& s : args) argv.push_back(s.data());
    argv.push_back(nullptr);
    const int result = nemiMain(int(args.size()), argv.data());
    __android_log_print(ANDROID_LOG_INFO, "Nemi", "[android] nemiMain returned %d", result);
    {
        const nemi::native::Memory memory;
        nemi_system_fdg_java_leave(nemi::platform::detail::androidGame.vm);
    }
    // NativeActivity may call android_main again in the same process when the activity is
    // recreated, but the engine and the app keep function-level statics (platform state with
    // quit=true, the game client) that are not designed to be re-entered. Ending the process
    // gives the next launch a clean start, which is what players expect after "back".
    if (nemi::platform::g_quarantineGpu) {
        std::fflush(nullptr);
        std::_Exit(0); // bypass static client, device and EGL teardown only on a failed barrier
    }
    std::exit(0);
}
